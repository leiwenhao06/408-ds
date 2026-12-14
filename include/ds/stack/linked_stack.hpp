#ifndef DS_STACK_LINKED_STACK_HPP
#define DS_STACK_LINKED_STACK_HPP

#include <cstddef>

#include "ds/common/status.hpp"

namespace ds
{
// Construction creates an empty container; clear() makes it reusable.
// Removal output pointers may be null; peek/get/find output pointers are required.
class LinkedStack
{
  public:
    // Nodes belong to this object; shallow copies would double-delete them.
    LinkedStack(const LinkedStack &) = delete;
    LinkedStack &operator=(const LinkedStack &) = delete;
    LinkedStack(LinkedStack &&) = delete;
    LinkedStack &operator=(LinkedStack &&) = delete;

    LinkedStack() noexcept;
    void clear() noexcept;
    ~LinkedStack() noexcept;
    Status push(int value) noexcept;
    Status pop(int *out_value = nullptr) noexcept;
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
    struct LinkedStackNode
    {
        int data;
        struct LinkedStackNode *next;
    };

    LinkedStackNode *top_{};
    std::size_t size_{};
};
} // namespace ds

#endif
