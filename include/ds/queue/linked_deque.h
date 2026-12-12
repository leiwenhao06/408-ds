#ifndef DS_QUEUE_LINKED_DEQUE_H
#define DS_QUEUE_LINKED_DEQUE_H

#include <stddef.h>

#include "ds/common/status.h"

typedef struct LinkedDequeNode
{
    int data;
    struct LinkedDequeNode *prev;
    struct LinkedDequeNode *next;
} LinkedDequeNode;

typedef struct
{
    LinkedDequeNode head; /* Front sentinel; not an element. */
    LinkedDequeNode tail; /* Back sentinel; not an element. */
    size_t size;
} LinkedDeque;

/* Initialize an unused or previously destroyed deque. */
DsStatus linked_deque_init(LinkedDeque *deque);

/* Free all data nodes; the deque remains ready for reuse. */
void linked_deque_clear(LinkedDeque *deque);
void linked_deque_destroy(LinkedDeque *deque);

DsStatus linked_deque_push_front(LinkedDeque *deque, int value);
DsStatus linked_deque_push_back(LinkedDeque *deque, int value);

/* out_value may be NULL to discard the removed value. */
DsStatus linked_deque_pop_front(LinkedDeque *deque, int *out_value);
DsStatus linked_deque_pop_back(LinkedDeque *deque, int *out_value);

/* out_value must not be NULL. */
DsStatus linked_deque_peek_front(const LinkedDeque *deque, int *out_value);
DsStatus linked_deque_peek_back(const LinkedDeque *deque, int *out_value);

#endif
