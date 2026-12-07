module;
#include <SDL3/SDL.h>

export module Platform.PlatformSDL3.PlatformInputSDL3;

import std;
import Core.String;
import Core.Logging;
import Core.Containers.ResizableArray;
import Core.Containers.Dictionary;
import Core.MemoryManagement.GeneralMemoryManager;
import Platform.PlatformInput;

namespace forge
{
	export class PlatformInputSDL3 : public PlatformInput
	{
	public:

		bool startup() override
		{
			SDL_PumpEvents();
			mSDLKeyboardState = SDL_GetKeyboardState(NULL);
			this->updateKeyboardAndMouseState();
			return true;
		}

		void shutdown() override
		{
			this->clear();
		}

		void update() override
		{
			this->clear();
			SDL_Event sdlEvent;
			while (SDL_PollEvent(&sdlEvent)) {
				Event event;
				if (this->convertSDLEventToEvent(sdlEvent, event)) {
					mEvents.append(event);
				}
			}
			this->updateKeyboardAndMouseState();
		}
		
		bool hasEvent(EventType platformInputEventType) const override
		{
			const std::size_t eventCount = mEvents.getElementCount();
			for (std::size_t eventIndex = 0; eventIndex < eventCount; ++eventIndex) {
				const Event &platformInputEvent = mEvents[eventIndex];
				if (platformInputEvent.type == platformInputEventType) {
					return true;
				}
			}

			return false;
		}
		
		const Event& getEvent(std::size_t index) const override
		{
			return mEvents[index];
		}

		std::size_t getEventCount() const override
		{
			return mEvents.getElementCount();
		}

		Vector2Int<int> getMouseCursorCoords() const override
		{
			return mMouseCursorCoords;
		}

		bool isKeyDown(KeyCode keyCode) const override
		{
			const Dictionary<KeyCode, bool>::Element *isKeyDownElement = mIsKeyDown.find(keyCode);
			if (isKeyDownElement == nullptr) {
				return false;
			}
			return isKeyDownElement->mValue;
		}

		bool isMouseButtonDown(MouseButtonCode mouseButtonCode) const override
		{
			const Dictionary<MouseButtonCode, bool>::Element *isMouseButtonDownElement = mIsMouseButtonDown.find(mouseButtonCode);
			if (isMouseButtonDownElement == nullptr) {
				return false;
			}
			return isMouseButtonDownElement->mValue;
		}

	private:

		using SDLEventToEventConverter = bool(*)(const SDL_Event&, Event&);

		struct KeyCodeMapping
		{
			KeyCode mKeyCode;
			SDL_Scancode mSDLScancode;
		};

		static constexpr SDLEventToEventConverter getSDLEventToEventConverter(Uint32 sdlEventType)
		{
			switch (sdlEventType) {
				case SDL_EVENT_QUIT: return convertSDLQuitEventToEvent;
				case SDL_EVENT_KEY_DOWN: return convertSDLKeyDownEventToEvent;
				case SDL_EVENT_KEY_UP: return convertSDLKeyUpEventToEvent;
				case SDL_EVENT_MOUSE_BUTTON_DOWN: return convertSDLMouseButtonDownEventToEvent;
				case SDL_EVENT_MOUSE_BUTTON_UP: return convertSDLMouseButtonUpEventToEvent;
				case SDL_EVENT_MOUSE_MOTION: return convertSDLMouseMotionEventToEvent;
				case SDL_EVENT_MOUSE_WHEEL: return convertSDLMouseWheelScrollToEvent;
				case SDL_EVENT_DROP_FILE: return convertSDLDropFileEventToEvent;
				default: return nullptr;
			}

			return nullptr;
		}

		static bool convertSDLQuitEventToEvent(const SDL_Event &sdlEvent, Event &outEvent)
		{
			outEvent.type = EventType::QuitApplication;
			return true;
		}

		static bool convertSDLKeyDownEventToEvent(const SDL_Event &sdlEvent, Event &outEvent)
		{
			KeyCode keyCode;
			if (!convertSDLScancodeToKeyCode(sdlEvent.key.scancode, keyCode)) {
				return false;
			}
			outEvent.type = EventType::KeyDown;
			outEvent.data.keyDownData.keyCode = keyCode;
			return true;
		}

		static bool convertSDLKeyUpEventToEvent(const SDL_Event &sdlEvent, Event &outEvent)
		{
			KeyCode keyCode;
			if (!convertSDLScancodeToKeyCode(sdlEvent.key.scancode, keyCode)) {
				return false;
			}
			outEvent.type = EventType::KeyUp;
			outEvent.data.keyDownData.keyCode = keyCode;
			return true;
		}

