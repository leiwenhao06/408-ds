#include <stdio.h>
#include <stdlib.h>

#include "ds/queue/linked_deque.h"

int main(void)
{
    LinkedDeque deque;
    int value = 0;

    if (linked_deque_init(&deque) != DS_OK)
    {
        return EXIT_FAILURE;
    }

    if (linked_deque_push_back(&deque, 20) != DS_OK ||
        linked_deque_push_front(&deque, 10) != DS_OK ||
        linked_deque_push_back(&deque, 30) != DS_OK)
    {
        fputs("Insert failed.\n", stderr);
        linked_deque_destroy(&deque);
        return EXIT_FAILURE;
    }

    if (linked_deque_peek_front(&deque, &value) != DS_OK)
    {
        linked_deque_destroy(&deque);
        return EXIT_FAILURE;
    }
    printf("Front: %d\n", value);

    if (linked_deque_peek_back(&deque, &value) != DS_OK)
    {
        linked_deque_destroy(&deque);
        return EXIT_FAILURE;
    }
    printf("Back: %d\n", value);

    if (linked_deque_pop_front(&deque, &value) != DS_OK)
    {
        linked_deque_destroy(&deque);
        return EXIT_FAILURE;
    }
    printf("Removed from front: %d\n", value);

    if (linked_deque_pop_back(&deque, &value) != DS_OK)
    {
        linked_deque_destroy(&deque);
        return EXIT_FAILURE;
    }
    printf("Removed from back: %d\n", value);

    if (linked_deque_pop_back(&deque, &value) != DS_OK)
    {
        linked_deque_destroy(&deque);
        return EXIT_FAILURE;
    }
    printf("Removed last element: %d\n", value);

    if (linked_deque_pop_front(&deque, &value) == DS_ERR_EMPTY)
    {
        puts("Deque is empty.");
    }

    if (linked_deque_push_front(&deque, 40) != DS_OK ||
        linked_deque_peek_back(&deque, &value) != DS_OK)
    {
        linked_deque_destroy(&deque);
        return EXIT_FAILURE;
    }
    printf("Back after reuse: %d\n", value);

    linked_deque_destroy(&deque);
    return EXIT_SUCCESS;
}
