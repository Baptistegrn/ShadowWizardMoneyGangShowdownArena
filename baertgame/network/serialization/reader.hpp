#pragma once
#include "baertgame/common.hpp"

namespace baert
{

/// reads bytes sequentially from `data`
struct Reader
{
    static constexpr auto kWriting = false;

    span<const uint8> data;
    uintsize position = 0;
    bool ok = true;

    void u8(uint8& v);
    void u16(uint16& v);
    void u32(uint32& v);
    void u64(uint64& v);
    void f32(float& v);
    void f64(double& v);
    void str(string& v, uintsize max_size = 512);

    void Fail();
};

} // namespace baert
