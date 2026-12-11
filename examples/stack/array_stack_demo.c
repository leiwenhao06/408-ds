#include <stdio.h>
#include <stdlib.h>

#include "ds/stack/array_stack.h"

int main(void)
{
    ArrayStack stack;
    int value = 0;

    if (array_stack_init(&stack) != DS_OK)
    {
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= 3; ++i)
    {
        if (array_stack_push(&stack, i * 10) != DS_OK)
        {
            fputs("Push failed.\n", stderr);
            return EXIT_FAILURE;
        }
    }

    /* From bottom to top, the stack now contains 10, 20, 30. */
    printf("size: %zu\n", stack.size);

    if (array_stack_peek(&stack, &value) != DS_OK)
    {
        return EXIT_FAILURE;
    }
    printf("top: %d\n", value);

    while (stack.size > 0)
    {
        if (array_stack_pop(&stack, &value) != DS_OK)
        {
            return EXIT_FAILURE;
        }
        printf("pop: %d\n", value);
    }

    if (array_stack_pop(&stack, &value) == DS_ERR_EMPTY)
    {
        puts("stack is empty");
    }

    return EXIT_SUCCESS;
}
