#pragma once

#include "baertgame/gameplay/core/world.hpp"
#include "baertgame/network/application/connection.hpp"
#include "baertgame/network/server/channel.hpp"

namespace baert
{
class ClientSession
{
    static constexpr double kInputInterval = 0.05;

    ITransport &transport;
    Address server;
    Connection connection;
    World &world;
    const ReplicationRegistry &registry;
    double previous_input_time = 0.0;
    bool join_queued = false;
    bool sent_input = false;

  public:
    ClientSession(ITransport &transport, Address server, World &world, const ReplicationRegistry &registry);

    void Tick(double now, float move_x, float move_y);

  private:
    void OnMessage(span<const uint8> message);
    static vector<uint8> Frame(Channel channel, span<const uint8> payload);
};
} // namespace baert