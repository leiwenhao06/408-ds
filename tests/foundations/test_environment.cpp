#include <cassert>
#include <iostream>
#include <memory>

#include "ds/common/status.hpp"

static_assert(__cplusplus >= 201703L, "C++17 or later is required");

int main()
{
    auto values = std::make_unique<int[]>(3);
    values[0] = 1;
    values[1] = 2;
    values[2] = 3;
    assert(values[0] + values[1] + values[2] == 6);
    assert(static_cast<int>(ds::Status::OK) == 0);
    std::cout << "PASS: environment (C++17, assertions, RAII)\n";
}
