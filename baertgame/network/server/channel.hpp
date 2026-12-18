#pragma once
#include "baertgame/common.hpp"

namespace baert
{

enum class Channel : uint8
{
    Rpc,
    Spawn,
    Snapshot,
    Join,
    Move,
};

} // namespace baert
