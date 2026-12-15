#pragma once
#include "baertgame/common.hpp"
#include "baertgame/network/application/delivery.hpp"

#include <string>
#include <utility>
#include <variant>
#include <hlsl++/vector_float_type.h>

namespace baert
{
using namespace hlslpp;
template <class T>
concept IsMessage = requires {
    { T::kDelivery } -> convertible_to<Delivery>;
};

struct ChatMessage
{
    static constexpr auto kDelivery = Delivery::Reliable;

    string text;
};

struct ChatBroadcast
{
    static constexpr auto kDelivery = Delivery::Reliable;

    string text;
    uint32 from;
};

using AnyMessage = variant<ChatMessage, ChatBroadcast>;
} // namespace baert