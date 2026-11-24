#include <assert.h>
#include <stdint.h>

#include "stack.h"

static void test_init_stack(void) {
  stack_t test_stack;
  init_stack(&test_stack);

  assert(test_stack.stack_pointer == 0);

  // test with stack that's already been used
  push(&test_stack, 0x100);
  push(&test_stack, 0x100);
  assert(test_stack.stack_pointer == 2);

  // re-init
  init_stack(&test_stack);
  assert(test_stack.stack_pointer == 0);
}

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

static void test_is_empty(void) {
  stack_t test_stack;
  init_stack(&test_stack);
  bool res;
  is_empty(&test_stack, &res);
  assert(res == true);

  push(&test_stack, 0x200);
  is_empty(&test_stack, &res);
  assert(res == false);
}

int main(void) {
  test_init_stack();
  test_push_pop();
  return 0;
}
