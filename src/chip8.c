#include "chip8.h"
#include "stack.h"
#include "status.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// decode macros for getting nibbles
#define NIBBLE_1(opcode) ((opcode & 0xF000) >> 12)
#define NIBBLE_X(opcode) ((opcode & 0x0F00) >> 8)
#define NIBBLE_Y(opcode) ((opcode & 0x00F0) >> 4)
#define NIBBLE_N(opcode) ((opcode & 0x000F))
#define NIBBLE_NN(opcode) ((opcode & 0x00FF))
#define NIBBLE_NNN(opcode) ((opcode & 0x0FFF))

status_t init_chip8(chip8_t *chip8) {
  if (chip8 == NULL) {
    return STATUS_ERR_NULL;
  }
  *chip8 = (chip8_t){0};

  if (init_stack(&chip8->stack) != STATUS_OK) {
    return STATUS_ERR_INVALID;
  }

  // only need to explicitly set pc
  chip8->program_counter = 0x200;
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
  uint8_t nib1 = NIBBLE_1(opcode);
  uint8_t nib2 = NIBBLE_X(opcode);
  uint8_t nib3 = NIBBLE_Y(opcode);
  uint8_t nib4 = NIBBLE_N(opcode);
  uint8_t nn = NIBBLE_NN(opcode);
  uint16_t nnn = NIBBLE_NNN(opcode);

  // TODO(ben) consider a macro for the cases in a diff header
  switch (nib1) {
  case 0x0:
    switch (nib3) {
    case 0xE:
      switch (nib4) {
      // clear screen
      case 0x0:
        memset(chip8->display, 0, sizeof(chip8->display));
        break;
      // return from subroutine
      // TODO(ben) starting with safe, but can do a refactor to direct pop
      case 0xE:
        uint16_t popped_output;
        if ((pop(&chip8->stack, &popped_output)) == STATUS_OK) {
          chip8->program_counter = popped_output;
        } else {
          return STATUS_ERR_INVALID;
        }
        break;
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
  }

  return STATUS_OK;
}
