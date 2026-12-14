#pragma once
#include "i_transport.hpp"

namespace baert
{
    class WebRtcTransport : public ITransport
    {
    public:
        size_t MaxPayload() const override;
        int x;
    private:
        int y;
        void caca();
    };
} // baert
