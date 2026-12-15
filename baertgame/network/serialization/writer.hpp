#pragma once
#include "baertgame/common.hpp"

#include <string_view>
#include <vector>

namespace baert
{

struct Writer
{
    static constexpr auto kWriting = true;

    vector<uint8> buf;

    void u8(uint8 v);
    void u16(uint16 v);
    void u32(uint32 v);
    void u64(uint64 v);

    void f32(float v);
    void f64(double v);

    void str(string_view s);

    void Fail();
};

} // namespace baert
