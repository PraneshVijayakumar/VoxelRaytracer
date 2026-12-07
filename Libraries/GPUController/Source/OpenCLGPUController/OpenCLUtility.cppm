module;
#include "OpenCLGPUController/OpenCLHeaders.h"

export module GPUController.OpenCLGPUController.OpenCLUtility;

import Core.Logging;
import Core.Math.Vector3;
import Core.Utility.ConstexprUtility;

export namespace forge
{
	void openCLErrorCheck(int returnValue)
	{
		if (returnValue != CL_SUCCESS) {
			Logging::logLine()(u8"OpenCL error");
			constexprAbort();
		}
	}

	cl_float3 convertVector3Tocl_float3(const Vector3 pVector3)
	{
		cl_float3 conversionResult;
		conversionResult.x = pVector3.mX;
		conversionResult.y = pVector3.mY;
		conversionResult.z = pVector3.mZ;
		
		return conversionResult;
	}
}