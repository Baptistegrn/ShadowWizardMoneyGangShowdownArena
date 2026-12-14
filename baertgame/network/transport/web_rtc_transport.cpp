#include "web_rtc_transport.hpp"

#include <hlsl++.h>

namespace baert
{
    size_t WebRtcTransport::MaxPayload() const
    {
        return 45;
    }
} // baert