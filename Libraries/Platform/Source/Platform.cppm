export module Platform.Platform;

import Core.Math.Vector2Int;
import Platform.PlatformWindow;
import Platform.PlatformInput;
import Platform.PlatformTime;
import Platform.PlatformJobs;
import Platform.PlatformSynchronization;
import Platform.PlatformFiles;

namespace forge
{
	export class Platform
	{
	public:

		virtual ~Platform() = default;
		virtual PlatformWindow* getPlatformWindow() = 0;
		virtual PlatformInput* getPlatformInput() = 0;
		virtual PlatformTime* getPlatformTime() = 0;
		virtual PlatformJobs* getPlatformJobs() = 0;
		virtual PlatformSynchronization* getPlatformSynchronization() = 0;
		virtual PlatformFiles* getPlatformFiles() = 0;
	};
}