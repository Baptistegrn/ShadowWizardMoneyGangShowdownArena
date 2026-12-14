#pragma once

#include "input_types.h"
#include <array>
#include <hlsl++.h>

namespace baert
{
class IMouse
{
  public:
    virtual ~IMouse() = default;

    void UpdateMouse();
    bool OnMouseEvent(const SDL_Event &event);

    bool IsMouseButtonDown(uint8 button) const;
    bool IsMouseButtonPressed(uint8 button) const;
    bool IsMouseButtonReleased(uint8 button) const;

    hlslpp::float2 GetMousePosition() const;
    hlslpp::float2 GetMouseDelta() const;
    hlslpp::float2 GetMouseWheel() const;

  private:
    std::array<KeyState, 8> keys{};
    hlslpp::float2 pos{0.0f, 0.0f};
    hlslpp::float2 scroll{0.0f, 0.0f};
};
} // namespace baert