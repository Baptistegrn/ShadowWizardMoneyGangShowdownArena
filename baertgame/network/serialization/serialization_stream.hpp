#pragma once
#include "reader.hpp"
#include "writer.hpp"
#include "baertgame/common.hpp"

#include <string>

namespace baert
{
/// a serialization stream which can be read/written from
template <class S>
concept Stream =
    requires(S s, uint8 &u8, uint16 &u16, uint32 &u32, uint64 &u64, float &f32, double &f64, string &str, uintsize n) {
        { S::kWriting } -> convertible_to<bool>;
        s.u8(u8);
        s.u16(u16);
        s.u32(u32);
        s.u64(u64);
        s.f32(f32);
        s.f64(f64);
        s.str(str, n);
        s.Fail();
    };

// verify our streams are streams
static_assert(Stream<Writer> && Stream<Reader>);
} // namespace baert