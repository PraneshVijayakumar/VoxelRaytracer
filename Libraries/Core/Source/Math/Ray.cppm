export module Core.Math.Ray;

import Core.Assert;
import Core.Math.Vector3;

namespace forge
{
	// Represents a directed line segment
	export class Ray
	{
	public:

		constexpr Ray(const Vector3 &origin, const Vector3 &direction, const float &length) :
		mOrigin(origin),
		mDirection(direction),
		mLength(length)
		{
		}

		constexpr Ray(const Vector3 &beginPoint, const Vector3 &endPoint) :
		mOrigin(beginPoint)
		{
			this->setOriginAndEndPoint(beginPoint, endPoint);
		}

		constexpr Vector3 getOrigin() const
		{
			return mOrigin;
		}

		constexpr void setOrigin(const Vector3 &origin)
		{
			mOrigin = origin;
		}

		constexpr Vector3 getEndPoint() const
		{
			return mOrigin + mDirection * mLength;
		}

		constexpr void setOriginAndEndPoint(const Vector3 &beginPoint, const Vector3 &endPoint)
		{
			const Vector3 beginToEndVector = endPoint - beginPoint;
			const float beginToEndVectorMagnitude = beginToEndVector.getMagnitude();
			forgeAssert(beginToEndVectorMagnitude > 0.0f);

			mOrigin = beginPoint;
			mDirection = beginToEndVector / beginToEndVectorMagnitude;
			mLength = beginToEndVectorMagnitude;
		}

		constexpr Vector3 getDirection() const
		{
			return mDirection;
		}

		constexpr void setDirection(const Vector3 &direction)
		{
			mDirection = direction;
		}

		constexpr float getLength() const
		{
			return mLength;
		}

		constexpr void setLength(const float &length)
		{
			mLength = length;
		}

	private:

		// The origin is where the ray starts
		Vector3 mOrigin;
		// The direction that the ray is facing
		Vector3 mDirection;
		// The length of the ray
		float mLength;
	};
}