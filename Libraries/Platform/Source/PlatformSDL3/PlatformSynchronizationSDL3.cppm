export module Platform.PlatformSDL3.PlatformSynchronizationSDL3;

import Core.MemoryManagement.GeneralMemoryManager;
import Platform.PlatformMutex;
import Platform.PlatformSynchronization;
import Platform.PlatformSDL3.PlatformMutexSDL3;

namespace forge
{
	export class PlatformSynchronizationSDL3 : public PlatformSynchronization
	{
	public:
	
		PlatformMutex* createMutex() override
		{
			return GeneralMemoryManager::getInstance().createObject<PlatformMutexSDL3>();
		}
	};
}