#ifndef DS_LINEAR_LIST_SEQ_LIST_H
#define DS_LINEAR_LIST_SEQ_LIST_H

#include <stddef.h>

#include "ds/common/status.h"

#define SEQ_LIST_CAPACITY 100

typedef struct {
    int data[SEQ_LIST_CAPACITY];
    size_t length;
} SeqList;

/* 初始化顺序表。 */
DsStatus seq_list_init(SeqList *list);

/* 清空顺序表。固定容量版本不需要释放内容。 */
void seq_list_clear(SeqList *list);

/* 在 index 处插入，允许 index == length。 */
DsStatus seq_list_insert(SeqList *list, size_t index, int value);

/* 删除 index 处的元素：out_value 可以为NULL。 */
DsStatus seq_list_erase(SeqList *list, size_t index, int *out_value);

/* 修改 index 处的元素。 */
DsStatus seq_list_set(SeqList *list, size_t index, int value);

/* 读取 index 处的元素：out_value 不可为 NULL。 */
DsStatus seq_list_get(const SeqList *list, size_t index, int *out_value);

/* 查找第一个等于 value 的元素：out_index 不可为 NULL。 */
DsStatus seq_list_find(const SeqList *list, int value, size_t *out_index);

#endif
