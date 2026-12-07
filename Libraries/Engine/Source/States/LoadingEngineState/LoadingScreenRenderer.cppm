export module Engine.States.LoadingEngineState.LoadingScreenRenderer;

import Core.Math.Vector2Int;
import Core.MemoryManagement.GeneralMemoryManager;
import Platform.PlatformFiles;
import GPUController.GPUController;
import GPUController.GPUShader;
import GPUController.GPUQueue;
import Engine.States.LoadingEngineState.RenderLoadingScreenPixelShader;

namespace forge
{
    export class LoadingScreenRenderer
    {
    public:

        LoadingScreenRenderer(PlatformFiles *platformFiles, GPUController *gpuController, const Vector2Int<int> &screenResolution) :
        mGPUController(gpuController),
		mScreenResolution(screenResolution)
        {
            { // Create the loading screen pixel shader
                const char8_t *shaderSourceString = platformFiles->openTextFile(u8"Assets/OpenCLCSource/Kernels/RenderLoadingScreenPixel.cl");
                GPUShader *renderLoadingScreenPixelGPUShader = mGPUController->createShader(shaderSourceString);
                GeneralMemoryManager::getInstance().deallocate(shaderSourceString);
                mRenderLoadingScreenPixelShader = GeneralMemoryManager::getInstance().createObject<RenderLoadingScreenPixelShader>(renderLoadingScreenPixelGPUShader);
                mRenderLoadingScreenPixelShader->setOutputUInt8Framebuffer(mGPUController->getFrameImageBuffer());
            }
            
            mGPUQueue = mGPUController->createQueue();
            this->setTimePassed(0.0f);
        }

        ~LoadingScreenRenderer()
        {
            GeneralMemoryManager::getInstance().destroyObject(mRenderLoadingScreenPixelShader);
        }

        void setTimePassed(float timePassed)
        {
            mRenderLoadingScreenPixelShader->setTimePassed(timePassed);
        }

        void render()
		{
			mGPUQueue->enqueueShaderDispatch(mRenderLoadingScreenPixelShader->mGPUShader, mScreenResolution.mX, mScreenResolution.mY, 1);
            mGPUQueue->execute();
            mGPUController->presentFrameImage();
		}

    private:

        GPUController *const mGPUController;
		const Vector2Int<int> mScreenResolution;
        RenderLoadingScreenPixelShader *mRenderLoadingScreenPixelShader;
        GPUQueue *mGPUQueue;
    };
}