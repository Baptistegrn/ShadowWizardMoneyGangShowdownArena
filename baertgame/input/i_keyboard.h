#pragma once

#include "input_types.h"
#include <array>

namespace baert
{
class IKeyboard
{
  public:
    virtual ~IKeyboard() = default;

    void UpdateKeyboard();
    bool OnKeyboardEvent(const SDL_Event &event);

    bool IsKeyDown(SDL_Scancode scancode) const;
    bool IsKeyPressed(SDL_Scancode scancode) const;
    bool IsKeyReleased(SDL_Scancode scancode) const;

  private:
    std::array<KeyState, SDL_SCANCODE_COUNT> keys{};
};
} // namespace baert