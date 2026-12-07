export module Engine.States.ExecutingEngineState.RunningEngineState.SimulationEngineState.GenerateNodeShader;

import std;
import GPUController.GPUBuffer;
import GPUController.GPUShader;
import Engine.States.Shader;

namespace forge
{
	export class GenerateNodeShader : public Shader
	{
	public:

		GenerateNodeShader(GPUShader *gpuShader) :
		Shader(gpuShader)
		{
		}

		void setKernelVoxelArrayBuffer(GPUBuffer *voxelArrayBuffer)
		{
			mGPUShader->setArgumentBufferAddress(0, voxelArrayBuffer);
		}

		void setVoxelOctreeDepth(std::uint32_t voxelOctreeDepth)
		{
			mGPUShader->setArgumentUint(1, voxelOctreeDepth);
		}
	};
}