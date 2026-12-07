export module Engine.States.ExecutingEngineState.RunningEngineState.RunningEngineState;

import Core.Math.Vector2;
import Core.MemoryManagement.GeneralMemoryManager;
import Platform.PlatformWindow;
import Platform.PlatformInput;
import GPUController.GPUController;
import GPUController.GPUBuffer;
import GPUController.GPUQueue;
import Engine.EngineData;
import Engine.Config.CompileTimeConfig;
import Engine.Profiler.Profiler;
import Engine.Camera.Camera;
import Engine.Camera.CameraRays;
import Engine.StateMachine.StateMachine;
import Engine.States.EngineState;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.EditorEngineState;
import Engine.States.ExecutingEngineState.RunningEngineState.SimulationEngineState.SimulationEngineState;
import Engine.States.ExecutingEngineState.RunningEngineState.CameraController;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;
import Engine.States.ExecutingEngineState.RunningEngineState.Renderer;

namespace forge
{
	export class RunningEngineState : public EngineState
	{
	public:

		RunningEngineState(StateMachine &stateMachine, EngineData &engineData) :
		EngineState(stateMachine, engineData),
		mVoxelGrid(10),
		mCameraRays(mEngineData.mPlatform->getPlatformWindow()->getResolution(), mMainCamera.getVerticalFieldOfView()),
		mCameraController(mMainCamera, mEngineData.mPlatform->getPlatformInput())
		{
			mVoxelDataBuffer = mEngineData.mGPUController->allocateBuffer(sizeof(VoxelGrid::VoxelData) * mVoxelGrid.getVoxelDataArray()->getElementCount());
			mGPUQueue = mEngineData.mGPUController->createQueue();

			mRenderer = GeneralMemoryManager::getInstance().createObject<Renderer>(mEngineData.mGPUController,
																				   mGPUQueue,
																				   mEngineData.mPlatform->getPlatformFiles(),
																				   mEngineData.mPlatform->getPlatformWindow(),
																				   mMainCamera,
																				   mVoxelGrid,
																				   mVoxelDataBuffer);

			mChildStateMachine.registerState<EditorEngineState>(engineData, mVoxelGrid, mGPUQueue, mVoxelDataBuffer, mCameraRays, mCameraController, *mRenderer);
			mChildStateMachine.registerState<SimulationEngineState>(engineData, mCameraController, mVoxelGrid, mGPUQueue, mVoxelDataBuffer);
		}

		~RunningEngineState() override
		{
			GeneralMemoryManager::getInstance().destroyObject(mRenderer);
		}

		void enter() override
		{
			mEngineData.mPlatform->getPlatformWindow()->setIsMouseCaptureEnabled(mEngineData.mPlatform->getPlatformInput()->isMouseButtonDown(PlatformInput::MouseButtonCode::Right));
			mCameraController.setIsRotationEnabled(mEngineData.mPlatform->getPlatformInput()->isMouseButtonDown(PlatformInput::MouseButtonCode::Right));
			mChildStateMachine.queueStateChange<SimulationEngineState>();
		}

		void update(float deltaTime) override
		{
			this->handleInput();
			mChildStateMachine.update(deltaTime);
			mRenderer->render();

			if constexpr (CompileTimeConfig::profilingEnabled) {
				Profiler::getInstance().markFrameCompletion();
			}
		}

	private:

		void handleInput()
		{
			for (std::size_t eventIndex = 0; eventIndex < mEngineData.mPlatform->getPlatformInput()->getEventCount(); ++eventIndex) {
				const PlatformInput::Event &event = mEngineData.mPlatform->getPlatformInput()->getEvent(eventIndex);
				
				if (event.type == PlatformInput::EventType::KeyUp) {
					if (event.data.keyUpData.keyCode == PlatformInput::KeyCode::E) {
						mChildStateMachine.queueStateChange<EditorEngineState>();
					} else if (event.data.keyUpData.keyCode == PlatformInput::KeyCode::R) {
						mChildStateMachine.queueStateChange<SimulationEngineState>();
					} else if (event.data.keyUpData.keyCode == PlatformInput::KeyCode::V) {
						mIsOctreeVisualizationEnabled = !mIsOctreeVisualizationEnabled;
						mRenderer->setIsOctreeVisualizationEnabled(mIsOctreeVisualizationEnabled);
					}
				} else if (event.type == PlatformInput::EventType::MouseButtonDown) {
					if (event.data.mouseButtonDownData.mouseButtonCode == PlatformInput::MouseButtonCode::Right) {
						mMouseCoordsOnCameraRotationStart = event.data.mouseButtonDownData.relativeCoords;
						mEngineData.mPlatform->getPlatformWindow()->setIsMouseCaptureEnabled(true);
						mCameraController.setIsRotationEnabled(true);
					}
				} else if (event.type == PlatformInput::EventType::MouseButtonUp) {
					if (event.data.mouseButtonDownData.mouseButtonCode == PlatformInput::MouseButtonCode::Right) {
						mEngineData.mPlatform->getPlatformWindow()->setMouseCursorCoords(mMouseCoordsOnCameraRotationStart);
						mEngineData.mPlatform->getPlatformWindow()->setIsMouseCaptureEnabled(false);
						mCameraController.setIsRotationEnabled(false);
					}
				}
			}
		}

		StateMachine mChildStateMachine;
		Camera mMainCamera;
		CameraRays mCameraRays;
		CameraController mCameraController;
		VoxelGrid mVoxelGrid;
		GPUQueue *mGPUQueue;
		GPUBuffer *mVoxelDataBuffer;
		Renderer *mRenderer;
		bool mIsOctreeVisualizationEnabled = false;
		Vector2Int<int> mMouseCoordsOnCameraRotationStart;
	};
}