#pragma once

#include "field_counting.hpp"
#include <tuple>

namespace baert
{
/// Uses C++ aggregate deconstruction to turn a struct with
/// only data into a tuple of references into its members.
/// For example for struct Hi { int x, int y, float z }, it
/// would make a tuple<int&, int&, float&> with x, y, z.
template <class T> constexpr auto AsTuple(T &v)
{
    constexpr auto n = FieldCount<remove_cvref_t<T>>();

    if constexpr (n == 1)
    {
        auto &[a] = v;
        return tie(a);
    }
    else if constexpr (n == 2)
    {
        auto &[a, b] = v;
        return tie(a, b);
    }
    else if constexpr (n == 3)
    {
        auto &[a, b, c] = v;
        return tie(a, b, c);
    }
    else if constexpr (n == 4)
    {
        auto &[a, b, c, d] = v;
        return tie(a, b, c, d);
    }
    else if constexpr (n == 5)
    {
        auto &[a, b, c, d, e] = v;
        return tie(a, b, c, d, e);
    }
    else if constexpr (n == 6)
    {
        auto &[a, b, c, d, e, f] = v;
        return tie(a, b, c, d, e, f);
    }
    else if constexpr (n == 7)
    {
        auto &[a, b, c, d, e, f, g] = v;
        return tie(a, b, c, d, e, f);
    }
    else
    {
        static_assert(n >= 1 && n <= 7, "extend AsTuple for more fields");
    }
}
} // namespace baert