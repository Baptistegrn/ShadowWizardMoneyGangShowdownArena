#pragma once
#include "baertgame/common.hpp"
#include <type_traits>
#include <utility>

namespace baert
{
template <uintsize> struct AnyT
{
    // ReSharper disable once CppFunctionIsNotImplemented
    template <class T> constexpr operator T() const; // declared not called
};

template <class T, uintsize... I> consteval bool brace_n(index_sequence<I...>)
{
    return requires { T{AnyT<I>{}...}; };
}

template <class T, std::size_t N = 0> consteval uintsize FieldCount()
{
    if constexpr (!brace_n<T>(std::make_index_sequence<N + 1>{}))
        return N;
    else
        return FieldCount<T, N + 1>();
}
} // namespace baert