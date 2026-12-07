module;
#include "OpenCLGPUController/OpenCLHeaders.h"

export module GPUController.OpenCLGPUController.OpenCLGPUShader;

import std;
import Core.Logging;
import Core.String;
import Core.MemoryManagement.GeneralMemoryManager;
import Core.Containers.Array;
import GPUController.GPUShader;
import GPUController.OpenCLGPUController.OpenCLUtility;
import GPUController.OpenCLGPUController.OpenCLGPUBuffer;

namespace forge
{
    export class OpenCLGPUShader : public GPUShader
    {
    public:

        OpenCLGPUShader(cl_device_id deviceID, cl_context context, const char8_t *sourceStringAddress)
        {
            // Used to store the return code from OpenCL functions
			cl_int returnCode;

			// Create the program
			const size_t kernelStringLength = stringGetCodeUnitCount(sourceStringAddress);
			const char *kernelCStringPointer = reinterpret_cast<const char*>(sourceStringAddress);
			mProgram = clCreateProgramWithSource(context, 1, &kernelCStringPointer, &kernelStringLength, &returnCode);
			openCLErrorCheck(returnCode);

			// Build the program
			std::filesystem::path currentDirectory = std::filesystem::current_path();
			std::string programBuildOptionsString = std::string("-I ") + std::string("\"") + currentDirectory.string() + std::string("\"");
			clBuildProgram(mProgram, 1, &deviceID, programBuildOptionsString.c_str(), NULL, NULL);

			// Check if the program build succeded
			cl_build_status buildStatus;
			clGetProgramBuildInfo(mProgram, deviceID, CL_PROGRAM_BUILD_STATUS, sizeof(cl_build_status), &buildStatus, NULL);
			if (buildStatus != CL_BUILD_SUCCESS) {
				// Print the error log if the program build failed
				size_t buildLogSize = 0;
				clGetProgramBuildInfo(mProgram, deviceID, CL_PROGRAM_BUILD_LOG, 0, NULL, &buildLogSize);
				if (buildLogSize > 0) {
					Array<char> buildLog(buildLogSize);
					clGetProgramBuildInfo(mProgram, deviceID, CL_PROGRAM_BUILD_LOG, buildLogSize, &buildLog[0], &buildLogSize);
					Logging::logError()(u8"Program build failure : ", reinterpret_cast<const char8_t*>(&buildLog[0]));
				}
			}

			mKernel = clCreateKernel(mProgram, "entryPoint", &returnCode);
			openCLErrorCheck(returnCode);
        }

        ~OpenCLGPUShader() override
        {
            openCLErrorCheck(clReleaseKernel(mKernel));
            openCLErrorCheck(clReleaseProgram(mProgram));
        }

        bool setArgumentBufferAddress(std::size_t index, const GPUBuffer *buffer) override
		{
			const OpenCLGPUBuffer *openCLGPUBuffer = dynamic_cast<const OpenCLGPUBuffer*>(buffer);
            cl_mem openCLBuffer = openCLGPUBuffer->getBuffer();
			return this->setArgumentWithSize(index, &openCLBuffer, sizeof(openCLBuffer));
		}

		bool setArgumentFloat(std::size_t index, float value) override
        {
			cl_float floatValue = value;
            return this->setArgumentWithSize(index, &floatValue, sizeof(floatValue));
        }

        bool setArgumentFloat3(std::size_t index, const Vector3 &value) override
        {
			cl_float3 float3Value = convertVector3Tocl_float3(value);
            return this->setArgumentWithSize(index, &float3Value, sizeof(float3Value));
        }

		bool setArgumentInt(std::size_t index, std::int32_t value) override
        {
            cl_uint intValue = value;
			return this->setArgumentWithSize(index, &intValue, sizeof(intValue));
        }

        bool setArgumentUint(std::size_t index, std::uint32_t value) override
		{
			cl_uint uintValue = value;
			return this->setArgumentWithSize(index, &uintValue, sizeof(uintValue));
		}

        bool setArgumentUint2(std::size_t index, const Vector2Int<std::uint32_t> &value) override
		{
			cl_uint2 uint2Value;
			uint2Value.x = value.mX;
			uint2Value.y = value.mY;
			return this->setArgumentWithSize(index, &uint2Value, sizeof(uint2Value));
		}

        cl_kernel getKernel() const
        {
            return mKernel;
        }

    private:

        bool setArgumentWithSize(std::size_t index, const void *argumentAddress, std::size_t argumentSize) override
        {
            openCLErrorCheck(clSetKernelArg(mKernel, index, argumentSize, argumentAddress));
			return true;
        }

        cl_program mProgram;
        cl_kernel mKernel;
    };
}