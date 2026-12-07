export module Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorTools.BlockEditTool;

import std;
import Core.Logging;
import Core.Containers.ResizableArray;
import Core.Math.Vector3Int;
import Core.Math.Plane;
import Core.Math.Ray;
import Core.Math.IntersectionTests;
import Core.Math.CommonMathUtility;
import GPUController.GPUController;
import Platform.PlatformInput;
import Engine.Camera.CameraRays;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;
import Engine.States.ExecutingEngineState.RunningEngineState.CameraController;
import Engine.States.ExecutingEngineState.RunningEngineState.Renderer;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGridIntersectionTest;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorCommands.SetVoxelsEditorCommand;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorTools.EditorTool;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorToolData;

namespace forge
{
	// Edits a block of voxels that is shaped like a cuboid.
	// The block is selected by selecting the minimum and maximum corner voxels of the block.
	// The two corner voxels can be selected in any order
	export class BlockEditTool : public EditorTool
	{
	public:

		BlockEditTool(EditorToolData &editorToolData) :
		EditorTool(editorToolData)
		{
		}

		void update() override
		{
			// If mouse look is enabled, then the current focus voxel should not be updated
			if (mEditorToolData.mCameraController.getIsRotationEnabled()) {
				return;
			}

			// Get the camera ray for the pixel that the mouse cursor is currently over
			const Ray &singleVoxelEditRay = mEditorToolData.mCameraRays.getRayForPixel(mEditorToolData.mCameraController.getCamera().getPosition(),
																					   mEditorToolData.mCameraController.getCamera().getOrientation(),
																					   mEditorToolData.mPlatformInput.getMouseCursorCoords());

			// Find the voxel that is the current focus distance away from the camera in the direction of the camera ray
			RayAndVoxelDataIntersectionData rayAndVoxelDataIntersectionData;
			rayAndVoxelGridIntersectionTest(singleVoxelEditRay, mEditorToolData.mVoxelGrid, rayAndVoxelDataIntersectionData, false, this->currentFocusVoxelDistance);

			// Update the current focus voxel
			this->currentFocusVoxelCoords = rayAndVoxelDataIntersectionData.mVoxelCoords;

			this->handleInput();
			this->render();
		}

	protected:

		void activateImplementation() override
		{
			// Reset the voxel edit distance every time the tool is activated
			this->currentFocusVoxelDistance = 5;
			this->firstCornerVoxelSelected = false;
		}

		void deactivateImplementation() override
		{
		}

	private:

		void onMouseLeftButtonUp()
		{
			// If mouse look is enabled, then the focus voxel distance should not be edited
			if (mEditorToolData.mCameraController.getIsRotationEnabled()) {
				return;
			}

			// If the first block edit voxel has already been selected
			if(this->firstCornerVoxelSelected)
			{
				// Set the second corner voxel coords to be equal to the current focus voxel coords
				this->secondCornerVoxelCoords = this->currentFocusVoxelCoords;

				// Calculate the integer coordinates of the minimum and maximum corner voxels of the block
				Vector3Int<VoxelGrid::VoxelCoordType> selectedBlockAABBMinCoords;
				selectedBlockAABBMinCoords.mX = min(this->firstCornerVoxelCoords.mX, this->secondCornerVoxelCoords.mX);
				selectedBlockAABBMinCoords.mY = min(this->firstCornerVoxelCoords.mY, this->secondCornerVoxelCoords.mY);
				selectedBlockAABBMinCoords.mZ = min(this->firstCornerVoxelCoords.mZ, this->secondCornerVoxelCoords.mZ);
				Vector3Int<VoxelGrid::VoxelCoordType> selectedBlockAABBMaxCoords;
				selectedBlockAABBMaxCoords.mX = max(this->firstCornerVoxelCoords.mX, this->secondCornerVoxelCoords.mX);
				selectedBlockAABBMaxCoords.mY = max(this->firstCornerVoxelCoords.mY, this->secondCornerVoxelCoords.mY);
				selectedBlockAABBMaxCoords.mZ = max(this->firstCornerVoxelCoords.mZ, this->secondCornerVoxelCoords.mZ);

				// Execute the command to edit the entire block
				mEditorToolData.mCommandManager->execute<SetVoxelsEditorCommand>(mEditorToolData.mVoxelGrid,
																				 mEditorToolData.mGPUQueue,
																				 mEditorToolData.mVoxelDataBuffer,
																				 selectedBlockAABBMinCoords,
																				 selectedBlockAABBMaxCoords,
																				 mEditorToolData.mCurrentBrushVoxelData);

				// The block has been edited, so clear both corner voxels
				this->firstCornerVoxelSelected = false;
			}
			else
			{
				// The first block edit voxel has been selected
				this->firstCornerVoxelCoords = this->currentFocusVoxelCoords;
				this->firstCornerVoxelSelected = true;
			}
		}

