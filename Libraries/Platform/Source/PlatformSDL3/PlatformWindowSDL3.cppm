module;
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

export module Platform.PlatformSDL3.PlatformWindowSDL3;

import std;
import Core.Containers.ResizableArray;
import Platform.PlatformWindow;

namespace forge
{
	export class PlatformWindowSDL3 : public PlatformWindow
	{
	public:

		bool startup() override
		{
			this->selectStartingResolution();
			if (SDL_CreateWindowAndRenderer("Forge", mResolution.mX, mResolution.mY, 0, &mWindow, &mRenderer) == false) {
				SDL_Log("Could not create window. SDL error : %s", SDL_GetError());
				return false;
			}

			SDL_SetWindowPosition(mWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

			mFramebufferTexture = SDL_CreateTexture(mRenderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, mResolution.mX, mResolution.mY);
			if (mFramebufferTexture == NULL) {
				SDL_Log("Could not create streaming texture. SDL error : %s", SDL_GetError());
				return false;
			}

			SDL_SetRenderDrawColor(mRenderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
			SDL_RenderClear(mRenderer);
			this->lockFramebufferTexture();
			return true;
		}

		bool shutdown() override
		{
			if (mWindow == NULL) {
				SDL_Log("SDL has not been started up yet");
				return false;
			}

			SDL_DestroyTexture(mFramebufferTexture);
			mFramebufferTexture = NULL;
			SDL_DestroyRenderer(mRenderer);
			mRenderer = NULL;
			SDL_DestroyWindow(mWindow);
			mWindow = NULL;

			return true;
		}

		std::uint8_t* getWindowPixelColors() override
		{
			return mPixels;
		}

		void updateWindowPixelColors() override
		{
			this->unlockFramebufferTexture();
			SDL_RenderTexture(mRenderer, mFramebufferTexture, NULL, NULL);
			SDL_SetRenderScale(mRenderer, 4.0f, 4.0f);
			SDL_SetRenderDrawColor(mRenderer, 255, 0, 0, 255);
			for (std::size_t i = 0; i < mCurrentDebugText.getElementCount(); ++i) {
				const DebugTextData &debugTextData = mCurrentDebugText[i];
				SDL_RenderDebugText(mRenderer, debugTextData.mTopLeftCornerCoords.mX, debugTextData.mTopLeftCornerCoords.mY, debugTextData.mString);
			}
			mCurrentDebugText.clear();
			SDL_SetRenderScale(mRenderer, 1.0f, 1.0f);
			SDL_RenderPresent(mRenderer);
			this->lockFramebufferTexture();
		}

		Vector2Int<int> getResolution() override
		{
			return mResolution;
		}

		bool setIsMouseCaptureEnabled(bool isEnabled) override
		{
			return SDL_SetWindowRelativeMouseMode(mWindow, isEnabled);
		}

		void setMouseCursorCoords(const Vector2Int<int> &mouseCursorCoords) const override
		{
			SDL_WarpMouseInWindow(mWindow, mouseCursorCoords.mX, mouseCursorCoords.mY);
		}

		void drawDebugText(const Vector2Int<int> &topLeftCornerCoords, const char8_t *stringAddress) override
		{
			DebugTextData debugTextData;
			debugTextData.mTopLeftCornerCoords = topLeftCornerCoords;
			debugTextData.mString = reinterpret_cast<const char*>(stringAddress);
			mCurrentDebugText.append(debugTextData);
		}

	private:

		struct DebugTextData
		{
			Vector2Int<int> mTopLeftCornerCoords;
			const char *mString;
		};

		void selectStartingResolution()
		{
			const SDL_DisplayID sdlDisplayID = SDL_GetPrimaryDisplay();
			const SDL_DisplayMode *sdlDisplayMode = SDL_GetCurrentDisplayMode(sdlDisplayID);
			// NOTE: Using 2/3 of the width and the height of the display
			mResolution.mX = sdlDisplayMode->w / 3 * 2;
			mResolution.mY = sdlDisplayMode->h / 3 * 2;
		}

		bool lockFramebufferTexture()
		{
			if (SDL_LockTexture(mFramebufferTexture, NULL, (void **)(&mPixels), &mPitch) == false) {
				SDL_Log("Could not lock the streaming texture. SDL error : %s", SDL_GetError());
				return false;
			}

			return true;
		}

		void unlockFramebufferTexture()
		{
			SDL_UnlockTexture(mFramebufferTexture);
		}

		Vector2Int<int> mResolution;
		Vector2Int<int> mFramebufferResolution;
		SDL_Window *mWindow;
		SDL_Renderer *mRenderer;
		SDL_Texture *mFramebufferTexture;
		std::uint8_t *mPixels = NULL;
		int mPitch;
		ResizableArray<DebugTextData> mCurrentDebugText;
	};
}