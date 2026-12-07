export module Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorCommands.SetVoxelsEditorCommand;

import std;
import Core.Math.Vector3Int;
import Core.MemoryManagement.GeneralMemoryManager;
import Core.Commands.Command;
import GPUController.GPUBuffer;
import GPUController.GPUQueue;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;

namespace forge
{
	export class SetVoxelsEditorCommand : public Command
	{
	public:

		SetVoxelsEditorCommand(VoxelGrid &voxelGrid,
							   GPUQueue *gpuQueue,
							   GPUBuffer *voxelDataBuffer,
							   const Vector3Int<VoxelGrid::VoxelCoordType> &setAreaMinCoords,
							   const Vector3Int<VoxelGrid::VoxelCoordType> &setAreaMaxCoords,
							   VoxelGrid::VoxelData voxelData) :
		voxelGrid(voxelGrid),
		mGPUQueue(gpuQueue),
		mVoxelDataBuffer(voxelDataBuffer),
		setAreaMinCoords(setAreaMinCoords),
		setAreaMaxCoords(setAreaMaxCoords),
		voxelDataToSetWith(voxelData)
		{
			this->previousAreaVoxelDataArray = GeneralMemoryManager::getInstance().createArray<VoxelGrid::VoxelData>((setAreaMaxCoords.mX - setAreaMinCoords.mX + 1) *
																										  			 (setAreaMaxCoords.mY - setAreaMinCoords.mY + 1) *
																										  			 (setAreaMaxCoords.mZ - setAreaMinCoords.mZ + 1));
		}

		~SetVoxelsEditorCommand()
		{
			GeneralMemoryManager::getInstance().destroyArray(this->previousAreaVoxelDataArray);
		}

	private:

		void execute() override
		{
			std::size_t nextIndex = 0;
			for (VoxelGrid::VoxelCoordType x = this->setAreaMinCoords.mX; x <= this->setAreaMaxCoords.mX; ++x) {
				for (VoxelGrid::VoxelCoordType y = this->setAreaMinCoords.mY; y <= this->setAreaMaxCoords.mY; ++y) {
					for (VoxelGrid::VoxelCoordType z = this->setAreaMinCoords.mZ; z <= this->setAreaMaxCoords.mZ; ++z) {
						Vector3Int<VoxelGrid::VoxelCoordType> integerVoxelCoords(x, y, z);
						this->previousAreaVoxelDataArray[nextIndex++] = this->voxelGrid.getVoxelData(integerVoxelCoords);
						this->voxelGrid.setVoxelData(integerVoxelCoords, this->voxelDataToSetWith);
					}
				}
			}
			this->updateGPUVoxelBuffer();
		}

		void undo() override
		{
			std::size_t nextIndex = 0;
			for (VoxelGrid::VoxelCoordType x = this->setAreaMinCoords.mX; x <= this->setAreaMaxCoords.mX; ++x) {
				for (VoxelGrid::VoxelCoordType y = this->setAreaMinCoords.mY; y <= this->setAreaMaxCoords.mY; ++y) {
					for (VoxelGrid::VoxelCoordType z = this->setAreaMinCoords.mZ; z <= this->setAreaMaxCoords.mZ; ++z) {
						this->voxelGrid.setVoxelData(Vector3Int<VoxelGrid::VoxelCoordType>(x, y, z), this->previousAreaVoxelDataArray[nextIndex++]);
					}
				}
			}
			this->updateGPUVoxelBuffer();
		}

		void updateGPUVoxelBuffer()
		{
			mGPUQueue->enqueueBufferWrite(&(*voxelGrid.getVoxelDataArray())[0], mVoxelDataBuffer, 0, voxelGrid.getVoxelDataArray()->getElementCount() * sizeof(VoxelGrid::VoxelData));
		}

		VoxelGrid &voxelGrid;
		GPUBuffer *mGPUBuffer;
		GPUQueue *mGPUQueue;
		GPUBuffer *mVoxelDataBuffer;
		Vector3Int<VoxelGrid::VoxelCoordType> setAreaMinCoords;
		Vector3Int<VoxelGrid::VoxelCoordType> setAreaMaxCoords;
		VoxelGrid::VoxelData voxelDataToSetWith;
		VoxelGrid::VoxelData *previousAreaVoxelDataArray = nullptr;
	};
}