#include "ds/linear_list/singly_linked_list.h"

#include <stdlib.h>

DsStatus slist_init(SList *list)
{
    if (list == NULL) {
        return DS_ERR_INVALID_ARGUMENT;
    }

    list->head.data = 0;
    list->head.next = NULL;
    list->length = 0;

    return DS_OK;
}

void slist_clear(SList *list)
{
    if (list == NULL) {
        return;
    }

    SListNode *current = list->head.next;

    while (current != NULL) {
        /* 必须在释放当前结点之前保存后继。 */
        SListNode *next = current->next;

        free(current);
        current = next;
    }

    list->head.next = NULL;
    list->length = 0;
}

void slist_destory(SList *list)
{
    slist_clear(list);
}

DsStatus slist_insert(SList *list, size_t index, int value)
{
    if (list == NULL) {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index > list->length) {
        return DS_ERR_RANGE;
    }

    /*
     * 从头结点出发，走 index 次，
     * 到达待插入位置的前驱结点。
     */
    SListNode *previous = &list->head;

    for (size_t i = 0; i < index; ++i) {
        previous = previous->next;
    }

    SListNode *node = malloc(sizeof(*node));

    if (node == NULL) {
        return DS_ERR_ALLOC;
    }

    node->data = value;

    /*
     * 先让新结点接住原后继，
     * 再让前驱指向新结点。
     */
    node->next = previous->next;
    previous->next = node;

    ++list->length;

    return DS_OK;
}

DsStatus slist_erase(SList *list, size_t index, int *out_value)
{
    if (list == NULL) {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index >= list->length) {
        return DS_ERR_RANGE;
    }

    SListNode *previous = &list->head;

    for (size_t i = 0; i < index; ++i) {
        previous = previous->next;
    }

    SListNode *removed = previous->next;

    if (out_value != NULL) {
        *out_value = removed->data;
    }

    /* 先摘链，再释放，释放后不再访问 removed。 */
    previous->next = removed->next;
    free(removed);

    --list->length;

    return DS_OK;
}

DsStatus slist_set(SList *list, size_t index,  int value)
{
    if (list == NULL) {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index >= list->length) {
        return DS_ERR_RANGE;
    }

    SListNode *current = list->head.next;

    for (size_t i = 0; i < index; ++i) {
        current = current->next;
    }

    current->data = value;
    return DS_OK;
}

DsStatus slist_get(const SList *list, size_t index, int *out_value)
{
    if (list == NULL || out_value == NULL) {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index >= list->length) {
        return DS_ERR_RANGE;
    }

    const SListNode *current = list->head.next;

    for (size_t i = 0; i < index; ++i) {
        current = current->next;
    }

    *out_value = current->data;

    return DS_OK;
}

DsStatus slist_find(const SList *list, int value, size_t *out_index)
{
    if (list == NULL || out_index == NULL) {
        return DS_ERR_INVALID_ARGUMENT;
    }

    const SListNode *current = list->head.next;
    size_t index = 0;

    while (current != NULL) {
        if (current->data == value) {
            *out_index = index;
            return DS_OK;
        }

        current = current->next;
        ++index;
    }

    return DS_ERR_NOT_FOUND;
}
