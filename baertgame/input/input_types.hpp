#pragma once

#include "baertgame/common.hpp"

#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_scancode.h>

namespace baert
{

enum class Keys : uint16
{
    A = SDL_SCANCODE_A,
    D = SDL_SCANCODE_D,
    S = SDL_SCANCODE_S,
    W = SDL_SCANCODE_W,
    Q = SDL_SCANCODE_Q,
    E = SDL_SCANCODE_E,
    R = SDL_SCANCODE_R,
    F = SDL_SCANCODE_F,
    Num1 = SDL_SCANCODE_1,
    Num2 = SDL_SCANCODE_2,
    Num3 = SDL_SCANCODE_3,
    Num4 = SDL_SCANCODE_4,
    Space = SDL_SCANCODE_SPACE,
    Enter = SDL_SCANCODE_RETURN,
    Escape = SDL_SCANCODE_ESCAPE,
    Tab = SDL_SCANCODE_TAB,
    LeftShift = SDL_SCANCODE_LSHIFT,
    LeftCtrl = SDL_SCANCODE_LCTRL,
    Up = SDL_SCANCODE_UP,
    Down = SDL_SCANCODE_DOWN,
    Left = SDL_SCANCODE_LEFT,
    Right = SDL_SCANCODE_RIGHT,
    Count = SDL_SCANCODE_COUNT,
    // todo: add more macro if necessary
};

enum class MouseButton : uint8
{
    Left = SDL_BUTTON_LEFT,
    Middle = SDL_BUTTON_MIDDLE,
    Right = SDL_BUTTON_RIGHT,
    X1 = SDL_BUTTON_X1,
    X2 = SDL_BUTTON_X2,
    Count = 6,
};

enum class PadButton : uint8
{
    South = SDL_GAMEPAD_BUTTON_SOUTH,
    East = SDL_GAMEPAD_BUTTON_EAST,
    West = SDL_GAMEPAD_BUTTON_WEST,
    North = SDL_GAMEPAD_BUTTON_NORTH,
    Back = SDL_GAMEPAD_BUTTON_BACK,
    Start = SDL_GAMEPAD_BUTTON_START,
    LeftStick = SDL_GAMEPAD_BUTTON_LEFT_STICK,
    RightStick = SDL_GAMEPAD_BUTTON_RIGHT_STICK,
    LeftShoulder = SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
    RightShoulder = SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,
    DPadUp = SDL_GAMEPAD_BUTTON_DPAD_UP,
    DPadDown = SDL_GAMEPAD_BUTTON_DPAD_DOWN,
    DPadLeft = SDL_GAMEPAD_BUTTON_DPAD_LEFT,
    DPadRight = SDL_GAMEPAD_BUTTON_DPAD_RIGHT,
    Count = SDL_GAMEPAD_BUTTON_COUNT,
};

enum class Axis : uint8
{
    ScrollUp,
    ScrollDown,
    ScrollLeft,
    ScrollRight,

    // this event is call based on player pos without click
    MouseUp,
    MouseDown,
    MouseLeft,
    MouseRight,

    // this event is call based on player pos with click
    MouseClickUp,
    MouseClickDown,
    MouseClickLeft,
    MouseClickRight,

    LeftStickUp,
    LeftStickDown,
    LeftStickLeft,
    LeftStickRight,
    RightStickUp,
    RightStickDown,
    RightStickLeft,
    RightStickRight,
    LeftTrigger,
    RightTrigger,

    Count,
};

enum class Query
{
    Held,
    Pressed,
    Released,
};

} // namespace baert