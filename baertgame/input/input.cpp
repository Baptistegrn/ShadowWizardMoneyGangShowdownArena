#include "baertgame/input/i_input.hpp"
#include "baertgame/dev/logging.hpp"
#include "quill/Logger.h"
#include <SDL3/SDL_mouse.h>
#include "baertgame/input/button_state.hpp"
#include "baertgame/dev/engine_loggers.hpp"
#include "baertgame/platform/window.hpp"

namespace baert
{

namespace
{

int32 ToInt(Keys k)
{
    return static_cast<int32>(k);
}
int32 ToInt(MouseButton m)
{
    return static_cast<int32>(m);
}
int32 ToInt(PadButton p)
{
    return static_cast<int32>(p);
}
int32 ToInt(Axis a)
{
    return static_cast<int32>(a);
}

float Normalize(int32 value)
{
    return static_cast<float>(value) / 32767.0f;
}

// how to bind axis and release,press array
void SetAxisPair(ButtonState &state, Axis negative, Axis positive, float value)
{
    if (value <= -DEFAULT_DEAD_ZONE)
        state.Press(ToInt(negative));
    else
        state.Release(ToInt(negative));

    if (value >= DEFAULT_DEAD_ZONE)
        state.Press(ToInt(positive));
    else
        state.Release(ToInt(positive));
}

void SetTrigger(ButtonState &state, Axis trigger, float value)
{
    if (value >= DEFAULT_DEAD_ZONE)
        state.Press(ToInt(trigger));
    else
        state.Release(ToInt(trigger));
}

} // namespace

ButtonState::ButtonState(int32 count) : down(count, false), pressed(count, false), released(count, false)
{
}

void ButtonState::Press(int32 index)
{
    // if button event arent implement by sdl
    if (index < 0 || index >= static_cast<int32>(down.size()))
        return;

    if (!down[index])
        pressed[index] = true;
    down[index] = true;
}

void ButtonState::Release(int32 index)
{
    // if button event arent implement by sdl
    if (index < 0 || index >= static_cast<int>(down.size()))
        return;

    if (down[index])
        released[index] = true;
    down[index] = false;
}

void ButtonState::Clear(int index)
{
    down[index] = false;
}

void ButtonState::Update()
{
    // clear pressed and released
    pressed.assign(pressed.size(), false);
    released.assign(released.size(), false);
}

void ButtonState::Reset()
{
    down.assign(down.size(), false);
    pressed.assign(pressed.size(), false);
    released.assign(released.size(), false);
}

bool ButtonState::Test(int32 index, Query query) const
{
    // index give by user action in the setter
    if (index < 0 || index >= static_cast<int>(down.size()))
    {
        LOG_WARNING(input_logger, "Invalid button or axis name in bindings");
        return false;
    }
    if (query == Query::Pressed)
        return pressed[index];
    if (query == Query::Released)
        return released[index];
    return down[index];
}

Input::Input()
    : keys(ToInt(Keys::Count)), mouse(ToInt(MouseButton::Count)), pad(ToInt(PadButton::Count)), axis(ToInt(Axis::Count))
{
}

void Input::Clean()
{
    keys.Update();
    mouse.Update();
    pad.Update();
    axis.Update();
    for (int i = ToInt(Axis::ScrollUp); i <= ToInt(Axis::MouseRight); i++)
        axis.Clear(i);
}

bool Input::ProcessEvent(const SDL_Event &event)
{

    if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST)
    {
        keys.Reset();
        mouse.Reset();
        pad.Reset();
        axis.Reset();
        return true;
    }
    if (event.type == SDL_EVENT_KEY_DOWN)
    {
        keys.Press(event.key.scancode);
        return true;
    }
    if (event.type == SDL_EVENT_KEY_UP)
    {
        keys.Release(event.key.scancode);
        return true;
    }

