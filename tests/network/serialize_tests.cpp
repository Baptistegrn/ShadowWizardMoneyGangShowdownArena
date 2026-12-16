#include "catch2/catch_test_macros.hpp"
#include "baertgame/common.hpp"
#include "baertgame/network/serialization/serialize.hpp"
#include "baertgame/network/serialization/writer.hpp"
using namespace baert;

namespace
{
template <class T>
vector<uint8> WriteToBytes(T value)
{
    auto writer = Writer();
    Serialize(writer, value);
    return writer.buf;
}

template <class T>
bool ReadFromBytes(span<const uint8> bytes, T &out)
{
    auto reader = Reader{.data = bytes};
    Serialize(reader, out);
    return reader.ok;
}

template <class T>
T RoundTrip(T value)
{
    auto bytes = WriteToBytes(value);
    auto result = T{};
    REQUIRE(ReadFromBytes(bytes, result));
    return result;
}

enum class TestEnum : uint8
{
    A = 1,
    B = 2,
    C = 200
};

struct Inner
{
    uint16 id;
    float weight;
};

struct Message
{
    uint32 tick;
    float x, y;
    uint8 buttons;
    std::string note;
};

struct Nested
{
    Inner inner;
    bool flag;
    vector<Inner> items;
};

struct Wrapped
{
    int value;
};
} // namespace

namespace baert
{
template <>
struct Serializer<Wrapped>
{
    template <Stream S>
    static void apply(S &s, Wrapped &v)
    {
        auto raw = static_cast<uint32>(v.value);
        s.u32(raw);
        if constexpr (!S::kWriting)
            v.value = static_cast<int>(raw);
    }
};
} // namespace baert

TEST_CASE("Serialize round trips unsigned integers", "[network][serialization][serialize]")
{
    REQUIRE(RoundTrip<uint8>(0) == 0);
    REQUIRE(RoundTrip<uint8>(255) == 255);
    REQUIRE(RoundTrip<uint16>(0xBEEF) == 0xBEEF);
    REQUIRE(RoundTrip<uint32>(0xDEADBEEF) == 0xDEADBEEF);
    REQUIRE(RoundTrip<uint64>(0x0123456789ABCDEFull) == 0x0123456789ABCDEFull);
}

TEST_CASE("Serialize round trips signed integers", "[network][serialization][serialize]")
{
    REQUIRE(RoundTrip<int8>(-1) == -1);
    REQUIRE(RoundTrip<int16>(-12345) == -12345);
    REQUIRE(RoundTrip<int32>(-123456789) == -123456789);
    REQUIRE(RoundTrip<int64>(-1234567890123ll) == -1234567890123ll);
}

TEST_CASE("Serialize writes little endian", "[network][serialization][serialize]")
{
    auto bytes = WriteToBytes<uint32>(0x01020304);
    REQUIRE(bytes == std::vector<uint8>{0x04, 0x03, 0x02, 0x01});

    bytes = WriteToBytes<uint16>(0xAABB);
    REQUIRE(bytes == std::vector<uint8>{0xBB, 0xAA});
}

TEST_CASE("Serialize round trips floats", "[network][serialization][serialize]")
{
    REQUIRE(RoundTrip<float>(0.0f) == 0.0f);
    REQUIRE(RoundTrip<float>(-1.5f) == -1.5f);
    REQUIRE(RoundTrip<float>(3.14159274f) == 3.14159274f);
}

TEST_CASE("Serialize round trips bool", "[network][serialization][serialize]")
{
    REQUIRE(RoundTrip<bool>(true) == true);
    REQUIRE(RoundTrip<bool>(false) == false);
    REQUIRE(WriteToBytes<bool>(true).size() == 1);
}

TEST_CASE("Serialize round trips enums", "[network][serialization][serialize]")
{
    REQUIRE(RoundTrip(TestEnum::A) == TestEnum::A);
    REQUIRE(RoundTrip(TestEnum::C) == TestEnum::C);
}

TEST_CASE("Serialize round trips strings", "[network][serialization][serialize]")
{
    REQUIRE(RoundTrip<std::string>("hello") == "hello");
    REQUIRE(RoundTrip<std::string>("") == "");

    auto longest = std::string(256, 'x');
    REQUIRE(RoundTrip(longest) == longest);
}

TEST_CASE("Serialize fails on strings over the max length", "[network][serialization][serialize]")
{
    // Length prefix of 65535 (little endian) followed by 2000 bytes
    auto bytes = std::vector<uint8>{0xFF, 0xFF};
    bytes.insert(bytes.end(), 2000, 'a');

    auto out = std::string();
    REQUIRE_FALSE(ReadFromBytes(bytes, out));
    REQUIRE(out.empty());
}

