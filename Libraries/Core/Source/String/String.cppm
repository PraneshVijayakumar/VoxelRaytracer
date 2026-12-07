export module Core.String;

import std;
import Core.Assert;
import Core.MemoryManagement.MemoryUtility;
import Core.Utility.ConceptsUtility;
import Core.Math.CommonMathUtility;
import Core.Math.IntegerMathUtility;

export namespace forge
{
    // Overview:
    // All strings are stored using char8_t arrays using UTF-8 encoding, and are null terminated. Each char8_t object in the array stores a UTF-8 code unit.
    // A string is represented by a pointer to char8_t that stores the address of the string's first char8_t object.
    // Therefore, a string type does not need to be defined using a struct.
    // Terminology:
    // Code point - Every chararcter in Unicode is represented by a unique numerical value called a code point. But not all code points represent characters.
    // Code unit - One byte long values that make up UTF-8 strings.
    // Code unit sequence - A sequence of code units. A valid code unit sequence denotes a specific code point. Valid code unit sequences must be 1 to 4 code units long.
    // Leading code unit - A code unit that can be used as the first code unit in a valid code unit sequence.
    // One byte lead - A leading code unit that can be used as the first code unit in a valid code unit sequence that is one code unit long.
    // Two byte lead - A leading code unit that can be used as the first code unit in a valid code unit sequence that is two code units long.
    // Three byte lead - A leading code unit that can be used as the first code unit in a valid code unit sequence that is three code units long.
    // Four byte lead - A leading code unit that can be used as the first code unit in a valid code unit sequence that is four code units long.
    // Continuation byte - A code unit that is not a leading code unit and can be used in a valid code unit sequence