		static bool convertSDLMouseButtonDownEventToEvent(const SDL_Event &sdlEvent, Event &outEvent)
		{
			outEvent.type = EventType::MouseButtonDown;
			switch (sdlEvent.button.button) {
				case SDL_BUTTON_LEFT:
					outEvent.data.mouseButtonDownData.mouseButtonCode = MouseButtonCode::Left;
					outEvent.data.mouseButtonDownData.relativeCoords.mX = sdlEvent.button.x;
					outEvent.data.mouseButtonDownData.relativeCoords.mY = sdlEvent.button.y;
					break;

				case SDL_BUTTON_RIGHT:
					outEvent.data.mouseButtonUpData.mouseButtonCode = MouseButtonCode::Right;
					outEvent.data.mouseButtonUpData.relativeCoords.mX = sdlEvent.button.x;
					outEvent.data.mouseButtonUpData.relativeCoords.mY = sdlEvent.button.y;
					break;

				default:
					return false;
					break;
			}
			return true;
		}

		static bool convertSDLMouseButtonUpEventToEvent(const SDL_Event &sdlEvent, Event &outEvent)
		{
			outEvent.type = EventType::MouseButtonUp;
			switch (sdlEvent.button.button) {
				case SDL_BUTTON_LEFT:
					outEvent.data.mouseButtonDownData.mouseButtonCode = MouseButtonCode::Left;
					outEvent.data.mouseButtonDownData.relativeCoords.mX = sdlEvent.button.x;
					outEvent.data.mouseButtonDownData.relativeCoords.mY = sdlEvent.button.y;
					break;

				case SDL_BUTTON_RIGHT:
					outEvent.data.mouseButtonUpData.mouseButtonCode = MouseButtonCode::Right;
					outEvent.data.mouseButtonUpData.relativeCoords.mX = sdlEvent.button.x;
					outEvent.data.mouseButtonUpData.relativeCoords.mY = sdlEvent.button.y;
					break;

				default:
					return false;
					break;
			}
			return true;
		}

		static bool convertSDLMouseMotionEventToEvent(const SDL_Event &sdlEvent, Event &outEvent)
		{
			outEvent.type = EventType::MouseMotion;
			outEvent.data.mouseMovementData.mMovement.mX = sdlEvent.motion.xrel;
			outEvent.data.mouseMovementData.mMovement.mY = sdlEvent.motion.yrel;
			return true;
		}

		static bool convertSDLMouseWheelScrollToEvent(const SDL_Event &sdlEvent, Event &outEvent)
		{
			outEvent.type = EventType::MouseWheelScroll;
			outEvent.data.mouseWheelScrollData.mAmount = sdlEvent.wheel.y;
			return true;
		}

		static bool convertSDLDropFileEventToEvent(const SDL_Event &sdlEvent, Event &outEvent)
		{
			outEvent.type = EventType::FileDrop;

			{ // Copy the dropped file's path to the event data
				const char8_t *pathAddress = reinterpret_cast<const char8_t*>(sdlEvent.drop.data);
				const std::size_t pathCodeUnitCount = stringGetCodeUnitCount(pathAddress);
				char8_t *pathCopyAddress = GeneralMemoryManager::getInstance().allocateArray<char8_t>(pathCodeUnitCount);
				stringCopy(pathAddress, pathCopyAddress);
				outEvent.data.fileDropData.droppedFilePathAddress = pathCopyAddress;
				Logging::logLine()(pathCopyAddress);
			}
			return true;
		}

		static bool convertSDLEventToEvent(const SDL_Event &sdlEvent, Event &outEvent)
		{
			SDLEventToEventConverter converterFunction = getSDLEventToEventConverter(sdlEvent.type);
			if (converterFunction == nullptr) {
				return false;
			}
			return converterFunction(sdlEvent, outEvent);
		}

		static constexpr bool convertSDLScancodeToKeyCode(SDL_Scancode sdlScancode, KeyCode &outKeyCode)
		{
			for (std::size_t i = 0; i < sizeof(mKeyCodeMappings) / sizeof(mKeyCodeMappings[0]); ++i) {
				if (mKeyCodeMappings[i].mSDLScancode == sdlScancode) {
					outKeyCode = mKeyCodeMappings[i].mKeyCode;
					return true;
				}
			}

			return false;
		}

