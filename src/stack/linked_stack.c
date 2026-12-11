#include "ds/stack/linked_stack.h"

#include <stdlib.h>

DsStatus linked_stack_init(LinkedStack *stack)
{
    if (stack == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    stack->top = NULL;
    stack->size = 0;
    return DS_OK;
}

void linked_stack_clear(LinkedStack *stack)
{
    if (stack == NULL)
    {
        return;
    }

    LinkedStackNode *current = stack->top;

    while (current != NULL)
    {
        LinkedStackNode *next = current->next;
        free(current);
        current = next;
    }

    stack->top = NULL;
    stack->size = 0;
}

void linked_stack_destroy(LinkedStack *stack)
{
    linked_stack_clear(stack);
}

DsStatus linked_stack_push(LinkedStack *stack, int value)
{
    if (stack == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    LinkedStackNode *node = malloc(sizeof(*node));

    if (node == NULL)
    {
        return DS_ERR_ALLOC;
    }

    node->data = value;
    node->next = stack->top;
    stack->top = node;
    ++stack->size;

    return DS_OK;
}

DsStatus linked_stack_pop(LinkedStack *stack, int *out_value)
{
    if (stack == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (stack->top == NULL)
    {
        return DS_ERR_EMPTY;
    }

    LinkedStackNode *removed = stack->top;

    if (out_value != NULL)
    {
        *out_value = removed->data;
    }

    stack->top = removed->next;
    free(removed);
    --stack->size;

    return DS_OK;
}

DsStatus linked_stack_peek(const LinkedStack *stack, int *out_value)
{
    if (stack == NULL || out_value == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (stack->top == NULL)
    {
        return DS_ERR_EMPTY;
    }

    *out_value = stack->top->data;
    return DS_OK;
}
