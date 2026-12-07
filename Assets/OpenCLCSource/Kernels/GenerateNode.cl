#include "Assets/OpenCLCSource/Include/Random.cl"
#include "Assets/OpenCLCSource/include/Voxel.cl"
#include "Assets/OpenCLCSource/include/VoxelUtility.cl"

__kernel void entryPoint(__global struct Voxel *voxelArray,
						 uint voxelOctreeDepth)
{
	// Get the coordinates of the node for which this kernel instance is being executed for remmaped to the range (0, gridSize - 1)
	uint3 remappedVoxelCoords;
	remappedVoxelCoords.x = get_global_id(0);
	remappedVoxelCoords.y = get_global_id(1);
	remappedVoxelCoords.z = get_global_id(2);

	uint nodeMortonCode = getMortonCodeForVoxelCoords(remappedVoxelCoords, voxelOctreeDepth);
	// For each of the children of the current node
	for (uint i = 0; i < 8; ++i) {
		// Calculate the morton code of the child node
		uint childNodeMortonCode = (nodeMortonCode << 3) | i;
		if (voxelArray[childNodeMortonCode].mVoxelID) { // If the child node exists or has any children
			// Set the hasChild bit of the child to 1
			voxelArray[nodeMortonCode].mVoxelID |= (1 << i);
		} else { // If the child node does not exist or have any children
			// Set the hasChild bit of the child to 0
			voxelArray[nodeMortonCode].mVoxelID &= ~(1 << i);
		}
	}
}