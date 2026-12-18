#pragma once
#include "baertgame/common.hpp"
#include "baertgame/network/serialization/reader.hpp"
#include "baertgame/network/serialization/serialize.hpp"
#include "baertgame/dev/engine_loggers.hpp"

namespace baert
{
class ServerRouter
{
public:
    using Handler = function<void(uint32 sender, Reader& reader)>;
private:
    boost::unordered_flat_map<uint32, Handler> handlers;
public:
    /// register a function to be called when we see a message of that type
    template <typename T, typename Fn>
    void On(Fn&& fn);
    void Dispatch(uint32 sender, span<const uint8> body);
};
template <typename T, typename Fn> void ServerRouter::On(Fn &&fn)
{
    constexpr auto id = T::kNetTypeId;
    if (handlers.contains(id))
    {
        LOG_ERROR(network_logger, "Net type ID collision with {}, message will be ignored", id);
        return;
    }
    handlers[id] = [fn = forward<Fn>(fn)](uint32 sender, Reader &reader) {
        auto msg = T{};
        msg.Fields(reader);
        if (!reader.ok || reader.position != reader.data.size())
        {
            QUILL_LOG_WARNING(network_logger, "Malformed RPC payload for network type {}", id);
            return;
        }
        fn(sender, msg);
    };
}

} // namespace baert
