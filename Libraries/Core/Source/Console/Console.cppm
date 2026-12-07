module;
#include <print>
#include <cstdio> // NOTE: Using headers instead of importing the standard library module into this module because stdout is a macro

export module Core.Console;

export namespace forge
{
    /// @brief Prints the given string to the console
	/// @param stringAddress The address of the string to print
    void consolePrintString(const char8_t *stringAddress)
    {
        std::print(stdout, "{}", reinterpret_cast<const char*>(stringAddress));
	    std::fflush(stdout);
    }
}