#include "client_session.hpp"

#include "baertgame/dev/engine_loggers.hpp"
#include "baertgame/network/serialization/serialize.hpp"

namespace baert
{
ClientSession::ClientSession(ITransport &transport, Address server, World &world, const ReplicationRegistry &registry)
    : transport(transport), server(server), connection(transport, server), world(world), registry(registry)
{
}

//todo : take a float2
void ClientSession::Tick(double now, float move_x, float move_y)
{
    auto packet = Packet();
    while (transport.Receive(packet))
    {
        if (packet.from != server)
            continue;

        auto messages = vector<vector<uint8>>();
        connection.HandlePacket(packet.data, now, messages);
        for (const auto &message : messages)
            OnMessage(message);
    }

    if (!join_queued)
    {
        auto empty = span<const uint8>();
        join_queued = connection.Send(Frame(Channel::Join, empty), Delivery::Reliable);
    }

    if (!sent_input || now - previous_input_time >= kInputInterval)
    {
        auto writer = Writer();
        Serialize(writer, move_x);
        Serialize(writer, move_y);
        if (connection.Send(Frame(Channel::Move, writer.buf), Delivery::Unreliable))
        {
            previous_input_time = now;
            sent_input = true;
        }
    }

    connection.Update(now);
}

void ClientSession::OnMessage(span<const uint8> message)
{
    if (message.empty())
        return;

    auto body = span(message.data() + 1, message.size() - 1);
    switch (Channel(message[0]))
    {
    case Channel::Snapshot:
    {
        auto reader = Reader{.data = body};
        world.ApplySnapshot(reader, registry);
        if (!reader.ok || reader.position != reader.data.size())
            QUILL_LOG_WARNING(network_logger, "Received an invalid world snapshot");
        break;
    }
    default:
        break;
    }
}

vector<uint8> ClientSession::Frame(Channel channel, span<const uint8> payload)
{
    auto out = vector<uint8>();
    out.reserve(payload.size() + 1);
    out.push_back(uint8(channel));
    out.insert(out.end(), payload.begin(), payload.end());
    return out;
}
} // namespace baert