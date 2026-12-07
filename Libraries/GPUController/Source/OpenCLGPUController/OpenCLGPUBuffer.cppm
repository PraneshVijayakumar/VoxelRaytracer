module;
#include "OpenCLGPUController/OpenCLHeaders.h"

export module GPUController.OpenCLGPUController.OpenCLGPUBuffer;

import std;
import GPUController.GPUBuffer;
import GPUController.OpenCLGPUController.OpenCLUtility;

namespace forge
{
    export class OpenCLGPUBuffer : public GPUBuffer
    {
    public:

        OpenCLGPUBuffer(cl_context context, std::size_t size) :
        GPUBuffer(size)
        {
            mBuffer = clCreateBuffer(context, CL_MEM_READ_WRITE, size, NULL, NULL);
        }

        ~OpenCLGPUBuffer() override
        {
            openCLErrorCheck(clReleaseMemObject(mBuffer));
        }

        cl_mem getBuffer() const
        {
            return mBuffer;
        }

    private:

        cl_mem mBuffer;
    };
}