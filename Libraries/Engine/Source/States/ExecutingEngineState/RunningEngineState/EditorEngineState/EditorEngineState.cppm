export module Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.EditorEngineState;

import Core.Math.Vector2Int;
import Core.MemoryManagement.GeneralMemoryManager;
import Platform.PlatformWindow;
import Platform.PlatformInput;
import GPUController.GPUBuffer;
import GPUController.GPUQueue;
import Engine.Camera.Camera;
import Engine.Camera.CameraRays;
import Engine.EngineData;
import Engine.StateMachine.StateMachine;
import Engine.States.EngineState;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;
import Engine.States.ExecutingEngineState.RunningEngineState.CameraController;
import Engine.States.ExecutingEngineState.RunningEngineState.Renderer;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.Editor;

namespace forge
{
	export class EditorEngineState : public EngineState
	{
	public:

		EditorEngineState(StateMachine &stateMachine, EngineData &engineData, VoxelGrid &voxelGrid, GPUQueue *gpuQueue, GPUBuffer *voxelDataBuffer, const CameraRays &cameraRays, CameraController &cameraController, Renderer &renderer) :
		EngineState(stateMachine, engineData),
		mVoxelGrid(voxelGrid),
		mGPUQueue(gpuQueue),
		mVoxelDataBuffer(voxelDataBuffer),
		mCameraRays(cameraRays),
		mCameraController(cameraController),
		mRenderer(renderer)
		{
			mEditor = GeneralMemoryManager::getInstance().createObject<Editor>(*mEngineData.mPlatform->getPlatformInput(),
																			   gpuQueue,
																			   voxelDataBuffer,
																			   voxelGrid,
																			   cameraRays,
																			   cameraController,
																			   renderer);
		}

		~EditorEngineState() override
		{
			GeneralMemoryManager::getInstance().destroyObject(mEditor);
		}

		void enter() override
		{
			mGPUQueue->enqueueBufferRead(mVoxelDataBuffer, 0, &(*mVoxelGrid.getVoxelDataArray())[0], mVoxelGrid.getVoxelDataArray()->getElementCount() * sizeof(VoxelGrid::VoxelData));
			mGPUQueue->execute();

			mEditor->reset();
		}

		void update(float deltaTime) override
		{
			mCameraController.update(deltaTime);
			mEditor->update();
		}

	private:

		VoxelGrid &mVoxelGrid;
		GPUQueue *mGPUQueue;
		GPUBuffer *mVoxelDataBuffer;
		const CameraRays &mCameraRays;
		CameraController &mCameraController;
		Renderer &mRenderer;
		Editor *mEditor;
	};
}