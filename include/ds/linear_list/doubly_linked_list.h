#ifndef DS_LINEAR_LIST_DOUBLY_LINKED_LIST_H
#define DS_LINEAR_LIST_DOUBLY_LINKED_LIST_H

#include <stddef.h>

#include "ds/common/status.h"

typedef struct DListNode
{
    int data;
    struct DListNode *prior;
    struct DListNode *next;
} DListNode;

typedef struct
{
    DListNode head; /* Sentinel node; its data is not an element. */
    size_t length;
} DList;

/* Initialize an unused or previously destroyed list. */
DsStatus dlist_init(DList *list);

/* Free all data nodes and restore an empty list. */
void dlist_clear(DList *list);
void dlist_destroy(DList *list);

/* Insertion allows index == length; other indexed operations require index < length. */
DsStatus dlist_insert(DList *list, size_t index, int value);
DsStatus dlist_erase(DList *list, size_t index, int *out_value);
DsStatus dlist_set(DList *list, size_t index, int value);
DsStatus dlist_get(const DList *list, size_t index, int *out_value);

/* Find the first node containing value. */
DsStatus dlist_find(const DList *list, int value, size_t *out_index);

#endif
