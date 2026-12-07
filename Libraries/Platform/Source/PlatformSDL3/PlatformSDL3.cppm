module;
#include <SDL3/SDL.h>

export module Platform.PlatformSDL3.PlatformSDL3;

import Core.Logging;
import Core.Math.Vector2Int;
import Platform.Platform;
import Platform.PlatformSDL3.PlatformWindowSDL3;
import Platform.PlatformSDL3.PlatformInputSDL3;
import Platform.PlatformSDL3.PlatformTimeSDL3;
import Platform.PlatformSDL3.PlatformJobsSDL3;
import Platform.PlatformSDL3.PlatformSynchronizationSDL3;
import Platform.PlatformSDL3.PlatformFilesSDL3;

namespace forge
{
	export class PlatformSDL3 : public Platform
	{
	public:

		PlatformSDL3()
		{
			if (SDL_Init(SDL_INIT_VIDEO) == false) {
				SDL_Log("Could not initialize SDL. SDL error : ", SDL_GetError());
				return;
			}

			mPlatformWindow.startup();
			mPlatformInput.startup();
			mPlatformJobs.startup();
		}

		~PlatformSDL3() override
		{
			mPlatformJobs.shutdown();
			mPlatformInput.shutdown();
			mPlatformWindow.shutdown();
			SDL_Quit();
		}

		PlatformWindow* getPlatformWindow() override
		{
			return &mPlatformWindow;
		}

		PlatformInput* getPlatformInput() override
		{
			return &mPlatformInput;
		}

		PlatformTime* getPlatformTime() override
		{
			return &mPlatformTime;
		}

		PlatformJobs* getPlatformJobs() override
		{
			return &mPlatformJobs;
		}

		PlatformSynchronization* getPlatformSynchronization() override
		{
			return &mPlatformSynchronizationSDL3;
		}

		PlatformFiles* getPlatformFiles() override
		{
			return &mPlatformFiles;
		}

	private:

		PlatformWindowSDL3 mPlatformWindow;
		PlatformInputSDL3 mPlatformInput;
		PlatformTimeSDL3 mPlatformTime;
		PlatformJobsSDL3 mPlatformJobs;
		PlatformSynchronizationSDL3 mPlatformSynchronizationSDL3;
		PlatformFilesSDL3 mPlatformFiles;
	};
}