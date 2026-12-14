#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <type_traits>
#include <vector>

#include "ds/stack/array_stack.hpp"

using ds::ArrayStack;
using ds::Status;

int main()
{
    ArrayStack container;
    std::deque<int> expected;
    std::mt19937 random(408);
    int value = -1;
    assert(container.empty());
    assert(container.pop(&value) == Status::EMPTY && value == -1);
    assert(container.peek(nullptr) == Status::INVALID_ARGUMENT);
    for (int step = 0; step < 5000; ++step)
    {
        if (random() % 2 == 0)
        {
            const auto status = container.push(step);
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
            assert(container.pop() == Status::EMPTY);
        }
        else
        {
            assert(container.peek(&value) == Status::OK);
            assert(value == expected.back());
            assert(container.pop(&value) == Status::OK);
            assert(value == expected.back());
            expected.pop_back();
        }
        assert(container.size() == expected.size());
    }
    container.clear();
    container.clear();
    assert(container.empty());
    assert(container.push(42) == Status::OK);
    assert(container.pop(&value) == Status::OK && value == 42);
    assert(container.empty());
    assert(container.push(99) == Status::OK);
    for (std::size_t i = 1; i < ArrayStack::CAPACITY; ++i)
    {
        assert(container.push(static_cast<int>(i)) == Status::OK);
    }
    assert(container.push(100) == Status::FULL);
    auto copy = container;
    assert(copy.pop() == Status::OK);
    assert(container.size() == ArrayStack::CAPACITY);

    std::cout << "PASS: array_stack\n";
}
