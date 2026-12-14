#include "baertgame/network/transport/asio_udp_transport.hpp"
#include "catch2/catch_test_macros.hpp"
#include "tests/globals.hpp"

#include <baertgame/network/transport/address.hpp>
#include <chrono>

using namespace baert;
using namespace std::chrono_literals;

constexpr uint32 kLoopBack = 0x7F000001; // 127.0.0.1

static bool ReceiveWithTimeout(AsioUdpTransport& transport, Packet& out, chrono::milliseconds timeout = 100ms)
{
    auto deadline = chrono::steady_clock::now() + timeout;
    while (chrono::steady_clock::now() < deadline)
    {
        if (transport.Receive(out))
            return true;
        this_thread::sleep_for(1ms);
    }
    return false;
}

TEST_CASE("Receive returns false when nothing is pending", "[network][transport][udp]")
{
    auto& io = TestContext();
    auto transport = AsioUdpTransport(io);
    auto packet = Packet();
    REQUIRE_FALSE(transport.Receive(packet));
}

TEST_CASE("Max size packet round-trips between two transports over loopback", "[network][transport][udp]")
{
    auto& io = TestContext();
    auto sender = AsioUdpTransport(io, 47003);
    auto receiver = AsioUdpTransport(io, 47004);

    auto payload = vector<uint8>(sender.MaxPayload(), 67);
    sender.Send(Address{.ip = kLoopBack, .port = 47004}, payload);

    auto packet = Packet();
    REQUIRE(ReceiveWithTimeout(receiver, packet));
    REQUIRE(packet.data == payload);
    REQUIRE(packet.from.ip == kLoopBack);
    REQUIRE(packet.from.port == 47003);
}

TEST_CASE("Sending a large payload fails", "[network][transport][udp]")
{
    auto& io = TestContext();
    auto sender = AsioUdpTransport(io, 47005);
    auto receiver = AsioUdpTransport(io, 47006);

    auto payload = vector<uint8>(1024 * 1024, 0);
    sender.Send(Address{.ip = kLoopBack, .port = 47006}, payload);

    auto packet = Packet();
    REQUIRE_FALSE(ReceiveWithTimeout(receiver, packet));
}

TEST_CASE("Oversized incoming datagram from the wire is dropped", "[network][transport][udp]")
{
    using udp = boost::asio::ip::udp;
    auto& io = TestContext();

    auto receiver = AsioUdpTransport(io, 47011);

    auto raw = udp::socket(io, udp::endpoint(udp::v4(), 0));
    auto payload = std::vector<uint8>(2000, 67);
    raw.send_to(boost::asio::buffer(payload),
                udp::endpoint(boost::asio::ip::make_address_v4("127.0.0.1"), 47011));

    auto packet = Packet();
    REQUIRE_FALSE(ReceiveWithTimeout(receiver, packet));
}