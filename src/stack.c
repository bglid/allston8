#include "stack.h"
#include <stdlib.h>

status_t create_node(stack_node_t **node, uint16_t value) {
  // Validate pointer to pointer is valid
  if (node == NULL) {
    return STATUS_ERR_NULL;
  }

  *node = malloc(sizeof(stack_node_t));

  if (*node == NULL) {
    return STATUS_ERR_ALLOC;
  }

  (*node)->next = NULL;
  (*node)->value = value;

  return STATUS_OK;
}

status_t destroy_node(stack_node_t *node) {
  if (node == NULL) {
    return STATUS_ERR_NULL;
  }

  free(node);
  return STATUS_OK;
}

status_t create_stack(stack_t **stack) {
  // validate double pointer
  if (stack == NULL) {
    return STATUS_ERR_NULL;
  }

  *stack = malloc(sizeof(stack_t));

  if (*stack == NULL) {
    return STATUS_ERR_ALLOC;
  }

  (*stack)->head = NULL;
  (*stack)->size = 0;
  return STATUS_OK;
}

status_t destroy_stack(stack_t *stack) {
  if (stack == NULL) {
    return STATUS_ERR_NULL;
  }
  // free remaining nodes
  stack_node_t *curr = stack->head;
  while (curr) {
    stack_node_t *tmp = curr->next;
    destroy_node(curr);
    curr = tmp;
  }

  free(stack);
  return STATUS_OK;
}

status_t push(stack_t *stack, uint16_t item) {
  // Check if stack is NULL
  if (stack == NULL) {
    return STATUS_ERR_NULL;
  }

  stack_node_t *node = NULL;
  status_t node_status = create_node(&node, item);
  if (node_status != STATUS_OK) {
    return node_status;
  }

  // No nodes yet
  if (stack->head == NULL) {
    stack->head = node;
  } else {
    // else pushing onto actual stack
    stack_node_t *tmp = stack->head;
    stack->head = node;
    stack->head->next = tmp;
  }
  // TODO: MAke this and other things static since we should nknow this
  stack->size++;
  return STATUS_OK;
}

status_t pop(stack_t *stack, uint16_t *out_value) {
  if (stack == NULL || out_value == NULL) {
    return STATUS_ERR_NULL;
  }

  // check for empty
  if (stack->size == 0) {
    return STATUS_ERR_EMPTY;
  }

  // check for only head
  // I think this and below can be refactored together TODO
  if (stack->size == 1) {
    *out_value = stack->head->value;
    destroy_node(stack->head);
    stack->head = NULL;
    stack->size--;
    return STATUS_OK;
  }

  stack_node_t *h = stack->head;
  *out_value = h->value;
  if (stack->head->next != NULL) {
    stack->head = h->next;
    h->next = NULL;
  }

  // not sure this is correct!
  destroy_node(h);
  stack->size--;

  return STATUS_OK;
}

status_t peek(stack_t *stack, uint16_t *out_value) {
  if (stack == NULL || out_value == NULL) {
    return STATUS_ERR_NULL;
  }

  // check for empty
  if (stack->size == 0) {
    return STATUS_ERR_EMPTY;
  }
  *out_value = stack->head->value;
  return STATUS_OK;
}

status_t is_empty(stack_t *stack, uint8_t *out_val) {
  if (stack == NULL) {
    return STATUS_ERR_NULL;
  }
  // separating for easier debugging
  if (out_val == NULL) {
    return STATUS_ERR_NULL;
  }
  if (stack->size > 0) {
    *out_val = 0;
    return STATUS_OK;
  }
  *out_val = 1;
  return STATUS_OK;
}
