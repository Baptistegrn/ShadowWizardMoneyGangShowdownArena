#include "writer.hpp"
#include <cstring>

namespace baert
{
void Writer::u8(uint8 v)
{
    buf.push_back(v);
}
void Writer::u16(uint16 v)
{
    u8(v & 0xFF);
    u8(v >> 8);
}
void Writer::u32(uint32 v)
{
    u16(v & 0xFFFF);
    u16(v >> 16);
}
void Writer::u64(uint64 v)
{
    u32(v & 0xFFFFFFFF);
    u32(v >> 32);
}
void Writer::f32(float v)
{
    auto b = uint32();
    memcpy(&b, &v, sizeof(float));
    u32(b);
}
void Writer::f64(double v)
{
    auto b = uint64();
    memcpy(&b, &v, sizeof(double));
    u64(b);
}
void Writer::str(string_view s, uintsize max_size)
{
    if (s.size() > max_size || s.size() > UINT16_MAX)
    {
        Fail();
        return;
    }

    u16(s.size());
    buf.insert(buf.end(), s.begin(), s.end());
}
void Writer::Fail()
{
    throw runtime_error("Writer shouldn't fail");
}
} // namespace baert