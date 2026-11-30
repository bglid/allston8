#include "input.h"
#include "status.h"
#include <SDL3/SDL_scancode.h>
#include <stdint.h>

uint8_t map_key(SDL_Scancode scancode) {
  switch (scancode) {
  case SDL_SCANCODE_X:
    return 0x0;
    break;
  case SDL_SCANCODE_1:
    return 0x1;
    break;
  case SDL_SCANCODE_2:
    return 0x2;
    break;
  case SDL_SCANCODE_3:
    return 0x3;
    break;
  case SDL_SCANCODE_Q:
    return 0x4;
    break;
  case SDL_SCANCODE_W:
    return 0x5;
    break;
  case SDL_SCANCODE_E:
    return 0x6;
    break;
  case SDL_SCANCODE_A:
    return 0x7;
    break;
  case SDL_SCANCODE_S:
    return 0x8;
    break;
  case SDL_SCANCODE_D:
    return 0x9;
    break;
  case SDL_SCANCODE_Z:
    return 0xA;
    break;
  case SDL_SCANCODE_C:
    return 0xB;
    break;
  case SDL_SCANCODE_4:
    return 0xC;
    break;
  case SDL_SCANCODE_R:
    return 0xD;
    break;
  case SDL_SCANCODE_F:
    return 0xE;
    break;
  case SDL_SCANCODE_V:
    return 0xF;
    break;
  // impossible case, but needed for thoroughness
  default:
    return -1;
  }
}

// NOTE: this can probably be included in the chip8.c file
status_t handle_keyboard_input(chip8_t *chip8, uint8_t key, bool pressed) {
  if (chip8 == NULL) {
    return STATUS_ERR_NULL;
  }
  if (key >= 16) {
    return STATUS_ERR_INVALID;
  }
  chip8->keys[key] = pressed;
  return STATUS_OK;
}
