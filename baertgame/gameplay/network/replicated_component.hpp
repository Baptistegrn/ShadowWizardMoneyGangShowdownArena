#pragma once
#include "i_replicated_component.hpp"

namespace baert
{
template <typename Derived> struct Replicated : IReplicatedComponent
{
    uint16 NetTypeId() const override;
    void WriteState(Writer &writer) override;
    void ReadState(Reader &reader) override;
};
template <typename Derived> uint16 Replicated<Derived>::NetTypeId() const
{
    return Derived::kNetTypeId;
}
template <typename Derived> void Replicated<Derived>::WriteState(Writer &writer)
{
    static_cast<Derived *>(this)->Fields(writer);
}
template <typename Derived> void Replicated<Derived>::ReadState(Reader &reader)
{
    static_cast<Derived *>(this)->Fields(reader);
}
} // namespace baert