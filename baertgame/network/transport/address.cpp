#include "address.hpp"

#include "fmt/format.h"

namespace baert
{
string Address::ToUrl() const
{
    return fmt::format("{}.{}.{}.{}:{}",
        ip >> 24,
        (ip >> 16) & 255,
        (ip >> 8) & 255,
        ip & 255,
        port);
}
Address Address::Create(uint8 ip1, uint8 ip2, uint8 ip3, uint8 ip4, uint16 port)
{
    return Address((ip1 << 24) | (ip2 << 16) | (ip3 << 8) | ip4, port);
}
string Address::ToWebsocketUrl() const
{
    return fmt::format("ws://{}", ToUrl());
}
uintsize Address::hash() const noexcept
{
    auto packed = uintsize(ip << 16) | port;
    return std::hash<uintsize>{}(packed);
}
uintsize AddressHash::operator()(Address address) const noexcept
{
    return address.hash();
}
} // namespace baert