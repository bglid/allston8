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
    printf("Error in stack init");
    return STATUS_ERR_INVALID;
  }

  // only need to explicitly set pc
  chip8->program_counter = 0x200;
  return STATUS_OK;
}

status_t fetch(chip8_t *chip8, uint16_t *output_opcode) {
  if (chip8 == NULL || output_opcode == NULL) {
    printf("NULL ERR");
    return STATUS_ERR_NULL;
  }

  // bounds check for pc
  if (chip8->program_counter >= sizeof(chip8->memory) - 1) {
    printf("INVALID ERR");
    return STATUS_ERR_INVALID;
  }

  *output_opcode = (chip8->memory[chip8->program_counter] << 8) |
                   chip8->memory[chip8->program_counter + 1];
  chip8->program_counter += 2;
  printf("full instr %x\n-----------\n", *output_opcode);
  return STATUS_OK;
}

status_t decode(chip8_t *chip8, uint16_t opcode) {
  uint8_t nib1 = NIBBLE_1(opcode);
  uint8_t nib2 = NIBBLE_X(opcode);
  uint8_t nib3 = NIBBLE_Y(opcode);
  uint8_t nib4 = NIBBLE_N(opcode);

  // TODO(ben) consider a macro for the cases in a diff header
  switch (nib1) {
  case 0x0:
    switch (nib3) {
    case 0xE:
      switch (nib4) {
      // clear screen
      case 0x0:
        printf("clear screen\n");
        memset(chip8->display, 0, sizeof(chip8->display));
        break;
      }
      break;
    }
    break;
  // jump: 1NNN
  case 0x1:
    chip8->program_counter = (0x0 << 12) | (nib2 << 8) | (nib3 << 4) | nib4;
    break;
  }

  return STATUS_OK;
}
