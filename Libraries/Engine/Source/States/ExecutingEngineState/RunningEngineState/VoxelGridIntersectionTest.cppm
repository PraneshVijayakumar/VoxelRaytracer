export module Engine.States.ExecutingEngineState.RunningEngineState.VoxelGridIntersectionTest;

import std;
import Core.Math.Vector3;
import Core.Math.Vector3Int;
import Core.Math.Ray;
import Core.Math.IntersectionTests;
import Core.Math.FloatMathUtility;
import Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;

export namespace forge
{
	// Holds data about the intersection between a ray and a voxel grid
	struct RayAndVoxelDataIntersectionData
	{
		bool mWasNonEmptyVoxelHit;
		Vector3Int<VoxelGrid::VoxelCoordType> mVoxelCoords; // The coordinates of the first voxel that the ray is intersecting
		VoxelGrid::VoxelData mVoxelData; // The data of the first voxel that the ray is intersecting
		float mDistance; // The distance from the ray's origin along the ray's direction that the ray enters the voxel
		Vector3 mPoint; // The point at which the ray enters the voxel
		Vector3 mNormal; // The normal of the face of the voxel that the ray enters the voxel through
	};

	/// @brief Perform an intersection test between a ray and a voxel grid.
	/// If they are intersecting, the data about the intersection is placed inside the intersection data.
	/// If the origin of the ray is outside the bounds of the voxel grid, it is clamped so that it intersects the bounds of the voxel grid.
	/// The ray length is maximum mDistance that the ray is allowed to travel from its origin in its direction before intersecting a voxel in the grid.
	///	This mDistance is counted after the ray origin is clamped to the bounds of the voxel grid, if the given origin is outside the bounds of the voxel grid
	/// @param pRay The ray
	/// @param pVoxelGrid The voxel grid
	/// @param pIntersectionData The output parameter into which the result of the intersection test will be written if an intersection is found
	/// @param pShouldStopOnNonEmptyVoxelHit Whether the ray iteration should stop once the ray hits a non empty voxel. The non empty voxel's data will be returned in the intersection data
	/// @param pMaximumNumberOfVoxelsToTraverse The maximum number of voxels, excluding the starting voxel, that the ray is allowed to traverse
	/// @return True if the ray intersects the given voxel grid AABB, false if it does not
	bool rayAndVoxelGridIntersectionTest(Ray pRay,
										 const VoxelGrid &pVoxelGrid,
										 RayAndVoxelDataIntersectionData &pIntersectionData,
										 bool pShouldStopOnNonEmptyVoxelHit = true,
										 std::size_t pMaximumNumberOfVoxelsToTraverse = std::numeric_limits<std::size_t>::max())
	{
		// The integer coordinates of the current voxel
		Vector3Int<VoxelGrid::VoxelCoordType> currentVoxelCoords;

		// Calculate the starting value for the current voxel coordinates.
		// They are just the coordinates of the voxel the origin of the ray is in.
		// The starting coordinates are calculated differently depending on whether the origin of the ray is inside the voxel volume or not
		if (pVoxelGrid.getAABB().isPointInside(pRay.getOrigin())) {
			for (std::size_t i = 0; i < 3; ++i) {
				currentVoxelCoords[i] = roundFloatToInteger<VoxelGrid::VoxelCoordType>(pRay.getOrigin()[i]);
			}
		} else {
			// Check if the ray intersects the AABB of the voxel grid
			RayAndAABBIntersectionData rayAndAABBIntersectionData;
			if (!rayAndAABBIntersectionTest(Ray(pRay.getOrigin(), pRay.getDirection(), std::numeric_limits<float>::max()), pVoxelGrid.getAABB(), rayAndAABBIntersectionData)) {
				// If the ray does not intersect the AABB of the voxel grid, then the ray does not intersect any voxel in the voxel grid
				return false;
			}

			// Move the origin of the ray to the mPoint on the AABB at which the ray enters the AABB
			pRay.setOrigin(pRay.getOrigin() + pRay.getDirection() * rayAndAABBIntersectionData.mDistance);

			// Calculate the integer coordinates of the voxel that the origin of the ray is in
			for (std::size_t i = 0; i < 3; ++i) {
				// If the coord is the one for which the corresponding coord in the mNormal is 1.0f, then the coord will be 0.5f.
				// Just set the integer coordinate explicitly, in order to avoid floating mPoint rounding error when rounding 0.5f to the nearest integer.
				// If the coord is not the one for which the mNormal is 1.0f, then it can be rounded to the nearest integer

				if (rayAndAABBIntersectionData.mNormal[i] > 0.5f) {
					currentVoxelCoords[i] = pVoxelGrid.getMaxVoxelCoords()[i];
				} else if(rayAndAABBIntersectionData.mNormal[i] < -0.5f) {
					currentVoxelCoords[i] = pVoxelGrid.getMinVoxelCoords()[i];
				} else {
					currentVoxelCoords[i] = roundFloatToInteger<VoxelGrid::VoxelCoordType>(pRay.getOrigin()[i]);
				}
			}
		}
		
		// The values used to increment the current voxel coordinates every time the ray exits a voxel boundary
		Vector3Int<VoxelGrid::VoxelCoordType> voxelCoordIncrements;
		// Each component holds the mDistance that the ray must travel along its direction in order to increase its corresponding coordinate by 1.0f
		Vector3 rayDistancesBetweenCoords;
		// Each component holds the mDistance that the ray needs to travel for the whole number part of the corresponding coordinate to reach its next value
		Vector3 rayDistancesToNextCoords;

		// Initialize the iteration variables
		// TODO: Using a loop and indexing here instead of setting the x, y, and z components individually seems to perform a bit slower.
		//		 Is there any way to make the indexing faster?
		for (std::size_t i = 0; i < 3; ++i) {
			if (pRay.getDirection()[i] > 0.0f) {
				voxelCoordIncrements[i] = 1;
				rayDistancesBetweenCoords[i] = 1.0f / pRay.getDirection()[i];
				rayDistancesToNextCoords[i] = (static_cast<float>(currentVoxelCoords[i]) + 0.5f - pRay.getOrigin()[i]) * rayDistancesBetweenCoords[i];
			} else if(pRay.getDirection()[i] < 0.0f) {
				voxelCoordIncrements[i] = -1;
				rayDistancesBetweenCoords[i] = 1.0f / abs(pRay.getDirection()[i]);
				rayDistancesToNextCoords[i] = (pRay.getOrigin()[i] - (static_cast<float>(currentVoxelCoords[i]) - 0.5f)) * rayDistancesBetweenCoords[i];
			} else {
				voxelCoordIncrements[i] = 0;
				rayDistancesBetweenCoords[i] = std::numeric_limits<float>::max();
				rayDistancesToNextCoords[i] = std::numeric_limits<float>::max();
			}
		}

		std::size_t numberOfVoxelsTraversed = 0;
		pIntersectionData.mWasNonEmptyVoxelHit = false;
		Vector3Int<VoxelGrid::VoxelCoordType> previousVoxelCoords;

		// Iterate through the voxels that the ray intersects in order.
		// Each iteration of this loop processes one voxel and updates the iteration data to indicate the next voxel
		while (numberOfVoxelsTraversed < pMaximumNumberOfVoxelsToTraverse && pVoxelGrid.areCoordinatesWithinBounds(currentVoxelCoords)) {
			// Get the data for the current voxel
			VoxelGrid::VoxelData currentVoxelData = pVoxelGrid.getVoxelData(currentVoxelCoords);

			// If the current voxel is not empty, then the value true must be returned from this function
			if (pShouldStopOnNonEmptyVoxelHit && !currentVoxelData.getIsEmpty()) {
				pIntersectionData.mWasNonEmptyVoxelHit = true;
				break;
			}

			// Record the current voxel's coords, in case the next one ends up being out of bounds
			previousVoxelCoords = currentVoxelCoords;

			// Update the increment variables
			if (rayDistancesToNextCoords.mX < rayDistancesToNextCoords.mY) {
				if (rayDistancesToNextCoords.mX < rayDistancesToNextCoords.mZ) {
					if (rayDistancesToNextCoords.mX > pRay.getLength()) {
						break;
					}

					currentVoxelCoords.mX += voxelCoordIncrements.mX;
					rayDistancesToNextCoords.mX += rayDistancesBetweenCoords.mX;
				} else {
					if (rayDistancesToNextCoords.mZ > pRay.getLength()) {
						break;
					}

					currentVoxelCoords.mZ += voxelCoordIncrements.mZ;
					rayDistancesToNextCoords.mZ += rayDistancesBetweenCoords.mZ;
				}
			} else {
				if (rayDistancesToNextCoords.mY < rayDistancesToNextCoords.mZ) {
					if (rayDistancesToNextCoords.mY > pRay.getLength()) {
						break;
					}

					currentVoxelCoords.mY += voxelCoordIncrements.mY;
					rayDistancesToNextCoords.mY += rayDistancesBetweenCoords.mY;
				} else {
					if (rayDistancesToNextCoords.mZ > pRay.getLength()) {
						break;
					}

					currentVoxelCoords.mZ += voxelCoordIncrements.mZ;
					rayDistancesToNextCoords.mZ += rayDistancesBetweenCoords.mZ;
				}
			}

			++numberOfVoxelsTraversed;
		}

		// If the current voxel is out of bounds, then we select the last voxel
		if (pVoxelGrid.areCoordinatesWithinBounds(currentVoxelCoords)) {
			pIntersectionData.mVoxelCoords = currentVoxelCoords;
		} else {
			pIntersectionData.mVoxelCoords = previousVoxelCoords;
		}

		RayAndAABBIntersectionData rayAndVoxelAABBIntersectionData;
		{ // Do a ray and AABB test to get intersection data for the ray and the current voxel
			AABB voxelAABB;
			voxelAABB.setMinPoint(Vector3(pIntersectionData.mVoxelCoords.mX - 0.5f, pIntersectionData.mVoxelCoords.mY - 0.5f, pIntersectionData.mVoxelCoords.mZ - 0.5f));
			voxelAABB.setMaxPoint(Vector3(pIntersectionData.mVoxelCoords.mX + 0.5f, pIntersectionData.mVoxelCoords.mY + 0.5f, pIntersectionData.mVoxelCoords.mZ + 0.5f));
			rayAndAABBIntersectionTest(Ray(pRay.getOrigin(), pRay.getDirection(), std::numeric_limits<float>::max()), voxelAABB, rayAndVoxelAABBIntersectionData);
		}

		{ // Fill in the output intersection data
			pIntersectionData.mVoxelData = pVoxelGrid.getVoxelData(pIntersectionData.mVoxelCoords);
			pIntersectionData.mDistance = rayAndVoxelAABBIntersectionData.mDistance;
			pIntersectionData.mPoint = pRay.getOrigin() + pRay.getDirection() * rayAndVoxelAABBIntersectionData.mDistance;
			pIntersectionData.mNormal = rayAndVoxelAABBIntersectionData.mNormal;
		}

		// The ray intersects the voxel grid
		return true;
	}
}