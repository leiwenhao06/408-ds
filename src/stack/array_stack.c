#include "ds/stack/array_stack.h"

DsStatus array_stack_init(ArrayStack *stack)
{
    if (stack == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    stack->size = 0;
    return DS_OK;
}

void array_stack_clear(ArrayStack *stack)
{
    if (stack != NULL)
    {
        stack->size = 0;
    }
}

DsStatus array_stack_push(ArrayStack *stack, int value)
{
    if (stack == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (stack->size == ARRAY_STACK_CAPACITY)
    {
        return DS_ERR_FULL;
    }

    stack->data[stack->size] = value;
    ++stack->size;

    return DS_OK;
}

DsStatus array_stack_pop(ArrayStack *stack, int *out_value)
{
    if (stack == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (stack->size == 0)
    {
        return DS_ERR_EMPTY;
    }

    --stack->size;

    if (out_value != NULL)
    {
        *out_value = stack->data[stack->size];
    }

    return DS_OK;
}

DsStatus array_stack_peek(const ArrayStack *stack, int *out_value)
{
    if (stack == NULL || out_value == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (stack->size == 0)
    {
        return DS_ERR_EMPTY;
    }

    *out_value = stack->data[stack->size - 1];
    return DS_OK;
}
