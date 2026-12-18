#pragma once
#include "baertgame/utils/hashing/fnv1a.hpp"

#define BAERT_NET_TYPE(name) static constexpr uint32 kNetTypeId = ::baert::Fnv1a(name);