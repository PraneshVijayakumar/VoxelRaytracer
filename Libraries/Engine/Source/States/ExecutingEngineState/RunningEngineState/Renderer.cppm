module;
#include <Assets/SharedSource/SharedDebugAABB.h>
#include <Assets/SharedSource/SharedTexture.h>

export module Engine.States.ExecutingEngineState.RunningEngineState.Renderer;

import std;
import Core.Containers.ResizableArray;
import Core.Math.Vector3;
import Core.Math.AABB;
import Core.Math.Vector2Int;
import Core.MemoryManagement.GeneralMemoryManager;
import Core.MemoryManagement.StackMemoryJanitor;
import Core.String;
import Core.String.StringStackMemoryUtility;
import Platform.PlatformFiles;
import Platform.PlatformWindow;
import GPUController.GPUController;
import GPUController.GPUBuffer;
import GPUController.GPUShader;
import GPUController.GPUQueue;
import Engine.Config.CompileTimeConfig;
import Engine.Camera.Camera;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;
import Engine.States.ExecutingEngineState.GenerateDirtTexelShader;
import Engine.States.ExecutingEngineState.RenderPixelShader;
import Engine.Profiler.Profiler;

namespace forge
{
    export class Renderer
    {
    public:

        Renderer(GPUController *gpuController,
				 GPUQueue *gpuQueue,
				 PlatformFiles *platformFiles,
				 PlatformWindow *platformWindow,
				 const Camera &mainCamera,
				 const VoxelGrid &voxelGrid,
				 GPUBuffer *voxelDataBuffer) :
		mPlatformWindow(platformWindow),
        mGPUController(gpuController),
		mGPUQueue(gpuQueue),
        mMainCamera(mainCamera),
		mVoxelGrid(voxelGrid),
		mVoxelDataBuffer(voxelDataBuffer)
        {
            mTexturesBuffer = mGPUController->allocateBuffer(sizeof(SharedTexture) * 5);
            mDebugAABBsBuffer = mGPUController->allocateBuffer(sizeof(SharedDebugAABB) * mMaxNumberOfDebugAABBs);
            this->generateTextures(platformFiles);
			this->createRenderPixelShader(platformFiles);
        }

        ~Renderer()
        {
            GeneralMemoryManager::getInstance().destroyObject(mRenderPixelShader);
            GeneralMemoryManager::getInstance().destroyObject(mGenerateDirtTexelShader);
        }

		Vector2Int<int> getScreenResolution()
		{
			return mPlatformWindow->getResolution();
		}

		void setIsOctreeVisualizationEnabled(bool isEnabled)
		{
			mIsOctreeVisualizationEnabled = isEnabled;
		}

		void addDebugAABB(const AABB &aabb, const Vector3 &color)
		{
			SharedDebugAABB sharedDebugAABB;
			{
				const Vector3 &aabbMinPoint = aabb.getMinPoint();
				const Vector3 &aabbMaxPoint = aabb.getMaxPoint();

				sharedDebugAABB.mAABB.mMinPoint.x = aabbMinPoint.mX;
				sharedDebugAABB.mAABB.mMinPoint.y = aabbMinPoint.mY;
				sharedDebugAABB.mAABB.mMinPoint.z = aabbMinPoint.mZ;

				sharedDebugAABB.mAABB.mMaxPoint.x = aabbMaxPoint.mX;
				sharedDebugAABB.mAABB.mMaxPoint.y = aabbMaxPoint.mY;
				sharedDebugAABB.mAABB.mMaxPoint.z = aabbMaxPoint.mZ;

				sharedDebugAABB.mColor.x = color.mX;
				sharedDebugAABB.mColor.y = color.mY;
				sharedDebugAABB.mColor.z = color.mZ;
			}
			mDebugAABBs.append(sharedDebugAABB);
		}

