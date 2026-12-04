#ifndef DS_LINEAR_LIST_SINGLY_LINKED_LIST_H
#define DS_LINEAR_LIST_SINGLY_LINKED_LIST_H

#include <stddef.h>

#include "ds/common/status.h"

typedef struct SListNode {
    int data;               // 数据域
    struct SListNode *next; // 指针域
} SListNode;

typedef struct {
    SListNode head; /* 头结点，data 不表示有效元素 */
    size_t length;
} SList;

/* 初始化：仅用于尚未初始化或已经销毁的对象。 */
DsStatus slist_init(SList *list);

/* 清空全部有效结点，链表仍可继续使用。 */
void slist_clear(SList *list);

/* 销毁：释放全部有效结点，恢复为空表。 */
void slist_destory(SList *list);

/* 在 index 处插入，原来该位置及之后的元素后移。 */
DsStatus slist_insert(SList *list, size_t index, int value);

/* 删除 index 处的元素：out_value 可为 NULL，表示不接收被删值。 */
DsStatus slist_erase(SList *list, size_t index, int *out_value);

/* 修改 index 处的元素。 */
DsStatus slist_set(SList *list, size_t index, int value);

/* 读取 index 处的元素：out_value 不可为 NULL。 */
DsStatus slist_get(const SList *list, size_t index, int *out_value);

/* 查找第一个等于 value 的元素：out_index 不可为 NULL。 */
DsStatus slist_find(const SList *list, int value, size_t *out_index);

#endif
