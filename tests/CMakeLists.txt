CPMAddPackage(
        NAME Catch2
        VERSION 3.16.1
        URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.16.1.tar.gz
        OPTIONS
        "CATCH_BUILD_TESTING OFF"
)

add_executable(tests
        network/address_tests.cpp
        globals.cpp
        globals.hpp
        network/udp_transport_tests.cpp
        main.cpp
        network/connection_tests.cpp
        network/serialize_tests.cpp
        gameplay/entity_replication_tests.cpp
        physics/test_hitbox.cpp
        physics/bench_physics.cpp
)

target_link_libraries(tests PRIVATE
        BaertGame
        Catch2::Catch2
)

list(APPEND CMAKE_MODULE_PATH "${Catch2_SOURCE_DIR}/extras")
include(Catch)

catch_discover_tests(tests
        TEST_SPEC "~[benchmark]"
)