        void render()
		{
			const StackMemoryJanitor stackMemoryJanitor;

			if (!mDebugAABBs.isEmpty()) {
				mGPUQueue->enqueueBufferWrite(&mDebugAABBs[0], mDebugAABBsBuffer, 0, sizeof(SharedDebugAABB) * mDebugAABBs.getElementCount());
			}
			
			{ // Pass arguments to the parameters of the renderer kernel
				mRenderPixelShader->setCameraPosition(mMainCamera.getPosition());
				mRenderPixelShader->setCameraOrientationXAxis(mMainCamera.getOrientation().getXAxis());
				mRenderPixelShader->setCameraOrientationYAxis(mMainCamera.getOrientation().getYAxis());
				mRenderPixelShader->setCameraOrientationZAxis(mMainCamera.getOrientation().getZAxis());
				mRenderPixelShader->setCameraVerticalFieldOfViewInDegrees(mMainCamera.getVerticalFieldOfView());
				mRenderPixelShader->setIsOctreeVisualizationEnabled(mIsOctreeVisualizationEnabled);
				mRenderPixelShader->setNumberOfDebugAABBs(mDebugAABBs.getElementCount());
			}

			mGPUQueue->enqueueShaderDispatch(mRenderPixelShader->mGPUShader, mPlatformWindow->getResolution().mX, mPlatformWindow->getResolution().mY, 1);
			mGPUQueue->execute();

			if constexpr (CompileTimeConfig::profilingEnabled) {
				mPlatformWindow->drawDebugText(Vector2Int<int>(1, 1), stringConvertAndCombine(stringGetStackMemoryAllocationFunction(), u8"FPS : ", Profiler::getInstance().getFramerate()));
			}
			
			mGPUController->presentFrameImage();
			mDebugAABBs.clear();
		}

    private:

        void generateTextures(PlatformFiles *platformFiles)
		{
			{ // Create the generate dirt texture shader
				const char8_t *shaderSourceString = platformFiles->openTextFile(u8"Assets/OpenCLCSource/Kernels/GenerateDirtTexel.cl");
				GPUShader *generateDirtTexelShader = mGPUController->createShader(shaderSourceString);
				GeneralMemoryManager::getInstance().destroyObject(shaderSourceString);
				mGenerateDirtTexelShader = GeneralMemoryManager::getInstance().createObject<GenerateDirtTexelShader>(generateDirtTexelShader);
			}

			mGenerateDirtTexelShader->setTextureBuffer(mTexturesBuffer);
			mGenerateDirtTexelShader->setTextureIndex(0);
			mGPUQueue->enqueueShaderDispatch(mGenerateDirtTexelShader->mGPUShader, mTextureSize, mTextureSize, 1);
			mGPUQueue->execute();
		}

		void createRenderPixelShader(PlatformFiles *platformFiles)
		{
			const char8_t *shaderSourceString = platformFiles->openTextFile(u8"Assets/OpenCLCSource/Kernels/RenderPixel.cl");
			GPUShader *renderPixelShader = mGPUController->createShader(shaderSourceString);
			GeneralMemoryManager::getInstance().destroyObject(shaderSourceString);
			mRenderPixelShader = GeneralMemoryManager::getInstance().createObject<RenderPixelShader>(renderPixelShader);
			mRenderPixelShader->setKernelTexturesBuffer(mTexturesBuffer);
			mRenderPixelShader->setKernelVoxelArrayBuffer(mVoxelDataBuffer);
			mRenderPixelShader->setVoxelOctreeDepth(mVoxelGrid.getOctreeDepth());
			mRenderPixelShader->setKernelDebugAABBsBuffer(mDebugAABBsBuffer);
			mRenderPixelShader->setOutputUInt8Framebuffer(mGPUController->getFrameImageBuffer());
		}

		PlatformWindow *const mPlatformWindow;
        GPUController *const mGPUController;
		GPUQueue *const mGPUQueue;
        const Camera &mMainCamera;
		const VoxelGrid &mVoxelGrid;
		GPUBuffer *mVoxelDataBuffer;
        const std::size_t mTextureSize = 16;
		GPUBuffer *mTexturesBuffer;
        const std::size_t mMaxNumberOfDebugAABBs = 10;
		GPUBuffer *mDebugAABBsBuffer;
        GenerateDirtTexelShader *mGenerateDirtTexelShader;
		RenderPixelShader *mRenderPixelShader;
		bool mIsOctreeVisualizationEnabled = false;
		ResizableArray<SharedDebugAABB> mDebugAABBs;
    };
}