#pragma once
#include "i_transport.hpp"

#include <boost/asio.hpp>

namespace baert
{
using boost::asio::ip::udp;

class AsioUdpTransport : public ITransport
{
    udp::socket socket;

  public:
    AsioUdpTransport(boost::asio::io_context &io, uint16_t port = 0);

    uintsize MaxPayload() const override;
    void Send(Address to, span<const uint8> data) override;
    bool Receive(Packet &out) override;
};
} // namespace baert
