#include "chip8.h"
#include "stack.h"
#include "status.h"
#include <stdint.h>
#include <stdio.h>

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

// TODO(ben) consider doing this in macro
status_t decode(chip8_t *chip8, uint16_t opcode) {
  uint8_t nib1 = (opcode & 0xF000) >> 12;
  uint8_t nib2 = (opcode & 0x0F00) >> 8;
  uint8_t nib3 = (opcode & 0x00F0) >> 4;
  uint8_t nib4 = (opcode & 0x000F);

  printf("nib1: %x\n", nib1);
  printf("nib2: %x\n", nib2);
  printf("nib3: %x\n", nib3);
  printf("nib4: %x\n", nib4);
  return STATUS_OK;
}
