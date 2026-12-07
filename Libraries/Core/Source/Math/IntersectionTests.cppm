export module Core.Math.IntersectionTests;

import Core.Utility.Utility;
import Core.Math.Vector3;
import Core.Math.Ray;
import Core.Math.AABB;
import Core.Math.Plane;

export namespace forge
{
	/// @brief Holds data about the intersection between a ray and an AABB
	struct RayAndAABBIntersectionData
	{
		// The distance from the ray's origin along the ray's direction that the ray enters the AABB
		float mDistance;
		// The normal of the face of the AABB that the ray enters the AABB through
		Vector3 mNormal;
	};

	/// @brief Perform an intersection test netween a ray and an AABB.
	///        TODO: This has not been tested after some changes were made to it
	/// @param ray The ray
	/// @param aabb The AABB
	/// @param intersectionData The output parameter into which the intersection data will be written if an intersection is found
	/// @return True if the ray and AABB are intersecting, false if they are not
	bool rayAndAABBIntersectionTest(const Ray &ray, const AABB &aabb, RayAndAABBIntersectionData &intersectionData)
	{
		// The signed distance from the ray's origin along its direction at which it enters the AABB
		float rayInsideAABBRangeMin = 0.0f;
		// The signed distance from the ray's origin along its direction at which it exits the AABB
		float rayInsideAABBRangeMax = ray.getLength();
		// The mNormal of the AABB face that the ray enters
		Vector3 currentRayAABBEntryFaceNormal(0.0f, 0.0f, 0.0f);

		// This loop processes each of the three coordinates x, y, and z
		for (std::size_t i = 0; i < 3; ++i) {
			// Test if the ray is parallel to the AABB plane.
			// This case needs to be handled first. If it is not, there might be a division by zero later.
			// TODO: Can the test for ray.getDirection()[i] == 0.0f be done better here?
			if (std::fabs(ray.getDirection()[i]) < 0.00001f) {
				// If the ray is parallel to the AABB plane and the origin is outside the AABB, then the ray cannot intersect the plane
				if (ray.getOrigin()[i] < aabb.getMinPoint()[i] || ray.getOrigin()[i] > aabb.getMaxPoint()[i]) {
					return false;
				}
			} else {
				// The signed distance that the ray needs to travel starting from its origin in its direction in order to
				// increase the absolute value of the coordinate that this loop is processing by 1.0
				const float rayDistanceIncreaseForOneCoordIncrease = 1.0f / ray.getDirection()[i];

				// The signed distance from the ray origin in the ray's direction to the nearest point with the coordinate within range
				float rayInsideCoordRangeMin = (aabb.getMinPoint()[i] - ray.getOrigin()[i]) * rayDistanceIncreaseForOneCoordIncrease;
				// The signed distance from the ray origin in the ray's direction to the furthest point with the coordinate within range
				float rayInsideCoordRangeMax = (aabb.getMaxPoint()[i] - ray.getOrigin()[i]) * rayDistanceIncreaseForOneCoordIncrease;
				
				// The nearest and furthest points in the ray's direction will depend on the ray's direction in this coordinate.
				// Just swap the nearest and furthest points if the value of the nearest point is greater then the value of the furthest point
				if (rayInsideCoordRangeMin > rayInsideCoordRangeMax) {
					swap(rayInsideCoordRangeMin, rayInsideCoordRangeMax);
				}

				// Update the min value of the ray inside AABB range if needed
				if (rayInsideCoordRangeMin > rayInsideAABBRangeMin) {
					rayInsideAABBRangeMin = rayInsideCoordRangeMin;

					// Calculate the mNormal. If a new min value for the ray inside AABB range is obtained,
					// that means we have updated the face of the AABB through which the ray enters.
					// So the mNormal must be updated based on which face this is
					for (std::size_t i2 = 0; i2 < 3; ++i2) {
						if (i == i2) {
							if (ray.getDirection()[i2] > 0.0f) {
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
		intersectionData.mDistance = rayInsideAABBRangeMin;
		intersectionData.mNormal = currentRayAABBEntryFaceNormal;
		return true;
	}

	struct RayAndPlaneIntersectionData
	{
		float mDistance;
		Vector3 mNormal;
		Vector3 mPoint;
	};

	bool rayAndPlaneIntersectionTest(const Ray &ray, const Plane &plane, RayAndPlaneIntersectionData &rayAndPlaneIntersectionData)
	{
		const float denominator = Vector3::dot(ray.getDirection(), plane.getNormal());

		// If the ray is parallel to the plane, then the value of the denomoinator will be 0.0f.
		// If the ray is facing the same direction as the plane, the denominator will be greater than 0.0f.
		// There must be no intersection in the first case.
		// TODO: This check must be updated. Dividing by a very small denominator can result in overflow
		if (denominator == 0.0f) {
			return false;
		}

		// The ray intersects the plane, so calculate the output data and return true
		rayAndPlaneIntersectionData.mDistance = (plane.getDistance() - Vector3::dot(ray.getOrigin(), plane.getNormal())) / denominator;
		rayAndPlaneIntersectionData.mNormal = plane.getNormal();
		rayAndPlaneIntersectionData.mPoint = ray.getOrigin() + ray.getDirection() * rayAndPlaneIntersectionData.mDistance;

		if (rayAndPlaneIntersectionData.mDistance > 0.0f && rayAndPlaneIntersectionData.mDistance < ray.getLength()) {
			return true;
		} else {
			return false;
		}
	}
}