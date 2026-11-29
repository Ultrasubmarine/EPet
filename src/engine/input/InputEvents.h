//
//  InputEvents.h
//  EPet
//
//  Created by marina porkhunova on 03.05.2024.
//

#ifndef InputEvents_h
#define InputEvents_h

#include <variant>

#include "EngineSettings.h"
#include "Point.h"

enum KeyCode; // get it from current action library. it's here only for view.

enum KeyState
{
    Pressed,
    Released
};

enum class MouseButton
{
    Left,
    Right,
    Middle
};

struct KeyEvent
{
    KeyCode code;
    KeyState state;
};

struct MouseButtonEvent
{
    IPoint position; /// in window coordinates
    MouseButton button;
    KeyState state;
};

using InputEvent = std::variant<KeyEvent, MouseButtonEvent>;

inline const char* ToString(KeyState state)
{
    switch(state)
    {
        case KeyState::Pressed:  return "Pressed";
        case KeyState::Released: return "Released";
    }
    return "Unknown";
}

inline const char* ToString(MouseButton button)
{
    switch(button)
    {
        case MouseButton::Left:   return "Left";
        case MouseButton::Right:  return "Right";
        case MouseButton::Middle: return "Middle";
    }
    return "Unknown";
}

#endif /* InputEvents_h */
