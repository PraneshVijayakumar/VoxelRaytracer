#include "Assets/OpenCLCSource/include/Random.cl"
#include "Assets/SharedSource/SharedTexture.h"

// This kernel gets executed for every voxel in the voxel grid. The global ID in the first, second and third dimensions correspond
// to the integer coordinates of the voxel the current work item is being executed for
__kernel void entryPoint(__global struct SharedTexture *texturesBuffer,
						 uint textureIndex) // An array in which each element represents the output data for a pixel
{
	// Get the coordinates of the texel for which this kernel instance is being executed for
	int2 texelCoords;
	texelCoords.x = get_global_id(0);
	texelCoords.y = get_global_id(1);

	// Get the size of the texture
	int2 textureSize;
	textureSize.x = get_global_size(0);
	textureSize.y = get_global_size(1);

	float2 texelCoordsFloat = convert_float2(texelCoords);
	float4 texelColor = (float4)(0.0f, 1.0f, 0.0f, 0.0f) * mix(0.2f, 0.4f, hash2DGrid(texelCoords));
	texturesBuffer[textureIndex].mTexels[texelCoords.x][texelCoords.y] = texelColor;
}