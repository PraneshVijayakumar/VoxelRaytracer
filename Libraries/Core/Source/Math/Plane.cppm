export module Core.Math.Plane;

import Core.Math.Vector3;

namespace forge
{
	export class Plane
	{
	public:

		constexpr Plane() :
		mNormal(0.0f, 0.0f, 0.0f),
		mDistance(0.0f)
		{
		}

		constexpr Plane(const Vector3 &normal, float distance) :
		mNormal(normal),
		mDistance(distance)
		{
		}

		constexpr Plane(const Vector3 &normal, const Vector3 &pointOnThePlane) :
		mNormal(normal)
		{
			mDistance = Vector3::dot(pointOnThePlane, normal);
		}

		constexpr Vector3 getNormal() const
		{
			return mNormal;
		}

		constexpr void setNormal(const Vector3 &normal)
		{
			mNormal = normal;
		}

		constexpr float getDistance() const
		{
			return mDistance;
		}

		constexpr void setDistance(float distance)
		{
			mDistance = distance;
		}

		constexpr bool isPointOnPositiveSide(Vector3 point) const
		{
			return (Vector3::dot(point, mNormal) - mDistance) > 0.0f;
		}

	private:

		Vector3 mNormal;
		float mDistance;
	};
}