add_library(BaertGame STATIC
        common.hpp
        network/transport/i_transport.hpp
        network/transport/packet.hpp
        network/transport/asio_udp_transport.cpp
        network/transport/asio_udp_transport.hpp
        network/transport/address.hpp
        network/transport/address.cpp
        network/transport/fake_transport.cpp
        network/transport/fake_transport.hpp
        physics/hitbox.cpp
        physics/hitbox.hpp
        physics/collision_matrix.cpp
        physics/collision_matrix.cpp
        physics/collision_matrix.hpp
        physics/chunk_grid.hpp
        physics/chunk_grid.cpp
        platform/window.cpp
        platform/window.hpp
        graphics/texture.cpp
        graphics/texture.hpp
        dev/logging.cpp
        dev/logging.hpp
        dev/engine_loggers.cpp
        dev/engine_loggers.hpp
        input/input_types.hpp
        graphics/renderer.cpp
        graphics/renderer.hpp
        utils/sdl/sdl_exception.cpp
        utils/sdl/sdl_exception.hpp
        network/application/connection.cpp
        network/application/connection.hpp
        network/application/delivery.hpp
        input/input.cpp
        input/i_input.hpp
        network/serialization/writer.cpp
        network/serialization/writer.hpp
        network/serialization/reader.cpp
        network/serialization/reader.hpp
        network/serialization/serialization_stream.hpp
        network/serialization/serialize.hpp
        utils/reflection/field_counting.hpp
        utils/reflection/as_tuple.hpp
        utils/reflection/is_x.hpp
        network/serialization/serialize_hlslpp.hpp
        gameplay/core/world.cpp
        gameplay/core/world.hpp
        gameplay/core/tick_input.hpp
        gameplay/core/entity.cpp
        gameplay/core/entity.hpp
        gameplay/core/component.cpp
        gameplay/core/component.hpp
        gameplay/network/i_replicated_component.cpp
        gameplay/network/replicated_component.hpp
        gameplay/network/replicated_component.hpp
        network/server/server.cpp
        network/server/server.hpp
        network/server/peer.hpp
        network/server/channel.hpp
        network/server/server_router.cpp
        network/server/server_router.hpp
        network/client/client_session.cpp
        network/client/client_session.hpp
        gameplay/core/component_registry.cpp
        gameplay/core/component_registry.hpp
        utils/hashing/fnv1a.hpp
        gameplay/network/net_type.hpp
        gameplay/components/transform.hpp
        gameplay/network/replication_registry.cpp
        gameplay/network/replication_registry.hpp
        graphics/assets_manager.cpp
        graphics/assets_manager.hpp
        #todo : add input headers and source when class are implement
)

target_precompile_headers(BaertGame PUBLIC
        pch.hpp
)

target_include_directories(BaertGame PUBLIC
        ${CMAKE_SOURCE_DIR}
)

#auto static
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

#openssl arent on ios use MbedTLS backend for libdatachannel
#if (CMAKE_SYSTEM_NAME STREQUAL "iOS")
#    CPMAddPackage(
#            NAME MbedTLS
#            GITHUB_REPOSITORY Mbed-TLS/mbedtls
#            GIT_TAG v3.6.3
#            GIT_SHALLOW TRUE
#            OPTIONS
#            "ENABLE_TESTING OFF"
#            "ENABLE_PROGRAMS OFF"
#            "USE_STATIC_MBEDTLS_LIBRARY ON"
#            "USE_SHARED_MBEDTLS_LIBRARY OFF"
#    )
#    if (NOT TARGET MbedTLS::MbedTLS)
#        add_library(MbedTLS::MbedTLS INTERFACE IMPORTED)
#        set_target_properties(MbedTLS::MbedTLS PROPERTIES
#                INTERFACE_LINK_LIBRARIES "mbedtls;mbedx509;mbedcrypto"
#                INTERFACE_INCLUDE_DIRECTORIES "${MbedTLS_SOURCE_DIR}/include"
#        )
#    endif ()
#    set(DATACHANNEL_TLS_OPT "USE_MBEDTLS ON")
#else ()
#    set(DATACHANNEL_TLS_OPT "USE_MBEDTLS OFF")
#endif ()
#
#CPMAddPackage(
#        NAME libdatachannel
#        GITHUB_REPOSITORY paullouisageneau/libdatachannel
#        GIT_TAG v0.25.0
#        GIT_SHALLOW TRUE
#        GIT_PROGRESS TRUE
#        OPTIONS
#        "NO_TESTS ON"
#        "NO_EXAMPLES ON"
#        "NO_MEDIA ON"
#        "${DATACHANNEL_TLS_OPT}"
#)

