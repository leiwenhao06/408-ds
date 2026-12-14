#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <type_traits>
#include <vector>

#include "ds/stack/shared_stack.hpp"

using ds::SharedStack;
using ds::Status;

int main()
{
    SharedStack stack;
    const auto left = ds::SharedStackSide::LEFT;
    const auto right = ds::SharedStackSide::RIGHT;
    const auto invalid = static_cast<ds::SharedStackSide>(99);
    int value = -1;
    assert(stack.empty());
    assert(stack.pop(left) == Status::EMPTY);
    assert(stack.peek(right, &value) == Status::EMPTY);
    assert(stack.push(invalid, 1) == Status::INVALID_ARGUMENT);
    assert(stack.pop(invalid) == Status::INVALID_ARGUMENT);
    assert(stack.peek(invalid, &value) == Status::INVALID_ARGUMENT);
    assert(stack.peek(left, nullptr) == Status::INVALID_ARGUMENT);
    for (int i = 0; i < 50; ++i)
    {
        assert(stack.push(left, i) == Status::OK);
        assert(stack.push(right, 100 + i) == Status::OK);
    }
    assert(stack.size() == SharedStack::CAPACITY);
    assert(stack.push(left, 9) == Status::FULL);
    assert(stack.push(right, 9) == Status::FULL);
    assert(stack.pop(left, &value) == Status::OK && value == 49);
    assert(stack.push(right, 999) == Status::OK);
    assert(stack.pop(right, &value) == Status::OK && value == 999);
    for (int i = 49; i >= 0; --i)
    {
        assert(stack.pop(right, &value) == Status::OK && value == 100 + i);
    }
    for (int i = 48; i >= 0; --i)
    {
        assert(stack.pop(left, &value) == Status::OK && value == i);
    }
    assert(stack.empty());
    assert(stack.left_size() == 0 && stack.right_size() == 0);
    assert(stack.push(left, 8) == Status::OK);
    auto copy = stack;
    assert(copy.pop(left) == Status::OK && stack.size() == 1);
    stack.clear();
    assert(stack.empty());

    std::cout << "PASS: shared_stack\n";
}
