#include "connection.hpp"

#include "baertgame/dev/engine_loggers.hpp"

namespace baert
{
vector<uint8> Incoming::Join() const
{
    auto all = vector<uint8>();
    for (const auto &fragment : fragments)
        all.insert(all.end(), fragment.begin(), fragment.end());
    return all;
}

Connection::Connection(ITransport &transport, Address peer) : transport(transport), peer(peer)
{
    // should never happen but ehh
    if (transport.MaxPayload() <= kHeaderSize + 16)
        throw runtime_error("Transport's max size was too small");
}

bool Connection::Send(span<const uint8> data, Delivery delivery)
{
    auto chunk = transport.MaxPayload() - kHeaderSize;
    auto count = data.empty() ? 1 : (data.size() + chunk - 1) / chunk;
    if (count > kMaxFragments)
    {
        LOG_ERROR(
            network_logger,
            "Tried to send data too big to be split ({} bytes in {} fragments > maximum of {} bytes in {} fragments)",
            data.size(), count, kMaxFragments * transport.MaxPayload(), kMaxFragments);
        return false;
    }

    auto packet_is_reliable = delivery == Delivery::Reliable;
    auto id = packet_is_reliable ? next_reliable_id++ : next_unreliable_id++;

    auto message = Outgoing();
    for (uintsize i = 0; i < count; i++)
    {
        auto begin = i * chunk;
        auto end = min(begin + chunk, data.size());

        // TODO make it a util
        auto packet = vector{uint8(packet_is_reliable ? kKindReliable : kKindUnreliable),
                             uint8(id & 0xFF), // lower 8 bytes of id
                             uint8(id >> 8),   // upper 8 bytes of id
                             uint8(i), uint8(count)};
        packet.insert(packet.end(), data.begin() + begin, data.begin() + end);
        if (packet_is_reliable)
            message.fragments.push_back({std::move(packet)});
        else
            transport.Send(peer, packet);
    }

    if (packet_is_reliable)
        outgoing.push_back(std::move(message));

    return true;
}

void Connection::Update(double now)
{
    auto window = min(outgoing.size(), kWindow);
    auto budget = kMaxUnreliablePacketsPerTick;

    for (uintsize m = 0; m < window; m++)
    {
        for (Fragment &f : outgoing[m].fragments)
        {
            if (!f.acked && now - f.last_sent >= kResendDelay && budget > 0)
            {
                transport.Send(peer, f.packet);
                f.last_sent = now;
                budget--;
            }
        }
    }

    erase_if(unreliable, [&](const auto &e) { return now - e.second.started > 1.0; });
}

void Connection::HandlePacket(span<const uint8> packet, double now, vector<vector<uint8>> &out)
{
    if (packet.size() < kHeaderSize)
    {
        LOG_ERROR(network_logger, "Tried to send a packet too small to even have a header");
        return;
    }

    auto kind = packet[0];
    auto id = uint16(packet[1] | (packet[2] << 8));
    auto index = packet[3];
    auto count = packet[4];

    if (kind == kKindAck)
    {
        OnAck(id, index);
        return;
    }

    if ((kind != kKindReliable && kind != kKindUnreliable) || count == 0 || count > kMaxFragments || index >= count)
    {
        LOG_WARNING(network_logger, "Received a corrupted packet, ignoring");
        return;
    }

    auto packet_is_reliable = kind == kKindReliable;
    if (packet_is_reliable)
    {
        auto ahead = uint16(id - next_delivery_id);
        auto old = ahead >= UINT16_MAX / 2;

        if (!old && ahead >= kWindow) // too far ahead, dont ack since it will be resent
            return;

        // if we have a duplicate we should re acknowledge it
        // since it could mean the peer didnt see our ack
        auto ack = {kKindAck, packet[1], packet[2], index, count};
        transport.Send(peer, ack);

        if (old)
            return;
    }

    auto &pending = packet_is_reliable ? reliable : unreliable;
    if (!packet_is_reliable && pending.size() >= kWindow && !pending.contains(id))
        return;

    auto &incoming = pending[id];
    if (incoming.fragments.empty())
    {
        incoming.fragments.resize(count);
        incoming.have.resize(count);
        incoming.started = now;
    }

    if (incoming.fragments.size() != count)
    {
        LOG_WARNING(network_logger, "Fragment count mismatch for message {}", id);
        return;
    }

    if (incoming.have[index])
        return; // duplicated packet

    incoming.fragments[index].assign(packet.begin() + kHeaderSize, packet.end());
    incoming.have[index] = true;
    incoming.received++;

    if (!packet_is_reliable)
    {
        if (incoming.received == count)
        {
            out.push_back(incoming.Join());
            pending.erase(id);
        }
        return;
    }

    // deliver next in line complete reliable messages
    for (auto it = pending.find(next_delivery_id);
         it != pending.end() && it->second.received == it->second.fragments.size(); it = pending.find(next_delivery_id))
    {
        out.push_back(it->second.Join());
        pending.erase(it);
        next_delivery_id++;
    }
}

void Connection::OnAck(uint16 id, uint8 index)
{
    auto oldest = uint16(next_reliable_id - outgoing.size());
    auto offset = uint16(id - oldest);

    if (offset >= outgoing.size())
        return; // late or duplicate ack

    if (index >= outgoing[offset].fragments.size())
    {
        LOG_WARNING(network_logger, "ack for message {} has bad fragment index {}", id, index);
        return;
    }

    outgoing[offset].fragments[index].acked = true;

    while (!outgoing.empty() && ranges::all_of(outgoing.front().fragments, [](const auto &f) { return f.acked; }))
    {
        outgoing.pop_front();
    }
}
} // namespace baert