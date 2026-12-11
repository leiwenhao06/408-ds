#include <stdio.h>
#include <stdlib.h>

#include "ds/stack/linked_stack.h"

int main(void)
{
    LinkedStack stack;
    int value = 0;

    if (linked_stack_init(&stack) != DS_OK)
    {
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= 3; ++i)
    {
        if (linked_stack_push(&stack, i * 10) != DS_OK)
        {
            fputs("Push failed.\n", stderr);
            linked_stack_destroy(&stack);
            return EXIT_FAILURE;
        }
    }

    /* From top to bottom: 30 -> 20 -> 10 -> NULL. */
    printf("size: %zu\n", stack.size);

    if (linked_stack_peek(&stack, &value) != DS_OK)
    {
        linked_stack_destroy(&stack);
        return EXIT_FAILURE;
    }
    printf("top: %d\n", value);

    while (stack.size > 0)
    {
        if (linked_stack_pop(&stack, &value) != DS_OK)
        {
            linked_stack_destroy(&stack);
            return EXIT_FAILURE;
        }
        printf("pop: %d\n", value);
    }

    if (linked_stack_pop(&stack, &value) == DS_ERR_EMPTY)
    {
        puts("stack is empty");
    }

    linked_stack_destroy(&stack);
    return EXIT_SUCCESS;
}
