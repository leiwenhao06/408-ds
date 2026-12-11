#include <stdio.h>
#include <stdlib.h>

#include "ds/linear_list/singly_linked_list.h"

static void print_list(const SList *list)
{
    const SListNode *current = list->head.next;

    printf("length=%zu: ", list->length);

    while (current != NULL)
    {
        printf("%d -> ", current->data);
        current = current->next;
    }

    puts("NULL");
}

int main(void)
{
    SList list;
    int value = 0;
    size_t index = 0;

    if (slist_init(&list) != DS_OK)
    {
        return EXIT_FAILURE;
    }

    /* Insert at length each time to append to the list. */
    for (int i = 1; i <= 3; ++i)
    {
        if (slist_insert(&list, list.length, i * 10) != DS_OK)
        {
            goto cleanup_error;
        }
    }

    print_list(&list);

    if (slist_insert(&list, 1, 15) != DS_OK)
    {
        goto cleanup_error;
    }

    print_list(&list);

    if (slist_set(&list, 1, 99) != DS_OK)
    {
        goto cleanup_error;
    }

    printf("set index 1: 99\n");
    print_list(&list);

    if (slist_get(&list, 2, &value) != DS_OK)
    {
        goto cleanup_error;
    }

    printf("get index 2: %d\n", value);

    if (slist_erase(&list, 2, &value) != DS_OK)
    {
        goto cleanup_error;
    }

    printf("erased: %d\n", value);
    print_list(&list);

    if (slist_find(&list, 30, &index) != DS_OK)
    {
        goto cleanup_error;
    }

    printf("find 30: index=%zu\n", index);

    slist_clear(&list);
    print_list(&list);

    slist_destroy(&list);
    return EXIT_SUCCESS;

cleanup_error:
    /* Free all allocated nodes on failure. */
    fputs("List operation failed.\n", stderr);
    slist_destroy(&list);
    return EXIT_FAILURE;
}
