#include "Assets/OpenCLCSource/Include/Random.cl"
#include "Assets/OpenCLCSource/include/Voxel.cl"
#include "Assets/OpenCLCSource/include/VoxelUtility.cl"

struct Voxel generateVoxel(const uint seed, int3 voxelCoords, float offset)
{
	float3 floatCoords;
	floatCoords.x = (float)(voxelCoords.x) + offset;
	floatCoords.y = (float)(voxelCoords.y) + offset;
	floatCoords.z = (float)(voxelCoords.z) + offset;
	float heightValue = valueNoise3D(seed, floatCoords / 80.0f);
	if (heightValue <= (float)(0.2f)) {
		struct Voxel voxel;
		voxel.mVoxelID = 1;
		return voxel;
	} else {
		struct Voxel voxel;
		voxel.mVoxelID = 0;
		return voxel;
	}
}

// This kernel gets executed for every voxel in the voxel grid. The global ID in the first, second and third dimensions correspond
// to the integer coordinates of the voxel the current work item is being executed for
__kernel void entryPoint(__global struct Voxel *voxelArray,
						 uint voxelOctreeDepth, // An array in which each element represents the output data for a pixel
						 float offset) 
{
	// Get the coordinates of the voxel for which this kernel instance is being executed for remmaped to the range (0, voxelGridSize - 1)
	uint3 remappedVoxelCoords;
	remappedVoxelCoords.x = get_global_id(0);
	remappedVoxelCoords.y = get_global_id(1);
	remappedVoxelCoords.z = get_global_id(2);

	// Get half the resolution of the voxel grid
	int3 halfVoxelGridSize;
	halfVoxelGridSize.x = get_global_size(0) / 2;
	halfVoxelGridSize.y = get_global_size(1) / 2;
	halfVoxelGridSize.z = get_global_size(2) / 2;

	// The actual coordinates of the current voxel
	int3 voxelCoords = convert_int3(remappedVoxelCoords) - halfVoxelGridSize;

	// Generate the voxel and put it into its position in the voxel data array
	voxelArray[getMortonCodeForVoxelCoords(remappedVoxelCoords, voxelOctreeDepth)] = generateVoxel(1, voxelCoords, offset);
}