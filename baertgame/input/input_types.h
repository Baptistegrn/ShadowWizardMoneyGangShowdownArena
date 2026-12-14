#pragma once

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