export module Engine.States.ExecutingEngineState.GenerateDirtTexelShader;

import std;
import GPUController.GPUBuffer;
import GPUController.GPUShader;
import Engine.States.Shader;

namespace forge
{
	export class GenerateDirtTexelShader : public Shader
	{
	public:

		GenerateDirtTexelShader(GPUShader *gpuShader) :
		Shader(gpuShader)
		{
		}

		void setTextureBuffer(GPUBuffer *texturesBuffer)
		{
			mGPUShader->setArgumentBufferAddress(0, texturesBuffer);
		}

		void setTextureIndex(std::uint32_t textureIndex)
		{
			mGPUShader->setArgumentUint(1, textureIndex);
		}
	};
}