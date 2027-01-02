#include "chip8.h"
#include "stack.h"
#include "status.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// decode macros for getting nibbles
#define NIBBLE_1(opcode) ((opcode & 0xF000) >> 12)
#define NIBBLE_X(opcode) ((opcode & 0x0F00) >> 8)
#define NIBBLE_Y(opcode) ((opcode & 0x00F0) >> 4)
#define NIBBLE_N(opcode) ((opcode & 0x000F))
#define NIBBLE_NN(opcode) ((opcode & 0x00FF))
#define NIBBLE_NNN(opcode) ((opcode & 0x0FFF))

#define FONT_BASE_ADDR 0x050
#define FONT_CHAR_SIZE 5

static const uint8_t chip8_font[] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

status_t init_chip8(chip8_t *chip8, config_t *config) {
  if (chip8 == NULL || config == NULL) {
    return STATUS_ERR_NULL;
  }
  *chip8 = (chip8_t){0};

  if (init_stack(&chip8->stack) != STATUS_OK) {
    return STATUS_ERR_INVALID;
  }

  // only need to explicitly set pc
  chip8->program_counter = 0x200;
  chip8->config = *config;
  chip8->key_pressed = -1;

  // setting font
  for (uint8_t i = 0x050; i <= 0x09F; i++) {
    chip8->memory[i] = chip8_font[i - 0x50];
  }
  return STATUS_OK;
}

status_t load_rom(chip8_t *chip8, const char *filename) {
  // check rom pathsize
  char full_path[256];
  int pathname = snprintf(full_path, sizeof(full_path), "%s", filename);
  if (pathname < 0 || pathname > (int)sizeof(full_path)) {
    return STATUS_ERR_INVALID;
  }

  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    return STATUS_ERR_NULL;
  }

  // double check the file size
  fseek(fp, 0, SEEK_END);
  uint64_t rom_size = ftell(fp);
  rewind(fp);
  // checking to make sure there is mem space for loading rom
  if (rom_size > (sizeof(chip8->memory) - 512)) {
    return STATUS_ERR_FULL;
  }

  size_t read_res = fread(&chip8->memory[0x200], 1, rom_size, fp);
  if (read_res != rom_size) {
    return STATUS_ERR_INVALID;
  }
  return STATUS_OK;
}

status_t fetch(chip8_t *chip8, uint16_t *output_opcode) {
  if (chip8 == NULL || output_opcode == NULL) {
    return STATUS_ERR_NULL;
  }

  // bounds check for pc
  if (chip8->program_counter >= sizeof(chip8->memory) - 1) {
    return STATUS_ERR_INVALID;
  }

  *output_opcode = (chip8->memory[chip8->program_counter] << 8) |
                   chip8->memory[chip8->program_counter + 1];
  chip8->program_counter += 2;
  return STATUS_OK;
}

