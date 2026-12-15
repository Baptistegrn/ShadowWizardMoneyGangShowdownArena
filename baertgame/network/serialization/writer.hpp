#pragma once
#include "baertgame/common.hpp"

#include <string_view>
#include <vector>

namespace baert
{

/// write bytes sequentially into bug
struct Writer
{
    static constexpr auto kWriting = true;

    vector<uint8> buf; // could be a span especially if we want to reuse buffers later

    void u8(uint8 v);
    void u16(uint16 v);
    void u32(uint32 v);
    void u64(uint64 v);

    void f32(float v);
    void f64(double v);

    void str(string_view s, uintsize max_size);

    void Fail();
};

} // namespace baert