TEST_CASE("Serialize fails on string length larger than the packet", "[network][serialization][serialize]")
{
    // Claims 10 bytes but only 3 follow
    auto bytes = std::vector<uint8>{0x0A, 0x00, 'a', 'b', 'c'};

    auto out = std::string();
    REQUIRE_FALSE(ReadFromBytes(bytes, out));
}

TEST_CASE("Serialize round trips vectors", "[network][serialization][serialize]")
{
    auto values = std::vector<uint32>{1, 2, 3, 0xFFFFFFFF};
    REQUIRE(RoundTrip(values) == values);

    auto empty = std::vector<uint32>();
    REQUIRE(RoundTrip(empty).empty());
}

TEST_CASE("Serialize fails on vectors over the max count", "[network][serialization][serialize]")
{
    // Count of 1025 as a u32 (little endian); rejected before any element is read
    auto bytes = std::vector<uint8>{0x01, 0x04, 0x00, 0x00};

    auto out = std::vector<uint8>();
    REQUIRE_FALSE(ReadFromBytes(bytes, out));
}

TEST_CASE("Serialize round trips aggregates", "[network][serialization][serialize]")
{
    auto in = Message{42, 1.5f, -2.25f, 0b101, "move"};
    auto out = RoundTrip(in);

    REQUIRE(out.tick == 42);
    REQUIRE(out.x == 1.5f);
    REQUIRE(out.y == -2.25f);
    REQUIRE(out.buttons == 0b101);
    REQUIRE(out.note == "move");
}

TEST_CASE("Serialize round trips nested aggregates", "[network][serialization][serialize]")
{
    auto in = Nested{{7, 0.5f}, true, {{1, 1.0f}, {2, 2.0f}}};
    auto out = RoundTrip(in);

    REQUIRE(out.inner.id == 7);
    REQUIRE(out.inner.weight == 0.5f);
    REQUIRE(out.flag == true);
    REQUIRE(out.items.size() == 2);
    REQUIRE(out.items[1].id == 2);
    REQUIRE(out.items[1].weight == 2.0f);
}

TEST_CASE("Serialize uses a Serializer specialization", "[network][serialization][serialize]")
{
    REQUIRE(RoundTrip(Wrapped{-17}).value == -17);
    REQUIRE(RoundTrip(Wrapped{123456}).value == 123456);
}

TEST_CASE("Serialize fails on truncated data", "[network][serialization][serialize]")
{
    auto bytes = WriteToBytes(Message{42, 1.5f, -2.25f, 3, "move"});

    // Every strict prefix of a valid message must be rejected
    for (auto length = uintsize(0); length < bytes.size(); ++length)
    {
        auto truncated = std::vector<uint8>(bytes.begin(), bytes.begin() + length);
        auto out = Message{};
        INFO("truncated length: " << length);
        REQUIRE_FALSE(ReadFromBytes(truncated, out));
    }
}

TEST_CASE("Serialize fails on empty data", "[network][serialization][serialize]")
{
    auto empty = std::vector<uint8>();

    auto a = uint8(0);
    auto b = uint32(0);
    auto c = std::string();
    REQUIRE_FALSE(ReadFromBytes(empty, a));
    REQUIRE_FALSE(ReadFromBytes(empty, b));
    REQUIRE_FALSE(ReadFromBytes(empty, c));
}

TEST_CASE("Serialize consumes exactly the written bytes", "[network][serialization][serialize]")
{
    auto in = Message{1, 2.0f, 3.0f, 4, "abc"};
    auto bytes = WriteToBytes(in);

    auto reader = Reader{.data = bytes};
    auto out = Message{};
    Serialize(reader, out);

    REQUIRE(reader.ok);
    REQUIRE(reader.position == bytes.size());
}

TEST_CASE("Reader stays failed after a failed Serialize", "[network][serialization][serialize]")
{
    auto bytes = std::vector<uint8>{0x01, 0x02};

    auto reader = Reader{.data = bytes};
    auto tooBig = uint32(0);
    Serialize(reader, tooBig); // needs 4 bytes, only 2 available
    REQUIRE_FALSE(reader.ok);

    auto small = uint8(0);
    Serialize(reader, small); // would fit, but the reader is already failed
    REQUIRE_FALSE(reader.ok);
    REQUIRE(small == 0);
}