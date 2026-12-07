export module Engine.States.LoadingEngineState.RenderLoadingScreenPixelShader;

import std;
import GPUController.GPUBuffer;
import GPUController.GPUShader;
import Engine.States.Shader;

namespace forge
{
	export class RenderLoadingScreenPixelShader : public Shader
	{
	public:

		RenderLoadingScreenPixelShader(GPUShader *gpuShader) :
		Shader(gpuShader)
		{
		}

		void setTimePassed(float timePassed)
		{
			mGPUShader->setArgumentFloat(0, timePassed);
		}

        void setOutputUInt8Framebuffer(GPUBuffer *outputUInt8Framebuffer)
		{
			mGPUShader->setArgumentBufferAddress(1, outputUInt8Framebuffer);
		}
	};
}