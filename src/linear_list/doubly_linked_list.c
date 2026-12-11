#include "ds/linear_list/doubly_linked_list.h"

#include <stdlib.h>

DsStatus dlist_init(DList *list)
{
    if (list == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    list->head.data = 0;
    list->head.prior = NULL;
    list->head.next = NULL;
    list->length = 0;

    return DS_OK;
}

void dlist_clear(DList *list)
{
    if (list == NULL)
    {
        return;
    }

    DListNode *current = list->head.next;

    while (current != NULL)
    {
        DListNode *next = current->next;
        free(current);
        current = next;
    }

    list->head.next = NULL;
    list->length = 0;
}

void dlist_destroy(DList *list)
{
    dlist_clear(list);
}

DsStatus dlist_insert(DList *list, size_t index, int value)
{
    if (list == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index > list->length)
    {
        return DS_ERR_RANGE;
    }

    /* Find the predecessor; index 0 uses the sentinel node. */
    DListNode *previous = &list->head;

    for (size_t i = 0; i < index; ++i)
    {
        previous = previous->next;
    }

    DListNode *node = malloc(sizeof(*node));

    if (node == NULL)
    {
        return DS_ERR_ALLOC;
    }

    node->data = value;
    node->prior = previous;
    node->next = previous->next;

    if (node->next != NULL)
    {
        node->next->prior = node;
    }

    previous->next = node;
    ++list->length;

    return DS_OK;
}

DsStatus dlist_erase(DList *list, size_t index, int *out_value)
{
    if (list == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index >= list->length)
    {
        return DS_ERR_RANGE;
    }

    /* Walk from the first data node to the node to remove. */
    DListNode *removed = list->head.next;

    for (size_t i = 0; i < index; ++i)
    {
        removed = removed->next;
    }

    if (out_value != NULL)
    {
        *out_value = removed->data;
    }

    removed->prior->next = removed->next;

    if (removed->next != NULL)
    {
        removed->next->prior = removed->prior;
    }

    free(removed);
    --list->length;

    return DS_OK;
}

DsStatus dlist_set(DList *list, size_t index, int value)
{
    if (list == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index >= list->length)
    {
        return DS_ERR_RANGE;
    }

    DListNode *current = list->head.next;

    for (size_t i = 0; i < index; ++i)
    {
        current = current->next;
    }

    current->data = value;
    return DS_OK;
}

DsStatus dlist_get(const DList *list, size_t index, int *out_value)
{
    if (list == NULL || out_value == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index >= list->length)
    {
        return DS_ERR_RANGE;
    }

    const DListNode *current = list->head.next;

    for (size_t i = 0; i < index; ++i)
    {
        current = current->next;
    }

    *out_value = current->data;
    return DS_OK;
}

DsStatus dlist_find(const DList *list, int value, size_t *out_index)
{
    if (list == NULL || out_index == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    const DListNode *current = list->head.next;
    size_t index = 0;

    while (current != NULL)
    {
        if (current->data == value)
        {
            *out_index = index;
            return DS_OK;
        }

        current = current->next;
        ++index;
    }

    return DS_ERR_NOT_FOUND;
}
