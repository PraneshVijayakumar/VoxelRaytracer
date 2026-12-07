#ifndef FORGE_CL_PROGRAM_INTERSECTION_TESTS_H
#define FORGE_CL_PROGRAM_INTERSECTION_TESTS_H

#include "Assets/OpenCLCSource/Include/Ray.cl"
#include "Assets/SharedSource/SharedAABB.h"
#include "Assets/OpenCLCSource/include/Voxel.cl"
#include "Assets/OpenCLCSource/include/VoxelUtility.cl"
#include "Assets/OpenCLCSource/Include/Ray.cl"

// Holds data about the intersection between a ray and an AABB
struct RayAndAABBIntersectionData
{
	// The distance from the ray's origin along the ray's direction that the ray enters the AABB
	float mEntryDistance;
	// The distance from the ray's origin along the ray's direction that the ray exits the AABB
	float mExitDistance;
	// The mNormal of the face of the AABB that the ray enters the AABB through
	float3 mNormal;
};

bool rayAndAABBIntersectionTest(struct Ray ray, struct SharedAABB aabb, struct RayAndAABBIntersectionData *intersectionData, float maxRayDistance)
{
	// The signed distance from the ray's origin along its direction at which it enters the AABB
	float rayInsideAABBRangeMin = 0.0f;
	// The signed distance from the ray's origin along its direction at which it exits the AABB
	float rayInsideAABBRangeMax = maxRayDistance;
	// The mNormal of the AABB face that the ray enters
	float3 currentRayAABBEntryFaceNormal = (float3)(0.0f, 0.0f, 0.0f);

	// This loop processes each of the three coordinates x, y, and z
	for (int i = 0; i < 3; ++i) {
		// Test if the ray is parallel to the AABB plane.
		// This case needs to be handled first. If it is not, there might be a division by zero later
		// TODO: Can the test for ray.mDirection[i] == 0.0f be done better/faster here?
		if (fabs(ray.mDirection[i]) < 0.00001f) {
			// If the ray is parallel to the AABB plane and the origin is outside the AABB, then the ray cannot intersect the plane
			if (ray.mOrigin[i] < aabb.mMinPoint[i] || ray.mOrigin[i] > aabb.mMaxPoint[i]) {
				return false;
			}
		} else {
			// The signed distance that the ray needs to travel starting from its origin in its direction in order to
			// increase the absolute value of the coordinate that this loop is processing by 1.0f
			const float rayDistanceIncreaseForOneCoordIncrease = 1.0f / ray.mDirection[i];

			// The signed distance from the ray origin in the ray's direction to the nearest point with the coordinate within range
			float rayInsideCoordRangeMin = (aabb.mMinPoint[i] - ray.mOrigin[i]) * rayDistanceIncreaseForOneCoordIncrease;
			// The signed distance from the ray origin in the ray's direction to the furthest point with the coordinate within range
			float rayInsideCoordRangeMax = (aabb.mMaxPoint[i] - ray.mOrigin[i]) * rayDistanceIncreaseForOneCoordIncrease;
			
			// The nearest and furthest points in the ray's direction will depend on the ray's direction in this coordinate.
			// Just swap the nearest and furthest points if the value of the nearest point is greater then the value of the furthest point
			if (rayInsideCoordRangeMin > rayInsideCoordRangeMax) {
				float rayInsideCoordRangeMinCopy = rayInsideCoordRangeMin;
				rayInsideCoordRangeMin = rayInsideCoordRangeMax;
				rayInsideCoordRangeMax = rayInsideCoordRangeMinCopy;
			}

			// Update the min value of the ray inside AABB range if needed
			if (rayInsideCoordRangeMin > rayInsideAABBRangeMin) {
				rayInsideAABBRangeMin = rayInsideCoordRangeMin;

				// Calculate the mNormal. If a new min value for the ray inside AABB range is obtained,
				// that means we have updated the face of the AABB through which the ray enters.
				// So the mNormal must be updated based on which face this is
				for (int i2 = 0; i2 < 3; ++i2) {
					if (i == i2) {
						if (ray.mDirection[i2] > 0.0f) {
							currentRayAABBEntryFaceNormal[i2] = -1.0f;
						} else {
							currentRayAABBEntryFaceNormal[i2] = 1.0f;
						}
					} else {
						currentRayAABBEntryFaceNormal[i2] = 0.0f;
					}
				}
			}

			// Update the max value of the ray inside AABB range if needed
			if (rayInsideCoordRangeMax < rayInsideAABBRangeMax) {
				rayInsideAABBRangeMax = rayInsideCoordRangeMax;
			}

			// If the ray inside AABB range becomes less than zero, then the ray does not intersect the AABB
			if (rayInsideAABBRangeMin > rayInsideAABBRangeMax) {
				return false;
			}
		}
	}

	// The ray inside AABB range is greater than or equal to zero, so the ray intersects the AABB
	intersectionData->mEntryDistance = rayInsideAABBRangeMin;
	intersectionData->mExitDistance = rayInsideAABBRangeMax;
	intersectionData->mNormal = currentRayAABBEntryFaceNormal;
	return true;
}

