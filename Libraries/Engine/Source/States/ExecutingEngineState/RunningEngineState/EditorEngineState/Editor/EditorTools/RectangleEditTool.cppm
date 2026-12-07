export module Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorTools.RectangleEditTool;

import std;
import Core.Containers.ResizableArray;
import Core.Math.Vector3Int;
import Core.Math.Plane;
import Core.Math.Ray;
import Core.Math.IntersectionTests;
import Core.Math.CommonMathUtility;
import Core.Math.FloatMathUtility;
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
	export class RectangleEditTool : public EditorTool
	{
	public:

		RectangleEditTool(EditorToolData &editorToolData) :
		EditorTool(editorToolData)
		{
		}

		void update() override
		{
			this->handleInput();
			// Update the current focus voxel coordinates
			this->updateCurrentFocusVoxelCoordinates();
			this->render();
		}

	protected:

		void activateImplementation() override
		{
			// Clear the corner voxels
			this->firstCornerVoxelSelected = false;

			// Update the current focus voxel coordinates
			this->updateCurrentFocusVoxelCoordinates();
		}

		void deactivateImplementation() override
		{
		}

	private:

		void onMouseLeftButtonDown()
		{
			if (this->currentFocusVoxelExists) {
				// Set the first corner voxel coordinates to be the same as the the current focus voxel coordinates
				this->firstCornerVoxelCoords = this->currentFocusVoxelCoords;
				this->firstCornerVoxelSelected = true;
			}
		}

		void onMouseLeftButtonUp()
		{
			// If the first corner voxel has not been selected, the edit cannot be done
			if (!this->firstCornerVoxelSelected) {
				return;
			}

			// Set the second corner voxel coordinates to be the same as the the current focus voxel coordinates
			this->secondCornerVoxelCoords = this->currentFocusVoxelCoords;

			// Calculate the integer coordinates of the minimum and maximum corner voxels of the rectangular block
			Vector3Int<VoxelGrid::VoxelCoordType> selectedBlockAABBMinCoords;
			selectedBlockAABBMinCoords.mX = min<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mX, this->secondCornerVoxelCoords.mX);
			selectedBlockAABBMinCoords.mY = min<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mY, this->secondCornerVoxelCoords.mY);
			selectedBlockAABBMinCoords.mZ = min<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mZ, this->secondCornerVoxelCoords.mZ);
			Vector3Int<VoxelGrid::VoxelCoordType> selectedBlockAABBMaxCoords;
			selectedBlockAABBMaxCoords.mX = max<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mX, this->secondCornerVoxelCoords.mX);
			selectedBlockAABBMaxCoords.mY = max<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mY, this->secondCornerVoxelCoords.mY);
			selectedBlockAABBMaxCoords.mZ = max<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mZ, this->secondCornerVoxelCoords.mZ);

			// Execute the editor command to edit the selected rectangular block of voxels
			mEditorToolData.mCommandManager->execute<SetVoxelsEditorCommand>(mEditorToolData.mVoxelGrid,
																			 mEditorToolData.mGPUQueue,
																			 mEditorToolData.mVoxelDataBuffer,
																			 selectedBlockAABBMinCoords,
																			 selectedBlockAABBMaxCoords,
																			 mEditorToolData.mCurrentBrushVoxelData);

			// The rectangular block has been edited, so clear both corner voxels
			this->firstCornerVoxelSelected = false;
		}

		void onMouseCursorMoved(int pXCoord, int pYCoord)
		{
			// Update the current focus voxel coordinates
			//this->updateCurrentFocusVoxelCoordinates();
		}

		void updateCurrentFocusVoxelCoordinates()
		{
			// Get the camera ray for the pixel that the mouse cursor is currently over
			const Ray &cameraMouseCursorRay = mEditorToolData.mCameraRays.getRayForPixel(mEditorToolData.mCameraController.getCamera().getPosition(),
																						 mEditorToolData.mCameraController.getCamera().getOrientation(),
																						 mEditorToolData.mPlatformInput.getMouseCursorCoords());

			if (this->firstCornerVoxelSelected) {
				RayAndPlaneIntersectionData rayAndPlaneIntersectionData;
				if (rayAndPlaneIntersectionTest(cameraMouseCursorRay, this->currentFocusVoxelPlane, rayAndPlaneIntersectionData)) {
					this->currentFocusVoxelCoords.mX = roundFloatToInteger<VoxelGrid::VoxelCoordType>(rayAndPlaneIntersectionData.mPoint.mX);
					this->currentFocusVoxelCoords.mY = roundFloatToInteger<VoxelGrid::VoxelCoordType>(rayAndPlaneIntersectionData.mPoint.mY);
					this->currentFocusVoxelCoords.mZ = roundFloatToInteger<VoxelGrid::VoxelCoordType>(rayAndPlaneIntersectionData.mPoint.mZ);

					// Calculate the integer coordinates of the voxel that the origin of the ray is in
					for (std::size_t i = 0; i < 3; ++i) {
						// If the coord is the one for which the corresponding coord in the normal is 1.0f, then the coord will be 0.5f.
						// Just set the integer coordinate explicitly, in order to avoid floating point rounding error when rounding 0.5f to the nearest integer.
						// If the coord is not the one for which the normal is 1.0f, then it can be rounded to the nearest integer

						if (rayAndPlaneIntersectionData.mNormal[i] > 0.5f) {
							this->currentFocusVoxelCoords[i] = floorFloatToInteger<VoxelGrid::VoxelCoordType>(rayAndPlaneIntersectionData.mPoint[i]);
						} else if(rayAndPlaneIntersectionData.mNormal[i] < -0.5f) {
							this->currentFocusVoxelCoords[i] = ceilingFloatToInteger<VoxelGrid::VoxelCoordType>(rayAndPlaneIntersectionData.mPoint[i]);
						} else {
							this->currentFocusVoxelCoords[i] = roundFloatToInteger<VoxelGrid::VoxelCoordType>(rayAndPlaneIntersectionData.mPoint[i]);
						}

						this->currentFocusVoxelCoords[i] = clamp<VoxelGrid::VoxelCoordType>(this->currentFocusVoxelCoords[i],
																							mEditorToolData.mVoxelGrid.getMinVoxelCoords()[i],
																							mEditorToolData.mVoxelGrid.getMaxVoxelCoords()[i]);
					}
				} else {
					this->currentFocusVoxelExists = false;
				}
			} else {
				RayAndVoxelDataIntersectionData rayAndVoxelDataIntersectionData;
				rayAndVoxelGridIntersectionTest(cameraMouseCursorRay, mEditorToolData.mVoxelGrid, rayAndVoxelDataIntersectionData);
				// If the current camera mouse cursor ray intersects a non-empty voxel
				if (rayAndVoxelDataIntersectionData.mWasNonEmptyVoxelHit) {
					// Update the current focus voxel
					this->currentFocusVoxelCoords = rayAndVoxelDataIntersectionData.mVoxelCoords;
					this->currentFocusVoxelExists = true;
				} else {
					this->currentFocusVoxelExists = false;
				}

				this->currentFocusVoxelPlane = Plane(rayAndVoxelDataIntersectionData.mNormal, rayAndVoxelDataIntersectionData.mPoint);
			}
		}

		void handleInput()
		{
			for (std::size_t eventIndex = 0; eventIndex < mEditorToolData.mPlatformInput.getEventCount(); ++eventIndex) {
				const PlatformInput::Event &event = mEditorToolData.mPlatformInput.getEvent(eventIndex);
				
				if (event.type == PlatformInput::EventType::MouseButtonDown) {
					if (event.data.mouseButtonDownData.mouseButtonCode == PlatformInput::MouseButtonCode::Left) {
						this->onMouseLeftButtonDown();
					}
				} else if (event.type == PlatformInput::EventType::MouseButtonUp) {
					if (event.data.mouseButtonDownData.mouseButtonCode == PlatformInput::MouseButtonCode::Left) {
						this->onMouseLeftButtonUp();
					}
				}
			}
		}

		void render()
		{
			// If the tool is not active or mouse look is enabled, return
			if (mEditorToolData.mCameraController.getIsRotationEnabled()) {
				return;
			}

			// If the first corner voxel has been selected, it is always displayed
			if (this->firstCornerVoxelSelected) {
				// Calculate the integer coordinates of the minimum and maximum corner voxels of the rectangular block
				Vector3Int<VoxelGrid::VoxelCoordType> selectedBlockAABBMinCoords;
				selectedBlockAABBMinCoords.mX = min<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mX, this->currentFocusVoxelCoords.mX);
				selectedBlockAABBMinCoords.mY = min<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mY, this->currentFocusVoxelCoords.mY);
				selectedBlockAABBMinCoords.mZ = min<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mZ, this->currentFocusVoxelCoords.mZ);
				Vector3Int<VoxelGrid::VoxelCoordType> selectedBlockAABBMaxCoords;
				selectedBlockAABBMaxCoords.mX = max<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mX, this->currentFocusVoxelCoords.mX);
				selectedBlockAABBMaxCoords.mY = max<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mY, this->currentFocusVoxelCoords.mY);
				selectedBlockAABBMaxCoords.mZ = max<VoxelGrid::VoxelCoordType>(this->firstCornerVoxelCoords.mZ, this->currentFocusVoxelCoords.mZ);

				AABB currentFirstVoxelDebugAABB(Vector3(selectedBlockAABBMinCoords.mX - 0.5f, selectedBlockAABBMinCoords.mY - 0.5f, selectedBlockAABBMinCoords.mZ - 0.5f),
												Vector3(selectedBlockAABBMaxCoords.mX + 0.5f, selectedBlockAABBMaxCoords.mY + 0.5f, selectedBlockAABBMaxCoords.mZ + 0.5f));
				mEditorToolData.mRenderer.addDebugAABB(currentFirstVoxelDebugAABB, Vector3(1.0f, 0.0f, 0.0f));
			} else {
				// If the curent focus voxel exists and mouse look is not enabled
				if(this->currentFocusVoxelExists && !mEditorToolData.mCameraController.getIsRotationEnabled())
				{
					// Display the current focus voxel
					AABB currentFirstVoxelDebugAABB(Vector3(this->currentFocusVoxelCoords.mX - 0.5f, this->currentFocusVoxelCoords.mY - 0.5f, this->currentFocusVoxelCoords.mZ - 0.5f),
													Vector3(this->currentFocusVoxelCoords.mX + 0.5f, this->currentFocusVoxelCoords.mY + 0.5f, this->currentFocusVoxelCoords.mZ + 0.5f));
					mEditorToolData.mRenderer.addDebugAABB(currentFirstVoxelDebugAABB, Vector3(1.0f, 0.0f, 0.0f));
				}
			}
		}

		bool currentFocusVoxelExists;
		// The coordinates of the current focus voxel. The focus voxel is the one that will be chosen
		// as the first or rectangular second block edit voxel when the use clicks the left mouse button
		Vector3Int<VoxelGrid::VoxelCoordType> currentFocusVoxelCoords;

		// Indicates whether the first corner voxel of the rectangular block to be edited has been selected
		bool firstCornerVoxelSelected;
		// The coordinates of the first corner voxel
		Vector3Int<VoxelGrid::VoxelCoordType> firstCornerVoxelCoords;
		// The coordinates of the second corner voxel
		Vector3Int<VoxelGrid::VoxelCoordType> secondCornerVoxelCoords;
		Plane currentFocusVoxelPlane;
	};
}