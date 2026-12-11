#ifndef DS_LINEAR_LIST_SINGLY_LINKED_LIST_H
#define DS_LINEAR_LIST_SINGLY_LINKED_LIST_H

#include <stddef.h>

#include "ds/common/status.h"

typedef struct SListNode
{
    int data;               /* Stored value. */
    struct SListNode *next; /* Next node. */
} SListNode;

typedef struct
{
    SListNode head; /* Sentinel node; its data is not an element. */
    size_t length;
} SList;

/* Initialize an unused or previously destroyed list. */
DsStatus slist_init(SList *list);

/* Free all data nodes; the list remains ready for reuse. */
void slist_clear(SList *list);

/* Destroy the list by freeing all data nodes. */
void slist_destroy(SList *list);

/* Insert before the existing element at index; appending is allowed. */
DsStatus slist_insert(SList *list, size_t index, int value);

/* Erase at index; out_value may be NULL to discard the removed value. */
DsStatus slist_erase(SList *list, size_t index, int *out_value);

/* Replace the element at index. */
DsStatus slist_set(SList *list, size_t index, int value);

/* Read the element at index; out_value must not be NULL. */
DsStatus slist_get(const SList *list, size_t index, int *out_value);

/* Find the first matching element; out_index must not be NULL. */
DsStatus slist_find(const SList *list, int value, size_t *out_index);

#endif
