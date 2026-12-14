#include <stdio.h>
#include <stdlib.h>

#include "ds/linear_list/seq_list.hpp"

using ds::SeqList;
using ds::Status;

int main()
{
    SeqList list;
    int value;
    std::size_t index;

    list.insert(0, 10); /* [10] */
    list.insert(1, 30); /* [10, 30] */
    list.insert(1, 20); /* [10, 20, 30] */

    list.set(1, 25); /* [10, 25, 30] */

    if (list.get(1, &value) == Status::OK)
    {
        printf("Value at index 1: %d\n", value);
    }

    if (list.find(30, &index) == Status::OK)
    {
        printf("Index of 30: %zu\n", index);
    }

    if (list.erase(0, &value) == Status::OK)
    {
        printf("Removed value: %d\n", value);
    }

    printf("Current length: %zu\n", list.size());
    list.clear();

    return EXIT_SUCCESS;
}
