export module Core.Assert;

import std;
import Core.Utility.ConstexprUtility;

namespace forge
{
    export constexpr
    void forgeAssert(bool value)
    {
        if (value) {
            return;
        }

        if consteval {
            constexprAbort();
        } else {
            std::abort();
        }
    }
}