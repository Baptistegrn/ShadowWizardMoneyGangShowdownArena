#pragma once
#include "baertgame/gameplay/core/component.hpp"
#include "baertgame/network/serialization/reader.hpp"
#include "baertgame/network/serialization/writer.hpp"

namespace baert
{

struct IReplicatedComponent : Component
{
    // cant be typeid as it isnt stable accross compilers
    virtual uint32 NetTypeId() const = 0;
    virtual void WriteState(Writer &writer) const = 0;
    virtual void ReadState(Reader &reader) = 0;
};

} // namespace baert