    /// @brief Checks if the given code unit is a one byte lead
    /// @param codeUnit The code unit to check
    /// @return true if the given code unit is a one byte lead, false otherwise
    constexpr bool stringIsCodeUnitAOneByteLead(char8_t codeUnit)
    {
        return ((codeUnit & 0b1000'0000u) == 0b0000'0000u);
    }

    /// @brief Checks if the given code unit is a two byte lead
    /// @param codeUnit The code unit to check
    /// @return true if the given code unit is a two byte lead, false otherwise
    constexpr bool stringIsCodeUnitATwoByteLead(char8_t codeUnit)
    {
        return ((codeUnit & 0b1110'0000u) == 0b1100'0000u);
    }

    /// @brief Checks if the given code unit is a three byte lead
    /// @param codeUnit The code unit to check
    /// @return true if the given code unit is a three byte lead, false otherwise
    constexpr bool stringIsCodeUnitAThreeByteLead(char8_t codeUnit)
    {
        return ((codeUnit & 0b1111'0000u) == 0b1110'0000u);
    }

    /// @brief Checks if the given code unit is a four byte lead
    /// @param codeUnit The code unit to check
    /// @return true if the given code unit is a four byte lead, false otherwise
    constexpr bool stringIsCodeUnitAFourByteLead(char8_t codeUnit)
    {
        return ((codeUnit & 0b1111'1000u) == 0b1111'0000u);
    }

    /// @brief Checks if the given code unit is a continuation byte
    /// @param codeUnit The code unit to check
    /// @return true if the given code unit is a continuation byte, false otherwise
    constexpr bool stringIsCodeUnitAContinuationByte(char8_t codeUnit)
    {
        return ((codeUnit & 0b1100'0000u) == 0b1000'0000u);
    }

    /// @brief Checks if the given code unit is a leading code unit
    /// @param codeUnit The code unit to check
    /// @return true if the given code unit is a leading code unit, false if it is not
    constexpr bool stringIsALeadingCodeUnit(char8_t codeUnit)
    {
        if (stringIsCodeUnitAOneByteLead(codeUnit) ||
            stringIsCodeUnitATwoByteLead(codeUnit) ||
            stringIsCodeUnitAThreeByteLead(codeUnit) ||
            stringIsCodeUnitAFourByteLead(codeUnit)) {
            return true;
        } else {
            return false;
        }
    }

    /// @brief Gets the number of code units in the given code unit sequence
    /// @param codeUnitSequenceAddress The address of the first code unit in the code unit sequence
    /// @param outByteCount The address of an integer that the number of code units in the given code unit sequence will be written to
    /// @return true if the given code unit sequence is valid, false otherwise
    constexpr bool stringGetCodeUnitSequenceCodeUnitCount(const char8_t *codeUnitSequenceAddress, std::size_t *outByteCount)
    {
        const char8_t codeUnit = (*codeUnitSequenceAddress);
        forgeAssert(stringIsALeadingCodeUnit(codeUnit));

        if (stringIsCodeUnitAOneByteLead(codeUnit)) {
            (*outByteCount) = 1;
        } else if (stringIsCodeUnitATwoByteLead(codeUnit)) {
            (*outByteCount) = 2;
        } else if (stringIsCodeUnitAThreeByteLead(codeUnit)) {
            (*outByteCount) = 3;
        } else if (stringIsCodeUnitAFourByteLead(codeUnit)) {
            (*outByteCount) = 4;
        } else { // If the current code unit is not a leading code unit
            return false;
        }

        return true;
    }

    /// @brief Update a pointer variable holding the address of a code unit sequence in a string to hold the address of the next code unit sequence in the string
    /// @param codeUnitSequenceAddressAddress The address of the pointer variable to update. If the code unit sequence pointed to represents the null terminator, the pointer variable will not be updated
    /// @return true if the given pointer variable holds the address of a valid code unit sequence, false otherwise
    constexpr bool stringMoveToNextCodeUnitSequence(const char8_t **codeUnitSequenceAddressAddress)
    {
        if ((**codeUnitSequenceAddressAddress) == u8'\0') {
            return true;
        }

        std::size_t bytesToNextCodeUnitSequence;
        if (!stringGetCodeUnitSequenceCodeUnitCount(*codeUnitSequenceAddressAddress, &bytesToNextCodeUnitSequence)) {
            return false;
        }

        (*codeUnitSequenceAddressAddress) += bytesToNextCodeUnitSequence;
        return true;
    }

    /// @brief Get the number of code units in the code unit sequence immediately preceding the given code unit sequence
    /// @param stringAddress The address of the string that the given code unit sequence is a part of
    /// @param codeUnitSequenceAddress The code unit sequence
    /// @param outByteCount The number of code units in the code unit sequence immediately preceding the given code unit sequence
    /// @return true if the given parameters are valid, false otherwise
    constexpr bool stringGetBytesToPreviousCodeUnitSequence(const char8_t *stringAddress, const char8_t *codeUnitSequenceAddress, std::size_t *outByteCount)
    {
        forgeAssert(codeUnitSequenceAddress >= stringAddress);
        forgeAssert(stringIsALeadingCodeUnit(*codeUnitSequenceAddress));

        (*outByteCount) = 0;
        if (codeUnitSequenceAddress == stringAddress) {
            return true;
        }

        const char8_t *currentCodeUnitSequenceAddress = codeUnitSequenceAddress;
        do {
            --currentCodeUnitSequenceAddress;
            ++(*outByteCount);
        } while (stringIsCodeUnitAContinuationByte(*currentCodeUnitSequenceAddress));

        return true;
    }

    /// @brief Update a pointer variable holding the address of a code unit sequence in a string to hold the address of the previous code unit sequence in the string
    /// @param stringAddress The address of the string that the given code unit sequence is a part of
    /// @param codeUnitSequenceAddressAddress The address of the pointer variable to update. If the code unit sequence pointed to represents the null terminator, the pointer variable will not be updated
    /// @return true if the given parameters are valid, false otherwise
    constexpr bool stringMoveToPreviousCodeUnitSequence(const char8_t *stringAddress, const char8_t **codeUnitSequenceAddressAddress)
    {
        std::size_t bytesToPreviousCodeUnitSequence;
        if (!stringGetBytesToPreviousCodeUnitSequence(stringAddress, *codeUnitSequenceAddressAddress, &bytesToPreviousCodeUnitSequence)) {
            return false;
        }

        (*codeUnitSequenceAddressAddress) -= bytesToPreviousCodeUnitSequence;
        return true;
    }

    /// @brief Gets a new string that only holds the given code unit sequence
    /// @param codeUnitSequenceAddress The code unit sequence. Can be an empty string. If it is an empty string, the output will be an empty string as well
    /// @param outStringAddress The address of the char8_t array to which the new string will be written. The array must be able to hold at least 5 code units, because the code unit sequence might be up to 4 code units long, and another code unit is needed for the null terminator
    /// @return true if the given code unit sequence is valid, false otherwise
    constexpr bool stringGetCodeUnitSequenceString(const char8_t *codeUnitSequenceAddress, char8_t *outStringAddress)
    {
        std::size_t bytesToNextCodeUnitSequence;
        if (!stringGetCodeUnitSequenceCodeUnitCount(codeUnitSequenceAddress, &bytesToNextCodeUnitSequence)) {
            return false;
        }

        // Assign the null terminator to the final code unit in the code unit sequence string
        outStringAddress[bytesToNextCodeUnitSequence] = u8'\0';

        // Copy all of the code units in the given code unit sequence to the output code unit sequence string
        for (std::size_t i = 0; i < bytesToNextCodeUnitSequence; ++i) {
            (*outStringAddress) = (*codeUnitSequenceAddress);
            ++codeUnitSequenceAddress;
            ++outStringAddress;
        }

        return true;
    }

    /// @brief Gets the number of code unit sequences in a string
    /// @param stringAddress The string to count the number of code unit sequences in
    /// @return The number of code unit sequences in the string
    constexpr std::size_t stringGetCodeUnitSequenceCount(const char8_t *stringAddress)
    {
        std::size_t codePointCount = 1;
        for (const char8_t *currentCodeUnitSequenceAddress = stringAddress;
             (*currentCodeUnitSequenceAddress) != u8'\0';
             stringMoveToNextCodeUnitSequence(&currentCodeUnitSequenceAddress)) {
            ++codePointCount;
        }
        return codePointCount;
    }

    /// @brief Gets the number of code units in a string
    /// @param stringAddress The string to count the number of code units in
    /// @return The number of code units in the string
    template <stringAsAddress PointerToString>
    constexpr std::size_t stringGetCodeUnitCount(const PointerToString &stringAddress)
    {
        std::size_t codeUnitCount = 1;
        for (const char8_t *currentCodeUnitAddress = stringAddress;
             (*currentCodeUnitAddress) != u8'\0';
             ++currentCodeUnitAddress) {
            ++codeUnitCount;
        }
        return codeUnitCount;
    }

    template <stringAsArray PointerToString>
    constexpr std::size_t stringGetCodeUnitCount(const PointerToString &stringAddress)
    {
        return std::extent_v<PointerToString>;
    }

    /// @brief Copy a string from one address to another
    /// @param sourceStringAddress The address of the string to copy
    /// @param targetStringAddress The address to copy the string to. This function assumes that there is enough memory starting at this address to hold the entire string
    constexpr void stringCopy(const char8_t *sourceStringAddress, char8_t *targetStringAddress)
    {
        const std::size_t sourceStringCodeUnitCount = stringGetCodeUnitCount(sourceStringAddress);
        copyMemory(sourceStringAddress, targetStringAddress, sourceStringCodeUnitCount);
    }

    template <typename MemoryAllocationCallableType, stringAsAddress PointerToString>
    constexpr char8_t* convertToString(MemoryAllocationCallableType memoryAllocationCallable, const PointerToString &object)
    {
        char8_t *copiedStringAddress = memoryAllocationCallable(stringGetCodeUnitCount(object));
        stringCopy(object, copiedStringAddress);
        return copiedStringAddress;
    }

    template <typename MemoryAllocationCallableType, stringAsArray PointerToString>
    constexpr char8_t* convertToString(MemoryAllocationCallableType memoryAllocationCallable, const PointerToString &object)
    {
        static constexpr std::size_t stringCodeUnitCount = std::extent_v<std::remove_cvref_t<PointerToString>>;
        char8_t *copiedStringAddress = memoryAllocationCallable(stringCodeUnitCount);
        copyMemory(object, copiedStringAddress, stringCodeUnitCount);
        return copiedStringAddress;
    }

    /// @brief Get the UTF-8 code unit that represents the given decimal digit
    /// @param digit The decimal digit
    /// @return The UTF-8 code unit that represents the given decimal digit
    constexpr char8_t getDecimalDigitCodeUnit(unsigned int digit)
    {
        forgeAssert(digit < 10);
        static constexpr char8_t oneDigitWholeNumberCodePoints[10] = { u8'0', u8'1', u8'2', u8'3', u8'4', u8'5', u8'6', u8'7', u8'8', u8'9' };
        return oneDigitWholeNumberCodePoints[digit];
    }

    /// @brief Get the number of code units that a string representing the given unsigned integer will occupy
    /// @param integer The integer
    /// @return The number of code units that the string representing the given unsigned integer will occupy
    template <nonBoolUnsignedIntegral UnsignedIntegerType>
    constexpr std::size_t getUnsignedIntegerStringCodeUnitCount(UnsignedIntegerType integer)
    {
        std::size_t codeUnitCount = 1;
        do {
            ++codeUnitCount;
            integer /= 10;
		} while (integer != 0);
        return codeUnitCount;
    }

    consteval std::size_t getUnsignedIntegerStringMaxCodeUnitCount()
    {
        return getUnsignedIntegerStringCodeUnitCount(std::numeric_limits<std::uintmax_t>::max());
    }

    /// @brief Converts the given unsigned integer to a string. This function allocates and returns stack or general memory
    /// @tparam allocateOnStack If true, memory for the string will be allocated using the StackMemoryManager. If false, it will be allocated using the GeneralMemoryManager
    /// @param integer The integer to convert
    /// @return A string that represents the given integer. This must be deallocated by the calling code
    template <typename MemoryAllocationCallableType, nonBoolUnsignedIntegral UnsignedIntegerType>
    constexpr char8_t* convertToString(MemoryAllocationCallableType memoryAllocationCallable, const UnsignedIntegerType &integer)
	{
        const std::size_t codeUnitCount = getUnsignedIntegerStringCodeUnitCount(integer);
        char8_t *stringAddress = memoryAllocationCallable(codeUnitCount);

        char8_t *nullTerminatorAddress = stringAddress + codeUnitCount - 1;
        (*nullTerminatorAddress) = u8'\0';

        char8_t *nextDigitCodePointAddress = nullTerminatorAddress - 1;
        UnsignedIntegerType integerCopy = integer;
		// Each iteration of this loop converts one digit to a code point and assigns it to correct position in the output string
		do {
			(*nextDigitCodePointAddress) = getDecimalDigitCodeUnit(integerCopy % 10);
            --nextDigitCodePointAddress;
            integerCopy /= 10;
		} while (integerCopy != 0);
        return stringAddress;
	}

    /// @brief Get the number of code units that a string representing the given signed integer will occupy
    /// @param integer The integer
    /// @return The number of code units that a string representing the given signed integer will occupy
    template <nonBoolSignedIntegral SignedIntegerType>
    constexpr std::size_t getSignedIntegerStringCodeUnitCount(SignedIntegerType integer)
    {
        std::size_t codeUnitCount = 1;
        if (integer < 0) {
            ++codeUnitCount;
        }
        
        do {
            ++codeUnitCount;
            integer /= 10;
		} while (integer != 0);
        return codeUnitCount;
    }
    
    /// @brief Converts the given signed integer to a string. This function allocates and returns stack or general memory
    /// @tparam allocateOnStack If true, memory for the string will be allocated using the StackMemoryManager. If false, it will be allocated using the GeneralMemoryManager
    /// @param integer The integer to convert
    /// @return A string that represents the given integer. This must be deallocated by the calling code
    template <typename MemoryAllocationCallableType, nonBoolSignedIntegral SignedIntegerType>
	constexpr char8_t* convertToString(MemoryAllocationCallableType memoryAllocationCallable, const SignedIntegerType &integer)
	{
        const std::size_t codeUnitCount = getSignedIntegerStringCodeUnitCount(integer);
        char8_t *stringAddress = memoryAllocationCallable(codeUnitCount);

        if (integer < 0) {
            (*stringAddress) = u8'-';
        }

        char8_t *nullTerminatorAddress = stringAddress + codeUnitCount - 1;
        (*nullTerminatorAddress) = u8'\0';
        
        char8_t *nextDigitCodePointAddress = nullTerminatorAddress - 1;
        SignedIntegerType integerCopy = integer;
		// Each iteration of this loop converts one digit to a code point and assigns it to correct position in the output string
		do {
			(*nextDigitCodePointAddress) = getDecimalDigitCodeUnit(abs<SignedIntegerType>(integerCopy % 10));
            --nextDigitCodePointAddress;
            integerCopy /= 10;
		} while (integerCopy != 0);
        return stringAddress;
	}

    /// @brief Converts the given bool value to a string. This function allocates and returns stack or general memory
    /// @tparam allocateOnStack If true, memory for the string will be allocated using the StackMemoryManager. If false, it will be allocated using the GeneralMemoryManager
    /// @param value The bool value to convert
    /// @return A string that represents the given bool value. This must be deallocated by the calling code
    template <typename MemoryAllocationCallableType, boolIntegral BoolType>
    constexpr char8_t* convertToString(MemoryAllocationCallableType memoryAllocationCallable, const BoolType &value)
    {
        static constexpr char8_t trueString[] = u8"true";
        static constexpr std::size_t trueStringCodeUnitCount = stringGetCodeUnitCount(trueString);
        static constexpr char8_t falseString[] = u8"false";
        static constexpr std::size_t falseStringCodeUnitCount = stringGetCodeUnitCount(falseString);

        const char8_t *chosenString;
        std::size_t chosenStringCodeUnitCount;
        if (value) {
            chosenString = trueString;
            chosenStringCodeUnitCount = trueStringCodeUnitCount;
        } else {
            chosenString = falseString;
            chosenStringCodeUnitCount = falseStringCodeUnitCount;
        }

        char8_t *resultStringAddress = memoryAllocationCallable(chosenStringCodeUnitCount);
        stringCopy(chosenString, resultStringAddress);
        return resultStringAddress;
    }

    template <typename MemoryAllocationCallableType, floatingPoint FloatType>
    constexpr char8_t* convertToString(MemoryAllocationCallableType memoryAllocationCallable, const FloatType &value)
    {
        // TODO: Is there a better way to set the size of this array? It must be able to hold the string representation of any float value
        char charString[64];
        const std::to_chars_result toCharsResult = std::to_chars(charString, charString + sizeof(charString), value);
        const std::size_t stringCodeUnitCount = toCharsResult.ptr - charString + 1;
        charString[stringCodeUnitCount - 1] = '\0';
        char8_t *resultStringAddress = memoryAllocationCallable(stringCodeUnitCount);
        copyMemory(charString, resultStringAddress, stringCodeUnitCount);
        return resultStringAddress;
    }

    template <typename MemoryAllocationCallableType, stringAsAddressOrArray... PointerToString>
    constexpr char8_t* stringCombine(MemoryAllocationCallableType memoryAllocationCallable, PointerToString&&... stringAddresses)
    {
        static constexpr std::size_t stringCount = sizeof...(stringAddresses);
        const char8_t *stringAddressesArray[stringCount] = {stringAddresses...};
        const std::size_t stringCodeUnitCounts[stringCount] = {stringGetCodeUnitCount(std::forward<PointerToString>(stringAddresses))...};

        std::size_t combinedStringCodeUnitCount = 0;
        { // Calculate the code unit count of the combined string
            for (std::size_t stringIndex = 0; stringIndex < stringCount; ++stringIndex) {
                const char8_t *stringAddress = stringAddressesArray[stringIndex];
                combinedStringCodeUnitCount += stringCodeUnitCounts[stringIndex];
                --combinedStringCodeUnitCount;
            }
            ++combinedStringCodeUnitCount;
        }

        char8_t *combinedStringAddress = memoryAllocationCallable(combinedStringCodeUnitCount);

        { // Copy each string into the combined string
            char8_t *nextSubstringAddress = combinedStringAddress;
            for (std::size_t stringIndex = 0; stringIndex < stringCount; ++stringIndex) {
                const char8_t *stringAddress = stringAddressesArray[stringIndex];
                const std::size_t stringWithoutNullTerminatorCodeUnitCount = stringCodeUnitCounts[stringIndex] - 1;
                copyMemory(stringAddress, nextSubstringAddress, stringWithoutNullTerminatorCodeUnitCount);
                nextSubstringAddress += stringWithoutNullTerminatorCodeUnitCount;
            }
            (*nextSubstringAddress) = u8'\0';
        }

        return combinedStringAddress;
    }

    template <typename MemoryAllocationCallableType, typename Type>
    constexpr decltype(auto) convertToStringIfNotStringAsArray(MemoryAllocationCallableType memoryAllocationCallable, Type &&object)
    {
        if constexpr (stringAsArray<Type>) {
            return std::forward<Type>(object);
        } else {
            return convertToString(memoryAllocationCallable, std::forward<Type>(object));
        }
    }

    template <typename MemoryAllocationCallableType, typename... Types>
    constexpr char8_t* stringConvertAndCombine(MemoryAllocationCallableType memoryAllocationCallable, Types&&... objects)
    {
        return stringCombine(memoryAllocationCallable, convertToStringIfNotStringAsArray(memoryAllocationCallable, std::forward<Types>(objects))...);
    }
}