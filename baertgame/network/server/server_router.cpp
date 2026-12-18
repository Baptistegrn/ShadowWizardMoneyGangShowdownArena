#include "server_router.hpp"

#include "baertgame/dev/engine_loggers.hpp"

namespace baert
{
void ServerRouter::Dispatch(uint32 sender, span<const uint8> body)
{
    auto reader = Reader(body);
    auto type = uint32(0);
    Serialize(reader, type);
    if (!reader.ok)
    {
        QUILL_LOG_WARNING(network_logger, "Received a malformed RPC header from network id {}", sender);
        return;
    }

    auto it = handlers.find(type);
    if (it == handlers.end())
    {
        LOG_WARNING(network_logger, "Unknown RPC type {} from network id {}", type, sender);
        return;
    }
    it->second(sender, reader);
}
} // baert