#pragma once
#include "baertgame/common.hpp"

namespace baert
{

class Reader
{
    static constexpr auto kWriting = false;

    span<uint8> data;
    uintsize position = 0;
    bool ok = true;

    void u8(uint8& v);
    void u16(uint16& v);
    void u32(uint32& v);
    void u64(uint64& v);
    void f32(float& v);
    void f64(double& v);
    void str(string& v, uintsize max_size = 512);

    float f32();
    double f64();

    string str(uintsize max_length = 512);

    void Fail();
};

} // namespace baert
