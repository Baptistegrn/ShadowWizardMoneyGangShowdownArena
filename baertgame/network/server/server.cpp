#include "server.hpp"
#include "baertgame/dev/engine_loggers.hpp"
#include "baertgame/gameplay/components/transform.hpp"
#include "baertgame/network/serialization/serialize.hpp"

#include <cmath>

namespace baert
{
Server::Server(ITransport &transport, ServerRouter &router, World &world)
    : transport(transport), router(router), world(world)
{
}

void Server::Tick(double now)
{
    auto packet = Packet();
    for (int i = 0; i < kMaxPacketsPerTick && transport.Receive(packet); i++)
    {
        auto it = peers.find(packet.from);
        if (it == peers.end())
        {
            if (peers.size() >= kMaxPeers)
                continue;

            auto peer = Peer();
            peer.addr = packet.from;
            peer.connection = make_unique<Connection>(transport, packet.from);
            it = peers.emplace(packet.from, std::move(peer)).first;
        }

        auto &peer = it->second;
        peer.last_heard = now;
        auto messages = vector<vector<uint8>>();
        peer.connection->HandlePacket(packet.data, now, messages);
        for (const auto &message : messages)
            OnMessage(peer, message);
    }

    for (auto &[address, peer] : peers)
        peer.connection->Update(now);

    if (!ticked)
    {
        ticked = true;
        previous_tick_time = now;
        previous_snapshot_time = now;
        return;
    }

    auto elapsed = clamp(now - previous_tick_time, 0.0, 0.25);
    previous_tick_time = now;
    accumulated_time += elapsed;
    while (accumulated_time >= World::kStep)
    {
        for (auto &[address, peer] : peers)
        {
            if (!peer.entity)
                continue;

            if (auto *transform = peer.entity->Get<Transform>())
            {
                transform->position.x = clamp(transform->position.x + peer.move_x * 180.0f * World::kStep,
                                              0.0f, 776.0f);
                transform->position.y = clamp(transform->position.y + peer.move_y * 180.0f * World::kStep,
                                              0.0f, 576.0f);
            }
        }
        accumulated_time -= World::kStep;
    }

    if (now - previous_snapshot_time >= kSnapshotInterval)
    {
        auto snapshot = Writer();
        if (world.WriteSnapshot(snapshot))
            Broadcast(Channel::Snapshot, snapshot.buf, Delivery::Unreliable);
        else
            LOG_ERROR(network_logger, "World snapshot exceeded a wire-format limit");
        previous_snapshot_time = now;
    }
}
bool Server::Send(Address to, Channel channel, span<const uint8> payload, Delivery delivery)
{
    auto it = peers.find(to);
    return it != peers.end() && it->second.player_id != 0 &&
           it->second.connection->Send(Frame(channel, payload), delivery);
}
void Server::Broadcast(Channel channel, span<const uint8> payload, Delivery delivery)
{
    auto framed = Frame(channel, payload);
    for (auto& [addr, peer] : peers)
        if (peer.player_id != 0)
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
    case Channel::Join:
        if (!body.empty() || peer.player_id != 0)
            return;
        peer.entity = world.Create();
        peer.player_id = peer.entity->net_id;
        peer.move_x = 0.0f;
        peer.move_y = 0.0f;
        if (auto *transform = peer.entity->Emplace<Transform>())
        {
            const auto slot = next_spawn_slot++ % 8;
            transform->position = {80.0f + float(slot) * 48.0f, 80.0f};
            peer.entity->BeginPlay();
        }
        else
        {
            peer.player_id = 0;
            peer.entity = nullptr;
        }
        break;
    case Channel::Move:
        if (peer.player_id == 0)
            return;
        {
            auto reader = Reader{.data = body};
            auto x = 0.0f;
            auto y = 0.0f;
            Serialize(reader, x);
            Serialize(reader, y);
            if (!reader.ok || reader.position != reader.data.size() || !std::isfinite(x) || !std::isfinite(y))
                return;

            const auto length = std::sqrt(x * x + y * y);
            if (length > 1.0f)
            {
                x /= length;
                y /= length;
            }
            peer.move_x = x;
            peer.move_y = y;
        }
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