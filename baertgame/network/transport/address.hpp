#pragma once
#include "baertgame/common.hpp"

#include <cstdint>
#include <compare>

namespace baert
{
using namespace std;
struct Address
{
    uint32 ip;
    uint16 port;

    string ToUrl() const;
    string ToWebsocketUrl() const;

    /// generate !=, ==, <, etc... automatically
    auto operator<=>(const Address &) const = default;
    uintsize hash() const noexcept;
};

struct AddressHash {
    uintsize operator()(Address address) const noexcept;
};
}