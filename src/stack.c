#include "stack.h"
#include <stdlib.h>

status_t init_stack(stack_t *stack) {
  if (stack == NULL) {
    return STATUS_ERR_NULL;
  }

  stack->stack_pointer = 0;

  return STATUS_OK;
}

status_t push(stack_t *stack, uint16_t item) {
  // Check if stack is NULL
  if (stack == NULL) {
    return STATUS_ERR_NULL;
  }

  if (stack->stack_pointer >= CHIP8_STACK_CAPACITY) {
    return STATUS_ERR_FULL;
  }

  stack->data[stack->stack_pointer++] = item;
  return STATUS_OK;
}

status_t pop(stack_t *stack, uint16_t *out_value) {
  if (stack == NULL || out_value == NULL) {
    return STATUS_ERR_NULL;
  }

  // check for empty
  if (stack->stack_pointer == 0) {
    return STATUS_ERR_EMPTY;
  }

  // TODO(ben) (Check if we have some potential memory corruption here)
  // decrement stack pointer FIRST
  stack->stack_pointer--;
  *out_value = stack->data[stack->stack_pointer];
  // setting back to 0
  stack->data[stack->stack_pointer] = 0;
  return STATUS_OK;
}

status_t peek(stack_t *stack, uint16_t *out_value) {
  if (stack == NULL || out_value == NULL) {
    return STATUS_ERR_NULL;
  }

  // check for empty
  if (stack->stack_pointer == 0) {
    return STATUS_ERR_EMPTY;
  }
  *out_value = stack->data[stack->stack_pointer - 1];
  return STATUS_OK;
}

status_t is_empty(stack_t *stack, bool *out_val) {
  if (stack == NULL) {
    return STATUS_ERR_NULL;
  }
  // separating for easier debugging
  if (out_val == NULL) {
    return STATUS_ERR_NULL;
  }
  if (stack->stack_pointer > 0) {
    *out_val = false;
    return STATUS_OK;
  }
  *out_val = true;
  return STATUS_OK;
}
