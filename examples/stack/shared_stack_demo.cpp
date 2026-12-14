#include <stdio.h>
#include <stdlib.h>

#include "ds/stack/shared_stack.hpp"

using ds::SharedStack;
using ds::SharedStackSide;
using ds::Status;

int main()
{
    SharedStack stack;
    int value = 0;

    if (stack.push(SharedStackSide::LEFT, 10) != Status::OK ||
        stack.push(SharedStackSide::LEFT, 20) != Status::OK ||
        stack.push(SharedStackSide::RIGHT, 90) != Status::OK ||
        stack.push(SharedStackSide::RIGHT, 80) != Status::OK)
    {
        fputs("Push failed.\n", stderr);
        return EXIT_FAILURE;
    }

    if (stack.peek(SharedStackSide::LEFT, &value) != Status::OK)
    {
        return EXIT_FAILURE;
    }
    printf("left top: %d\n", value); /* 20 */

    if (stack.peek(SharedStackSide::RIGHT, &value) != Status::OK)
    {
        return EXIT_FAILURE;
    }
    printf("right top: %d\n", value); /* 80 */

    if (stack.pop(SharedStackSide::LEFT, &value) != Status::OK)
    {
        return EXIT_FAILURE;
    }
    printf("left pop: %d\n", value); /* 20 */

    if (stack.pop(SharedStackSide::RIGHT, &value) != Status::OK)
    {
        return EXIT_FAILURE;
    }
    printf("right pop: %d\n", value); /* 80 */

    printf("left size: %zu, right size: %zu\n", stack.left_size(), stack.right_size());

    stack.clear();
    return EXIT_SUCCESS;
}
