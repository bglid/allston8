#ifndef CHIP8_H
#define CHIP8_H

#include "stack.h"
#include "status.h"
#include <stdint.h>

// config for handling ambiguous instructions
typedef struct {
  uint8_t modern_shift;
} config_t;

// Main chip8 data structure. Holds required specs for chip8 interpreter
// TODO: pack the struct better for alignment
typedef struct {
  uint8_t memory[4096];
  uint8_t display[64 * 32];
  uint8_t variable_register[16];
  stack_t stack;
  uint16_t program_counter;
  uint16_t i_reg;
  uint8_t delay_timer;
  uint8_t sound_timer;
  config_t config;
} chip8_t;

// Initializes chip8 struct, add config or something
status_t init_chip8(chip8_t *chip8, config_t *config);

// loads rom from file path
status_t load_rom(chip8_t *chip8, const char *filename);

// Read opcode instruction PC is pointing at & increment PC by 2
status_t fetch(chip8_t *chip8, uint16_t *opcode);

// Decode current instruction for chip8
status_t decode(chip8_t *chip8, uint16_t opcode);

#endif // CHIP8_H
