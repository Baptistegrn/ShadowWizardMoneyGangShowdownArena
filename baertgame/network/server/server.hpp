#pragma once
#include "channel.hpp"
#include "baertgame/gameplay/core/world.hpp"
#include "baertgame/network/transport/address.hpp"
#include "baertgame/network/application/connection.hpp"
#include "peer.hpp"
#include "server_router.hpp"

namespace baert
{
class Server
{
    static constexpr auto kMaxPacketsPerTick = 256;
    static constexpr uintsize kMaxPeers = 16;
    static constexpr double kSnapshotInterval = 0.05;

    ITransport& transport;
    ServerRouter& router;
    World& world;
    boost::unordered_flat_map<Address, Peer, AddressHash> peers;
    double previous_tick_time = 0.0;
    double accumulated_time = 0.0;
    double previous_snapshot_time = 0.0;
    uint32 next_spawn_slot = 0;
    bool ticked = false;
  public:
    Server(ITransport& transport, ServerRouter& router, World& world);
    void Tick(double now);
    bool Send(Address to, Channel channel, span<const uint8> payload, Delivery delivery);
    void Broadcast(Channel channel, span<const uint8> payload, Delivery delivery);

    template <typename Fn>
    void ForEachPeer(Fn&& fn);
private:
    void OnMessage(Peer& peer, span<const uint8> message);
    static vector<uint8> Frame(Channel channel, span<const uint8> payload);
};

template <typename Fn> void Server::ForEachPeer(Fn &&fn)
{
    for (auto& [addr, peer] : peers)
        fn(peer);
}
} // namespace baert
