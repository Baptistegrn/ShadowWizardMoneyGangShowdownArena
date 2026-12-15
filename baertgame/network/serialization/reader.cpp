#include "reader.hpp"

#include <bit>
#include <cstring>

namespace baert
{
void Reader::u8(uint8 &v)
{
    if (!ok || position >= data.size())
    {
        ok = false;
        return;
    }
    v = data[position++];
}

void Reader::u16(uint16 &v)
{
    if (!ok || data.size() - position < 2)
    {
        ok = false;
        return;
    }
    v = static_cast<uint16>(data[position]) | static_cast<uint16>(data[position + 1]) << 8;
    position += 2;
}

void Reader::u32(uint32 &v)
{
    if (!ok || data.size() - position < 4)
    {
        ok = false;
        return;
    }
    v = static_cast<uint32>(data[position]) | static_cast<uint32>(data[position + 1]) << 8 |
        static_cast<uint32>(data[position + 2]) << 16 | static_cast<uint32>(data[position + 3]) << 24;
    position += 4;
}

void Reader::u64(uint64 &v)
{
    if (!ok || data.size() - position < 8)
    {
        ok = false;
        return;
    }
    uint64 result = 0;
    for (uintsize i = 0; i < 8; ++i)
        result |= static_cast<uint64>(data[position + i]) << (8 * i);
    v = result;
    position += 8;
}

void Reader::f32(float &v)
{
    uint32 bits = 0;
    u32(bits);
    if (ok)
        v = std::bit_cast<float>(bits);
}

void Reader::f64(double &v)
{
    uint64 bits = 0;
    u64(bits);
    if (ok)
        v = std::bit_cast<double>(bits);
}

void Reader::str(string &v, uintsize max_size)
{
    auto length = uint16();
    u16(length);
    if (!ok)
        return;

    if (length > max_size || data.size() - position < length)
    {
        ok = false;
        return;
    }

    v.assign(reinterpret_cast<const char *>(data.data() + position), length);
    position += length;
}

void Reader::Fail()
{
    ok = false;
}
} // namespace baert