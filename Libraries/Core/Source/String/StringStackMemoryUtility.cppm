export module Core.String.StringStackMemoryUtility;

import std;
import Core.Functional.Function;
import Core.MemoryManagement.StackMemoryManager;

export namespace forge
{
    Function<char8_t*, std::size_t> stringGetStackMemoryAllocationFunction()
    {
        static const Function<char8_t*, std::size_t> stackMemoryAllocationFunction = Function<char8_t*, std::size_t>::create<StackMemoryManager, &StackMemoryManager::allocateArray<char8_t>>(&StackMemoryManager::getInstance());
        return stackMemoryAllocationFunction;
    }
}