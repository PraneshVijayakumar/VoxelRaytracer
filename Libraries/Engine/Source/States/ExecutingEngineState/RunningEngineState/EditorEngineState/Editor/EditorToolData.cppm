export module Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorToolData;

import Core.Math.Vector2Int;
import Core.Commands.CommandManager;
import Platform.PlatformInput;
import GPUController.GPUBuffer;
import GPUController.GPUQueue;
import Engine.Camera.CameraRays;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;
import Engine.States.ExecutingEngineState.RunningEngineState.CameraController;
import Engine.States.ExecutingEngineState.RunningEngineState.Renderer;

namespace forge
{
    export class EditorToolData
    {
    public:

        EditorToolData(PlatformInput &platformInput,
                       GPUQueue *gpuQueue,
                       GPUBuffer *voxelDataBuffer,
                       VoxelGrid &voxelGrid,
                       const CameraRays &cameraRays,
                       const CameraController &cameraController,
                       Renderer &renderer) :
        mPlatformInput(platformInput),
        mGPUQueue(gpuQueue),
        mVoxelDataBuffer(voxelDataBuffer),
        mVoxelGrid(voxelGrid),
        mCameraRays(cameraRays),
		mCameraController(cameraController),
		mRenderer(renderer)
        {
        }

        PlatformInput &mPlatformInput;
        GPUQueue *const mGPUQueue;
        GPUBuffer *mVoxelDataBuffer;
        VoxelGrid &mVoxelGrid;
        const CameraRays &mCameraRays;
		const CameraController &mCameraController;
		Renderer &mRenderer;
        CommandManager *mCommandManager = nullptr;
        VoxelGrid::VoxelData mCurrentBrushVoxelData;
    };
}