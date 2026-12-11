#include <stdio.h>
#include <stdlib.h>

#include "ds/queue/linked_queue.h"

int main(void)
{
    LinkedQueue queue;
    int value = 0;

    if (linked_queue_init(&queue) != DS_OK)
    {
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= 3; ++i)
    {
        if (linked_queue_enqueue(&queue, i * 10) != DS_OK)
        {
            fputs("Enqueue failed.\n", stderr);
            linked_queue_destroy(&queue);
            return EXIT_FAILURE;
        }
    }

    if (linked_queue_peek(&queue, &value) != DS_OK)
    {
        linked_queue_destroy(&queue);
        return EXIT_FAILURE;
    }

    printf("Front: %d\n", value); /* 10 */

    while (queue.size > 0)
    {
        if (linked_queue_dequeue(&queue, &value) != DS_OK)
        {
            linked_queue_destroy(&queue);
            return EXIT_FAILURE;
        }

        printf("Dequeued: %d\n", value);
    }

    if (linked_queue_dequeue(&queue, &value) == DS_ERR_EMPTY)
    {
        puts("Queue is empty.");
    }

    /* Check that rear was reset after removing the last node. */
    if (linked_queue_enqueue(&queue, 40) != DS_OK)
    {
        linked_queue_destroy(&queue);
        return EXIT_FAILURE;
    }

    if (linked_queue_peek(&queue, &value) == DS_OK)
    {
        printf("Front after reuse: %d\n", value); /* 40 */
    }

    linked_queue_destroy(&queue);
    return EXIT_SUCCESS;
}
