#ifndef FORGE_CL_VOXEL_UTILITY_H
#define FORGE_CL_VOXEL_UTILITY_H

uint part1By2For32BitInteger(uint value)
{
	// value used bits are now 00000000000000000000001111111111

	value = (value ^ (value << 16)) & 0x030000ff;
	// value used bits are now 00000011000000000000000011111111

	value = (value ^ (value << 8)) &  0x0300f00f;
	// value used bits are now 00000011000000001111000000001111

	value = (value ^ (value << 4)) &  0x030c30c3;
	// value used bits are now 00000011000011000011000011000011

	value = (value ^ (value << 2)) &  0x09249249;
	// value used bits are now 00001001001001001001001001001001

	return value;
}

uint getMortonCodeForVoxelCoords(uint3 remappedVoxelCoords,
								 uint voxelOctreeDepth)
{
	return (part1By2For32BitInteger(remappedVoxelCoords.z) << 2) |
		   (part1By2For32BitInteger(remappedVoxelCoords.y) << 1) |
		   part1By2For32BitInteger(remappedVoxelCoords.x) |
		   (1 << ((voxelOctreeDepth - 1) * 3));
}

#endif