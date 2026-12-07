export module Core.Math.Vector2Int;

import std;
import Core.Assert;

namespace forge
{
	/// @brief An 2-component vector in which all the components are integers
	/// @tparam IntegerComponentType The integer type that the components should have
	export template <typename IntegerComponentType>
	class Vector2Int
	{
	public:

		constexpr Vector2Int<IntegerComponentType>() = default;

		constexpr Vector2Int(IntegerComponentType pX, IntegerComponentType pY) :
		mX(pX),
		mY(pY)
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

		constexpr Vector2Int<IntegerComponentType>& operator+=(const Vector2Int<IntegerComponentType> &otherIntegerVector2)
		{
			mX += otherIntegerVector2.mX;
			mY += otherIntegerVector2.mY;
			return *this;
		}

		constexpr Vector2Int<IntegerComponentType> &operator-=(const Vector2Int<IntegerComponentType> &otherIntegerVector2)
		{
			mX -= otherIntegerVector2.mX;
			mY -= otherIntegerVector2.mY;
			return *this;
		}

		friend constexpr bool operator<(const Vector2Int<IntegerComponentType> &firstIntegerVector3, const Vector2Int<IntegerComponentType> &secondIntegerVector3)
		{
			if (firstIntegerVector3.mX < secondIntegerVector3.mX) {
				return true;
			} else if (secondIntegerVector3.mX < firstIntegerVector3.mX) {
				return false;
			}

			if (firstIntegerVector3.mY < secondIntegerVector3.mY) {
				return true;
			} else if (secondIntegerVector3.mY < firstIntegerVector3.mY) {
				return false;
			}

			return false;
		}

		friend constexpr bool operator==(const Vector2Int<IntegerComponentType> &firstIntegerVector3, const Vector2Int<IntegerComponentType> &secondIntegerVector3)
		{
			return firstIntegerVector3.mX == secondIntegerVector3.mX &&
				   firstIntegerVector3.mY == secondIntegerVector3.mY;
		}

		friend constexpr Vector2Int<IntegerComponentType> operator+(const Vector2Int<IntegerComponentType> &firstIntegerVector2, const Vector2Int<IntegerComponentType> &secondIntegerVector2)
		{
			Vector2Int newIntegerVector2 = firstIntegerVector2;
			newIntegerVector2 += secondIntegerVector2;
			return newIntegerVector2;
		}

		friend constexpr Vector2Int<IntegerComponentType> operator-(const Vector2Int<IntegerComponentType> &firstIntegerVector2, const Vector2Int<IntegerComponentType> &secondIntegerVector2)
		{
			Vector2Int newIntegerVector2 = firstIntegerVector2;
			newIntegerVector2 -= secondIntegerVector2;
			return newIntegerVector2;
		}

		IntegerComponentType mX;
		IntegerComponentType mY;

	private:

		template <typename ThisObjectType>
		constexpr auto&& getElementAtIndex(this ThisObjectType &&thisObject, std::size_t index)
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