#include <stdio.h>
#include <stdlib.h>

#include "ds/queue/circular_queue.hpp"

using ds::CircularQueue;
using ds::Status;

int main()
{
    CircularQueue queue;
    int value = 0;

    if (queue.enqueue(10) != Status::OK || queue.enqueue(20) != Status::OK ||
        queue.enqueue(30) != Status::OK)
    {
        fputs("Enqueue failed.\n", stderr);
        return EXIT_FAILURE;
    }

    if (queue.peek(&value) != Status::OK)
    {
        return EXIT_FAILURE;
    }
    printf("Front: %d\n", value);

    if (queue.dequeue(&value) != Status::OK)
    {
        return EXIT_FAILURE;
    }
    printf("Dequeue: %d\n", value);

    if (queue.enqueue(40) != Status::OK)
    {
        return EXIT_FAILURE;
    }

    while (queue.size() > 0)
    {
        if (queue.dequeue(&value) != Status::OK)
        {
            return EXIT_FAILURE;
        }

        printf("Dequeue: %d\n", value);
    }

    if (queue.dequeue(&value) == Status::EMPTY)
    {
        puts("Queue is empty.");
    }

    queue.clear();
    return EXIT_SUCCESS;
}
