#include <stdio.h>
#include <stdlib.h>

#include "ds/stack/shared_stack.h"

int main(void)
{
    SharedStack stack;
    int value = 0;

    if (shared_stack_init(&stack) != DS_OK)
    {
        return EXIT_FAILURE;
    }

    if (shared_stack_push(&stack, SHARED_STACK_LEFT, 10) != DS_OK ||
        shared_stack_push(&stack, SHARED_STACK_LEFT, 20) != DS_OK ||
        shared_stack_push(&stack, SHARED_STACK_RIGHT, 90) != DS_OK ||
        shared_stack_push(&stack, SHARED_STACK_RIGHT, 80) != DS_OK)
    {
        fputs("Push failed.\n", stderr);
        return EXIT_FAILURE;
    }

    if (shared_stack_peek(&stack, SHARED_STACK_LEFT, &value) != DS_OK)
    {
        return EXIT_FAILURE;
    }
    printf("left top: %d\n", value); /* 20 */

    if (shared_stack_peek(&stack, SHARED_STACK_RIGHT, &value) != DS_OK)
    {
        return EXIT_FAILURE;
    }
    printf("right top: %d\n", value); /* 80 */

    if (shared_stack_pop(&stack, SHARED_STACK_LEFT, &value) != DS_OK)
    {
        return EXIT_FAILURE;
    }
    printf("left pop: %d\n", value); /* 20 */

    if (shared_stack_pop(&stack, SHARED_STACK_RIGHT, &value) != DS_OK)
    {
        return EXIT_FAILURE;
    }
    printf("right pop: %d\n", value); /* 80 */

    printf("left size: %zu, right size: %zu\n", stack.left_size, stack.right_size);

    shared_stack_clear(&stack);
    return EXIT_SUCCESS;
}
