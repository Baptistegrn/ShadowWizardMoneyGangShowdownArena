#pragma once

#include "input_types.h"
#include <array>

namespace baert
{
class IPad
{
  public:
    static constexpr uint32 PAD_INDEX = 0;

    virtual ~IPad();

    void UpdatePad();
    bool OnPadEvent(const SDL_Event &event);

    bool IsPadConnected() const;

    bool IsPadButtonDown(SDL_GamepadButton button) const;
    bool IsPadButtonPressed(SDL_GamepadButton button) const;
    bool IsPadButtonReleased(SDL_GamepadButton button) const;

    float GetPadAxis(SDL_GamepadAxis axis) const;
    hlslpp::float2 GetLeftStick() const;
    hlslpp::float2 GetRightStick() const;

  private:
    void OpenPad();
    void ClosePad();

    SDL_Gamepad *pad = nullptr;
    SDL_JoystickID id = 0;
    std::array<KeyState, SDL_GAMEPAD_BUTTON_COUNT> keys{};
    std::array<float, SDL_GAMEPAD_AXIS_COUNT> axis{};
};
} // namespace baert