#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <type_traits>
#include <vector>

#include "ds/stack/linked_stack.hpp"

using ds::LinkedStack;
using ds::Status;

int main()
{
    LinkedStack container;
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
    static_assert(!std::is_copy_constructible_v<LinkedStack>);
    static_assert(!std::is_move_constructible_v<LinkedStack>);

    std::cout << "PASS: linked_stack\n";
}