CPMAddPackage(
        NAME hlslpp
        GITHUB_REPOSITORY redorav/hlslpp
        GIT_TAG 3.9
        GIT_SHALLOW TRUE
        DOWNLOAD_ONLY YES
)

if (NOT TARGET hlslpp::hlslpp)
    add_library(hlslpp INTERFACE)
    add_library(hlslpp::hlslpp ALIAS hlslpp)
    target_include_directories(hlslpp SYSTEM INTERFACE ${hlslpp_SOURCE_DIR}/include)
    #a lot of platfoms and compiler dont support simd mode on hlslpp
    if (CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64|ARM64" OR APPLE OR CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_definitions(hlslpp INTERFACE HLSLPP_SCALAR)
    endif ()
endif ()

CPMAddPackage(
        NAME SDL3
        VERSION 3.4.22
        URL https://github.com/libsdl-org/SDL/archive/refs/tags/release-3.4.22.tar.gz
        OPTIONS
            "SDL_STATIC ON"
            "SDL_SHARED OFF"
            "SDL_TESTS OFF"
)

CPMAddPackage(
        NAME SDL3_image
        VERSION 3.2.4
        URL https://github.com/libsdl-org/SDL_image/releases/download/release-3.2.4/SDL3_image-3.2.4.tar.gz
        OPTIONS
            "BUILD_SHARED_LIBS OFF"
            "SDLIMAGE_VENDORED ON"
            "SDLIMAGE_DEPS_SHARED OFF"
            "SDLIMAGE_INSTALL OFF"
            "SDLIMAGE_SAMPLES OFF"
            "SDLIMAGE_STRICT ON"
            "SDLIMAGE_AVIF OFF"
            "SDLIMAGE_TIF OFF"
            "SDLIMAGE_WEBP OFF"
            "SDLIMAGE_JXL OFF"
)
if (CMAKE_SYSTEM_NAME STREQUAL "iOS")
    target_link_libraries(SDL3_image-static PUBLIC
            "-framework ImageIO"
            "-framework MobileCoreServices"
    )
endif ()

CPMAddPackage(
        NAME SDL3_mixer
        VERSION 3.2.4
        URL https://github.com/libsdl-org/SDL_mixer/releases/download/release-3.2.4/SDL3_mixer-3.2.4.tar.gz
        OPTIONS
            "SDLMIXER_VENDORED OFF"
            "SDLMIXER_FLAC OFF"
            "SDLMIXER_OPUS OFF"
            "SDLMIXER_MOD OFF"
            "SDLMIXER_MIDI OFF"
            "SDLMIXER_GME OFF"
            "SDLMIXER_WAVPACK OFF"
)

CPMAddPackage(
        NAME Boost
        VERSION 1.92.0
        URL https://github.com/boostorg/boost/releases/download/boost-1.92.0/boost-1.92.0-cmake.tar.xz
        OPTIONS
            "BOOST_ENABLE_CMAKE ON"
            "BOOST_SKIP_INSTALL_RULES ON"
            "BOOST_INCLUDE_LIBRARIES asio;unordered;leaf;interprocess"
)

CPMAddPackage(
        NAME fmt
        VERSION 12.2.1
        URL https://github.com/fmtlib/fmt/releases/download/12.2.1/fmt-12.2.1.zip
        OPTIONS
        "FMT_MODULE OFF"
)

CPMAddPackage(
        NAME quill
        VERSION 14.1.0
        URL https://github.com/odygrd/quill/releases/download/v14.1.0/quill-14.1.0.zip
)

target_link_libraries(BaertGame PUBLIC
        SDL3::SDL3-static
        SDL3_image::SDL3_image-static
        SDL3_mixer::SDL3_mixer-static
        Boost::unordered
        Boost::asio
        fmt::fmt
        quill::quill
        hlslpp::hlslpp
)

if (BAERTGAME_USE_MIMALLOC)
    CPMAddPackage(
            NAME mimalloc
            VERSION 3.7.2
            URL https://github.com/microsoft/mimalloc/archive/refs/tags/v3.7.2.tar.gz
            OPTIONS
                "MI_OPT_SIMD ON"
                "MI_BUILD_SHARED OFF"
                "MI_BUILD_STATIC ON"
                "MI_BUILD_TESTS OFF"
                "MI_BUILD_OBJECT OFF" # fixes ios error
    )
    target_link_libraries(BaertGame PUBLIC mimalloc-static)
    target_compile_definitions(BaertGame PUBLIC BAERTGAME_USE_MIMALLOC)
endif ()