#include "reader.hpp"

namespace baert
{
void Reader::u8(uint8 &v)
{
    if (position >= data.size())
    {
        ok = false;
        return;
    }
    v = data[position++];
}
void Reader::u16(uint16 &v)
{

}
void Reader::u32(uint32 &v)
{
}
void Reader::u64(uint64 &v)
{
}
void Reader::f32(float &v)
{
}
void Reader::f64(double &v)
{
}
void Reader::str(string &v, uintsize max_size)
{
}
void Reader::Fail()
{
    ok = false;
}
} // baert