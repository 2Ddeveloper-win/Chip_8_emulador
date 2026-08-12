cmake_minimum_required(VERSION 4.3)
project(wawin)

set(CMAKE_CXX_STANDARD 20)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

add_executable(wawin main.cpp
        chip8.cpp
        chip8.h
        instrucciones.cpp)

target_include_directories(wawin PRIVATE ${SDL2_INCLUDE_DIRS})
target_link_libraries(wawin PRIVATE ${SDL2_LIBRARIES})


