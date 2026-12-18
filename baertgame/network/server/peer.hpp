#pragma once
#include "baertgame/network/application/connection.hpp"
#include "baertgame/network/transport/address.hpp"

#include <memory>

namespace baert
{
class Entity;

struct Peer
{
    Address addr{};
    unique_ptr<Connection> connection;
    double last_heard = 0.0;
    uint32 player_id = 0;
    Entity *entity = nullptr;
    float move_x = 0.0f;
    float move_y = 0.0f;
};

} // namespace baert

