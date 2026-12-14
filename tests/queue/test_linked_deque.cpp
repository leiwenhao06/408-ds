#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <type_traits>
#include <vector>

#include "ds/queue/linked_deque.hpp"

using ds::LinkedDeque;
using ds::Status;

int main()
{
    LinkedDeque deque;
    std::deque<int> expected;
    std::mt19937 random(408);
    int value = -1;
    static_assert(!std::is_copy_constructible_v<LinkedDeque>);
    static_assert(!std::is_move_constructible_v<LinkedDeque>);
    assert(deque.pop_front() == Status::EMPTY);
    assert(deque.pop_back() == Status::EMPTY);
    assert(deque.peek_front(nullptr) == Status::INVALID_ARGUMENT);
    assert(deque.peek_back(nullptr) == Status::INVALID_ARGUMENT);
    assert(deque.peek_front(&value) == Status::EMPTY);
    assert(deque.peek_back(&value) == Status::EMPTY);
    for (int step = 0; step < 5000; ++step)
    {
        switch (random() % 4)
        {
        case 0:
            assert(deque.push_front(step) == Status::OK);
            expected.push_front(step);
            break;
        case 1:
            assert(deque.push_back(step) == Status::OK);
            expected.push_back(step);
            break;
        case 2:
            if (!expected.empty())
            {
                assert(deque.pop_front(&value) == Status::OK && value == expected.front());
                expected.pop_front();
            }
            break;
        default:
            if (!expected.empty())
            {
                assert(deque.pop_back(&value) == Status::OK && value == expected.back());
                expected.pop_back();
            }
        }
        assert(deque.size() == expected.size());
        if (!expected.empty())
        {
            assert(deque.peek_front(&value) == Status::OK && value == expected.front());
            assert(deque.peek_back(&value) == Status::OK && value == expected.back());
        }
    }
    deque.clear();
    deque.clear();
    assert(deque.empty());
    assert(deque.push_front(1) == Status::OK);
    assert(deque.pop_back(&value) == Status::OK && value == 1);
    assert(deque.push_back(2) == Status::OK);
    assert(deque.pop_front(&value) == Status::OK && value == 2);
    assert(deque.push_front(3) == Status::OK);
    assert(deque.pop_front() == Status::OK);
    assert(deque.push_back(4) == Status::OK);
    assert(deque.pop_back() == Status::OK);
    assert(deque.empty());
    assert(deque.push_back(5) == Status::OK);

    std::cout << "PASS: linked_deque\n";
}
