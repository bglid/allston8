#include <stdint.h>
#include <stdio.h>

#include "chip8.h"
#include "stack.h"
#include "status.h"

// int main() {
//   printf("STACK TEST\n");
//   // TODO: reconsider this stack API
//   // Not sure I like the unit like result for creating the stack
//   // Also maybe the malloc is unecessary for this use-case. But can save
//   stack stack_t *test_stack = NULL; uint16_t pop_test; status_t create_res =
//   create_stack(&test_stack); if (create_res != STATUS_OK) {
//     return 1;
//   }
//   chip8_test.stack = *test_stack;
//   if (push(&chip8_test.stack, 0xBF) == STATUS_OK) {
//     if (pop(&chip8_test.stack, &pop_test) == STATUS_OK) {
//       printf("RES of PUSH + POP: %u\n", pop_test);
//     }
//   }
//   destroy_stack(test_stack);
//   return 0;
// }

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

      if (decode(&test_chip8, test_instruction) != STATUS_OK) {
        return 1;
      }
    }

    // Decode

    // Excecute
  }

  return 0;
}
