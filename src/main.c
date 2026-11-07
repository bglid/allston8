#include <stdint.h>
#include <stdio.h>

#include "chip8.h"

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
  chip8_t test_chip8;
  uint16_t test_inst = 0x1101;

  // main loop for running chip8 interpreter/emu
  printf("Welcome to allston8\n");
  while (1) {
    // Fetch
    if (fetch(&test_chip8, &test_inst) != STATUS_OK) {
      return 1;
    }

    // Decode

    // Excecute
  }
  return 0;
}
