#ifndef DESKTOP_INPUT_H_
#define DESKTOP_INPUT_H_

#include "chip8.h"
#include "status.h"
#include <SDL3/SDL_scancode.h>
#include <stdbool.h>
#include <stdint.h>

// maps the SDL_Scancodes to chip8 keys
uint8_t map_key(SDL_Scancode scancode);

// handles keyboard inputs for chip8
status_t handle_keyboard_input(chip8_t *chip8, uint8_t key, bool pressed);

#endif // DESKTOP_INPUT_H_
