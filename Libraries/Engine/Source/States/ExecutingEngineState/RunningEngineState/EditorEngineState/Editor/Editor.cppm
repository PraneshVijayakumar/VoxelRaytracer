export module Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.Editor;

import Core.Commands.CommandManager;
import Core.MemoryManagement.GeneralMemoryManager;
import Core.Math.Vector2Int;
import GPUController.GPUBuffer;
import GPUController.GPUQueue;
import Platform.PlatformInput;
import Engine.Camera.CameraRays;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;
import Engine.States.ExecutingEngineState.RunningEngineState.CameraController;
import Engine.States.ExecutingEngineState.RunningEngineState.Renderer;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorTools.EditorTool;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorTools.BlockEditTool;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorTools.RectangleEditTool;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorToolData;

namespace forge
{
	export class Editor
	{
	public:

		Editor(PlatformInput &platformInput,
			   GPUQueue *gpuQueue,
			   GPUBuffer *voxelDataBuffer,
			   VoxelGrid &voxelGrid,
			   const CameraRays &cameraRays,
			   const CameraController &cameraController,
			   Renderer &renderer) :
		mEditorToolData(platformInput, gpuQueue, voxelDataBuffer, voxelGrid, cameraRays, cameraController, renderer)
		{
			mEditorToolData.mCommandManager = GeneralMemoryManager::getInstance().createObject<CommandManager>();
			mEditorToolData.mCurrentBrushVoxelData.mVoxelID = 1;

			// Create all the editor tools
			mRectangleEditTool = GeneralMemoryManager::getInstance().createObject<RectangleEditTool>(mEditorToolData);
			mBlockEditTool = GeneralMemoryManager::getInstance().createObject<BlockEditTool>(mEditorToolData);
			// No editor tool is selected on editor startup
			mCurrentEditorTool = nullptr;
		}

		~Editor()
		{
			if (mCurrentEditorTool) {
				mCurrentEditorTool->deactivate();
			}

			GeneralMemoryManager::getInstance().destroyObject(mBlockEditTool);
			GeneralMemoryManager::getInstance().destroyObject(mRectangleEditTool);
			GeneralMemoryManager::getInstance().destroyObject(mEditorToolData.mCommandManager);
		}

		void update()
		{
			this->handleInput();
			// If mouse look is not enabled, then a voxel face is in focus
			if (!mEditorToolData.mCameraController.getIsRotationEnabled()) {
				if (mCurrentEditorTool) {
					mCurrentEditorTool->update();
				}
			}
		}

		void reset()
		{
			mEditorToolData.mCommandManager->clear();
		}

	private:

		template<typename EditorToolType>
		void toggleEditorTool(EditorToolType *pEditorTool)
		{
			// If an editor tool is currently selected
			if (mCurrentEditorTool) {
				// If the selected editor tool is the same as the one being toggled
				if (typeid(*mCurrentEditorTool) == typeid(EditorToolType)) {
					// Deselect the curent editor tool
					mCurrentEditorTool->deactivate();
					mCurrentEditorTool = nullptr;
				} else {
					// Deactivate the current editor tool
					mCurrentEditorTool->deactivate();

					// Select the editor tool
					mCurrentEditorTool = pEditorTool;
					mCurrentEditorTool->activate();
				}
			} else {
				// Select the editor tool
				mCurrentEditorTool = pEditorTool;
				mCurrentEditorTool->activate();
			}
		}

		void handleInput()
		{
			for (std::size_t eventIndex = 0; eventIndex < mEditorToolData.mPlatformInput.getEventCount(); ++eventIndex) {
				const PlatformInput::Event &event = mEditorToolData.mPlatformInput.getEvent(eventIndex);
				
				if (event.type == PlatformInput::EventType::KeyUp) {
					if (event.data.keyUpData.keyCode == PlatformInput::KeyCode::Number1) {
						this->toggleEditorTool(mRectangleEditTool);
					} else if (event.data.keyUpData.keyCode == PlatformInput::KeyCode::Number2) {
						this->toggleEditorTool(mBlockEditTool);
					} else if (event.data.keyUpData.keyCode == PlatformInput::KeyCode::Z) {
						if (mEditorToolData.mPlatformInput.isKeyDown(PlatformInput::KeyCode::LeftControl)) {
							if (mEditorToolData.mPlatformInput.isKeyDown(PlatformInput::KeyCode::LeftShift)) {
								mEditorToolData.mCommandManager->redo();
							} else {
								mEditorToolData.mCommandManager->undo();
							}
						}
					}
				}
			}
		}

		EditorToolData mEditorToolData;

		EditorTool *mCurrentEditorTool = nullptr;
		RectangleEditTool *mRectangleEditTool = nullptr;
		BlockEditTool *mBlockEditTool = nullptr;
	};
}