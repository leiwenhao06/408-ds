#ifndef DS_QUEUE_CIRCULAR_QUEUE_HPP
#define DS_QUEUE_CIRCULAR_QUEUE_HPP

#include <cstddef>

#include "ds/common/status.hpp"

namespace ds
{
// Construction creates an empty container; clear() makes it reusable.
// Removal output pointers may be null; peek/get/find output pointers are required.
class CircularQueue
{
  public:
    static constexpr std::size_t CAPACITY = 100;

    CircularQueue() noexcept;
    void clear() noexcept;
    Status enqueue(int value) noexcept;
    Status dequeue(int *out_value = nullptr) noexcept;
    Status peek(int *out_value) const noexcept;

    std::size_t size() const noexcept
    {
        return size_;
    }
    bool empty() const noexcept
    {
        return size() == 0;
    }

  private:
    int data_[CAPACITY]{};
    std::size_t front_{};
    std::size_t size_{};
};
} // namespace ds

#endif
