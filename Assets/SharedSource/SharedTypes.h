#ifndef FORGE_SHARED_TYPES_H
#define FORGE_SHARED_TYPES_H

#if defined(__cplusplus)

#include "OpenCLGPUController/OpenCLHeaders.h"

#define SharedFloat3 cl_float3
#define SharedFloat4 cl_float4

#else

#define SharedFloat3 float3
#define SharedFloat4 float4

#endif

#endif