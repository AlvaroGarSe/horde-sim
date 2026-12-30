cmake_minimum_required(VERSION 3.25)
project(horde LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to Release on single-config generators
get_property(is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT is_multi_config AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(FetchContent)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        6.2
    GIT_SHALLOW    TRUE
    SYSTEM
)
FetchContent_MakeAvailable(raylib)

# Warnings for our targets only
add_library(horde_warnings INTERFACE)
target_compile_options(horde_warnings INTERFACE
    $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra>
)

# Simulation: must never link raylib
add_library(horde_sim STATIC
    src/sim/simulation.h
    src/sim/simulation.cpp
    src/sim/enemies.h
    src/sim/enemies.cpp
)
target_include_directories(horde_sim PUBLIC src)
target_link_libraries(horde_sim PRIVATE horde_warnings)

# Game: window, input, rendering
add_executable(horde src/app/main.cpp)
target_link_libraries(horde PRIVATE horde_sim raylib horde_warnings)

# Headless benchmark
add_executable(horde_bench src/bench/main.cpp)
target_link_libraries(horde_bench PRIVATE horde_sim horde_warnings)

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT horde)