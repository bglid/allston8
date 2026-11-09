#ifndef SRC_STACK_H_
#define SRC_STACK_H_

#include "status.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// TODO: Save this for personal API of C - STACK, but simplify for this project

// node struct for stack
typedef struct stack_node {
  struct stack_node *next;
  uint16_t value;
} stack_node_t;

typedef struct stack {
  size_t size;
  stack_node_t *head;
} stack_t;

// Create stacknode
status_t create_node(stack_node_t **node, uint16_t value);
// Destroy stacknode
status_t destroy_node(stack_node_t *node);

// Create stack struct
status_t create_stack(stack_t **stack);

// Destroy stack struct
status_t destroy_stack(stack_t *stack);

// Push a value onto the stack
status_t push(stack_t *stack, uint16_t item);

// Pop a value off the stack
status_t pop(stack_t *stack, uint16_t *out_value);

// Return item at top of stack without removing it
status_t peek(stack_t *stack, uint16_t *out_value);

// Return value of whether the stack is empty or not
status_t is_empty(stack_t *stack, uint8_t *out_val);

#endif // SRC_STACK_H_