status_t decode(chip8_t *chip8, uint16_t opcode) {
  uint8_t nib_1 = NIBBLE_1(opcode);
  uint8_t nib_x = NIBBLE_X(opcode);
  uint8_t nib_y = NIBBLE_Y(opcode);
  uint8_t nib_n = NIBBLE_N(opcode);
  uint8_t nn = NIBBLE_NN(opcode);
  uint16_t nnn = NIBBLE_NNN(opcode);

  // TODO(ben) consider a macro for the cases in a diff header
  switch (nib_1) {
  case 0x0:
    switch (nib_n) {
    // clear screen
    case 0x0:
      memset(chip8->display, 0, sizeof(chip8->display));
      break;
    // return from subroutine
    case 0xE:
      if ((pop(&chip8->stack, &chip8->program_counter)) == STATUS_OK) {
        break;
      } else {
        return STATUS_ERR_INVALID;
      }
      break;
    }
    break;
  // jump: 1NNN
  case 0x1:
    chip8->program_counter = nnn;
    break;
  // call subroutine at NNN
  case 0x2:
    if ((push(&chip8->stack, chip8->program_counter)) == STATUS_OK) {
      chip8->program_counter = nnn;
    } else {
      return STATUS_ERR_INVALID;
    }
    break;
  // skip conditional instructions
  // skip if VX == NN
  case 0x3:
    if (chip8->variable_register[nib_x] == nn) {
      chip8->program_counter += 2;
    }
    break;
  // skip if VX != NN
  case 0x4:
    if (chip8->variable_register[nib_x] != nn) {
      chip8->program_counter += 2;
    }
    break;
  // skip if VX == VY
  case 0x5:
    if (chip8->variable_register[nib_x] == chip8->variable_register[nib_y]) {
      chip8->program_counter += 2;
    }
    break;
  // skip if VX != VY
  case 0x9:
    if (chip8->variable_register[nib_x] != chip8->variable_register[nib_y]) {
      chip8->program_counter += 2;
    }
    break;
  // set instruction
  case 0x6:
    chip8->variable_register[nib_x] = nn;
    break;
  // add instruction
  case 0x7:
    chip8->variable_register[nib_x] += nn;
    break;

  // arithmetic instructions
  case 0x8:
    switch (nib_n) {
    // set
    case 0x0:
      chip8->variable_register[nib_x] = chip8->variable_register[nib_y];
      break;
    // bitwise or
    case 0x1:
      chip8->variable_register[nib_x] =
          chip8->variable_register[nib_x] | chip8->variable_register[nib_y];
      break;
    // bitwise and
    case 0x2:
      chip8->variable_register[nib_x] =
          chip8->variable_register[nib_x] & chip8->variable_register[nib_y];
      break;
    // bitwise xor
    case 0x3:
      chip8->variable_register[nib_x] =
          chip8->variable_register[nib_x] ^ chip8->variable_register[nib_y];
      break;
    // add
    case 0x4: {
      uint16_t acc =
          chip8->variable_register[nib_x] + chip8->variable_register[nib_y];
      chip8->variable_register[nib_x] = (uint8_t)acc;
      // check for carry flag overflow
      chip8->variable_register[0xF] = (acc > UINT8_MAX);
      break;
    }
    // subtract VX - VY
    case 0x5: {
      // check for underflow
      uint8_t flag =
          (chip8->variable_register[nib_x] >= chip8->variable_register[nib_y]);

      chip8->variable_register[nib_x] =
          chip8->variable_register[nib_x] - chip8->variable_register[nib_y];
      chip8->variable_register[0xF] = flag;
      break;
    }
    // shift right
    case 0x6: {
      uint8_t vx =
          chip8->variable_register[chip8->config.modern_shift ? nib_x : nib_y];
      chip8->variable_register[nib_x] = vx >> 1;
      chip8->variable_register[0xF] = vx & 0x01;
      break;
    }
    // shift left
    case 0xE: {
      uint8_t vx =
          chip8->variable_register[chip8->config.modern_shift ? nib_x : nib_y];
      chip8->variable_register[nib_x] = vx << 1;
      chip8->variable_register[0xF] = vx >> 7;
      break;
    }
    // subtract VY - VX
    case 0x7: {
      // check for underflow
      uint8_t flag =
          (chip8->variable_register[nib_y] >= chip8->variable_register[nib_x]);

      chip8->variable_register[nib_x] =
          chip8->variable_register[nib_y] - chip8->variable_register[nib_x];

      chip8->variable_register[0xF] = flag;
      break;
    }
    }
    break;
  // set index instruction
  case 0xA:
    chip8->i_reg = nnn;
    break;
  // jump with offset
  case 0xB: {
    uint16_t addr =
        nnn + chip8->variable_register[chip8->config.modern_jump ? nib_x : 0x0];
    chip8->program_counter = addr;
    break;
  }
  // random number
  case 0xC: {
    uint8_t random_byte = (uint8_t)(rand() % 256);
    chip8->variable_register[nib_x] = random_byte & nn;
    break;
  }
  // DISPLAY instruction
  case 0xD: {
    uint8_t x = chip8->variable_register[nib_x] % 64;
    uint8_t y = chip8->variable_register[nib_y] % 32;
    chip8->variable_register[0xF] = 0;
    for (uint8_t row = 0; row < nib_n; row++) {
      // oob on y-axis check
      if ((y + row) >= 32) {
        break;
      }
      // mem bounds check
      if (nib_n + chip8->i_reg >= sizeof(chip8->memory)) {
        return STATUS_ERR_INVALID;
      }
      // gets nth bye of sprite data at mem addr i_reg
      uint8_t sprite_data = chip8->memory[chip8->i_reg + row];
      for (uint8_t col = 0; col < 8; col++) {
        // oob on x-axis check
        if ((x + col) >= 64) {
          break;
        }
        // current pixel in sprite row
        if ((sprite_data & (0x80 >> col)) != 0) {
          // pixel at x y coord.
          if (chip8->display[x + col + ((y + row) * 64)] == 1) {
            chip8->variable_register[0xF] = 1;
          }
          chip8->display[x + col + ((y + row) * 64)] ^= 1;
        }
      }
    }
    break;
  }
  // Skip if keys!
  case 0xE:
    switch (nn) {
      // skip if key in VX is pressed
    case 0x9E: {
      uint8_t key = chip8->variable_register[nib_x];
      if (key < 16) {
        if (chip8->keys[key] == 1) {
          chip8->program_counter += 2;
        }
      }
      break;
    }
    // skip if key in VX is NOT pressed
    case 0xA1: {
      uint8_t key = chip8->variable_register[nib_x];
      if (key < 16) {
        if (chip8->keys[key] != 1) {
          chip8->program_counter += 2;
        }
      }
    } break;
    }
    break;

  // many things
  case 0xF:
    switch (nn) {
    // Timer stuff
    case 0x07:
      chip8->variable_register[nib_x] = chip8->delay_timer;
      break;
    case 0x15:
      chip8->delay_timer = chip8->variable_register[nib_x];
      break;
    case 0x18:
      chip8->sound_timer = chip8->variable_register[nib_x];
      break;

    // add to index
    case 0x1E: {
      uint16_t acc = chip8->variable_register[nib_x] + chip8->i_reg;
      chip8->i_reg = acc;
      // check for carry flag overflow
      chip8->variable_register[0xF] = (acc > 0xFFF);
    }; break;
    // get key
    case 0x0A: {
      // nothing is pressed and awaiting a key
      if (chip8->key_pressed == -1) {
        for (uint8_t i = 0; i < 16; i++) {
          if (chip8->keys[i] == 1) {
            chip8->key_pressed = i;
            break;
          }
        }
        // key has been released
      } else if (chip8->keys[chip8->key_pressed] == 0) {
        chip8->variable_register[nib_x] = chip8->key_pressed;
        chip8->key_pressed = -1;
        break;
      }
      // no key pressed, decrement pc
      chip8->program_counter -= 2;
    } break;

    // font character
    case 0x29: {
      uint8_t font_char = chip8->variable_register[nib_x] & 0x0F;
      chip8->i_reg = FONT_BASE_ADDR + (font_char * FONT_CHAR_SIZE);
    } break;

    // binary decimal conversion
    case 0x33: {
      // OOB check
      if (2 + chip8->i_reg >= sizeof(chip8->memory)) {
        return STATUS_ERR_INVALID;
      }
      uint8_t byte = chip8->variable_register[nib_x];
      chip8->memory[chip8->i_reg] = (byte / 100) % 10;
      chip8->memory[chip8->i_reg + 1] = (byte / 10) % 10;
      chip8->memory[chip8->i_reg + 2] = byte % 10;
    } break;
      // store and load memory
      // NOTE: consider configuring these for old games
    case 0x55: {
      // OOB check
      if (nib_x + chip8->i_reg >= sizeof(chip8->memory)) {
        return STATUS_ERR_INVALID;
      }
      for (uint8_t i = 0; i <= nib_x; i++) {
        chip8->memory[chip8->i_reg + i] = chip8->variable_register[i];
      }
    } break;
    case 0x65: {
      // OOB check
      if (nib_x + chip8->i_reg >= sizeof(chip8->memory)) {
        return STATUS_ERR_INVALID;
      }
      for (uint8_t i = 0; i <= nib_x; i++) {
        chip8->variable_register[i] = chip8->memory[chip8->i_reg + i];
      }
    } break;
    }
    break;
  }

  return STATUS_OK;
}

status_t draw_display(chip8_t *chip8, uint16_t pixel_buffer[]) {
  // drawing what's in the chip8 display?
  for (size_t i = 0; i < 2048; i++) {
    pixel_buffer[i] = chip8->display[i] ? 0x8841 : 0x0000;
  }
  return STATUS_OK;
}

status_t update_timers(chip8_t *chip8) {
  if (chip8->delay_timer > 0) {
    chip8->delay_timer--;
  }
  if (chip8->sound_timer > 0) {
    chip8->sound_timer--;
  }
  return STATUS_OK;
}
