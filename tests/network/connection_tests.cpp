#include "baertgame/network/transport/fake_transport.hpp"
#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"

#include <baertgame/network/application/connection.hpp>

using namespace baert;

namespace
{
vector<uint8> MakeData(size_t size, int seed = 0)
{
    auto b = vector<uint8>(size);
    for (size_t i = 0; i < size; ++i)
        b[i] = uint8(i * 31 + seed);
    return b;
}

struct UselessTransport : public ITransport
{
    uintsize MaxPayload() const override
    {
        return 1;
    }

    void Send(Address to, span<const uint8> data) override
    {
    }

    bool Receive(Packet &out) override
    {
        return true;
    }
};

// two peers with one fake network
struct Harness
{
    FakeNetwork network;
    Address address_a;
    Address address_b;
    FakeTransport transport_a;
    FakeTransport transport_b;
    Connection a;
    Connection b;
    vector<vector<uint8>> at_a;
    vector<vector<uint8>> at_b;
    double now = 0;

    Harness(Address first, Address second)
        : address_a(first), address_b(second),
          transport_a(network, address_a, 100), // small max payloads to test chunking better
          transport_b(network, address_b, 100), a(transport_a, address_b), b(transport_b, address_a)
    {
    }

    void Pump(FakeTransport &transport, Connection &connection, vector<vector<uint8>> &out)
    {
        auto packet = Packet();
        while (transport.Receive(packet))
        {
            connection.HandlePacket(packet.data, now, out);
        }
    }

    void Run(int ticks)
    {
        for (int i = 0; i < ticks; i++)
        {
            a.Update(now);
            b.Update(now);

            network.now += 10ms;
            now += 0.01;

            Pump(transport_a, a, at_a);
            Pump(transport_b, b, at_b);
        }
    }
};

Harness MakeHarness()
{
    return Harness{Address::Create(127, 0, 0, 1, 47001), Address::Create(127, 0, 0, 1, 47002)};
}
} // namespace

TEST_CASE("Constructor throws with a useless transport layer", "[network][application][connection]")
{
    auto transport = UselessTransport();
    REQUIRE_THROWS_AS(Connection(transport, Address::Create(127, 0, 0, 1, 47001)), std::runtime_error);
}

TEST_CASE("Large messages are split and reassembled", "[network][application][connection]")
{
    auto h = MakeHarness();
    auto size = GENERATE_COPY(0, 1, 95, 96, 1000);
    auto delivery = GENERATE(Delivery::Unreliable, Delivery::Reliable);

    REQUIRE(h.a.Send(MakeData(size), delivery));
    h.Run(5);

    REQUIRE(h.at_b.size() == 1);
    CHECK(h.at_b[0] == MakeData(size));
}

TEST_CASE("Too large messages are rejected", "[network][application][connection]")
{
    auto h = MakeHarness();
    CHECK_FALSE(h.a.Send(MakeData(95 * 96 * 97), Delivery::Reliable));
}

TEST_CASE("Reliable messages survive loss and jitter, arrive in order, and one time",
          "[network][application][connection]")
{
    auto h = MakeHarness();
    h.network.loss = 0.3;
    h.network.latency = 50ms;
    h.network.jitter = 80ms;

    for (int i = 0; i < 600; i++)
        REQUIRE(h.a.Send(MakeData(250, i), Delivery::Reliable));

    h.Run(3000);

    REQUIRE(h.at_b.size() == 600);

    for (int i = 0; i < 600; i++)
        CHECK(h.at_b[i] == MakeData(250, i));
}

TEST_CASE("Lost unreliable messages are not resent", "[network][application][connection]")
{
    auto h = MakeHarness();
    h.network.loss = 1.0;
    h.a.Send(MakeData(300), Delivery::Unreliable);
    h.network.loss = 0.0;
    h.Run(200);

    CHECK(h.at_b.empty());
}

TEST_CASE("Lost reliable messages are resent", "[network][application][connection]")
{
    auto h = MakeHarness();
    h.a.Send(MakeData(300), Delivery::Reliable);
    h.network.loss = 1.0;
    h.Run(5);
    CHECK(h.at_b.empty());

    h.network.loss = 0.0;
    h.Run(30);
    REQUIRE(h.at_b.size() == 1);
}