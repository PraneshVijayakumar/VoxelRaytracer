export module Platform.PlatformMutex;

namespace forge
{
	export class PlatformMutex
	{
	public:
	
		virtual ~PlatformMutex() = default;
		virtual void lock() = 0;
        virtual void unlock() = 0;
	};
}