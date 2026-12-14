#include <stdio.h>
#include <stdlib.h>

#include "ds/queue/linked_deque.hpp"

using ds::LinkedDeque;
using ds::Status;

int main()
{
    LinkedDeque deque;
    int value = 0;

    if (deque.push_back(20) != Status::OK || deque.push_front(10) != Status::OK ||
        deque.push_back(30) != Status::OK)
    {
        fputs("Insert failed.\n", stderr);

        return EXIT_FAILURE;
    }

    if (deque.peek_front(&value) != Status::OK)
    {

        return EXIT_FAILURE;
    }
    printf("Front: %d\n", value);

    if (deque.peek_back(&value) != Status::OK)
    {

        return EXIT_FAILURE;
    }
    printf("Back: %d\n", value);

    if (deque.pop_front(&value) != Status::OK)
    {

        return EXIT_FAILURE;
    }
    printf("Removed from front: %d\n", value);

    if (deque.pop_back(&value) != Status::OK)
    {

        return EXIT_FAILURE;
    }
    printf("Removed from back: %d\n", value);

    if (deque.pop_back(&value) != Status::OK)
    {

        return EXIT_FAILURE;
    }
    printf("Removed last element: %d\n", value);

    if (deque.pop_front(&value) == Status::EMPTY)
    {
        puts("Deque is empty.");
    }

    if (deque.push_front(40) != Status::OK || deque.peek_back(&value) != Status::OK)
    {

        return EXIT_FAILURE;
    }
    printf("Back after reuse: %d\n", value);

    return EXIT_SUCCESS;
}
