#include "ds/queue/circular_queue.h"

DsStatus circular_queue_init(CircularQueue *queue)
{
    if (queue == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    queue->front = 0;
    queue->size = 0;
    return DS_OK;
}

void circular_queue_clear(CircularQueue *queue)
{
    if (queue != NULL)
    {
        queue->front = 0;
        queue->size = 0;
    }
}

DsStatus circular_queue_enqueue(CircularQueue *queue, int value)
{
    if (queue == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (queue->size == CIRCULAR_QUEUE_CAPACITY)
    {
        return DS_ERR_FULL;
    }

    size_t rear = (queue->front + queue->size) % CIRCULAR_QUEUE_CAPACITY;

    queue->data[rear] = value;
    ++queue->size;

    return DS_OK;
}

DsStatus circular_queue_dequeue(CircularQueue *queue, int *out_value)
{
    if (queue == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (queue->size == 0)
    {
        return DS_ERR_EMPTY;
    }

    if (out_value != NULL)
    {
        *out_value = queue->data[queue->front];
    }

    queue->front = (queue->front + 1) % CIRCULAR_QUEUE_CAPACITY;
    --queue->size;

    return DS_OK;
}

DsStatus circular_queue_peek(const CircularQueue *queue, int *out_value)
{
    if (queue == NULL || out_value == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (queue->size == 0)
    {
        return DS_ERR_EMPTY;
    }

    *out_value = queue->data[queue->front];
    return DS_OK;
}