struct RayAndVoxelOctreeIntersectionData
{
	struct Voxel mVoxel;
	float3 mPoint;
	float2 mUVCoords;
	float3 mNormal;
};

bool rayAndVoxelOctreeIntersectionTest(struct Ray ray,
									   __global struct Voxel *voxelOctreeNodesArray,
									   uint voxelOctreeDepth,
									   long3 voxelGridMinCoords,
									   long3 voxelGridMaxCoords,
									   float maxRayDistance,
									   int isOctreeVisualizationEnabled,
									   struct RayAndVoxelOctreeIntersectionData *intersectionData)
{
	// This AABB that represents the bounds of the voxel grid
	struct SharedAABB voxelGridAABB;
	{ // Calculate the AABB that represents the bounds of the voxel grid
		voxelGridAABB.mMinPoint = convert_float3(voxelGridMinCoords) - 0.5f;
		voxelGridAABB.mMaxPoint = convert_float3(voxelGridMaxCoords) + 0.5f;
	}

	{ // Check if the origin of the ray is outside the voxel grid AABB, and handle that case as necessary
		// Check if the origin of the ray is outside the voxel grid AABB
		if (ray.mOrigin.x < voxelGridAABB.mMinPoint.x || ray.mOrigin.x > voxelGridAABB.mMaxPoint.x ||
		    ray.mOrigin.y < voxelGridAABB.mMinPoint.y || ray.mOrigin.y > voxelGridAABB.mMaxPoint.y ||
		    ray.mOrigin.z < voxelGridAABB.mMinPoint.z || ray.mOrigin.z > voxelGridAABB.mMaxPoint.z) {
			// Check if the ray intersects the AABB of the voxel data
			struct RayAndAABBIntersectionData rayAndAABBIntersectionData;
			if (rayAndAABBIntersectionTest(ray, voxelGridAABB, &rayAndAABBIntersectionData, MAXFLOAT)) {
				// Move the origin of the ray to the point on the AABB at which the ray enters the AABB
				ray.mOrigin += ray.mDirection * rayAndAABBIntersectionData.mEntryDistance;
			} else {
				// If the ray does not intersect the AABB of the voxel data, then the ray cannot not intersect any voxel in the voxel data
				return false;
			}
		}
	}

	// These are the iteration variables that are initialized at the start of the iteration and do not change during the iteration
	const float3 rayDirectionSigns = sign(ray.mDirection);
	const uint coordMasks[3] = {0x00000001, 0x00000002, 0x00000004};

	// These are the iteration variables that are initialized at the start of the iteration and can change during the iteration
	uint currentNodeMortonCode = 0x00000001;
	uint currentLevel = 0;
	float nodeHalfScale = (voxelGridAABB.mMaxPoint.x - voxelGridAABB.mMinPoint.x) / 2.0f;
	float3 rayDistancesBetweenCoords = fabs(1.0f / ray.mDirection) * (voxelGridAABB.mMaxPoint.x - voxelGridAABB.mMinPoint.x);
	bool hasCurrentNodeBeenExplored = false;
	float3 currentRayPosition = ray.mOrigin;
	float3 currentNodeCenter = (float3)(-0.5f, -0.5f, -0.5f);
	float3 currentNodeParentCenter = currentNodeCenter;

