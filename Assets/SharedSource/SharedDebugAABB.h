#ifndef FORGE_CL_SHARED_DEBUG_AABB_CLH
#define FORGE_CL_SHARED_DEBUG_AABB_CLH

#include "Assets/SharedSource/SharedTypes.h"
#include "Assets/SharedSource/SharedAABB.h"

struct SharedDebugAABB
{
	struct SharedAABB mAABB;
	SharedFloat3 mColor;
};

#endif