#ifndef DS_STACK_ARRAY_STACK_H
#define DS_STACK_ARRAY_STACK_H

#include <stddef.h>

#include "ds/common/status.h"

#define ARRAY_STACK_CAPACITY 100

typedef struct {
    int data[ARRAY_STACK_CAPACITY];
    size_t size;
} ArrayStack;

/* 初始化或清空只需将 size 置为零。 */
DsStatus array_stack_init(ArrayStack *stack);
void array_stack_clear(ArrayStack *stack);

/* 入栈。栈满时返回 DS_ERR_FULL。 */
DsStatus array_stack_push(ArrayStack *stack, int value);

/* 出栈。out_value 可以为 NULL，表示不接收弹出的值。 */
DsStatus array_stack_pop(ArrayStack *stack, int *out_value);

/* 读取栈顶，但不弹出。out_value 不可为 NULL。 */
DsStatus array_stack_peek(const ArrayStack *stack, int *out_value);

#endif
