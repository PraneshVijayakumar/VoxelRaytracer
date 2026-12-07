export module Engine.States.ExecutingEngineState.RunningEngineState.SimulationEngineState.SimulationEngineState;

import Core.MemoryManagement.GeneralMemoryManager;
import Platform.PlatformWindow;
import Platform.PlatformInput;
import GPUController.GPUBuffer;
import GPUController.GPUShader;
import GPUController.GPUQueue;
import Engine.Camera.CameraRays;
import Engine.EngineData;
import Engine.StateMachine.StateMachine;
import Engine.States.EngineState;
import Engine.States.ExecutingEngineState.RunningEngineState.SimulationEngineState.GenerateNodeShader;
import Engine.States.ExecutingEngineState.RunningEngineState.SimulationEngineState.GenerateVoxelShader;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;
import Engine.States.ExecutingEngineState.RunningEngineState.CameraController;

namespace forge
{
	export class SimulationEngineState : public EngineState
	{
	public:

		SimulationEngineState(StateMachine &stateMachine, EngineData &engineData, CameraController &cameraController, VoxelGrid &voxelGrid, GPUQueue *gpuQueue, GPUBuffer *voxelBuffer) :
		EngineState(stateMachine, engineData),
		mVoxelGrid(voxelGrid),
		mGPUQueue(gpuQueue),
		mVoxelBuffer(voxelBuffer),
		mCameraController(cameraController)
		{
			{ // Create the generate voxel shader
				const char8_t *shaderSourceString = mEngineData.mPlatform->getPlatformFiles()->openTextFile(u8"Assets/OpenCLCSource/Kernels/GenerateVoxel.cl");
				GPUShader *generateVoxelShader = mEngineData.mGPUController->createShader(shaderSourceString);
				GeneralMemoryManager::getInstance().destroyObject(shaderSourceString);
				mGenerateVoxelShader = GeneralMemoryManager::getInstance().createObject<GenerateVoxelShader>(generateVoxelShader);
			}

			{ // Create the generate node shader
				const char8_t *shaderSourceString = mEngineData.mPlatform->getPlatformFiles()->openTextFile(u8"Assets/OpenCLCSource/Kernels/GenerateNode.cl");
				GPUShader *generateNodeShader = mEngineData.mGPUController->createShader(shaderSourceString);
				GeneralMemoryManager::getInstance().destroyObject(shaderSourceString);
				mGenerateNodeShader = GeneralMemoryManager::getInstance().createObject<GenerateNodeShader>(generateNodeShader);
			}
		}

		~SimulationEngineState() override
		{
			GeneralMemoryManager::getInstance().destroyObject(mGenerateVoxelShader);
			GeneralMemoryManager::getInstance().destroyObject(mGenerateNodeShader);
		}

		void update(float deltaTime) override
		{
			mCameraController.update(deltaTime);
			mOffset += 10.0f * deltaTime;
			this->generateWorld();
		}

	private:

		void generateWorld()
		{
			{ // Generate the voxels
				mGenerateVoxelShader->setKernelVoxelArrayBuffer(mVoxelBuffer);
				mGenerateVoxelShader->setVoxelOctreeDepth(mVoxelGrid.getOctreeDepth());
				mGenerateVoxelShader->setOffset(mOffset);
				mGPUQueue->enqueueShaderDispatch(mGenerateVoxelShader->mGPUShader, mVoxelGrid.getSideLength(), mVoxelGrid.getSideLength(), mVoxelGrid.getSideLength());
			}
			
			{ // Generate all the parent nodes
				mGenerateNodeShader->setKernelVoxelArrayBuffer(mVoxelBuffer);

				std::uint32_t currentGridSideLength = mVoxelGrid.getSideLength() / 2;
				for (std::uint32_t octreeDepth = mVoxelGrid.getOctreeDepth() - 1; octreeDepth != 0; --octreeDepth) {
					mGenerateNodeShader->setVoxelOctreeDepth(octreeDepth);
					mGPUQueue->enqueueShaderDispatch(mGenerateNodeShader->mGPUShader, currentGridSideLength, currentGridSideLength, currentGridSideLength);
					currentGridSideLength /= 2;
				}
			}
		}

		CameraController &mCameraController;
		GenerateVoxelShader *mGenerateVoxelShader;
		GenerateNodeShader *mGenerateNodeShader;
		VoxelGrid &mVoxelGrid;
		GPUQueue *mGPUQueue;
		GPUBuffer *mVoxelBuffer;
		float mOffset = 0.0f;
	};
}