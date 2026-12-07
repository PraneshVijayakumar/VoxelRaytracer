module;
#include "OpenCLGPUController/OpenCLHeaders.h"

export module GPUController.OpenCLGPUController.OpenCLGPUQueue;

import std;
import GPUController.GPUBuffer;
import GPUController.GPUShader;
import GPUController.GPUQueue;
import GPUController.OpenCLGPUController.OpenCLGPUBuffer;
import GPUController.OpenCLGPUController.OpenCLGPUShader;
import GPUController.OpenCLGPUController.OpenCLUtility;

namespace forge
{
    export class OpenCLGPUQueue : public GPUQueue
    {
    public:

        OpenCLGPUQueue(cl_device_id deviceID, cl_context context) :
        mDeviceID(deviceID),
        mContext(context)
        {
            cl_int returnCode;
            mCommandQueue = clCreateCommandQueue(mContext, mDeviceID, 0, &returnCode);
            openCLErrorCheck(returnCode);
        }

        ~OpenCLGPUQueue() override
        {
            openCLErrorCheck(clReleaseCommandQueue(mCommandQueue));
        }

        bool enqueueBufferRead(GPUBuffer *buffer, std::uint64_t bufferOffset, void *destinationAddress, std::uint64_t size) override
		{
            const OpenCLGPUBuffer *openCLGPUBuffer = dynamic_cast<const OpenCLGPUBuffer*>(buffer);
			openCLErrorCheck(clEnqueueReadBuffer(mCommandQueue,
										  		 openCLGPUBuffer->getBuffer(),
										  		 CL_NON_BLOCKING,
										  		 0,
										  		 size,
										  		 destinationAddress,
										  		 0,
										  		 NULL,
										  		 NULL));
			return true;
		}

        bool enqueueBufferWrite(const void *sourceAddress, GPUBuffer *buffer, std::uint64_t bufferOffset, std::uint64_t size) override
		{
            const OpenCLGPUBuffer *openCLGPUBuffer = dynamic_cast<const OpenCLGPUBuffer*>(buffer);
			openCLErrorCheck(clEnqueueWriteBuffer(mCommandQueue,
												  openCLGPUBuffer->getBuffer(),
												  CL_NON_BLOCKING,
												  bufferOffset,
												  size,
												  sourceAddress,
												  0,
												  NULL,
												  NULL));
			return true;
		}

        void enqueueShaderDispatch(const GPUShader *shaderAddress, unsigned int threadCountX, unsigned int threadCountY, unsigned int threadCountZ) override
		{
			const OpenCLGPUShader *openCLGPUShader = dynamic_cast<const OpenCLGPUShader*>(shaderAddress);
			const size_t globalWorkSize[3] = {threadCountX, threadCountY, threadCountZ};
			openCLErrorCheck(clEnqueueNDRangeKernel(mCommandQueue, openCLGPUShader->getKernel(), 3, NULL, globalWorkSize, NULL, 0, NULL, NULL));
		}

        void enqueueBarrier() override
		{
			openCLErrorCheck(clEnqueueBarrierWithWaitList(mCommandQueue, 0, NULL, NULL));
		}

        void execute() override
		{
			this->enqueueBarrier();
			openCLErrorCheck(clFinish(mCommandQueue));
		}

    private:

        cl_device_id mDeviceID;
		cl_context mContext;
        cl_command_queue mCommandQueue;
    };
}