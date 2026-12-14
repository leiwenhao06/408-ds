#include <stdio.h>
#include <stdlib.h>

#include "ds/stack/array_stack.hpp"

using ds::ArrayStack;
using ds::Status;

int main()
{
    ArrayStack stack;
    int value = 0;

    for (int i = 1; i <= 3; ++i)
    {
        if (stack.push(i * 10) != Status::OK)
        {
            fputs("Push failed.\n", stderr);
            return EXIT_FAILURE;
        }
    }

    /* From bottom to top, the stack now contains 10, 20, 30. */
    printf("size: %zu\n", stack.size());

    if (stack.peek(&value) != Status::OK)
    {
        return EXIT_FAILURE;
    }
    printf("top: %d\n", value);

    while (stack.size() > 0)
    {
        if (stack.pop(&value) != Status::OK)
        {
            return EXIT_FAILURE;
        }
        printf("pop: %d\n", value);
    }

    if (stack.pop(&value) == Status::EMPTY)
    {
        puts("stack is empty");
    }

    return EXIT_SUCCESS;
}
