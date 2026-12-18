#pragma once
#include "baertgame/network/application/connection.hpp"
#include "baertgame/network/transport/address.hpp"

#include <memory>

namespace baert
{

struct Peer
{
    Address addr;
    unique_ptr<Connection> connection;
    double last_heard = 0.0;
    uint32 player_id = 0;
};

} // namespace baert

