export module Engine.States.Shader;

import std;
import GPUController.GPUShader;

namespace forge
{
	export class Shader
	{
	public:

		Shader(GPUShader *gpuShader) :
		mGPUShader(gpuShader)
		{
		}

		GPUShader *const mGPUShader;
	};
}