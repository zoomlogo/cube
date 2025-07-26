cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(cube)

# find sdl3
find_package(SDL3 CONFIG QUIET)
if (NOT SDL3_FOUND)
    message(STATUS "Building SDL3 from source.")
    include(FetchContent)
    FetchContent_Declare(
        SDL
        GIT_REPOSITORY https://github.com/libsdl-org/SDL
        GIT_TAG "release-3.2.18"
    )
    FetchContent_MakeAvailable(SDL)
else()
    find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)
endif()

include_directories(src)

add_library(linalg src/linalg/vec3.cpp src/linalg/vec4.cpp src/linalg/mat4.cpp)
add_executable(cube src/main.cpp src/camera.cpp)
target_link_libraries(cube PRIVATE linalg SDL3::SDL3)
