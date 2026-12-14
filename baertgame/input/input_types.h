#pragma once

#include <cstdint>
#include <SDL3/SDL.h>
#include <hlsl++.h>
#include "../common.hpp"

namespace baert
{
enum class KeyState : uint8
{
    Pressed,
    Held,
    Released
};
} // namespace baert