# allston8

#### A Chip8 emulator built in C.

- - - 
*Project is still WIP*
- - - 

### Overview

Allston8 is a Chip8 emulator written in C, with plans to port it to an STM32U385 MCU. The project is still WIP. Currently, a desktop prototype using SDL3 is available. 

> [!IMPORTANT]
> For anyone reading this who is using it as a reference, my timer setup needs some reworking. Also, currently I am not tracking the release during the 'get key' `Fx0A` well, and need to fix that. 

- - - 
### Project Background

This was a project recommended by friends and blogs. I wanted to keep plugging away at systems programming projects, specifically, trying something only using technical references and specs to impelement it. So far, this has been a great recommendation. I strongly advise anyone reading this go out and try building your own only looking at spec documents like [CHIP-8 Technical Reference](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Technical-Reference?)

- - - 
### How to run (WIP)

If for some reason you've landed on this page and want to test this out. Here's the commands to get this up and running. Allston8 project uses [CMake](https://cmake.org/) and [SDL3](https://wiki.libsdl.org/SDL3/FrontPage):

```bash
cmake --build build
./build/allston8 tests/roms/3-corax+.ch8  # chip8 interpreter tests
```

It'll result in...

![alt text](/assets/image.png)

- - - 