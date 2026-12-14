#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <type_traits>
#include <vector>

#include "ds/queue/circular_queue.hpp"

using ds::CircularQueue;
using ds::Status;

int main()
{
    CircularQueue container;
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
            if (expected.size() == 100)
            {
                assert(status == Status::FULL);
            }
            else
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
    for (std::size_t i = 1; i < CircularQueue::CAPACITY; ++i)
    {
        assert(container.enqueue(static_cast<int>(i)) == Status::OK);
    }
    assert(container.enqueue(100) == Status::FULL);
    auto copy = container;
    assert(copy.dequeue() == Status::OK);
    assert(container.size() == CircularQueue::CAPACITY);

    std::cout << "PASS: circular_queue\n";
}
