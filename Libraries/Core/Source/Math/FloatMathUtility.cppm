export module Core.Math.FloatMathUtility;

import std;
import Core.Utility.ConceptsUtility;

export namespace forge
{
	constexpr float PI = 3.141592f;
	constexpr float twoPI = PI * 2.0f;

	/// @brief Converts an angle from degrees to radians
	/// @param degrees The angle to convert, specified in degrees
	/// @return The angle in radians
	constexpr const float convertDegreesToRadians(float degrees)
	{
		static constexpr float piOver180 = PI / 180.0f;
		return piOver180 * degrees;
	}

	constexpr float lerp(float value1, float value2, float amount)
	{
		return value1 + (value2 - value1) * amount;
	}

	template <nonBoolIntegral IntegerType>
	constexpr IntegerType roundFloatToInteger(const float &floatValue)
	{
		return static_cast<IntegerType>(std::round(floatValue));
	}

	template <nonBoolIntegral IntegerType>
	constexpr IntegerType floorFloatToInteger(const float &floatValue)
	{
		return static_cast<IntegerType>(std::floor(floatValue));
	}

	template <nonBoolIntegral IntegerType>
	constexpr IntegerType ceilingFloatToInteger(const float &floatValue)
	{
		return static_cast<IntegerType>(std::ceil(floatValue));
	}
}