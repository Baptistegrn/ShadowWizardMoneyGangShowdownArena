#pragma once
#include "serialization_stream.hpp"
#include "baertgame/utils/reflection/as_tuple.hpp"
#include "baertgame/utils/reflection/is_x.hpp"

namespace baert
{
/// undefined master template for custom serializers
template <class T> struct Serializer;

template <Stream S, class T> void Serialize(S &s, T &v)
{
    // we don't really need a max but sending too much is a bad practice
    // so we enforce it
    constexpr auto kMaxListSize = uint32(1024);

    // if we can call Serializer<T>::Apply on s and v
    // aka if theres a specialized Serializer for T somewhere
    if constexpr (requires { Serializer<T>::Apply(s, v); })
        Serializer<T>::Apply(s, v);
    else if constexpr (same_as<T, uint8>)
        s.u8(v);
    else if constexpr (same_as<T, uint16>)
        s.u16(v);
    else if constexpr (same_as<T, uint32>)
        s.u32(v);
    else if constexpr (same_as<T, uint64>)
        s.u64(v);
    else if constexpr (same_as<T, float>)
        s.f32(v);
    else if constexpr (same_as<T, double>)
        s.f64(v);
    else if constexpr (same_as<T, std::string>)
        s.str(v, kMaxListSize);
    else if constexpr (same_as<T, bool>)
    {
        // booleans are treated as uint8's either 1 (true) or 0 (false)
        auto b = uint8(v);
        s.u8(b);
        if constexpr (!S::kWriting)
            v = (b != 0);
    }
    else if constexpr (is_enum_v<T>)
    {
        // enums are treated as their underlying type,
        // (so uint8 for most of them)
        auto u = static_cast<underlying_type_t<T>>(v);
        Serialize(s, u);
        if constexpr (!S::kWriting)
            v = static_cast<T>(u);
    }
    else if constexpr (is_integral_v<T>)
    {
        // for signed integers we make them go through the unsigned integer path
        auto u = static_cast<make_unsigned_t<T>>(v);
        Serialize(s, u);
        if constexpr (!S::kWriting)
            v = static_cast<T>(u);
    }
    else if constexpr (IsVector<T>::value)
    {
        auto n = uint32(v.size());
        s.u32(n);
        if constexpr (!S::kWriting)
        {
            if (n > kMaxListSize)
            {
                s.Fail();
                return;
            }
            v.resize(n);
        }
        for (auto &e : v)
            Serialize(s, e);
    }
    // the path where most structs will end up as they are aggregates
    else if constexpr (is_aggregate_v<T>)
    {
        // call serialize on all their fields, extracted via AsTuple
        apply([&](auto &...f) { (Serialize(s, f), ...); }, AsTuple(v));
    }
    else
    {
        static_assert(sizeof(T) == 0,
                      "No Serialize for this type, either add a Serialize for it or write your own Serialize method");
    }
}
} // namespace baert