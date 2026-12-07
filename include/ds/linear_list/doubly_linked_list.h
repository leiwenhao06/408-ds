#ifndef DS_LINEAR_LIST_DOUBLY_LINKED_LIST_H
#define DS_LINEAR_LIST_DOUBLY_LINKED_LIST_H

#include <stddef.h>

#include "ds/common/status.h"

typedef struct DListNode {
    int data;
    struct DListNode *prior;
    struct DListNode *next;
} DListNode;

typedef struct {
    DListNode head; /* 头结点不存有效数据 */
    size_t length;
} DList;

/* 仅用于尚未初始化或已经销毁的对象。 */
DsStatus dlist_init(DList *list);

/* 释放有效结点，恢复为空表。 */
void dlist_clear(DList *list);
void dlist_destroy(DList *list);

/* 插入允许 index == length：其余按位置操作要求 index < length。 */
DsStatus dlist_insert(DList *list, size_t index, int value);
DsStatus dlist_erase(DList *list, size_t index, int *out_value);
DsStatus dlist_set(DList *list, size_t index, int value);
DsStatus dlist_get(const DList *list, size_t index, int *out_value);

/* 查找第一个等于 value 的结点。 */
DsStatus dlist_find(const DList *list, int value, size_t *out_index);

#endif
