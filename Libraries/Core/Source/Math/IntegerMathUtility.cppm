export module Core.Math.IntegerMathUtility;

import Core.Utility.ConceptsUtility;

export namespace forge
{
    template <nonBoolIntegral BaseType, nonBoolUnsignedIntegral ExponentType>
	BaseType power(BaseType base, ExponentType exponent)
	{
		if (exponent == 0) {
			return 1;
		}

		BaseType result = base;
		for (ExponentType i = 1; i < exponent; ++i) {
			result *= base;
		}
		return result;
	}
}