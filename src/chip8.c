#include "chip8.h"
#include "stack.h"
#include "status.h"
#include <stdint.h>
#include <stdio.h>

chip8_t init_chip8(void) {
  chip8_t chip8 = {0};

  stack_t *stack = {0};
  if (init_stack(stack) != STATUS_OK) {
    printf("Error in stack init");
    return chip8;
  }

  chip8.stack = *stack;
  chip8.program_counter = 0x200;
  chip8.i_reg = 0;
  chip8.delay_timer = 0;
  chip8.sound_timer = 0;

  return chip8;
}

status_t fetch(chip8_t *chip8, uint16_t *opcode) {
  if (chip8 == NULL || opcode == NULL) {
    printf("NULL ERR");
    return STATUS_ERR_NULL;
  }

  // bounds check for pc
  if (chip8->program_counter >= sizeof(chip8->memory) - 1) {
    printf("INVALID ERR");
    return STATUS_ERR_INVALID;
  }

  *opcode = (chip8->memory[chip8->program_counter] << 8) |
            chip8->memory[chip8->program_counter + 1];
  chip8->program_counter += 2;
  printf("full instr %x\n-----------\n", *opcode);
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