		void onMouseScrollWheelRotated(int pScrollWheelRotationDelta)
		{
			// If mouse look is enabled, then the focus voxel distance should not be edited
			if (mEditorToolData.mCameraController.getIsRotationEnabled()) {
				return;
			}

			// Increase or decrease the foxus voxel distance based on the amount the scroll wheel has rotated
			this->currentFocusVoxelDistance += pScrollWheelRotationDelta;
		}

		void handleInput()
		{
			for (std::size_t eventIndex = 0; eventIndex < mEditorToolData.mPlatformInput.getEventCount(); ++eventIndex) {
				const PlatformInput::Event &event = mEditorToolData.mPlatformInput.getEvent(eventIndex);
				
				if (event.type == PlatformInput::EventType::MouseButtonUp) {
					if (event.data.mouseButtonDownData.mouseButtonCode == PlatformInput::MouseButtonCode::Left) {
						this->onMouseLeftButtonUp();
					}
				} else if (event.type == PlatformInput::EventType::MouseWheelScroll) {
					this->onMouseScrollWheelRotated(event.data.mouseWheelScrollData.mAmount);
				}
			}
		}

		void render()
		{
			// If the first corner voxel has been selected, it is always displayed
			if (this->firstCornerVoxelSelected) {
				AABB currentFirstVoxelDebugAABBData(Vector3(this->firstCornerVoxelCoords.mX - 0.5f, this->firstCornerVoxelCoords.mY - 0.5f, this->firstCornerVoxelCoords.mZ - 0.5f),
													Vector3(this->firstCornerVoxelCoords.mX + 0.5f, this->firstCornerVoxelCoords.mY + 0.5f, this->firstCornerVoxelCoords.mZ + 0.5f));
				mEditorToolData.mRenderer.addDebugAABB(currentFirstVoxelDebugAABBData, Vector3(0.0f, 1.0f, 0.0f));
			}

			// If mouse look is enabled, then the current focus voxel should not be displayed
			if (mEditorToolData.mCameraController.getIsRotationEnabled()) {
				return;
			}

			// Display the current focus voxel
			AABB currentFocusVoxelDebugAABBData(Vector3(this->currentFocusVoxelCoords.mX - 0.5f, this->currentFocusVoxelCoords.mY - 0.5f, this->currentFocusVoxelCoords.mZ - 0.5f),
												Vector3(this->currentFocusVoxelCoords.mX + 0.5f, this->currentFocusVoxelCoords.mY + 0.5f, this->currentFocusVoxelCoords.mZ + 0.5f));
			mEditorToolData.mRenderer.addDebugAABB(currentFocusVoxelDebugAABBData, Vector3(1.0f, 0.0f, 0.0f));
		}

		// The number of voxels, excluding the voxel the camera is in,
		// that the current mouse cursor camera ray must traverse to get to the current focus voxel
		VoxelGrid::VoxelCoordType currentFocusVoxelDistance;
		// The coordinates of the current focus voxel. The focus voxel is the one that will be chosen
		// as the first or second block edit voxel when the use clicks the left mouse button
		Vector3Int<VoxelGrid::VoxelCoordType> currentFocusVoxelCoords;

		// Indicates whether the first corner voxel of the block to be edited has been selected
		bool firstCornerVoxelSelected;
		// The coordinates of the first corner voxel
		Vector3Int<VoxelGrid::VoxelCoordType> firstCornerVoxelCoords;
		// The coordinates of the second corner voxel
		Vector3Int<VoxelGrid::VoxelCoordType> secondCornerVoxelCoords;
	};
}