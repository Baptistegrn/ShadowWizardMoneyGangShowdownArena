cmake_minimum_required(VERSION 3.20)
project(BaertGame
        VERSION 0.1.0
        LANGUAGES CXX C
)

# we dont build app bundle but just binary
if (CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(CMAKE_MACOSX_BUNDLE OFF)
endif ()

option(BAERTGAME_USE_MIMALLOC "Use mimalloc instead of malloc in operator new/delete" ON)
option(BAERTGAME_TESTS "Build tests" ON)
option(BAERTGAME_GAME "Build game" ON)

if (ANDROID OR EMSCRIPTEN)
    if (BAERTGAME_USE_MIMALLOC)
        message(WARNING "mimalloc is not supported on Android or Emscripten, disabling")
    endif ()
    set(BAERTGAME_USE_MIMALLOC OFF CACHE BOOL "" FORCE)
endif ()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON) # Lto in release

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(CMAKE_CXX_MODULE_STD OFF)
if (ANDROID)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif ()

set(FETCHCONTENT_QUIET OFF)
include(cmake/CPM.cmake)
include(CTest)

# every game binarys are in /out to avoid differents paths on differents platforms
set(GAME_OUT_DIR "${CMAKE_BINARY_DIR}/out")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${GAME_OUT_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${GAME_OUT_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG "${GAME_OUT_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${GAME_OUT_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${GAME_OUT_DIR}")

add_subdirectory(baertgame)
add_subdirectory(cooker)

if (BAERTGAME_GAME)
    add_subdirectory(game)
endif ()

if (BAERTGAME_TESTS AND NOT ANDROID OR Emscripten OR iOS)
    add_subdirectory(tests)
endif ()