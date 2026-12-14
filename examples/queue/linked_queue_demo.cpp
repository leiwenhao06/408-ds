#include <stdio.h>
#include <stdlib.h>

#include "ds/queue/linked_queue.hpp"

using ds::LinkedQueue;
using ds::Status;

int main()
{
    LinkedQueue queue;
    int value = 0;

    for (int i = 1; i <= 3; ++i)
    {
        if (queue.enqueue(i * 10) != Status::OK)
        {
            fputs("Enqueue failed.\n", stderr);

            return EXIT_FAILURE;
        }
    }

    if (queue.peek(&value) != Status::OK)
    {

        return EXIT_FAILURE;
    }

    printf("Front: %d\n", value); /* 10 */

    while (queue.size() > 0)
    {
        if (queue.dequeue(&value) != Status::OK)
        {

            return EXIT_FAILURE;
        }

        printf("Dequeued: %d\n", value);
    }

    if (queue.dequeue(&value) == Status::EMPTY)
    {
        puts("Queue is empty.");
    }

    /* Check that rear was reset after removing the last node. */
    if (queue.enqueue(40) != Status::OK)
    {

        return EXIT_FAILURE;
    }

    if (queue.peek(&value) == Status::OK)
    {
        printf("Front after reuse: %d\n", value); /* 40 */
    }

    return EXIT_SUCCESS;
}
