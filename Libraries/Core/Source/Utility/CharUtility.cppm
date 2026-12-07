export module Core.Utility.CharUtility;

import std;

export namespace forge
{
	namespace CharUtility
	{
		constexpr int convertCharToInt(char character)
		{
			const char characterKeys[] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9' };
			const int characterValues[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };

			for (std::size_t i = 0; i < sizeof(characterKeys) / sizeof(char); ++i) {
				if (character == characterKeys[i]) {
					return characterValues[i];
				}
			}

			return -1;
		}

		constexpr bool isCharADigit(char character)
		{
			return convertCharToInt(character) != -1;
		}

		constexpr std::size_t getCharStringCharacterCount(const char *string)
		{
			std::size_t characterCount = 0;
			const char *nextCharacter = string;
			while (*nextCharacter != u8'\0') {
				++nextCharacter;
				++characterCount;
			}
			return characterCount;
		}

		constexpr bool areCharStringsEqual(const char *string1, const char *string2)
		{
			while ((*string1) != '\0' || (*string2) != '\0') {
				if ((*string1) != (*string2)) {
					return false;
				}
				++string1;
				++string2;
			}

			return (*string1) == '\0' && (*string2) == '\0';
		}
	}
}