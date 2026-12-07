export module Platform.PlatformWindow;

import std;
import Core.Math.Vector2Int;

namespace forge
{
	export class PlatformWindow
	{
	public:

		virtual ~PlatformWindow() = default;
		virtual bool startup() = 0;
		virtual bool shutdown() = 0;
		virtual Vector2Int<int> getResolution() = 0;
		virtual std::uint8_t* getWindowPixelColors() = 0;
		virtual void updateWindowPixelColors() = 0;
		virtual bool setIsMouseCaptureEnabled(bool isEnabled) = 0;
		virtual void setMouseCursorCoords(const Vector2Int<int> &mouseCursorCoords) const = 0;
		virtual void drawDebugText(const Vector2Int<int> &topLeftCornerCoords, const char8_t *stringAddress) = 0;
	};
}