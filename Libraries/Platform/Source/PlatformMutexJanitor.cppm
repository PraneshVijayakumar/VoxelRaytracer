export module Platform.PlatformMutexJanitor;

import Platform.PlatformMutex;

namespace forge
{
	export class PlatformMutexJanitor
	{
	public:
	
        PlatformMutexJanitor(PlatformMutex *platformMutex) :
        mPlatformMutex(platformMutex)
        {
            platformMutex->lock();
        }

		~PlatformMutexJanitor()
        {
            mPlatformMutex->unlock();
        }

    private:

        PlatformMutex *mPlatformMutex;
	};
}