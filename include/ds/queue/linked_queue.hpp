#ifndef DS_QUEUE_LINKED_QUEUE_HPP
#define DS_QUEUE_LINKED_QUEUE_HPP

#include <cstddef>

#include "ds/common/status.hpp"

namespace ds
{
// Construction creates an empty container; clear() makes it reusable.
// Removal output pointers may be null; peek/get/find output pointers are required.
class LinkedQueue
{
  public:
    // Nodes belong to this object; shallow copies would double-delete them.
    LinkedQueue(const LinkedQueue &) = delete;
    LinkedQueue &operator=(const LinkedQueue &) = delete;
    LinkedQueue(LinkedQueue &&) = delete;
    LinkedQueue &operator=(LinkedQueue &&) = delete;

    LinkedQueue() noexcept;
    void clear() noexcept;
    ~LinkedQueue() noexcept;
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
    struct LinkedQueueNode
    {
        int data;
        struct LinkedQueueNode *next;
    };

    LinkedQueueNode head_{};
    LinkedQueueNode *rear_{};
    std::size_t size_{};
};
} // namespace ds

#endif
