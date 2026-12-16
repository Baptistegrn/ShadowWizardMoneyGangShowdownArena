#pragma once
#include "baertgame/common.hpp"
#include "baertgame/network/serialization/reader.hpp"
#include "baertgame/network/serialization/serialize.hpp"

namespace baert
{
class ServerRouter
{
public:
    using Handler = function<void(uint32 sender, Reader& reader)>;
private:
    boost::unordered_flat_map<uint16, Handler> handlers;
public:
    /// register a function to be called when we see a message of that type
    template <typename T, typename Fn>
    void On(Fn&& fn);
    void Dispatch(uint32 sender, span<const uint8> body);
};
template <typename T, typename Fn> void ServerRouter::On(Fn &&fn)
{
    handlers[T::kType] = [fn](uint32 sender, Reader &reader) {
        auto msg = T{};
        Serialize(reader, msg);
        fn(sender, msg);
    };
}

} // namespace baert
