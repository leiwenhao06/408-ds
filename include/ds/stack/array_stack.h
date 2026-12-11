#ifndef DS_STACK_ARRAY_STACK_H
#define DS_STACK_ARRAY_STACK_H

#include <stddef.h>

#include "ds/common/status.h"

#define ARRAY_STACK_CAPACITY 100

typedef struct
{
    int data[ARRAY_STACK_CAPACITY];
    size_t size;
} ArrayStack;

/* Initialization and clearing reset size to zero. */
DsStatus array_stack_init(ArrayStack *stack);
void array_stack_clear(ArrayStack *stack);

/* Push a value; return DS_ERR_FULL when the stack is full. */
DsStatus array_stack_push(ArrayStack *stack, int value);

/* Pop a value; out_value may be NULL to discard it. */
DsStatus array_stack_pop(ArrayStack *stack, int *out_value);

/* Read the top without popping; out_value must not be NULL. */
DsStatus array_stack_peek(const ArrayStack *stack, int *out_value);

#endif
