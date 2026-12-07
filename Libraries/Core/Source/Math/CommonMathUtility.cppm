export module Core.Math.CommonMathUtility;

import Core.Assert;
import Core.Utility.ConceptsUtility;

export namespace forge
{
	template <numeric NumericType>
	constexpr NumericType min(NumericType value1, NumericType value2)
	{
		if (value1 < value2) {
			return value1;
		} else {
			return value2;
		}
	}

	template <numeric NumericType>
	constexpr NumericType max(NumericType value1, NumericType value2)
	{
		if (value1 > value2) {
			return value1;
		} else {
			return value2;
		}
	}

	template <numeric NumericType>
	constexpr NumericType clamp(const NumericType &valueToClamp, const NumericType &minValue, const NumericType &maxValue)
	{
		return min<NumericType>(max<NumericType>(valueToClamp, minValue), maxValue);
	}

	template <nonBoolSignedIntegral IntegerType>
	constexpr IntegerType abs(IntegerType value)
	{
		forgeAssert(value != std::numeric_limits<IntegerType>::min());
		if (value >= static_cast<IntegerType>(0)) {
			return value;
		} else {
			return -value;
		}
	}

	template <floatingPoint IntegerType>
	constexpr IntegerType abs(IntegerType value)
	{
		if (value >= 0.0f) {
			return value;
		} else {
			return -value;
		}
	}
}