    if (event.type == SDL_EVENT_GAMEPAD_ADDED)
    {
        if (!SDL_OpenGamepad(event.gdevice.which))
            LOG_ERROR(input_logger, "Failed to open gamepad : {}", SDL_GetError());
        return true;
    }
    if (event.type == SDL_EVENT_GAMEPAD_REMOVED)
    {
        SDL_CloseGamepad(SDL_GetGamepadFromID(event.gdevice.which));
        pad.Reset();
        return true;
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
    {
        mouse.Press(event.button.button);
        return true;
    }
    if (event.type == SDL_EVENT_MOUSE_BUTTON_UP)
    {
        mouse.Release(event.button.button);
        return true;
    }

    // convert float into direction
    if (event.type == SDL_EVENT_MOUSE_WHEEL)
    {
        float x = event.wheel.x;
        float y = event.wheel.y;
        if (event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED)
        {
            x = -x;
            y = -y;
        }

        if (y > 0)
            axis.Press(ToInt(Axis::ScrollUp));
        if (y < 0)
            axis.Press(ToInt(Axis::ScrollDown));
        if (x > 0)
            axis.Press(ToInt(Axis::ScrollRight));
        if (x < 0)
            axis.Press(ToInt(Axis::ScrollLeft));
        return true;
    }

    if (event.type == SDL_EVENT_MOUSE_MOTION)
    {
        if (event.motion.xrel < 0)
            axis.Press(ToInt(Axis::MouseLeft));
        if (event.motion.xrel > 0)
            axis.Press(ToInt(Axis::MouseRight));
        if (event.motion.yrel < 0)
            axis.Press(ToInt(Axis::MouseUp));
        if (event.motion.yrel > 0)
            axis.Press(ToInt(Axis::MouseDown));
        return true;
    }

    if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
    {
        pad.Press(event.gbutton.button);
        return true;
    }
    if (event.type == SDL_EVENT_GAMEPAD_BUTTON_UP)
    {
        pad.Release(event.gbutton.button);
        return true;
    }

    // same here convert axis in direction
    if (event.type == SDL_EVENT_GAMEPAD_AXIS_MOTION)
    {
        const float value = Normalize(event.gaxis.value);
        const int32 which = event.gaxis.axis;

        if (which == SDL_GAMEPAD_AXIS_LEFTX)
            SetAxisPair(axis, Axis::LeftStickLeft, Axis::LeftStickRight, value);

        else if (which == SDL_GAMEPAD_AXIS_LEFTY)
            SetAxisPair(axis, Axis::LeftStickUp, Axis::LeftStickDown, value);

        else if (which == SDL_GAMEPAD_AXIS_RIGHTX)
            SetAxisPair(axis, Axis::RightStickLeft, Axis::RightStickRight, value);

        else if (which == SDL_GAMEPAD_AXIS_RIGHTY)
            SetAxisPair(axis, Axis::RightStickUp, Axis::RightStickDown, value);

        else if (which == SDL_GAMEPAD_AXIS_LEFT_TRIGGER)
            SetTrigger(axis, Axis::LeftTrigger, value);

        else if (which == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)
            SetTrigger(axis, Axis::RightTrigger, value);

        return true;
    }

    return false;
}

void Input::SetAction()
{
    // exemple here
    actions.clear();
    Bindings pause;
    pause.keys = {Keys::Escape};
    pause.pad_buttons = {PadButton::Start};
    actions["pause"] = pause;
    // todo : add game input
}

bool Input::Check(const std::string &name, Query query) const
{
    auto it = actions.find(name);
    if (it == actions.end())
    {
        LOG_ERROR(input_logger, "Unknown action give by user : '{}'", name);
        return false;
    }

    const Bindings &bindings = it->second;

    // test for each bindings set if is pressed
    for (auto k : bindings.keys)
        if (keys.Test(ToInt(k), query))
            return true;

    for (auto m : bindings.mouse_buttons)
        if (mouse.Test(ToInt(m), query))
            return true;

    for (auto p : bindings.pad_buttons)
        if (pad.Test(ToInt(p), query))
            return true;

    for (auto a : bindings.axis)
        if (axis.Test(ToInt(a), query))
            return true;

    return false;
}

bool Input::GetAction(const std::string &name) const
{
    return Check(name, Query::Held);
}

bool Input::GetActionPressed(const std::string &name) const
{
    return Check(name, Query::Pressed);
}

bool Input::GetActionReleased(const std::string &name) const
{
    return Check(name, Query::Released);
}

void Input::ShowMouse()
{
    if (!SDL_ShowCursor())
        LOG_ERROR(input_logger, "Cannot show cursor : {}", SDL_GetError());
}

void Input::HideMouse()
{
    if (!SDL_HideCursor())
        LOG_ERROR(input_logger, "Cannot hide cursor : {}", SDL_GetError());
}

void Input::SetMouse(hlslpp::float2 pos)
{
    // todo : use window class declared
    // SDL_WarpMouseInWindow(window.GetWindow(), pos.x, pos.y);
}

hlslpp::float2 Input::GetMouse() const
{
    float x = 0.0f;
    float y = 0.0f;
    SDL_GetMouseState(&x, &y);
    return {x, y};
}

} // namespace baert