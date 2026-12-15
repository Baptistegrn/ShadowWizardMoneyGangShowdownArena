#pragma once

#include "baertgame/common.hpp"

#include <type_traits>
#include <vector>

namespace baert
{
template <class T> struct IsVector : false_type
{
};

template <class T, class A> struct IsVector<vector<T, A>> : true_type
{
};
} // namespace baert