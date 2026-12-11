#include <stdio.h>
#include <stdlib.h>

#include "ds/linear_list/doubly_linked_list.h"

static void print_forward(const DList *list)
{
    const DListNode *current = list->head.next;

    printf("forward (length=%zu): ", list->length);

    while (current != NULL)
    {
        printf("%d", current->data);
        current = current->next;

        if (current != NULL)
        {
            printf(" <-> ");
        }
    }

    puts("");
}

static void print_backward(const DList *list)
{
    const DListNode *current = &list->head;

    /* Follow next pointers to find the tail. */
    while (current->next != NULL)
    {
        current = current->next;
    }

    printf("backward: ");

    /* Follow prior pointers back without printing the sentinel. */
    while (current != &list->head)
    {
        printf("%d", current->data);
        current = current->prior;

        if (current != &list->head)
        {
            printf(" <-> ");
        }
    }

    puts("");
}

static int run_demo(DList *list)
{
    int value = 0;
    size_t index = 0;

    /* Append to form [10, 20, 30]. */
    for (int i = 1; i <= 3; ++i)
    {
        if (dlist_insert(list, list->length, i * 10) != DS_OK)
        {
            fputs("Insert failed.\n", stderr);
            return EXIT_FAILURE;
        }
    }

    print_forward(list);
    print_backward(list);

    /* Insert 15 at index 1 to form [10, 15, 20, 30]. */
    if (dlist_insert(list, 1, 15) != DS_OK)
    {
        fputs("Insert failed.\n", stderr);
        return EXIT_FAILURE;
    }

    print_forward(list);
    print_backward(list);

    /* Replace 20 with 25 at index 2. */
    if (dlist_set(list, 2, 25) != DS_OK)
    {
        fputs("Set failed.\n", stderr);
        return EXIT_FAILURE;
    }

    if (dlist_get(list, 2, &value) != DS_OK)
    {
        fputs("Get failed.\n", stderr);
        return EXIT_FAILURE;
    }

    printf("value at index 2: %d\n", value);

    if (dlist_find(list, 30, &index) != DS_OK)
    {
        fputs("Find failed.\n", stderr);
        return EXIT_FAILURE;
    }

    printf("30 is at index %zu\n", index);
    print_forward(list);

    /* Remove the first data node. */
    if (dlist_erase(list, 0, &value) != DS_OK)
    {
        fputs("Erase head failed.\n", stderr);
        return EXIT_FAILURE;
    }

    printf("erase head: %d\n", value);
    print_forward(list);
    print_backward(list);

    /* Remove the last data node. */
    if (dlist_erase(list, list->length - 1, &value) != DS_OK)
    {
        fputs("Erase tail failed.\n", stderr);
        return EXIT_FAILURE;
    }

    printf("erase tail: %d\n", value);
    print_forward(list);
    print_backward(list);

    return EXIT_SUCCESS;
}

int main(void)
{
    DList list;

    if (dlist_init(&list) != DS_OK)
    {
        fputs("Initialize failed.\n", stderr);
        return EXIT_FAILURE;
    }

    int result = run_demo(&list);

    /* Free all nodes regardless of whether the demo succeeded. */
    dlist_destroy(&list);

    return result;
}
