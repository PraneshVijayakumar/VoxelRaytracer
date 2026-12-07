export module Platform.PlatformTime;

import std;

namespace forge
{
	export class PlatformTime
	{
	public:

		virtual ~PlatformTime() = default;
		virtual std::uint64_t getTimePassed() = 0;
	};
}