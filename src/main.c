#include <stdint.h>
#include <stdio.h>

#include "chip8.h"
#include "stack.h"
#include "status.h"

int main(int argc, char *argv[]) {
  // temp for now
  (void)argc;
  (void)argv;

  // test new chip8
  chip8_t test_chip8 = init_chip8();
  test_chip8.memory[0x200] = 0x00;
  test_chip8.memory[0x201] = 0xE0;
  test_chip8.memory[0x202] = 0x1F;
  test_chip8.memory[0x203] = 0xFF;

  // main loop for running chip8 interpreter/emu
  printf("Welcome to allston8\n");
  // while (1) {
  for (int i = 0; i < 2; i++) {
    // Fetch
    uint16_t test_instruction = 0;

    if (fetch(&test_chip8, &test_instruction) == STATUS_OK) {
      printf("Test instr: %x\n", test_instruction);

      // Decode
      if (decode(&test_chip8, test_instruction) != STATUS_OK) {
        return 1;
      }
    }

    // Excecute
  }

  return 0;
}
