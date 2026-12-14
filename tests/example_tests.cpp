#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/catch_test_macros.hpp>

// make sure it works
TEST_CASE("Add works correctly", "[math]")
{
    REQUIRE(2 + 3 == 5);
}

// benchmark it
TEST_CASE("Add benchmark", "[math][benchmark]")
{
    BENCHMARK("Add benchmark")
    {
        return 2 + 3;
    };
}
