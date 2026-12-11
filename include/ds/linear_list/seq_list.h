#ifndef DS_LINEAR_LIST_SEQ_LIST_H
#define DS_LINEAR_LIST_SEQ_LIST_H

#include <stddef.h>

#include "ds/common/status.h"

#define SEQ_LIST_CAPACITY 100

typedef struct
{
    int data[SEQ_LIST_CAPACITY];
    size_t length;
} SeqList;

/* Initialize the sequential list. */
DsStatus seq_list_init(SeqList *list);

/* Clear the list; fixed storage requires no deallocation. */
void seq_list_clear(SeqList *list);

/* Insert at index; index == length is allowed. */
DsStatus seq_list_insert(SeqList *list, size_t index, int value);

/* Erase at index; out_value may be NULL. */
DsStatus seq_list_erase(SeqList *list, size_t index, int *out_value);

/* Replace the element at index. */
DsStatus seq_list_set(SeqList *list, size_t index, int value);

/* Read at index; out_value must not be NULL. */
DsStatus seq_list_get(const SeqList *list, size_t index, int *out_value);

/* Find the first matching element; out_index must not be NULL. */
DsStatus seq_list_find(const SeqList *list, int value, size_t *out_index);

#endif
