#include "asio_udp_transport.hpp"
#include "baertgame/dev/engine_loggers.hpp"

namespace baert
{
AsioUdpTransport::AsioUdpTransport(boost::asio::io_context &io, uint16_t port)
    : socket(io, udp::endpoint(udp::v4(), port))
{
    socket.non_blocking(true);
}

uintsize AsioUdpTransport::MaxPayload() const
{
    return 1400; // a bit below ethernet MTU
}

void AsioUdpTransport::Send(Address to, span<const uint8> data)
{
    if (data.size() > MaxPayload())
    {
        LOG_ERROR(network_logger, "Payload size exceeds maximum allowed");
        return;
    }

    auto endpoint = udp::endpoint(boost::asio::ip::address_v4(to.ip), to.port);
    auto ec = boost::system::error_code();
    socket.send_to(boost::asio::buffer(data.data(), data.size()), endpoint, 0, ec);
}

bool AsioUdpTransport::Receive(Packet &out)
{
    auto from = udp::endpoint();
    auto ec = boost::system::error_code();
    out.data.resize(MaxPayload() + 1); // sentinel byte to detect oversized packets

    auto n = socket.receive_from(boost::asio::buffer(out.data), from, 0, ec);
    if (ec)
    {
        if (ec != boost::asio::error::would_block) // avoid error spam
            LOG_ERROR(network_logger, "Failed to receive data from UDP socket, error: {}", ec.message());
        return false;
    }
    if (n > MaxPayload())
    {
        LOG_ERROR(network_logger, "Received packet size exceeds maximum allowed");
        return false;
    }

    out.data.resize(n);
    out.from = {.ip = from.address().to_v4().to_uint(), .port = from.port()};

    return true;
}
} // namespace baert