export module Core.String.StringGeneralMemoryUtility;

import std;
import Core.Functional.Function;
import Core.MemoryManagement.GeneralMemoryManager;

export namespace forge
{
    Function<char8_t*, std::size_t> stringGetGeneralMemoryAllocationFunction()
    {
        static const Function<char8_t*, std::size_t> generalMemoryAllocationFunction = Function<char8_t*, std::size_t>::create<GeneralMemoryManager, &GeneralMemoryManager::allocateArray<char8_t>>(&GeneralMemoryManager::getInstance());
        return generalMemoryAllocationFunction;
    }
}