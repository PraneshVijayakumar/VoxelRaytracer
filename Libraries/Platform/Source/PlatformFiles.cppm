export module Platform.PlatformFiles;

import std;
import Core.Containers.Array;

namespace forge
{
	export class PlatformFiles
	{
	public:

		virtual ~PlatformFiles() = default;
		virtual char8_t* openTextFile(const char8_t *filePath) = 0;
	};
}