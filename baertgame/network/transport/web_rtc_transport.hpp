#pragma once
#include "i_transport.hpp"

namespace baert
{
    class WebRtcTransport : public ITransport
    {
    public:
        explicit WebRtcTransport(string stun_server, uint16 port = 0);
        ~WebRtcTransport() override;

        uintsize MaxPayload() const override;
        void Send(Address to, span<const uint8> data) override;
        bool Receive(Packet &out) override;
    private:
        struct State;
        shared_ptr<State> state;
    };
} // baert
