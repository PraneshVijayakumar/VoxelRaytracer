module;
#include <SDL3/SDL.h>

export module Platform.PlatformSDL3.PlatformJobSDL3;

import Core.Functional.Function;
import Platform.PlatformJob;

namespace forge
{
	// TODO: Can the type of the argument passed to the job function be a template parameter?
	export class PlatformJobSDL3 : public PlatformJob
	{
	public:

		PlatformJobSDL3(Function<void, void*> entryPoint, void *argument)
		{
			mEntryPoint = entryPoint;
			mArgument = argument;
			mMutex = SDL_CreateMutex();
			mCondition = SDL_CreateCondition();
			mHasBeenSignaled = false;
		}

		~PlatformJobSDL3()
		{
			SDL_DestroyMutex(mMutex);
			SDL_DestroyCondition(mCondition);
		}

		void wait() override
		{
			SDL_LockMutex(mMutex);
			while (mHasBeenSignaled == false) {
				SDL_WaitCondition(mCondition, mMutex);
			}
			SDL_UnlockMutex(mMutex);
		}

		bool isDone() override
		{
			bool isDone = false;
			SDL_LockMutex(mMutex);
			isDone = mHasBeenSignaled;
			SDL_UnlockMutex(mMutex);
			return isDone;
		}

		void execute() override
		{
			mEntryPoint(mArgument);
		}

		void signal() override
		{
			SDL_LockMutex(mMutex);
			mHasBeenSignaled = true;
			SDL_SignalCondition(mCondition);
			SDL_UnlockMutex(mMutex);
		}

		void reset() override
		{
			SDL_LockMutex(mMutex);
			mHasBeenSignaled = false;
			SDL_UnlockMutex(mMutex);
		}

	private:

		Function<void, void*> mEntryPoint;
		void *mArgument;
		SDL_Mutex *mMutex;
		SDL_Condition *mCondition;
		bool mHasBeenSignaled;
	};
}