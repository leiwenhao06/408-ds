#ifndef DS_STACK_LINKED_STACK_H
#define DS_STACK_LINKED_STACK_H

#include <stddef.h>

#include "ds/common/status.h"

typedef struct LinkedStackNode
{
    int data;
    struct LinkedStackNode *next;
} LinkedStackNode;

typedef struct
{
    LinkedStackNode *top;
    size_t size;
} LinkedStack;

/* Initialize an unused or previously destroyed stack. */
DsStatus linked_stack_init(LinkedStack *stack);

/* Free all nodes; the stack remains ready for reuse. */
void linked_stack_clear(LinkedStack *stack);
void linked_stack_destroy(LinkedStack *stack);

DsStatus linked_stack_push(LinkedStack *stack, int value);

/* out_value may be NULL to discard the popped value. */
DsStatus linked_stack_pop(LinkedStack *stack, int *out_value);

/* Read the top without popping; out_value must not be NULL. */
DsStatus linked_stack_peek(const LinkedStack *stack, int *out_value);

#endif
