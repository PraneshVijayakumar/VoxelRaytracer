export module Engine.States.ExecutingEngineState.RenderPixelShader;

import std;
import Core.Math.Vector3;
import GPUController.GPUBuffer;
import GPUController.GPUShader;
import Engine.States.Shader;

namespace forge
{
	export class RenderPixelShader : public Shader
	{
	public:

		RenderPixelShader(GPUShader *gpuShader) :
		Shader(gpuShader)
		{
		}

		void setCameraPosition(const Vector3 &cameraPosition)
		{
			mGPUShader->setArgumentFloat3(0, cameraPosition);
		}

		void setCameraOrientationXAxis(const Vector3 &cameraOrientationXAxis)
		{
			mGPUShader->setArgumentFloat3(1, cameraOrientationXAxis);
		}

		void setCameraOrientationYAxis(const Vector3 &cameraOrientationYAxis)
		{
			mGPUShader->setArgumentFloat3(2, cameraOrientationYAxis);
		}

		void setCameraOrientationZAxis(const Vector3 &cameraOrientationZAxis)
		{
			mGPUShader->setArgumentFloat3(3, cameraOrientationZAxis);
		}

		void setCameraVerticalFieldOfViewInDegrees(float cameraVerticalFieldOfViewInDegrees)
		{
			mGPUShader->setArgumentFloat(4, cameraVerticalFieldOfViewInDegrees);
		}

		void setKernelVoxelArrayBuffer(GPUBuffer *voxelArrayBuffer)
		{
			mGPUShader->setArgumentBufferAddress(5, voxelArrayBuffer);
		}

		void setVoxelOctreeDepth(std::uint32_t voxelOctreeDepth)
		{
			mGPUShader->setArgumentUint(6, voxelOctreeDepth);
		}

		void setKernelTexturesBuffer(GPUBuffer *texturesBuffer)
		{
			mGPUShader->setArgumentBufferAddress(7, texturesBuffer);
		}

		void setKernelDebugAABBsBuffer(GPUBuffer *debugAABBsBuffer)
		{
			mGPUShader->setArgumentBufferAddress(8, debugAABBsBuffer);
		}

		void setNumberOfDebugAABBs(std::int32_t numberOfDebugAABBs)
		{
			mGPUShader->setArgumentInt(9, numberOfDebugAABBs);
		}

		void setIsOctreeVisualizationEnabled(bool isOctreeVisualizationEnabled)
		{
			if (isOctreeVisualizationEnabled) {
				mGPUShader->setArgumentInt(10, 1);
			} else {
				mGPUShader->setArgumentInt(10, 0);
			}
		}

		void setOutputUInt8Framebuffer(GPUBuffer *outputUInt8Framebuffer)
		{
			mGPUShader->setArgumentBufferAddress(11, outputUInt8Framebuffer);
		}
	};
}