#ifndef FORGE_CL_SHARED_TEXTURE_H
#define FORGE_CL_SHARED_TEXTURE_H

#include "Assets/SharedSource/SharedTypes.h"

struct SharedTexture
{
	SharedFloat4 mTexels[16][16];
};

#endif