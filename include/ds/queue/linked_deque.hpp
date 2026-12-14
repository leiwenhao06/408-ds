#ifndef DS_QUEUE_LINKED_DEQUE_HPP
#define DS_QUEUE_LINKED_DEQUE_HPP

#include <cstddef>

#include "ds/common/status.hpp"

namespace ds
{
// Construction creates an empty container; clear() makes it reusable.
// Removal output pointers may be null; peek/get/find output pointers are required.
class LinkedDeque
{
  public:
    // Nodes belong to this object; shallow copies would double-delete them.
    LinkedDeque(const LinkedDeque &) = delete;
    LinkedDeque &operator=(const LinkedDeque &) = delete;
    LinkedDeque(LinkedDeque &&) = delete;
    LinkedDeque &operator=(LinkedDeque &&) = delete;

    LinkedDeque() noexcept;
    void clear() noexcept;
    ~LinkedDeque() noexcept;
    Status push_front(int value) noexcept;
    Status push_back(int value) noexcept;
    Status pop_front(int *out_value = nullptr) noexcept;
    Status pop_back(int *out_value = nullptr) noexcept;
    Status peek_front(int *out_value) const noexcept;
    Status peek_back(int *out_value) const noexcept;

    std::size_t size() const noexcept
    {
        return size_;
    }
    bool empty() const noexcept
    {
        return size() == 0;
    }

  private:
    struct LinkedDequeNode
    {
        int data;
        struct LinkedDequeNode *prev;
        struct LinkedDequeNode *next;
    };

    LinkedDequeNode head_{};
    LinkedDequeNode tail_{};
    std::size_t size_{};
};
} // namespace ds

#endif
