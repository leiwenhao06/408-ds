#ifndef DS_STACK_LINKED_STACK_H
#define DS_STACK_LINKED_STACK_H

#include <stddef.h>

#include "ds/common/status.h"

typedef struct LinkedStackNode {
    int data;
    struct LinkedStackNode *next;
} LinkedStackNode;

typedef struct {
    LinkedStackNode *top;
    size_t size;
} LinkedStack;

/* 仅用于尚未初始化或已销毁的对象。 */
DsStatus linked_stack_init(LinkedStack *stack);

/* 释放所有结点：清空后仍可继续使用。 */
void linked_stack_clear(LinkedStack *stack);
void linked_stack_destroy(LinkedStack *stack);

DsStatus linked_stack_push(LinkedStack *stack, int value);

/* out_value 可以为 NULL，表示丢弃弹出的值。 */
DsStatus linked_stack_pop(LinkedStack *stack, int *out_value);

/* 只读取栈顶，不出栈：out_value 不可为 NULL。 */
DsStatus linked_stack_peek(const LinkedStack *stack, int *out_value);

#endif
