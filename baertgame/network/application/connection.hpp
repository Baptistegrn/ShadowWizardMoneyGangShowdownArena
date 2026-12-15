#pragma once
#include "delivery.hpp"
#include "baertgame/network/transport/i_transport.hpp"

#include <deque>

namespace baert
{
struct Fragment
{
    vector<uint8> packet;
    double last_sent = -1000.0;
    bool acked = false;
};

struct Outgoing
{
    vector<Fragment> fragments;
};

struct Incoming
{
    vector<vector<uint8>> fragments;
    vector<bool> have;
    uintsize received = 0;
    double started = 0;

    vector<uint8> Join() const;
};

/// Symbolizes one per peer, handles splitting, reassembling, acking, resending.
/// Format is:
///     - uint8 kind
///     - uint16 message id (among all those in flight)
///     - uint8 fragment index
///     - uint8 fragment count
///     - payload
///
///
/// # Example
/// 1) We call Send on peer A with a 3000 bytes reliable message
/// If we have a max payload of 1200, after the 5 bytes of header, 1195 bytes are left for data
/// So a 3000 byte message would be stored as these 3 outgoing fragments:
/// - {Reliable, id=67, 0 of 3}{bytes 0..1194}
/// - {Reliable, id=67, 1 of 3}{bytes 1195..2389}
/// - {Reliable, id=67, 2 of 3}{bytes 2390..2999}
/// Nothing is immediately sent.
///
/// 2) When Update is called in A, as none have been sent before, all three are sent by the transport and last_sent
/// becomes 0 3) Fragment 1 is lost in the network due to it being used by someone else to play Shadow Wizard Money Gang
/// Showdown Arena 4) B receives 0 and 2 and sends an ack acknowleding it, it now has have = {true, false, true} and
/// received = 2 so nothing is delivered yet 5) A receives the acks, marks both fragments as done, but message 7 is
/// still in outgoing since it didnt ack fragment 1 6) A calls update and resends frag1 as frag 1 was sent more than 0.1
/// seconds ago but still has no ack 7) B receives it and stores it, the three payloads are joined into the original
/// 3000 bytes and appended to out 8) A receives the last ack, acknowledging it
///
/// An unreliable message is less complex as it's split and sent immediately.
/// If a fragment is lost, it holds it for a second, and then update drops them.
class Connection
{
    static constexpr uint8 kKindUnreliable = 0;
    static constexpr uint8 kKindReliable = 1;
    static constexpr uint8 kKindAck = 2;
    static constexpr uintsize kHeaderSize = 5;
    static constexpr uintsize kMaxFragments = 64;
    static constexpr uintsize kWindow =
        256; // limit of reliable messages in play at once, from oldest one that hasnt finished
    static constexpr uintsize kMaxUnreliablePacketsPerTick = 32;
    static constexpr double kResendDelay =
        0.1; // after how much seconds without an ACK should we send a reliable message again

    ITransport &transport;
    Address peer;
    uint16 next_reliable_id = 0;
    uint16 next_unreliable_id = 0;
    uint16 next_delivery_id = 0;
    deque<Outgoing> outgoing; // queue of outgoing messages to send, split in multiple fragments
    boost::unordered_flat_map<uint16, Incoming> reliable;
    boost::unordered_flat_map<uint16, Incoming> unreliable;

  public:
    Connection(ITransport &transport, Address peer);

    bool Send(span<const uint8> data, Delivery delivery);

    void Update(double now);

    void HandlePacket(span<const uint8> packet, double now, vector<vector<uint8>> &out);

  private:
    void OnAck(uint16 id, uint8 index);
};

} // namespace baert
