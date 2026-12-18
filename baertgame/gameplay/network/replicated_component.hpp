#pragma once
#include "i_replicated_component.hpp"

namespace baert
{
template <typename Derived> struct Replicated : IReplicatedComponent
{
    uint32 NetTypeId() const override;
    void WriteState(Writer &writer) const override;
    void ReadState(Reader &reader) override;
};
template <typename Derived> uint32 Replicated<Derived>::NetTypeId() const
{
    return Derived::kNetTypeId;
}
template <typename Derived> void Replicated<Derived>::WriteState(Writer &writer) const
{
    auto copy = static_cast<const Derived &>(*this);
    copy.Fields(writer);
}
template <typename Derived> void Replicated<Derived>::ReadState(Reader &reader)
{
    static_cast<Derived *>(this)->Fields(reader);
}
} // namespace baert