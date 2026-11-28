cmake_minimum_required(VERSION 3.16)
project(allston8 C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# TODO need to get flags in here like doing from cli with gcc

# this is the core that can be ported later to mcu
add_library(chip8_core STATIC src/chip8.c src/stack.c)

# for desktop
find_package(SDL3 REQUIRED CONFIG)

target_include_directories(chip8_core PUBLIC src)
# add_executable(allston8 src/main.c) # this would be the desktop one
target_link_libraries(allston8 PRIVATE chip8_core)
target_link_libraries(allston8 PRIVATE SDL3::SDL3)

include(CTest)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
