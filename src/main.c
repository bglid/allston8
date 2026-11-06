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
  uint16_t *pop_test = 0;
  if (push(&chip8_test.stack, 0x01) == STATUS_OK) {
    status_t pop_res = pop(&chip8_test.stack, pop_test);
    if (pop_res == STATUS_OK) {
      printf("RES of PUSH + POP: %u\n", *pop_test);
    }
  }
  return 0;
}
