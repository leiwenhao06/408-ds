#include <stdio.h>
#include <stdlib.h>

#include "ds/linear_list/doubly_linked_list.hpp"

using ds::DList;
using ds::Status;

static void print_forward(const DList *list)
{
    // Indexed traversal is deliberately simple; linked-list indexing is O(n).
    printf("length=%zu: ", list->size());
    for (std::size_t i = 0; i < list->size(); ++i)
    {
        int value = 0;
        if (list->get(i, &value) != Status::OK)
        {
            return;
        }
        printf("%d ", value);
    }
    puts("");
}

static void print_backward(const DList *list)
{
    // Indexed traversal is deliberately simple; linked-list indexing is O(n).
    printf("length=%zu: ", list->size());
    for (std::size_t i = 0; i < list->size(); ++i)
    {
        int value = 0;
        if (list->get(list->size() - 1 - i, &value) != Status::OK)
        {
            return;
        }
        printf("%d ", value);
    }
    puts("");
}

static int run_demo(DList *list)
{
    int value = 0;
    std::size_t index = 0;

    /* Append to form [10, 20, 30]. */
    for (int i = 1; i <= 3; ++i)
    {
        if (list->insert(list->size(), i * 10) != Status::OK)
        {
            fputs("Insert failed.\n", stderr);
            return EXIT_FAILURE;
        }
    }

    print_forward(list);
    print_backward(list);

    /* Insert 15 at index 1 to form [10, 15, 20, 30]. */
    if (list->insert(1, 15) != Status::OK)
    {
        fputs("Insert failed.\n", stderr);
        return EXIT_FAILURE;
    }

    print_forward(list);
    print_backward(list);

    /* Replace 20 with 25 at index 2. */
    if (list->set(2, 25) != Status::OK)
    {
        fputs("Set failed.\n", stderr);
        return EXIT_FAILURE;
    }

    if (list->get(2, &value) != Status::OK)
    {
        fputs("Get failed.\n", stderr);
        return EXIT_FAILURE;
    }

    printf("value at index 2: %d\n", value);

    if (list->find(30, &index) != Status::OK)
    {
        fputs("Find failed.\n", stderr);
        return EXIT_FAILURE;
    }

    printf("30 is at index %zu\n", index);
    print_forward(list);

    /* Remove the first data node. */
    if (list->erase(0, &value) != Status::OK)
    {
        fputs("Erase head failed.\n", stderr);
        return EXIT_FAILURE;
    }

    printf("erase head: %d\n", value);
    print_forward(list);
    print_backward(list);

    /* Remove the last data node. */
    if (list->erase(list->size() - 1, &value) != Status::OK)
    {
        fputs("Erase tail failed.\n", stderr);
        return EXIT_FAILURE;
    }

    printf("erase tail: %d\n", value);
    print_forward(list);
    print_backward(list);

    return EXIT_SUCCESS;
}

int main()
{
    DList list;

    int result = run_demo(&list);

    return result;
}
