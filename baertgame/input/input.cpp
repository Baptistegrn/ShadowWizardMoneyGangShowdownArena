#include "baertgame/input/i_input.hpp"
#include "baertgame/dev/engine_loggers.hpp"
#include "baertgame/dev/logging.hpp"
#include "baertgame/input/button_state.hpp"
#include "baertgame/platform/window.hpp"
#include "quill/Logger.h"
#include <SDL3/SDL.h>
#include <cmath>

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

void SetAxisState(ButtonState &state, std::vector<float> &values, Axis a, bool active, float amount)
{
    const int32 index = ToInt(a);
    if (active)
    {
        state.Press(index);
        values[index] = amount;
    }
    else
    {
        state.Release(index);
        values[index] = 0.0f;
    }
}

// how to bind axis and release,press array
void SetAxisPair(ButtonState &state, std::vector<float> &values, Axis negative, Axis positive, float value)
{
    const bool neg_active = value <= -DEFAULT_DEAD_ZONE;
    const bool pos_active = value >= DEFAULT_DEAD_ZONE;

    SetAxisState(state, values, negative, neg_active, neg_active ? -value : 0.0f);
    SetAxisState(state, values, positive, pos_active, pos_active ? value : 0.0f);
}

void SetTrigger(ButtonState &state, std::vector<float> &values, Axis trigger, float value)
{
    const bool active = value >= DEFAULT_DEAD_ZONE;
    SetAxisState(state, values, trigger, active, active ? value : 0.0f);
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
    if (index < 0 || index >= static_cast<int32>(down.size()))
        return;

    if (down[index])
        released[index] = true;
    down[index] = false;
}

void ButtonState::Clear(int index)
{
    if (index < 0 || index >= static_cast<int32>(down.size()))
        return;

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
    : keys(ToInt(Keys::Count)), mouse(ToInt(MouseButton::Count)), pad(ToInt(PadButton::Count)),
      axis(ToInt(Axis::Count)), axis_values(ToInt(Axis::Count), 0.0f)
{
    if (!SDL_InitSubSystem(SDL_INIT_JOYSTICK))
        LOG_ERROR(input_logger, "Failed to init joystick subsystem : {}", SDL_GetError());

    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD))
        LOG_ERROR(input_logger, "Failed to init gamepad subsystem : {}", SDL_GetError());
    mouse_pos = GetMouse();
}

void Input::Clean()
{
    keys.Update();
    mouse.Update();
    pad.Update();
    axis.Update();

    for (int32 i = ToInt(Axis::ScrollUp); i <= ToInt(Axis::ScrollRight); i++)
    {
        axis.Clear(i);
        axis_values[i] = 0.0f;
    }
}

bool Input::ProcessEvent(const SDL_Event &event)
{
    if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST)
    {
        keys.Reset();
        mouse.Reset();
        pad.Reset();
        axis.Reset();
        axis_values.assign(axis_values.size(), 0.0f);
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
        for (int32 i = ToInt(Axis::LeftStickUp); i <= ToInt(Axis::RightTrigger); i++)
        {
            axis.Clear(i);
            axis_values[i] = 0.0f;
        }
        return true;
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
    {
        mouse.Press(event.button.button);
        mouse_pos = {event.button.x, event.button.y};
        return true;
    }
    if (event.type == SDL_EVENT_MOUSE_BUTTON_UP)
    {
        mouse.Release(event.button.button);
        mouse_pos = {event.button.x, event.button.y};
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
        {
            axis.Press(ToInt(Axis::ScrollUp));
            axis_values[ToInt(Axis::ScrollUp)] = y;
        }
        if (y < 0)
        {
            axis.Press(ToInt(Axis::ScrollDown));
            axis_values[ToInt(Axis::ScrollDown)] = -y;
        }
        if (x > 0)
        {
            axis.Press(ToInt(Axis::ScrollRight));
            axis_values[ToInt(Axis::ScrollRight)] = x;
        }
        if (x < 0)
        {
            axis.Press(ToInt(Axis::ScrollLeft));
            axis_values[ToInt(Axis::ScrollLeft)] = -x;
        }
        return true;
    }

    if (event.type == SDL_EVENT_MOUSE_MOTION)
    {
        mouse_pos = {event.motion.x, event.motion.y};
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
            SetAxisPair(axis, axis_values, Axis::LeftStickLeft, Axis::LeftStickRight, value);

        else if (which == SDL_GAMEPAD_AXIS_LEFTY)
            SetAxisPair(axis, axis_values, Axis::LeftStickUp, Axis::LeftStickDown, value);

        else if (which == SDL_GAMEPAD_AXIS_RIGHTX)
            SetAxisPair(axis, axis_values, Axis::RightStickLeft, Axis::RightStickRight, value);

        else if (which == SDL_GAMEPAD_AXIS_RIGHTY)
            SetAxisPair(axis, axis_values, Axis::RightStickUp, Axis::RightStickDown, value);

        else if (which == SDL_GAMEPAD_AXIS_LEFT_TRIGGER)
            SetTrigger(axis, axis_values, Axis::LeftTrigger, value);

        else if (which == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)
            SetTrigger(axis, axis_values, Axis::RightTrigger, value);

        return true;
    }

    return false;
}

