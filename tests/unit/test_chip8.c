#include <assert.h>
#include <stdint.h>

#include "chip8.h"

static void test_init(void) {
  stack_t stack = {0};
  chip8_t chip8 = {0};
}

static void test_fetch(void) {
  //
  ...
}

static void test_decode(void) {
  //
  ...
}

int main(void) {
  test_init();
  test_fetch();
  test_decode();
  return 0;
}
