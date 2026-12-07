module;
#include <SDL3/SDL.h>

export module Platform.PlatformSDL3.PlatformMutexSDL3;

import Platform.PlatformMutex;

namespace forge
{
	export class PlatformMutexSDL3 : public PlatformMutex
	{
	public:

		PlatformMutexSDL3()
		{
			mSDLMutex = SDL_CreateMutex();
		}

		~PlatformMutexSDL3() override
		{
			SDL_DestroyMutex(mSDLMutex);
		}
	
		void lock() override
		{
			SDL_LockMutex(mSDLMutex);
		}

        void unlock() override
		{
			SDL_UnlockMutex(mSDLMutex);
		}

	private:

		SDL_Mutex *mSDLMutex;
	};
}