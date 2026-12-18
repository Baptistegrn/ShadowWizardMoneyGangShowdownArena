#pragma once
#include "baertgame/gameplay/network/net_type.hpp"
#include "baertgame/gameplay/network/replicated_component.hpp"
#include "baertgame/network/serialization/serialize_hlslpp.hpp"

namespace baert
{
struct Transform : Replicated<Transform>
{
    BAERT_NET_TYPE("Transform");

    float2 position = {0.0f, 0.0f};
    float rotation = 0.0f;

    template <class S>
    void Fields(S& s)
    {
        Serialize(s, position);
        Serialize(s, rotation);
    }
};
}