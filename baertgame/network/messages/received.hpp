#pragma once
#include "messages.hpp"
#include "baertgame/network/transport/address.hpp"

namespace baert
{
struct Received
{
    Address from;
    AnyMessage message;
};
} // namespace baert