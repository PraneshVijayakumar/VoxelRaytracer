export module Platform.PlatformSynchronization;

import Platform.PlatformMutex;

namespace forge
{
	export class PlatformSynchronization
	{
	public:
	
		virtual ~PlatformSynchronization() = default;
		virtual PlatformMutex* createMutex() = 0;
	};
}