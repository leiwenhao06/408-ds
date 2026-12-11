#include <stdio.h>
#include <stdlib.h>

#include "ds/linear_list/seq_list.h"

int main(void)
{
    SeqList list;
    int value;
    size_t index;

    if (seq_list_init(&list) != DS_OK)
    {
        return EXIT_FAILURE;
    }

    seq_list_insert(&list, 0, 10); /* [10] */
    seq_list_insert(&list, 1, 30); /* [10, 30] */
    seq_list_insert(&list, 1, 20); /* [10, 20, 30] */

    seq_list_set(&list, 1, 25); /* [10, 25, 30] */

    if (seq_list_get(&list, 1, &value) == DS_OK)
    {
        printf("Value at index 1: %d\n", value);
    }

    if (seq_list_find(&list, 30, &index) == DS_OK)
    {
        printf("Index of 30: %zu\n", index);
    }

    if (seq_list_erase(&list, 0, &value) == DS_OK)
    {
        printf("Removed value: %d\n", value);
    }

    printf("Current length: %zu\n", list.length);
    seq_list_clear(&list);

    return EXIT_SUCCESS;
}
