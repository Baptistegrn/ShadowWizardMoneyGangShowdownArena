#pragma once
#include "baertgame/common.hpp"

#include <string_view>

namespace baert
{
constexpr uint32 Fnv1a(string_view str)
{
    auto h = uint32(2166136261);
    for (auto c : str)
    {
        h ^= uint8(c);
        h *= 16777619;
    }
    return h;
}
}