#ifndef DS_QUEUE_CIRCULAR_QUEUE_H
#define DS_QUEUE_CIRCULAR_QUEUE_H

#include <stddef.h>

#include "ds/common/status.h"

#define CIRCULAR_QUEUE_CAPACITY 100

typedef struct
{
    int data[CIRCULAR_QUEUE_CAPACITY];
    size_t front;
    size_t size;
} CircularQueue;

/* Initialize an unused queue. */
DsStatus circular_queue_init(CircularQueue *queue);

/* Remove all elements without releasing the fixed array. */
void circular_queue_clear(CircularQueue *queue);

/* Add a value at the rear. */
DsStatus circular_queue_enqueue(CircularQueue *queue, int value);

/* Remove the front value; out_value may be NULL to discard it. */
DsStatus circular_queue_dequeue(CircularQueue *queue, int *out_value);

/* Read the front value without removing it. */
DsStatus circular_queue_peek(const CircularQueue *queue, int *out_value);

#endif
