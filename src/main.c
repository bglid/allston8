#include <stdint.h>
#include <stdio.h>

#include "chip8.h"
#include "stack.h"
#include "status.h"

int main() {
  // tests
  chip8_t chip8_test;
  // chip8_test.memory[0] = 0;
  printf("Hello a8\n");
  // just lookin at the display idk
  for (int i = 0; i < (64 * 32); i++) {
    if (i % 8 == 0) {
      chip8_test.display[i] = 0x1;
    } else {
      chip8_test.display[i] = 0x0;
    }
  }
  for (int i = 0; i < (64 * 32); i++) {
    if (i % 64 == 0) {
      printf("\n");
    }
    if (chip8_test.display[i] == 0x1) {
      printf("*");
    } else {
      printf("-");
    }
  }
  printf("\n");

  printf("STACK TEST\n");
  // TODO: reconsider this stack API
  // Not sure I like the unit like result for creating the stack
  // Also maybe the malloc is unecessary for this use-case. But can save stack
  stack_t *test_stack = NULL;
  uint16_t pop_test;
  status_t create_res = create_stack(&test_stack);
  if (create_res != STATUS_OK) {
    return 1;
  }
  chip8_test.stack = *test_stack;
  if (push(&chip8_test.stack, 0xBF) == STATUS_OK) {
    if (pop(&chip8_test.stack, &pop_test) == STATUS_OK) {
      printf("RES of PUSH + POP: %u\n", pop_test);
    }
  }
  destroy_stack(test_stack);
  return 0;
}
