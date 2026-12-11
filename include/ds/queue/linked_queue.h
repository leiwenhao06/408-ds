#ifndef DS_QUEUE_LINKED_QUEUE_H
#define DS_QUEUE_LINKED_QUEUE_H

#include <stddef.h>

#include "ds/common/status.h"

typedef struct LinkedQueueNode
{
    int data;
    struct LinkedQueueNode *next;
} LinkedQueueNode;

typedef struct
{
    LinkedQueueNode head; /* Sentinel node; its data is not an element. */
    LinkedQueueNode* rear;
    size_t size;
} LinkedQueue;

/* Initialize an unused or previously destroyed queue. */
DsStatus linked_queue_init(LinkedQueue *queue);

/* Free all data nodes; the queue remains ready for reuse. */
void linked_queue_clear(LinkedQueue *queue);
void linked_queue_destroy(LinkedQueue *queue);

DsStatus linked_queue_enqueue(LinkedQueue *queue, int value);

/* out_value may be NULL to discard the removed value. */
DsStatus linked_queue_dequeue(LinkedQueue *queue, int *out_value);

/* Read the front value without removing it; out_value must not be NULL. */
DsStatus linked_queue_peek(const LinkedQueue *queue, int *out_value);

#endif
