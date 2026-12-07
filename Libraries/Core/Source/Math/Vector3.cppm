export module Core.Math.Vector3;

import std;
import Core.Assert;
import Core.Math.FloatMathUtility;
import Core.Utility.ConceptsUtility;

export namespace forge
{
	// A three component floating point vector
	class Vector3
	{
	public:

		static constexpr float dot(const Vector3 &firstVector3, const Vector3 &secondVector3)
		{
			return firstVector3.mX * secondVector3.mX + firstVector3.mY * secondVector3.mY + firstVector3.mZ * secondVector3.mZ;
		}

		static constexpr Vector3 cross(const Vector3 &firstVector3, const Vector3 &secondVector3)
		{
			Vector3 crossProduct;
			crossProduct.mX = firstVector3.mY * secondVector3.mZ - firstVector3.mZ * secondVector3.mY;
			crossProduct.mY = firstVector3.mZ * secondVector3.mX - firstVector3.mX * secondVector3.mZ;
			crossProduct.mZ = firstVector3.mX * secondVector3.mY - firstVector3.mY * secondVector3.mX;
			return crossProduct;
		}

		static constexpr float distance(const Vector3 &firstVector3, const Vector3 &secondVector3)
		{
			return (secondVector3 - firstVector3).getMagnitude();
		}

		constexpr Vector3() = default;

		constexpr Vector3(float pX, float pY, float pZ) :
		mX(pX),
		mY(pY),
		mZ(pZ)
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

		constexpr Vector3& operator+=(const Vector3 &otherVector3)
		{
			this->mX += otherVector3.mX;
			this->mY += otherVector3.mY;
			this->mZ += otherVector3.mZ;
			return *this;
		}

		constexpr Vector3& operator-=(const Vector3 &otherVector3)
		{
			this->mX -= otherVector3.mX;
			this->mY -= otherVector3.mY;
			this->mZ -= otherVector3.mZ;
			return *this;
		}

		constexpr Vector3& operator*=(float scalar)
		{
			this->mX *= scalar;
			this->mY *= scalar;
			this->mZ *= scalar;
			return *this;
		}

		constexpr Vector3& operator/=(float scalar)
		{
			this->mX /= scalar;
			this->mY /= scalar;
			this->mZ /= scalar;
			return *this;
		}

		// Get the magnitude of the vector. The magnitude is the length of the vector
		constexpr float getMagnitude() const
		{
			return std::sqrt(this->mX * this->mX + this->mY * this->mY + this->mZ * this->mZ);
		}

		constexpr Vector3 getNormalized() const
		{
			Vector3 normalizedVector3 = (*this);
			normalizedVector3.normalize();
			return normalizedVector3;
		}

		// Converts the vector into a unit vector
		constexpr void normalize()
		{
			const float magnitude = this->getMagnitude();
			forgeAssert(magnitude > 0.0f);
			(*this) /= magnitude;
		}

		friend constexpr Vector3 operator+(const Vector3 &firstVector3, const Vector3 &secondVector3)
		{
			Vector3 newVector3 = firstVector3;
			newVector3 += secondVector3;
			return newVector3;
		}

		friend constexpr Vector3 operator-(const Vector3 &firstVector3, const Vector3 &secondVector3)
		{
			Vector3 newVector3 = firstVector3;
			newVector3 -= secondVector3;
			return newVector3;
		}

		friend constexpr Vector3 operator*(const Vector3 &vector3, const float &scalar)
		{
			Vector3 newVector3 = vector3;
			newVector3 *= scalar;
			return newVector3;
		}

		friend constexpr Vector3 operator/(const Vector3 &vector3, const float &scalar)
		{
			Vector3 newVector3 = vector3;
			newVector3 /= scalar;
			return newVector3;
		}
		
		float mX;
		float mY;
		float mZ;

	private:

		template <typename ThisObjectType>
		constexpr floatingPoint auto&& getElementAtIndex(this ThisObjectType &&thisObject, std::size_t index)
		{
			forgeAssert(index < 3);
			switch (index) {
				case 0: return std::forward<ThisObjectType>(thisObject).mX;
				case 1: return std::forward<ThisObjectType>(thisObject).mY;
				case 2: return std::forward<ThisObjectType>(thisObject).mZ;
				default: return std::forward<ThisObjectType>(thisObject).mX;
			}
		}
	};
}