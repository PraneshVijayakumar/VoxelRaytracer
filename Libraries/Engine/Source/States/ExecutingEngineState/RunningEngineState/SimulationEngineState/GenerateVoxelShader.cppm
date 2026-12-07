export module Engine.States.ExecutingEngineState.RunningEngineState.SimulationEngineState.GenerateVoxelShader;

import std;
import GPUController.GPUBuffer;
import GPUController.GPUShader;
import Engine.States.Shader;

namespace forge
{
	export class GenerateVoxelShader : public Shader
	{
	public:

		GenerateVoxelShader(GPUShader *gpuShader) :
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

		void setOffset(float offset)
		{
			mGPUShader->setArgumentFloat(2, offset);
		}
	};
}