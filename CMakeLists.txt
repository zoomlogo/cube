cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(cube)

include_directories(src)

add_library(vec src/vec.cpp)
add_library(camera src/camera.cpp)
add_executable(cube src/main.cpp)
target_link_libraries(cube vec camera)
