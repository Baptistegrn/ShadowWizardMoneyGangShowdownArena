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
        platform/window.cpp
        platform/window.hpp
        graphics/texture.cpp
        graphics/texture.hpp
        dev/logging.cpp
        dev/logging.hpp
        dev/engine_loggers.cpp
        dev/engine_loggers.hpp
        input/input_types.h
        graphics/renderer.cpp
        graphics/renderer.hpp
        utils/sdl/sdl_exception.cpp
        utils/sdl/sdl_exception.hpp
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

#openssl arent on ios use MedTLS backend for libdatachannel
if (CMAKE_SYSTEM_NAME STREQUAL "iOS")
    CPMAddPackage(
            NAME MbedTLS
            GITHUB_REPOSITORY Mbed-TLS/mbedtls
            GIT_TAG v3.6.3
            GIT_SHALLOW TRUE
            OPTIONS
            "ENABLE_TESTING OFF"
            "ENABLE_PROGRAMS OFF"
            "USE_STATIC_MBEDTLS_LIBRARY ON"
            "USE_SHARED_MBEDTLS_LIBRARY OFF"
    )
    set(DATACHANNEL_TLS_OPT "USE_MBEDTLS ON")
else()
    set(DATACHANNEL_TLS_OPT "USE_MBEDTLS OFF")
endif()

CPMAddPackage(
        NAME libdatachannel
        GITHUB_REPOSITORY paullouisageneau/libdatachannel
        GIT_TAG v0.25.0
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        OPTIONS
        "NO_TESTS ON"
        "NO_EXAMPLES ON"
        "NO_MEDIA ON"
        "${DATACHANNEL_TLS_OPT}"
)

CPMAddPackage(
        NAME hlslpp
        VERSION 3.9
        URL https://github.com/redorav/hlslpp/archive/refs/tags/3.9.tar.gz
        DOWNLOAD_ONLY YES
)

#bug in neon.h file
file(WRITE "${CMAKE_BINARY_DIR}/patch_hlslpp.cmake" [=[
file(READ "${FILE}" content)
string(REPLACE "vget_low_f32(x), vget_high_f32(x)" "vreinterpret_u8_f32(vget_low_f32(x)), vreinterpret_u8_f32(vget_high_f32(x))" content "${content}")
string(REPLACE "vget_low_f32(y), vget_high_f32(y)" "vreinterpret_u8_f32(vget_low_f32(y)), vreinterpret_u8_f32(vget_high_f32(y))" content "${content}")
string(REPLACE "vget_low_s32(x), vget_high_s32(x)" "vreinterpret_u8_s32(vget_low_s32(x)), vreinterpret_u8_s32(vget_high_s32(x))" content "${content}")
string(REPLACE "vget_low_s32(y), vget_high_s32(y)" "vreinterpret_u8_s32(vget_low_s32(y)), vreinterpret_u8_s32(vget_high_s32(y))" content "${content}")
string(REPLACE "vget_low_u32(x), vget_high_u32(x)" "vreinterpret_u8_u32(vget_low_u32(x)), vreinterpret_u8_u32(vget_high_u32(x))" content "${content}")
string(REPLACE "vget_low_u32(y), vget_high_u32(y)" "vreinterpret_u8_u32(vget_low_u32(y)), vreinterpret_u8_u32(vget_high_u32(y))" content "${content}")
file(WRITE "${FILE}" "${content}")
]=])

CPMAddPackage(
        NAME hlslpp
        VERSION 3.9.1
        URL https://github.com/redorav/hlslpp/archive/refs/tags/3.9.tar.gz
        DOWNLOAD_ONLY YES
        PATCH_COMMAND ${CMAKE_COMMAND} -DFILE=include/hlsl++/platforms/neon.h -P "${CMAKE_BINARY_DIR}/patch_hlslpp.cmake"
)

if (hlslpp_ADDED AND NOT TARGET hlslpp::hlslpp)
    add_library(hlslpp INTERFACE)
    add_library(hlslpp::hlslpp ALIAS hlslpp)
    target_include_directories(hlslpp SYSTEM INTERFACE ${hlslpp_SOURCE_DIR}/include)
    target_compile_options(hlslpp INTERFACE
            $<$<COMPILE_LANG_AND_ID:C,GNU,Clang,AppleClang>:-flax-vector-conversions>
            $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-flax-vector-conversions>
    )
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
#        Diligent-BuildSettings
#        Diligent-Common
#        Diligent-BasicPlatform
#        Diligent-GraphicsTools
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
