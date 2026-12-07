export module Core.Logging;

import std;
import Core.Console;
import Core.MemoryManagement.StackMemoryJanitor;
import Core.String;
import Core.String.StringStackMemoryUtility;

namespace forge
{
	namespace Logging
	{
		class Logger
		{
		public:

			Logger(const std::source_location &sourceLocation, bool prefixNewline, bool postfixNewline, bool sourceLocationInfo) :
			mSourceLocation(sourceLocation),
			mPrefixNewline(prefixNewline),
			mPostfixNewline(postfixNewline),
			mSourceLocationInfo(sourceLocationInfo)
			{
			}

			template <typename... ParameterTypes>
			void operator()(ParameterTypes&&... parameters)
			{
				const StackMemoryJanitor stackMemoryJanitor;
				if (mPrefixNewline) {
					consolePrintString(u8"\n");
				}
				consolePrintString(stringConvertAndCombine(stringGetStackMemoryAllocationFunction(), std::forward<ParameterTypes>(parameters)...));
				if (mPostfixNewline) {
					consolePrintString(u8"\n");
				}
				if (mSourceLocationInfo) {
					printSourceLocationInfo();
				}
			}

		private:

			void printSourceLocationInfo()
			{
				consolePrintString(u8"The code location info is given below.\n");
				consolePrintString(u8"Filename : ");
				consolePrintString(reinterpret_cast<const char8_t*>(mSourceLocation.file_name()));
				consolePrintString(u8"\n");
				consolePrintString(u8"Function name : ");
				consolePrintString(reinterpret_cast<const char8_t*>(mSourceLocation.function_name()));
				consolePrintString(u8"\n");
				consolePrintString(u8"Line number : ");
				char8_t lineString[getUnsignedIntegerStringMaxCodeUnitCount()];
				consolePrintString(convertToString([lineString] (std::size_t codeUnitCount) mutable {return lineString;}, mSourceLocation.line()));
			}

			const std::source_location mSourceLocation;
			const bool mPrefixNewline;
			const bool mPostfixNewline;
			const bool mSourceLocationInfo;
		};

		/// @brief Creates a callable object that can be called with arguments to log to the console. A newline character will not be logged before or after the given parameters are logged
		export Logger log(const std::source_location &sourceLocation = std::source_location::current())
		{
			return Logger(sourceLocation, false, false, false);
		}

		/// @brief Creates a callable object that can be called with arguments to log to the console. A newline character will logged after but not before the given parameters are logged
		export Logger logLine(const std::source_location &sourceLocation = std::source_location::current())
		{
			return Logger(sourceLocation, false, true, false);
		}

		/// @brief Creates a callable object that can be called with arguments to log to the console. A newline character will logged before and after the given parameters are logged
		export Logger logError(const std::source_location &sourceLocation = std::source_location::current())
		{
			return Logger(sourceLocation, true, true, true);
		}
	}
}