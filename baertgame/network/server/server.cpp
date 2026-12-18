#include "server.hpp"
#include "baertgame/dev/engine_loggers.hpp"

namespace baert
{
void Server::Tick(double now)
{
    auto packet = Packet();
    for (int i = 0; i < kMaxPacketsPerTick && transport.Receive(packet); i++)
    {
        auto it = peers.find(packet.from);
        if (it != peers.end())
            continue;
    }
}
bool Server::Send(Address to, Channel channel, span<const uint8> payload, Delivery delivery)
{
    auto it = peers.find(to);
    return it != peers.end() && it->second.connection->Send(Frame(channel, payload), delivery);
}
void Server::Broadcast(Channel channel, span<const uint8> payload, Delivery delivery)
{
    auto framed = Frame(channel, payload);
    for (auto& [addr, peer] : peers)
        peer.connection->Send(framed, delivery);
}
void Server::OnMessage(Peer &peer, span<const uint8> message)
{
    if (message.empty())
    {
        // todo find why it collides with LOG_WARNING from syslog.h
        QUILL_LOG_WARNING(network_logger, "Received empty message from player ID {}", peer.player_id);
        return;
    }

    auto body = span(message.data() + 1, message.size() - 1);
    switch (Channel(message[0]))
    {
    case Channel::Rpc:
        router.Dispatch(peer.player_id, body);
        break;
    default:
        break;
    }
}
vector<uint8> Server::Frame(Channel channel, span<const uint8> payload)
{
    auto out = vector<uint8>();
    out.reserve(payload.size() + 1);
    out.push_back(uint8(channel));
    out.insert(out.end(), payload.begin(), payload.end());
    return out;
}
} // namespace baert