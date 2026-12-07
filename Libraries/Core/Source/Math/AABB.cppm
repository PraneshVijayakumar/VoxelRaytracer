export module Core.Math.AABB;

import std;
import Core.Math.Vector3;

namespace forge
{
	// Represents a 3D axially aligned bounding box
	export class AABB
	{
	public:

		constexpr AABB() :
		mMinPoint(std::numeric_limits<float>::max(), std::numeric_limits<float>::max(), std::numeric_limits<float>::max()),
		mMaxPoint(std::numeric_limits<float>::min(), std::numeric_limits<float>::min(), std::numeric_limits<float>::min())
		{
		}

		constexpr AABB(const Vector3 &minPoint, const Vector3 &maxPoint) :
		mMinPoint(minPoint),
		mMaxPoint(maxPoint)
		{
		}

		constexpr AABB(const Vector3 &center, float extent)
		{
			const float halfExtent = extent / 2.0f;
			const Vector3 halfExtentVector(halfExtent, halfExtent, halfExtent);
			mMinPoint = center - halfExtentVector;
			mMaxPoint = center + halfExtentVector;
		}

		constexpr Vector3 getMinPoint() const
		{
			return mMinPoint;
		}

		constexpr void setMinPoint(const Vector3 &minPoint)
		{
			mMinPoint = minPoint;
		}

		constexpr Vector3 getMaxPoint() const
		{
			return mMaxPoint;
		}

		constexpr void setMaxPoint(const Vector3 &maxPoint)
		{
			mMaxPoint = maxPoint;
		}

		constexpr bool isPointInside(const Vector3 point) const
		{
			for (std::size_t i = 0; i < 3; ++i) {
				if (point[i] < mMinPoint[i] || point[i] > mMaxPoint[i]) {
					return false;
				}
			}

			return true;
		}

		constexpr Vector3 getCenter() const
		{
			return mMinPoint + ((mMaxPoint - mMinPoint) / 2.0f);
		}

	private:

		Vector3 mMinPoint;
		Vector3 mMaxPoint;
	};
}