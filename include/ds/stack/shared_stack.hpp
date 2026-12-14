#ifndef DS_STACK_SHARED_STACK_HPP
#define DS_STACK_SHARED_STACK_HPP

#include <cstddef>

#include "ds/common/status.hpp"

namespace ds
{
enum class SharedStackSide
{
    LEFT,
    RIGHT
};

// Construction creates an empty container; clear() makes it reusable.
// Removal output pointers may be null; peek/get/find output pointers are required.
class SharedStack
{
  public:
    static constexpr std::size_t CAPACITY = 100;

    SharedStack() noexcept;
    void clear() noexcept;
    Status push(SharedStackSide side, int value) noexcept;
    Status pop(SharedStackSide side, int *out_value = nullptr) noexcept;
    Status peek(SharedStackSide side, int *out_value) const noexcept;

    std::size_t left_size() const noexcept
    {
        return left_size_;
    }
    std::size_t right_size() const noexcept
    {
        return right_size_;
    }
    std::size_t size() const noexcept
    {
        return left_size_ + right_size_;
    }
    bool empty() const noexcept
    {
        return size() == 0;
    }

  private:
    int data_[CAPACITY]{};
    std::size_t left_size_{};
    std::size_t right_size_{};
};
} // namespace ds

#endif
