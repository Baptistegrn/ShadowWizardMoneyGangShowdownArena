#pragma once
#include "serialization_stream.hpp"
#include "baertgame/utils/reflection/as_tuple.hpp"
#include "baertgame/utils/reflection/is_x.hpp"

namespace baert
{
template <class T> struct Serializer;

template <Stream S, class T> void Serialize(S &s, T &v)
{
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
        s.str(v);
    else if constexpr (same_as<T, bool>)
    {
        auto b = uint8(v);
        s.u8(b);
        if constexpr (!S::kWriting)
            v = (b != 0);
    }
    else if constexpr (is_enum_v<T>)
    {
        auto u = static_cast<underlying_type_t<T>>(v);
        Serialize(s, u);
        if constexpr (!S::kWriting)
            v = static_cast<T>(u);
    }
    else if constexpr (is_integral_v<T>)
    {
        auto u = static_cast<make_unsigned_t<T>>(v);
        Serialize(s, u);
        if constexpr (!S::kWriting)
            v = static_cast<T>(u);
    }
    else if constexpr (IsVector<T>::value)
    {
        constexpr auto kMax = uint32(1024);
        auto n = uint32(v.size());
        s.u32(n);
        if constexpr (!S::kWriting)
        {
            if (n > kMax)
            {
                s.Fail();
                return;
                v.resize(n);
            }
        }
        for (auto &e : v)
            Serialize(s, e);
    }
    // the path where most structs will end up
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