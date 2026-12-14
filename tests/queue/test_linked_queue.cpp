#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <type_traits>
#include <vector>

#include "ds/queue/linked_queue.hpp"

using ds::LinkedQueue;
using ds::Status;

int main()
{
    LinkedQueue container;
    std::deque<int> expected;
    std::mt19937 random(408);
    int value = -1;
    assert(container.empty());
    assert(container.dequeue(&value) == Status::EMPTY && value == -1);
    assert(container.peek(nullptr) == Status::INVALID_ARGUMENT);
    for (int step = 0; step < 5000; ++step)
    {
        if (random() % 2 == 0)
        {
            const auto status = container.enqueue(step);
            {
                assert(status == Status::OK);
                expected.push_back(step);
            }
        }
        else if (expected.empty())
        {
            assert(container.dequeue() == Status::EMPTY);
        }
        else
        {
            assert(container.peek(&value) == Status::OK);
            assert(value == expected.front());
            assert(container.dequeue(&value) == Status::OK);
            assert(value == expected.front());
            expected.pop_front();
        }
        assert(container.size() == expected.size());
    }
    container.clear();
    container.clear();
    assert(container.empty());
    assert(container.enqueue(42) == Status::OK);
    assert(container.dequeue(&value) == Status::OK && value == 42);
    assert(container.empty());
    assert(container.enqueue(99) == Status::OK);
    static_assert(!std::is_copy_constructible_v<LinkedQueue>);
    static_assert(!std::is_move_constructible_v<LinkedQueue>);

    std::cout << "PASS: linked_queue\n";
}