		static constexpr bool convertKeyCodeSDLScancode(KeyCode keyCode, SDL_Scancode &outSDLScancode)
		{
			for (std::size_t i = 0; i < sizeof(mKeyCodeMappings) / sizeof(mKeyCodeMappings[0]); ++i) {
				if (mKeyCodeMappings[i].mKeyCode == keyCode) {
					outSDLScancode = mKeyCodeMappings[i].mSDLScancode;
					return true;
				}
			}

			return false;
		}

		void updateKeyboardState()
		{
			const std::size_t keyCodeMappingCount = sizeof(mKeyCodeMappings) / sizeof(mKeyCodeMappings[0]);
			for (std::size_t keyCodeMappingIndex = 0; keyCodeMappingIndex < keyCodeMappingCount; ++keyCodeMappingIndex) {
				const KeyCodeMapping &keyCodeMapping = mKeyCodeMappings[keyCodeMappingIndex];

				Dictionary<KeyCode, bool>::Element *isKeyDownElement = mIsKeyDown.find(keyCodeMapping.mKeyCode);
				if (isKeyDownElement == nullptr) {
					isKeyDownElement = mIsKeyDown.add(keyCodeMapping.mKeyCode, false);
				}

				isKeyDownElement->mValue = mSDLKeyboardState[keyCodeMapping.mSDLScancode];
			}
		}

		void updateMouseState()
		{
			float mouseCursorCoordX, mouseCursorCoordY;
			SDL_MouseButtonFlags mouseButtonFlags = SDL_GetMouseState(&mouseCursorCoordX, &mouseCursorCoordY);

			{ // Update the mouse cursor coords
				mMouseCursorCoords.mX = static_cast<int>(mouseCursorCoordX);
				mMouseCursorCoords.mY = static_cast<int>(mouseCursorCoordY);
			}

			{ // Update the left mouse button state
				Dictionary<MouseButtonCode, bool>::Element *isLeftMouseButtonDownElement = mIsMouseButtonDown.find(MouseButtonCode::Left);
				if (isLeftMouseButtonDownElement == nullptr) {
					isLeftMouseButtonDownElement = mIsMouseButtonDown.add(MouseButtonCode::Left, false);
				}
				isLeftMouseButtonDownElement->mValue = mouseButtonFlags & SDL_BUTTON_LMASK;
			}
				
			{ // Update the right mouse button state
				Dictionary<MouseButtonCode, bool>::Element *isRightMouseButtonDownElement = mIsMouseButtonDown.find(MouseButtonCode::Right);
				if (isRightMouseButtonDownElement == nullptr) {
					isRightMouseButtonDownElement = mIsMouseButtonDown.add(MouseButtonCode::Right, false);
				}
				isRightMouseButtonDownElement->mValue = mouseButtonFlags & SDL_BUTTON_RMASK;
			}
		}

		void updateKeyboardAndMouseState()
		{
			this->updateKeyboardState();
			this->updateMouseState();
		}

		void clear()
		{
			this->clearEvents();
			this->clearMouseCursorCoords();
		}

		void clearEvents()
		{
			for (std::size_t eventIndex = 0; eventIndex < mEvents.getElementCount(); ++eventIndex) {
				const Event &event = mEvents[eventIndex];
				if (event.type == EventType::FileDrop) {
					GeneralMemoryManager::getInstance().deallocate(event.data.fileDropData.droppedFilePathAddress);
				}
			}

			mEvents.clear();
		}

		void clearMouseCursorCoords()
		{
			mMouseCursorCoords = Vector2Int<int>(0, 0);
		}

		static constexpr KeyCodeMapping mKeyCodeMappings[] = {
			{KeyCode::Grave, SDL_SCANCODE_SPACE},
			{KeyCode::LeftControl, SDL_SCANCODE_LCTRL},
			{KeyCode::LeftShift, SDL_SCANCODE_LSHIFT},
			{KeyCode::Number1, SDL_SCANCODE_1},
			{KeyCode::Number2, SDL_SCANCODE_2},
			{KeyCode::W, SDL_SCANCODE_W},
			{KeyCode::A, SDL_SCANCODE_A},
			{KeyCode::S, SDL_SCANCODE_S},
			{KeyCode::D, SDL_SCANCODE_D},
			{KeyCode::E, SDL_SCANCODE_E},
			{KeyCode::R, SDL_SCANCODE_R},
			{KeyCode::V, SDL_SCANCODE_V},
			{KeyCode::Z, SDL_SCANCODE_Z}
		};

        ResizableArray<Event> mEvents;
		const bool *mSDLKeyboardState;
		Dictionary<KeyCode, bool> mIsKeyDown;
		Dictionary<MouseButtonCode, bool> mIsMouseButtonDown;
		Vector2Int<int> mMouseCursorCoords;
	};
}