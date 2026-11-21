#ifndef SRC_STACK_H_
#define SRC_STACK_H_

#include "status.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CHIP8_STACK_CAPACITY 16 // 16 entries, well beyond rec of 2

typedef struct stack {
  uint16_t data[CHIP8_STACK_CAPACITY];
  uint8_t stack_pointer;
} stack_t;

// Init stack struct
status_t init_stack(stack_t *stack);

// Push a value onto the stack
status_t push(stack_t *stack, uint16_t item);

// Pop a value off the stack
status_t pop(stack_t *stack, uint16_t *out_value);

// Return item at top of stack without removing it
status_t peek(stack_t *stack, uint16_t *out_value);

// Return value of whether the stack is empty or not
status_t is_empty(stack_t *stack, uint8_t *out_val);

#endif // SRC_STACK_H_
