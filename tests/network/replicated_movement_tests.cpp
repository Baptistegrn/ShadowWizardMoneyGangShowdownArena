#include "catch2/catch_test_macros.hpp"

#include "baertgame/gameplay/components/transform.hpp"
#include "baertgame/gameplay/core/world.hpp"
#include "baertgame/network/client/client_session.hpp"
#include "baertgame/network/server/server.hpp"
#include "baertgame/network/transport/fake_transport.hpp"

#include <cmath>

using namespace baert;

TEST_CASE("Client movement is server-authoritative and replicated", "[network][replication]")
{
    auto network = FakeNetwork();
    const auto serverAddress = Address::Create(127, 0, 0, 1, 7000);
    const auto clientAddress = Address::Create(127, 0, 0, 1, 7001);
    auto serverTransport = FakeTransport(network, serverAddress);
    auto clientTransport = FakeTransport(network, clientAddress);
    auto authoritativeWorld = World(1);
    auto proxyWorld = World(2);
    auto registry = ReplicationRegistry();
    registry.Register<Transform>();
    auto router = ServerRouter();
    auto server = Server(serverTransport, router, authoritativeWorld);
    auto client = ClientSession(clientTransport, serverAddress, proxyWorld, registry);
    auto now = 0.0;

    auto tick = [&](float moveX, float moveY) {
        network.now += std::chrono::milliseconds(50);
        now += 0.05;
        client.Tick(now, moveX, moveY);
        server.Tick(now);
    };

    for (int i = 0; i < 8; ++i)
        tick(1.0f, 0.0f);

    Entity *authority = nullptr;
    authoritativeWorld.ForEachEntity([&](Entity &entity) { authority = &entity; });
    REQUIRE(authority != nullptr);
    auto *authorityTransform = authority->Get<Transform>();
    REQUIRE(authorityTransform != nullptr);
    const auto movedX = authorityTransform->position.x;
    CHECK(movedX > 80.0f);

    for (int i = 0; i < 8; ++i)
        tick(0.0f, 0.0f);
    const auto stoppedX = authorityTransform->position.x;
    CHECK(stoppedX >= movedX);

    for (int i = 0; i < 4; ++i)
        tick(std::numeric_limits<float>::quiet_NaN(), 0.0f);
    CHECK(authorityTransform->position.x == stoppedX);

    client.Tick(now + 0.001, 0.0f, 0.0f);
    Entity *proxy = nullptr;
    proxyWorld.ForEachEntity([&](Entity &entity) { proxy = &entity; });
    REQUIRE(proxy != nullptr);
    REQUIRE(proxy->role == NetRole::Proxy);
    auto *proxyTransform = proxy->Get<Transform>();
    REQUIRE(proxyTransform != nullptr);
    CHECK(proxyTransform->position.x == authorityTransform->position.x);
    CHECK(proxyTransform->position.y == authorityTransform->position.y);
}