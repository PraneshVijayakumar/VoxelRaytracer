export module Core.Utility.ConstexprUtility;

export namespace forge
{
	// TODO: Is there a better way to implement this constexpr abort function?
	constexpr
	void constexprAbort()
	{
		int forgeConstexprFailVariable = 100;
		forgeConstexprFailVariable -= 100;
		forgeConstexprFailVariable /= forgeConstexprFailVariable;
	}
}