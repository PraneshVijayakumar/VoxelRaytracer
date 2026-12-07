export module Core.Math.Vector2;

import std;
import Core.Assert;
import Core.Math.FloatMathUtility;
import Core.Utility.ConceptsUtility;

export namespace forge
{
	// A two component floating point vector
	class Vector2
	{
	public:

		static constexpr float dot(const Vector2 &firstVector3, const Vector2 &secondVector3)
		{
			return firstVector3.mX * secondVector3.mX + firstVector3.mY * secondVector3.mY;
		}

		static constexpr float distance(const Vector2 &firstVector2, const Vector2 &secondVector2)
		{
			return (secondVector2 - firstVector2).getMagnitude();
		}

		static constexpr float distanceSquared(const Vector2 &firstVector2, const Vector2 &secondVector2)
		{
			return (secondVector2 - firstVector2).getSquaredMagnitude();
		}

		constexpr Vector2() = default;

		constexpr Vector2(float pX, float pY) :
		mX(pX),
		mY(pY)
		{
		}

		constexpr float& operator[](std::size_t index)
		{
			return getElementAtIndex(index);
		}

		constexpr const float& operator[](std::size_t index) const
		{
			return getElementAtIndex(index);
		}

		constexpr Vector2& operator+=(const Vector2 &otherVector3)
		{
			mX += otherVector3.mX;
			mY += otherVector3.mY;
			return *this;
		}

		constexpr Vector2& operator-=(const Vector2 &otherVector3)
		{
			mX -= otherVector3.mX;
			mY -= otherVector3.mY;
			return *this;
		}

		constexpr Vector2& operator*=(float scalar)
		{
			mX *= scalar;
			mY *= scalar;
			return *this;
		}

		constexpr Vector2& operator/=(float scalar)
		{
			mX /= scalar;
			mY /= scalar;
			return *this;
		}

		// Get the magnitude of the vector. The magnitude is the length of the vector
		constexpr float getMagnitude() const
		{
			return std::sqrt(this->getSquaredMagnitude());
		}

		constexpr float getSquaredMagnitude() const
		{
			return mX * mX + mY * mY;
		}

		constexpr Vector2 getNormalized() const
		{
			Vector2 normalizedVector3 = (*this);
			normalizedVector3.normalize();
			return normalizedVector3;
		}

		// Converts the vector into a unit vector
		constexpr void normalize()
		{
			float magnitude = this->getMagnitude();
			(*this) /= magnitude;
		}

		friend constexpr Vector2 operator+(const Vector2 &firstVector3, const Vector2 &secondVector3)
		{
			Vector2 newVector3 = firstVector3;
			newVector3 += secondVector3;
			return newVector3;
		}

		friend constexpr Vector2 operator-(const Vector2 &firstVector3, const Vector2 &secondVector3)
		{
			Vector2 newVector3 = firstVector3;
			newVector3 -= secondVector3;
			return newVector3;
		}

		friend constexpr Vector2 operator*(const Vector2 &vector3, const float &scalar)
		{
			Vector2 newVector3 = vector3;
			newVector3 *= scalar;
			return newVector3;
		}

		friend constexpr Vector2 operator/(const Vector2 &vector3, const float &scalar)
		{
			Vector2 newVector3 = vector3;
			newVector3 /= scalar;
			return newVector3;
		}

		float mX;
		float mY;

	private:

		template <typename ThisObjectType>
		constexpr floatingPoint auto&& getElementAtIndex(this ThisObjectType &&thisObject, std::size_t index)
		{
			forgeAssert(index < 2);
			switch (index) {
				case 0: return std::forward<ThisObjectType>(thisObject).mX;
				case 1: return std::forward<ThisObjectType>(thisObject).mY;
				default: return std::forward<ThisObjectType>(thisObject).mX;
			}
		}
	};
}