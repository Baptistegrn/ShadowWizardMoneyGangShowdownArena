#pragma once

#include "serialize.hpp"
#include <hlsl++.h>

namespace baert
{
using namespace hlslpp;

/// specialized serialisez for hlslpp float2
template <> struct Serializer<float2>
{
    template <Stream S> static void Apply(S &s, float2 &v)
    {
        float x = v.x;
        float y = v.y;
        s.f32(x);
        s.f32(y);
        if constexpr (!S::kWriting)
            v = float2(x, y);
    }
};
} // namespace baert