	// Traverse the octree
	while (true) {
		// If the current node has been explored
		if (hasCurrentNodeBeenExplored) {
			// If the current level is 0
			if (currentLevel == 0) {
				// The ray has exited the octree without hitting any voxel, so return false
				return false;
			// If the current level is not 0
			} else {
				// Each component holds the distance that the ray needs to travel for the whole number part of the corresponding coordinate to reach its next value
				float3 rayDistancesToNextCoords;
				{ // Calculate the ray distances to the next coords
					for (int i = 0; i < 3; ++i) {
						if (ray.mDirection[i] > 0.0f) {
							rayDistancesToNextCoords[i] = (currentNodeCenter[i] + nodeHalfScale - currentRayPosition[i]) / (nodeHalfScale * 2.0f) * rayDistancesBetweenCoords[i];
						} else if (ray.mDirection[i] < 0.0f) {
							rayDistancesToNextCoords[i] = (currentRayPosition[i] - (currentNodeCenter[i] - nodeHalfScale)) / (nodeHalfScale * 2.0f) * rayDistancesBetweenCoords[i];
						} else {
							rayDistancesToNextCoords[i] = MAXFLOAT;
						}
					}
				}

				float3 nextNodeCenter = currentNodeCenter;
				float3 nextRayPosition;
				{ // Calculate the center of the next node at this level and the next ray position
					int minRayDistancesToNextCoordsIndex = -1;
					float minRayDistancesToNextCoords = MAXFLOAT;
					for (int i = 0; i < 3; ++i) {
						if (rayDistancesToNextCoords[i] < minRayDistancesToNextCoords) {
							minRayDistancesToNextCoordsIndex = i;
							minRayDistancesToNextCoords = rayDistancesToNextCoords[i];
						}
					}

					nextNodeCenter[minRayDistancesToNextCoordsIndex] += nodeHalfScale * 2.0f * rayDirectionSigns[minRayDistancesToNextCoordsIndex];
					nextRayPosition = currentRayPosition + ray.mDirection * rayDistancesToNextCoords[minRayDistancesToNextCoordsIndex];
				}

				uint nextNodeIndex = 0;
				{ // Calculate the index of the next node
					for (int i = 0; i < 3; ++i) {
						if (nextNodeCenter[i] > currentNodeParentCenter[i]) {
							nextNodeIndex |= coordMasks[i];
						}
					}
				}

				// If the next node the ray enters at the current level is a child of the parent of the current node
				if ((currentNodeMortonCode & 0x00000007) != nextNodeIndex) {
					{ // Move to the next node at the current level that the ray enters
						currentNodeMortonCode = (currentNodeMortonCode & 0xfffffff8) | nextNodeIndex;
						currentNodeCenter = nextNodeCenter;
						currentRayPosition = nextRayPosition;
						// Mark the current node at the current level as not fully explored
						hasCurrentNodeBeenExplored = false;
					}
				// If the next node the ray enters at the current level is not a child of the parent of the current node
				} else {
					{ // Step up a certain number of levels
						{ // Step up to the next lowest level from which uniform grid traversal is possible
						  // TODO: Can this be made faster, by removing the loop?
							do {
								const uint currentChildIndex = currentNodeMortonCode & 0x00000007;

								for (int i = 0; i < 3; ++i) {
									if (currentChildIndex & coordMasks[i]) {
										currentNodeCenter[i] -= nodeHalfScale;
									} else {
										currentNodeCenter[i] += nodeHalfScale;
									}
								}

								currentNodeMortonCode >>= 3;
								--currentLevel;
								nodeHalfScale *= 2.0f;
								rayDistancesBetweenCoords *= 2.0f;
							} while (currentLevel != 0 && (currentNodeMortonCode & 0x00000007) == nextNodeIndex);

							{ // Calculate the center of the parent of the current node
								const uint currentChildIndex = currentNodeMortonCode & 0x00000007;
								currentNodeParentCenter = currentNodeCenter;

								for (int i = 0; i < 3; ++i) {
									if (currentChildIndex & coordMasks[i]) {
										currentNodeParentCenter[i] -= nodeHalfScale;
									} else {
										currentNodeParentCenter[i] += nodeHalfScale;
									}
								}
							}

							hasCurrentNodeBeenExplored = true;
						}
					}
				}
			}
		// If the current node has not been explored
		} else {
			// If the current level is (voxelOctreeDepth - 1), which means it is the leaf nodes level
			if (currentLevel == (voxelOctreeDepth - 1)) {
				// If the current leaf node has a non empty voxel
				if (voxelOctreeNodesArray[currentNodeMortonCode].mVoxelID) {
					{ // A voxel has been hit, so fill the intersection data and return true
						intersectionData->mVoxel = voxelOctreeNodesArray[currentNodeMortonCode];
						intersectionData->mPoint = currentRayPosition;

						// Calculate the uv coordinates and normals
						// TODO: Is there a better and/or faster way to do this?
						{
							struct SharedAABB voxelAABB;
							voxelAABB.mMinPoint = currentNodeCenter + (float3)(-0.5f, -0.5f, -0.5f);
							voxelAABB.mMaxPoint = currentNodeCenter + (float3)(0.5f, 0.5f, 0.5f);
							struct RayAndAABBIntersectionData rayAndVoxelAABBIntersectionData;
							if (rayAndAABBIntersectionTest(ray, voxelAABB, &rayAndVoxelAABBIntersectionData, MAXFLOAT)) {
								intersectionData->mNormal = rayAndVoxelAABBIntersectionData.mNormal;

								if (fabs(rayAndVoxelAABBIntersectionData.mNormal.x) > 0.5f) {
									intersectionData->mUVCoords.x = (currentRayPosition.z - voxelAABB.mMinPoint.z) / 1.0f;
									intersectionData->mUVCoords.y = (currentRayPosition.y - voxelAABB.mMinPoint.y) / 1.0f;
								} else if (fabs(rayAndVoxelAABBIntersectionData.mNormal.y) > 0.5f) {
									intersectionData->mUVCoords.x = (currentRayPosition.x - voxelAABB.mMinPoint.x) / 1.0f;
									intersectionData->mUVCoords.y = (currentRayPosition.z - voxelAABB.mMinPoint.z) / 1.0f;
								} else if (fabs(rayAndVoxelAABBIntersectionData.mNormal.z) > 0.5f) {
									intersectionData->mUVCoords.x = (currentRayPosition.x - voxelAABB.mMinPoint.x) / 1.0f;
									intersectionData->mUVCoords.y = (currentRayPosition.y - voxelAABB.mMinPoint.y) / 1.0f;
								}
							} else {
								intersectionData->mNormal = (float3)(0.0f, 0.0f, 0.0f);
								intersectionData->mUVCoords = (float2)(0.0f, 0.0f);
							}
						}

						return true;
					}
				// If the current leaf node has the empty voxel
				} else {
					// Mark the current node at the current level as explored
					hasCurrentNodeBeenExplored = true;
				}
			// If the current level is not (voxelOctreeDepth - 1), which means it is not the leaf nodes level
			} else {
				// If the current node has any children
				if (voxelOctreeNodesArray[currentNodeMortonCode].mVoxelID) {
					{ // TODO: This debug draws the octree nodes. Can this be done in a better way?
						if (isOctreeVisualizationEnabled) {
							int numberOfCoordsInBorderRange = 0;
							for (int i = 0; i < 3; ++i) {
								if (fabs(currentNodeCenter[i] - currentRayPosition[i]) > nodeHalfScale - 0.1f) {
									++numberOfCoordsInBorderRange;
								}
							}
							if (numberOfCoordsInBorderRange > 1) {
								intersectionData->mVoxel = voxelOctreeNodesArray[0];
								intersectionData->mPoint = currentRayPosition;
								return true;
							}
						}
					}

					{ // Step down to the next lower level node, which is one of the child nodes of the current node
						currentNodeParentCenter = currentNodeCenter;

						uint childNodeIndex = 0;
						for (int i = 0; i < 3; ++i) {
							if (currentRayPosition[i] > currentNodeCenter[i]) {
								childNodeIndex |= coordMasks[i];
								currentNodeCenter[i] += nodeHalfScale / 2.0f;
							} else {
								currentNodeCenter[i] -= nodeHalfScale / 2.0f;
							}
						}

						currentNodeMortonCode = (currentNodeMortonCode << 3) | childNodeIndex;
						++currentLevel;
						nodeHalfScale /= 2.0f;
						rayDistancesBetweenCoords /= 2.0f;

						// Mark the current node at the level just stepped down to as not explored
						hasCurrentNodeBeenExplored = false;
					}
				// If the current node does not have any children
				} else {
					// Mark the current node at the current level as explored
					hasCurrentNodeBeenExplored = true;
				}
			}
		}
	}

	// The code in the loop above should always return with the correct value, but this return statement is here just in case
	return false;
}

#endif