#include <stdio.h>
#include <stdlib.h>

#include "ds/stack/linked_stack.hpp"

using ds::LinkedStack;
using ds::Status;

int main()
{
    LinkedStack stack;
    int value = 0;

    for (int i = 1; i <= 3; ++i)
    {
        if (stack.push(i * 10) != Status::OK)
        {
            fputs("Push failed.\n", stderr);

            return EXIT_FAILURE;
        }
    }

    /* From top to bottom: 30 -> 20 -> 10 -> nullptr. */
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
