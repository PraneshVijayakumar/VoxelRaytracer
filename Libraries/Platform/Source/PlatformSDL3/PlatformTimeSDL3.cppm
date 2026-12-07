module;
#include <SDL3/SDL.h>

export module Platform.PlatformSDL3.PlatformTimeSDL3;

import std;
import Platform.PlatformTime;

namespace forge
{
	export class PlatformTimeSDL3 : public PlatformTime
	{
	public:

		std::uint64_t getTimePassed() override
		{
			return SDL_GetTicks();
		}
	};
}