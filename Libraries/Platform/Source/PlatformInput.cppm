export module Platform.PlatformInput;

import std;
import Core.Math.Vector2;
import Core.Math.Vector2Int;

namespace forge
{
    export class PlatformInput
    {
    public:

        enum class EventType
        {
            QuitApplication,
            KeyDown,
            KeyUp,
            MouseButtonDown,
            MouseButtonUp,
            MouseMotion,
            MouseWheelScroll,
            FileDrop
        };

        enum class KeyCode
        {
            Grave,
            LeftControl,
            LeftShift,
            Number1,
            Number2,
            W,
            A,
            S,
            D,
            E,
            R,
            V,
            Z
        };

        enum class MouseButtonCode
        {
            Left,
            Right
        };

        struct EventKeyDownData
        {
            KeyCode keyCode;
        };

        struct EventKeyUpData
        {
            KeyCode keyCode;
        };

        struct EventMouseButtonDownData
        {
            MouseButtonCode mouseButtonCode;
            Vector2Int<int> relativeCoords;
        };

        struct EventMouseButtonUpData
        {
            MouseButtonCode mouseButtonCode;
            Vector2Int<int> relativeCoords;
        };

        struct EventMouseMovement
        {
            Vector2 mMovement;
        };

        struct EventMouseWheelScroll
        {
            int mAmount;
        };

        struct EventFileDropData
        {
            const char8_t *droppedFilePathAddress;
        };

        union EventData
        {
            EventKeyDownData keyDownData;
            EventKeyUpData keyUpData;
            EventMouseButtonDownData mouseButtonDownData;
            EventMouseButtonUpData mouseButtonUpData;
            EventMouseMovement mouseMovementData;
            EventMouseWheelScroll mouseWheelScrollData;
            EventFileDropData fileDropData;
        };

        struct Event
        {
            EventType type;
            EventData data;
        };

        virtual ~PlatformInput() = default;
        virtual bool startup() = 0;
        virtual void shutdown() = 0;
        virtual void update() = 0;
        virtual bool hasEvent(EventType platformInputEventType) const = 0;
        virtual const Event& getEvent(std::size_t index) const = 0;
        virtual std::size_t getEventCount() const = 0;
        virtual Vector2Int<int> getMouseCursorCoords() const = 0;
        virtual bool isKeyDown(KeyCode keyCode) const = 0;
        virtual bool isMouseButtonDown(MouseButtonCode mouseButtonCode) const = 0;
    };
}