export module Core.MemoryManagement.MemoryUtility;

import std;
import Core.Utility.ConceptsUtility;

export namespace forge
{
	template <nonBoolUnsignedIntegral IntegerType>
	IntegerType alignAddress(IntegerType address, IntegerType alignment)
	{
		const IntegerType mask = alignment - 1;
		return (address + mask) & (~mask);
	}

	template <nonBoolUnsignedIntegral IntegerType>
	IntegerType getOffsetToAlignAddress(IntegerType address, IntegerType alignment)
	{
		return alignAddress(address, alignment) - address;
	}

	inline
	void copyMemory(const void *fromAddress, void *toAddress, std::size_t sizeInBytes)
	{
		const std::uint8_t *byteArrayToCopyFrom = static_cast<const std::uint8_t*>(fromAddress);
		std::uint8_t *byteArrayToCopyTo = static_cast<std::uint8_t*>(toAddress);
		for (std::size_t byteIndex = 0; byteIndex < sizeInBytes; ++byteIndex) {
			byteArrayToCopyTo[byteIndex] = byteArrayToCopyFrom[byteIndex];
		}
	}

	template <typename ClassType, typename MemberType>
	std::size_t getOffsetOf(const ClassType &classTypeObject, const MemberType &member)
	{
		return static_cast<std::size_t>((&member) - (&classTypeObject));
	}
}