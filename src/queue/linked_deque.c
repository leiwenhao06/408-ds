#include "ds/queue/linked_deque.h"

#include <stdlib.h>

DsStatus linked_deque_init(LinkedDeque *deque)
{
    if (deque == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    deque->head.prev = NULL;
    deque->head.next = &deque->tail;
    deque->tail.prev = &deque->head;
    deque->tail.next = NULL;
    deque->size = 0;

    return DS_OK;
}

void linked_deque_clear(LinkedDeque *deque)
{
    if (deque == NULL)
    {
        return;
    }

    LinkedDequeNode *current = deque->head.next;

    while (current != &deque->tail)
    {
        LinkedDequeNode *next = current->next;
        free(current);
        current = next;
    }

    deque->head.next = &deque->tail;
    deque->tail.prev = &deque->head;
    deque->size = 0;
}

void linked_deque_destroy(LinkedDeque *deque)
{
    linked_deque_clear(deque);
}

DsStatus linked_deque_push_front(LinkedDeque *deque, int value)
{
    if (deque == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    LinkedDequeNode *node = malloc(sizeof(*node));

    if (node == NULL)
    {
        return DS_ERR_ALLOC;
    }

    node->data = value;
    node->prev = &deque->head;
    node->next = deque->head.next;

    deque->head.next->prev = node;
    deque->head.next = node;
    ++deque->size;

    return DS_OK;
}

DsStatus linked_deque_push_back(LinkedDeque *deque, int value)
{
    if (deque == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    LinkedDequeNode *node = malloc(sizeof(*node));

    if (node == NULL)
    {
        return DS_ERR_ALLOC;
    }

    node->data = value;
    node->prev = deque->tail.prev;
    node->next = &deque->tail;

    deque->tail.prev->next = node;
    deque->tail.prev = node;
    ++deque->size;

    return DS_OK;
}

DsStatus linked_deque_pop_front(LinkedDeque *deque, int *out_value)
{
    if (deque == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (deque->size == 0)
    {
        return DS_ERR_EMPTY;
    }

    LinkedDequeNode *removed = deque->head.next;

    if (out_value != NULL)
    {
        *out_value = removed->data;
    }

    deque->head.next = removed->next;
    removed->next->prev = &deque->head;

    free(removed);
    --deque->size;

    return DS_OK;
}

DsStatus linked_deque_pop_back(LinkedDeque *deque, int *out_value)
{
    if (deque == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (deque->size == 0)
    {
        return DS_ERR_EMPTY;
    }

    LinkedDequeNode *removed = deque->tail.prev;

    if (out_value != NULL)
    {
        *out_value = removed->data;
    }

    deque->tail.prev = removed->prev;
    removed->prev->next = &deque->tail;

    free(removed);
    --deque->size;

    return DS_OK;
}

DsStatus linked_deque_peek_front(const LinkedDeque *deque, int *out_value)
{
    if (deque == NULL || out_value == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (deque->size == 0)
    {
        return DS_ERR_EMPTY;
    }

    *out_value = deque->head.next->data;
    return DS_OK;
}

DsStatus linked_deque_peek_back(const LinkedDeque *deque, int *out_value)
{
    if (deque == NULL || out_value == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (deque->size == 0)
    {
        return DS_ERR_EMPTY;
    }

    *out_value = deque->tail.prev->data;
    return DS_OK;
}
