#pragma once
#include "baertgame/common.hpp"

#include <vector>
#include <hlsl++/vector_float_type.h>

namespace baert
{
struct PlayerInput
{
    uint32 tick = 0;
    uint32 player_id = 0;
    float2 move;
    uint32 buttons;
};
struct TickInput
{
    vector<PlayerInput> player_inputs;
};
} // namespace baert