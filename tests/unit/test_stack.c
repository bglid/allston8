#include <assert.h>
#include <stdint.h>

#include "stack.h"

static void test_push_pop(void) {
  stack_t stack = {0};
  stack.stack_pointer = 0;
  uint16_t value;

  assert(push(&stack, 0x200) == STATUS_OK);
  assert(push(&stack, 0x400) == STATUS_OK);

  assert(pop(&stack, &value) == STATUS_OK);
  assert(value == 0x400);

  assert(pop(&stack, &value) == STATUS_OK);
  assert(value == 0x200);

  assert(pop(&stack, &value) == STATUS_ERR_EMPTY);
}

int main(void) {
  test_push_pop();
  return 0;
}
