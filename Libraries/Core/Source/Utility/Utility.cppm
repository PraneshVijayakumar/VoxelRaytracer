export module Core.Utility.Utility;

import Core.Utility.ConceptsUtility;

export namespace forge
{
	/// @brief Swaps the values of the two given objects
	/// @tparam Type The type of the given objects
	/// @param object1 The first object
	/// @param object2 The second object
	template <typename Type>
	inline
	void swap(Type &object1, Type &object2)
	{
		Type object1Copy = object1;
		object1 = object2;
		object2 = object1Copy;
	}

	template <typename ObjectType, typename... ConstructorParameters>
	inline
	ObjectType* construct(void *memoryPointer, ConstructorParameters... constructorArguments)
	{
		return new (memoryPointer) ObjectType(constructorArguments...);
	}

	template <typename ObjectType, typename... ConstructorParameters>
	inline
	void destroy(ObjectType *memoryPointer, ConstructorParameters... constructorArguments)
	{
		memoryPointer->~ObjectType();
	}

	template <nonBoolUnsignedIntegral Type>
	Type bitwiseLeftShiftInteger(Type integer, Type amountToShift)
	{
		return integer << amountToShift;
	}

	template <nonBoolUnsignedIntegral Type>
	Type bitwiseRightShiftInteger(Type integer, Type amountToShift)
	{
		return integer >> amountToShift;
	}
}