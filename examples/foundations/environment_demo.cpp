#include <iostream>

#include "ds/common/status.hpp"

int main()
{
    const ds::Status status = ds::Status::OK;
    std::cout << "408-ds: C++17 build and run OK (status=" << static_cast<int>(status) << ").\n";
    std::cout << "C++ standard: " << __cplusplus << "; pointer size: " << sizeof(void *)
              << " bytes.\n";
}
