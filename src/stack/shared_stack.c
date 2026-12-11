#include "ds/stack/shared_stack.h"

DsStatus shared_stack_init(SharedStack *stack)
{
    if (stack == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    stack->left_size = 0;
    stack->right_size = 0;
    return DS_OK;
}

void shared_stack_clear(SharedStack *stack)
{
    if (stack != NULL)
    {
        stack->left_size = 0;
        stack->right_size = 0;
    }
}

DsStatus shared_stack_push(SharedStack *stack, SharedStackSide side, int value)
{
    if (stack == NULL || (side != SHARED_STACK_LEFT && side != SHARED_STACK_RIGHT))
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (stack->left_size + stack->right_size == SHARED_STACK_CAPACITY)
    {
        return DS_ERR_FULL;
    }

    if (side == SHARED_STACK_LEFT)
    {
        stack->data[stack->left_size] = value;
        ++stack->left_size;
    }
    else
    {
        size_t index = SHARED_STACK_CAPACITY - 1 - stack->right_size;
        stack->data[index] = value;
        ++stack->right_size;
    }

    return DS_OK;
}

DsStatus shared_stack_pop(SharedStack *stack, SharedStackSide side, int *out_value)
{
    if (stack == NULL || (side != SHARED_STACK_LEFT && side != SHARED_STACK_RIGHT))
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (side == SHARED_STACK_LEFT)
    {
        if (stack->left_size == 0)
        {
            return DS_ERR_EMPTY;
        }

        --stack->left_size;

        if (out_value != NULL)
        {
            *out_value = stack->data[stack->left_size];
        }
    }
    else
    {
        if (stack->right_size == 0)
        {
            return DS_ERR_EMPTY;
        }

        --stack->right_size;
        size_t index = SHARED_STACK_CAPACITY - 1 - stack->right_size;

        if (out_value != NULL)
        {
            *out_value = stack->data[index];
        }
    }

    return DS_OK;
}

DsStatus shared_stack_peek(const SharedStack *stack, SharedStackSide side, int *out_value)
{
    if (stack == NULL || out_value == NULL ||
        (side != SHARED_STACK_LEFT && side != SHARED_STACK_RIGHT))
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (side == SHARED_STACK_LEFT)
    {
        if (stack->left_size == 0)
        {
            return DS_ERR_EMPTY;
        }

        *out_value = stack->data[stack->left_size - 1];
    }
    else
    {
        if (stack->right_size == 0)
        {
            return DS_ERR_EMPTY;
        }

        size_t index = SHARED_STACK_CAPACITY - stack->right_size;
        *out_value = stack->data[index];
    }

    return DS_OK;
}
