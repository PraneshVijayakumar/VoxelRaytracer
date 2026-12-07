export module Platform.PlatformFactory;

import std;
import Core.MemoryManagement.GeneralMemoryManager;
import Platform.Platform;
import Platform.PlatformSDL3.PlatformSDL3;

namespace forge
{
	export class PlatformFactory
	{
	public:

		template <typename... ParameterTypes>
        static Platform* createPlatformSDL3(ParameterTypes&&... parameters)
        {
            return GeneralMemoryManager::getInstance().createObject<PlatformSDL3>(std::forward<ParameterTypes>(parameters)...);
        }
	};
}