void Input::UpdateMouseAxis(hlslpp::float2 player_pos, float dead_zone)
{
    const float dx = mouse_pos.x - player_pos.x;
    const float dy = mouse_pos.y - player_pos.y;
    const float len = std::sqrt(dx * dx + dy * dy);

    const float nx = (len > 0.0f) ? (dx / len) : 0.0f;
    const float ny = (len > 0.0f) ? (dy / len) : 0.0f;

    const bool left = dx < -dead_zone;
    const bool right = dx > dead_zone;
    const bool up = dy < -dead_zone;
    const bool down = dy > dead_zone;

    // without click
    SetAxisState(axis, axis_values, Axis::MouseLeft, left, left ? -nx : 0.0f);
    SetAxisState(axis, axis_values, Axis::MouseRight, right, right ? nx : 0.0f);
    SetAxisState(axis, axis_values, Axis::MouseUp, up, up ? -ny : 0.0f);
    SetAxisState(axis, axis_values, Axis::MouseDown, down, down ? ny : 0.0f);

    // with click
    const bool clicking = mouse.Test(ToInt(MouseButton::Left), Query::Held);
    SetAxisState(axis, axis_values, Axis::MouseClickLeft, clicking && left, (clicking && left) ? -nx : 0.0f);
    SetAxisState(axis, axis_values, Axis::MouseClickRight, clicking && right, (clicking && right) ? nx : 0.0f);
    SetAxisState(axis, axis_values, Axis::MouseClickUp, clicking && up, (clicking && up) ? -ny : 0.0f);
    SetAxisState(axis, axis_values, Axis::MouseClickDown, clicking && down, (clicking && down) ? ny : 0.0f);
}

void Input::SetAction()
{
    actions.clear();

    Bindings pause;
    pause.keys = {Keys::Escape};
    pause.pad_buttons = {PadButton::Start};
    actions["pause"] = pause;

    Bindings move_left;
    move_left.keys = {Keys::A, Keys::Left};
    move_left.pad_buttons = {PadButton::DPadLeft};
    move_left.axis = {Axis::LeftStickLeft, Axis::MouseClickLeft};
    actions["move_left"] = move_left;

    Bindings move_right;
    move_right.keys = {Keys::D, Keys::Right};
    move_right.pad_buttons = {PadButton::DPadRight};
    move_right.axis = {Axis::LeftStickRight, Axis::MouseClickRight};
    actions["move_right"] = move_right;

    Bindings move_up;
    move_up.keys = {Keys::W, Keys::Up};
    move_up.pad_buttons = {PadButton::DPadUp};
    move_up.axis = {Axis::LeftStickUp, Axis::MouseClickUp};
    actions["move_up"] = move_up;

    Bindings move_down;
    move_down.keys = {Keys::S, Keys::Down};
    move_down.pad_buttons = {PadButton::DPadDown};
    move_down.axis = {Axis::LeftStickDown,Axis::MouseClickDown};
    actions["move_down"] = move_down;

    // exemple how to use move_left :
    // hlslpp::float2 dir = {0.0f, 0.0f};
    //
    //  if (input.GetAction("mouse_move_left"))
    //      dir.x -= 1.0f;

    // exemple with vectors
    //      hlslpp::float2 move_dir = input.GetAxisVector(
    //      Axis::MouseClickLeft,
    //      Axis::MouseClickRight,
    //      Axis::MouseClickUp,
    //      Axis::MouseClickDown
    //  );
    //
    //      player.position.x += move_dir.x * player.speed;
    //      player.position.y += move_dir.y * player.speed;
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

bool Input::GetAxis(Axis a) const
{
    return axis.Test(ToInt(a), Query::Held);
}

bool Input::GetAxisPressed(Axis a) const
{
    return axis.Test(ToInt(a), Query::Pressed);
}

bool Input::GetAxisReleased(Axis a) const
{
    return axis.Test(ToInt(a), Query::Released);
}

float Input::GetAxisValue(Axis a) const
{
    const int32 index = ToInt(a);
    if (index < 0 || index >= static_cast<int32>(axis_values.size()))
    {
        LOG_WARNING(input_logger, "Invalid axis name");
        return 0.0f;
    }
    return axis_values[index];
}

hlslpp::float2 Input::GetAxisVector(Axis left, Axis right, Axis up, Axis down, bool normalize) const
{
    float x = GetAxisValue(right) - GetAxisValue(left);
    float y = GetAxisValue(down) - GetAxisValue(up);

    if (normalize)
    {
        const float len = std::sqrt(x * x + y * y);
        if (len > 1.0f)
        {
            x /= len;
            y /= len;
        }
    }

    return {x, y};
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
