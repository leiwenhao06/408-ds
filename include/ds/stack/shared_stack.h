#ifndef DS_STACK_SHARED_STACK_H
#define DS_STACK_SHARED_STACK_H

#include <stddef.h>

#include "ds/common/status.h"

#define SHARED_STACK_CAPACITY 100

typedef enum
{
    SHARED_STACK_LEFT,
    SHARED_STACK_RIGHT
} SharedStackSide;

typedef struct
{
    int data[SHARED_STACK_CAPACITY];
    size_t left_size;
    size_t right_size;
} SharedStack;

/* Initialize both stacks. */
DsStatus shared_stack_init(SharedStack *stack);

/* Clear both stacks without releasing the array. */
void shared_stack_clear(SharedStack *stack);

/* Push a value onto the selected stack. */
DsStatus shared_stack_push(SharedStack *stack, SharedStackSide side, int value);

/* Pop a value; out_value may be NULL to discard it. */
DsStatus shared_stack_pop(SharedStack *stack, SharedStackSide side, int *out_value);

/* Read the top value without popping; out_value must not be NULL. */
DsStatus shared_stack_peek(const SharedStack *stack, SharedStackSide side, int *out_value);

#endif
