#pragma once

#include "button_state.hpp"
#include "input_types.hpp"

#include <SDL3/SDL_events.h>

#include <boost/unordered/unordered_flat_map.hpp>
#include <hlsl++/vector_float_type.h>
#include <string>
#include <vector>

#define DEFAULT_DEAD_ZONE 0.1f
#define DEFAULT_MOUSE_DEAD_ZONE 1.0f

namespace baert
{

struct Bindings
{
    std::vector<Keys> keys;
    std::vector<MouseButton> mouse_buttons;
    std::vector<PadButton> pad_buttons;
    std::vector<Axis> axis;
};

class Input
{
  public:
    Input();
    // before pollevent to clean state
    void Clean();
    // call it only if : not ui used because mouse can be for movement and ui and only if mouse or others are released.
    bool ProcessEvent(const SDL_Event &event);

    // for axis mouses events
    void UpdateMouseAxis(hlslpp::float2 player_pos, float dead_zone = DEFAULT_MOUSE_DEAD_ZONE);

    // default action (hardcoded)
    // todo : make a system for set our actions
    void SetAction();

    [[nodiscard]] bool GetAction(const std::string &name) const;
    [[nodiscard]] bool GetActionPressed(const std::string &name) const;
    [[nodiscard]] bool GetActionReleased(const std::string &name) const;

    [[nodiscard]] bool GetAxis(Axis a) const;
    [[nodiscard]] bool GetAxisPressed(Axis a) const;
    [[nodiscard]] bool GetAxisReleased(Axis a) const;
    [[nodiscard]] float GetAxisValue(Axis a) const;
    [[nodiscard]] hlslpp::float2 GetAxisVector(Axis left, Axis right, Axis up, Axis down, bool normalize = true) const;

    void ShowMouse();
    void HideMouse();
    void SetMouse(hlslpp::float2 pos);
    [[nodiscard]] hlslpp::float2 GetMouse() const;

  private:
    [[nodiscard]] bool Check(const std::string &name, Query query) const;

    boost::unordered_flat_map<std::string, Bindings> actions;

    ButtonState keys;
    ButtonState mouse;
    ButtonState pad;
    ButtonState axis;

    std::vector<float> axis_values;
    hlslpp::float2 mouse_pos = {0.0f, 0.0f};
};

} // namespace baert