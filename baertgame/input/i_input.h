#pragma once

#include "i_keyboard.h"
#include "i_mouse.h"
#include "i_pad.h"

#include <string>
#include <vector>
#include <boost/unordered_map.hpp>

namespace baert
{

struct ActionBinding
{
    std::vector<SDL_Scancode> keys;
    std::vector<uint8> mouseButtons;
    std::vector<SDL_GamepadButton> padButtons;
};

class Input : public IKeyboard, public IMouse, public IPad
{
  public:
    static bool ProcessEvent(const SDL_Event &event);
    static bool GetAction(const std::string &name);
    static bool GetActionPressed(const std::string &name);
    static bool GetActionReleased(const std::string &name);
    static float GetValue(const std::string &name);

  private:
    // todo: set hashmap for value name
    boost::unordered_map<std::string, ActionBinding> actions;
};

} // namespace baert