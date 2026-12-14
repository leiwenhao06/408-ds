#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <type_traits>
#include <vector>

#include "ds/linear_list/seq_list.hpp"

using ds::SeqList;
using ds::Status;

int main()
{
    SeqList list;
    std::vector<int> expected;
    std::mt19937 random(408);
    int value = -1;
    std::size_t found = 0;
    assert(list.empty());
    assert(list.get(0, &value) == Status::RANGE);
    assert(list.get(0, nullptr) == Status::INVALID_ARGUMENT);
    assert(list.find(0, nullptr) == Status::INVALID_ARGUMENT);
    assert(list.insert(1, 0) == Status::RANGE);
    assert(list.erase(0) == Status::RANGE);
    for (int step = 0; step < 2000; ++step)
    {
        const auto index = random() % (expected.size() + 1);
        const int input = static_cast<int>(random() % 50);
        switch (random() % 4)
        {
        case 0:
            if (expected.size() < 100)
            {
                assert(list.insert(index, input) == Status::OK);
                expected.insert(expected.begin() + index, input);
            }
            break;
        case 1:
            if (index < expected.size())
            {
                assert(list.erase(index, &value) == Status::OK);
                assert(value == expected[index]);
                expected.erase(expected.begin() + index);
            }
            break;
        case 2:
            if (index < expected.size())
            {
                assert(list.set(index, input) == Status::OK);
                expected[index] = input;
            }
            break;
        default:
            assert(list.find(-1, &found) == Status::NOT_FOUND);
            break;
        }
        assert(list.size() == expected.size());
        for (std::size_t i = 0; i < expected.size(); ++i)
        {
            assert(list.get(i, &value) == Status::OK);
            assert(value == expected[i]);
        }
    }
    list.clear();
    list.clear();
    assert(list.empty());
    assert(list.insert(0, 7) == Status::OK);
    assert(list.insert(1, 7) == Status::OK);
    assert(list.find(7, &found) == Status::OK && found == 0);
    assert(list.erase(0) == Status::OK);
    assert(list.erase(0) == Status::OK);
    assert(list.empty());
    assert(list.set(0, 1) == Status::RANGE);
    assert(list.insert(0, 9) == Status::OK);
    for (std::size_t i = 1; i < SeqList::CAPACITY; ++i)
    {
        assert(list.insert(list.size(), static_cast<int>(i)) == Status::OK);
    }
    assert(list.insert(0, 100) == Status::FULL);
    auto copy = list;
    assert(copy.set(0, -1) == Status::OK);
    assert(list.get(0, &value) == Status::OK && value == 9);

    std::cout << "PASS: seq_list\n";
}
