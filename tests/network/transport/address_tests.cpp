#include "catch2/catch_test_macros.hpp"
#include <thread>
#include <baertgame/network/transport/address.hpp>

using namespace baert;

TEST_CASE("Addres::Create works", "[network][transport][address]")
{
    auto address = Address::Create(127, 0, 0, 1, 8080);
    REQUIRE(address.ip == 2130706433);
    REQUIRE(address.port == 8080);
}

TEST_CASE("Address::ToUrl works", "[network][transport][address]")
{
    auto address = Address::Create(127, 0, 0, 1, 8080);
    REQUIRE(address.ToUrl() == "127.0.0.1:8080");
    REQUIRE(address.ToWebsocketUrl() == "ws://127.0.0.1:8080");
}