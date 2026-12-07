export module Core.Math.Vector3Int;

import std;
import Core.Assert;

namespace forge
{
	/// <summary>
	/// An 3-component vector in which all the components are integers
	/// </summary>
	/// <typeparam name="IntegerComponentType">The integer type that the components should have</typeparam>
	export template <typename IntegerComponentType>
	class Vector3Int
	{
	public:

		constexpr Vector3Int() = default;

		constexpr Vector3Int(IntegerComponentType x, IntegerComponentType y, IntegerComponentType z) :
		mX(x),
		mY(y),
		mZ(z)
		{
		}

		constexpr IntegerComponentType& operator[](std::size_t index)
		{
			return getElementAtIndex(index);
		}

		constexpr const IntegerComponentType& operator[](std::size_t index) const
		{
			return getElementAtIndex(index);
		}

		constexpr Vector3Int<IntegerComponentType>& operator+=(const Vector3Int<IntegerComponentType> &otherIntegerVector2)
		{
			mX += otherIntegerVector2.mX;
			mY += otherIntegerVector2.mY;
			mZ += otherIntegerVector2.mZ;
			return *this;
		}

		constexpr Vector3Int<IntegerComponentType> &operator-=(const Vector3Int<IntegerComponentType> &otherIntegerVector2)
		{
			mX -= otherIntegerVector2.mX;
			mY -= otherIntegerVector2.mY;
			mZ -= otherIntegerVector2.mZ;
			return *this;
		}

		friend constexpr bool operator<(const Vector3Int<IntegerComponentType> &firstIntegerVector3, const Vector3Int<IntegerComponentType> &secondIntegerVector3)
		{
			if (firstIntegerVector3.mX < secondIntegerVector3.mX) {
				return true;
			} else if(secondIntegerVector3.mX < firstIntegerVector3.mX) {
				return false;
			}

			if (firstIntegerVector3.mY < secondIntegerVector3.mY) {
				return true;
			} else if(secondIntegerVector3.mY < firstIntegerVector3.mY) {
				return false;
			}

			if (firstIntegerVector3.mZ < secondIntegerVector3.mZ) {
				return true;
			} else if(secondIntegerVector3.mZ < firstIntegerVector3.mZ) {
				return false;
			}

			return false;
		}

		friend constexpr bool operator==(const Vector3Int<IntegerComponentType> &firstIntegerVector3, const Vector3Int<IntegerComponentType> &secondIntegerVector3)
		{
			return firstIntegerVector3.mX == secondIntegerVector3.mX &&
				firstIntegerVector3.mY == secondIntegerVector3.mY &&
				firstIntegerVector3.mZ == secondIntegerVector3.mZ;
		}

		friend constexpr Vector3Int<IntegerComponentType> operator+(const Vector3Int<IntegerComponentType> &firstIntegerVector2, const Vector3Int<IntegerComponentType> &secondIntegerVector2)
		{
			Vector3Int newIntegerVector2 = firstIntegerVector2;
			newIntegerVector2 += secondIntegerVector2;
			return newIntegerVector2;
		}

		friend constexpr Vector3Int<IntegerComponentType> operator-(const Vector3Int<IntegerComponentType> &firstIntegerVector2, const Vector3Int<IntegerComponentType> &secondIntegerVector2)
		{
			Vector3Int newIntegerVector2 = firstIntegerVector2;
			newIntegerVector2 -= secondIntegerVector2;
			return newIntegerVector2;
		}

		IntegerComponentType mX;
		IntegerComponentType mY;
		IntegerComponentType mZ;

	private:

		template <typename ThisObjectType>
		constexpr auto&& getElementAtIndex(this ThisObjectType &&thisObject, std::size_t index)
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