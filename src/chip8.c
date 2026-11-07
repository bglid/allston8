#include "chip8.h"
#include "status.h"
#include <stdint.h>

status_t init_chip8(chip8_t *chip8) {
  if (chip8 == NULL) {
    return STATUS_ERR_NULL;
  }

  return STATUS_OK;
}

status_t fetch(chip8_t *chip8, uint16_t *instruction) {
  // TODO: refactor this
  uint8_t instr1 = *(chip8->program_counter);
  chip8->program_counter++;
  uint8_t instr2 = *(chip8->program_counter);
  chip8->program_counter++;

  *instruction = instr1 & instr2;
  return STATUS_OK;
}
