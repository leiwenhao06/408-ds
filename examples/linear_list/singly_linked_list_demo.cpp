#include <stdio.h>
#include <stdlib.h>

#include "ds/linear_list/singly_linked_list.hpp"

using ds::SList;
using ds::Status;

static void print_list(const SList *list)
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

int main()
{
    SList list;
    int value = 0;
    std::size_t index = 0;

    /* Insert at length each time to append to the list. */
    for (int i = 1; i <= 3; ++i)
    {
        if (list.insert(list.size(), i * 10) != Status::OK)
        {
            return EXIT_FAILURE;
        }
    }

    print_list(&list);

    if (list.insert(1, 15) != Status::OK)
    {
        return EXIT_FAILURE;
    }

    print_list(&list);

    if (list.set(1, 99) != Status::OK)
    {
        return EXIT_FAILURE;
    }

    printf("set index 1: 99\n");
    print_list(&list);

    if (list.get(2, &value) != Status::OK)
    {
        return EXIT_FAILURE;
    }

    printf("get index 2: %d\n", value);

    if (list.erase(2, &value) != Status::OK)
    {
        return EXIT_FAILURE;
    }

    printf("erased: %d\n", value);
    print_list(&list);

    if (list.find(30, &index) != Status::OK)
    {
        return EXIT_FAILURE;
    }

    printf("find 30: index=%zu\n", index);

    list.clear();
    print_list(&list);

    return EXIT_SUCCESS;
}
