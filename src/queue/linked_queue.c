#include "ds/queue/linked_queue.h"

#include <stdlib.h>

DsStatus linked_queue_init(LinkedQueue * queue)
{
    if (queue == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    queue->head.data = 0;
    queue->head.next = NULL;
    queue->rear = &queue->head;
    queue->size = 0;

    return DS_OK;
}

void linked_queue_clear(LinkedQueue *queue)
{
    if (queue == NULL)
    {
        return;
    }

    LinkedQueueNode *current = queue->head.next;

    while (current != NULL)
    {
        LinkedQueueNode *next = current->next;
        free(current);
        current = next;
    }

    queue->head.next = NULL;
    queue->rear = &queue->head;
    queue->size = 0;
}

void linked_queue_destroy(LinkedQueue *queue)
{
    linked_queue_clear(queue);
}

DsStatus linked_queue_enqueue(LinkedQueue *queue, int value)
{
    if (queue == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    LinkedQueueNode *node = malloc(sizeof(*node));

    if (node == NULL)
    {
        return DS_ERR_ALLOC;
    }

    node->data = value;
    node->next = NULL;

    queue->rear->next = node;
    queue->rear = node;
    ++queue->size;

    return DS_OK;
}

DsStatus linked_queue_dequeue(LinkedQueue *queue, int *out_value)
{
    if (queue == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (queue->head.next == NULL)
    {
        return DS_ERR_EMPTY;
    }

    LinkedQueueNode *removed = queue->head.next;

    if (out_value != NULL)
    {
        *out_value = removed->data;
    }

    queue->head.next = removed->next;

    /* The queue becomes empty when its last data node is removed. */
    if (queue->rear == removed)
    {
        queue->rear = &queue->head;
    }

    free(removed);
    --queue->size;

    return DS_OK;
}

DsStatus linked_queue_peek(const LinkedQueue *queue, int *out_value)
{
    if (queue == NULL || out_value == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (queue->head.next == NULL)
    {
        return DS_ERR_EMPTY;
    }

    *out_value = queue->head.next->data;
    return DS_OK;
}
