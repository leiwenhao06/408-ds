#include <stdio.h>
#include <stdlib.h>

#include "ds/queue/circular_queue.h"

int main(void)
{
    CircularQueue queue;
    int value = 0;

    if (circular_queue_init(&queue) != DS_OK)
    {
        return EXIT_FAILURE;
    }

    if (circular_queue_enqueue(&queue, 10) != DS_OK ||
        circular_queue_enqueue(&queue, 20) != DS_OK ||
        circular_queue_enqueue(&queue, 30) != DS_OK)
    {
        fputs("Enqueue failed.\n", stderr);
        return EXIT_FAILURE;
    }

    if (circular_queue_peek(&queue, &value) != DS_OK)
    {
        return EXIT_FAILURE;
    }
    printf("Front: %d\n", value);

    if (circular_queue_dequeue(&queue, &value) != DS_OK)
    {
        return EXIT_FAILURE;
    }
    printf("Dequeue: %d\n", value);

    if (circular_queue_enqueue(&queue, 40) != DS_OK)
    {
        return EXIT_FAILURE;
    }

    while (queue.size > 0)
    {
        if (circular_queue_dequeue(&queue, &value) != DS_OK)
        {
            return EXIT_FAILURE;
        }

        printf("Dequeue: %d\n", value);
    }

    if (circular_queue_dequeue(&queue, &value) == DS_ERR_EMPTY)
    {
        puts("Queue is empty.");
    }

    circular_queue_clear(&queue);
    return EXIT_SUCCESS;
}
