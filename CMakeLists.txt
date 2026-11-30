cmake_minimum_required(VERSION 3.16)
project(allston8 C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(BUILD_DESKTOP "Builds the SDL3 driven desktop emulator" ON)

# this is the core that can be ported later to mcu, platform independent
add_library(chip8_core STATIC src/chip8.c src/stack.c)
target_include_directories(chip8_core PUBLIC src)
target_compile_options(chip8_core PRIVATE -Wall -Wextra -Wpedantic -Wpadded)

# for desktop
if(BUILD_DESKTOP)
  find_package(SDL3 REQUIRED CONFIG)

  add_executable(allston8 desktop/main.c desktop/display.c desktop/input.c)
  target_link_libraries(allston8 PRIVATE chip8_core SDL3::SDL3)
  target_compile_options(allston8 PRIVATE -Wall -Wextra -Wpedantic)

endif()

# unit tests
include(CTest)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
