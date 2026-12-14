#ifndef DS_LINEAR_LIST_SINGLY_LINKED_LIST_HPP
#define DS_LINEAR_LIST_SINGLY_LINKED_LIST_HPP

#include <cstddef>

#include "ds/common/status.hpp"

namespace ds
{
// Construction creates an empty container; clear() makes it reusable.
// Removal output pointers may be null; peek/get/find output pointers are required.
class SList
{
  public:
    // Nodes belong to this object; shallow copies would double-delete them.
    SList(const SList &) = delete;
    SList &operator=(const SList &) = delete;
    SList(SList &&) = delete;
    SList &operator=(SList &&) = delete;

    SList() noexcept;
    void clear() noexcept;
    ~SList() noexcept;
    Status insert(std::size_t index, int value) noexcept;
    Status erase(std::size_t index, int *out_value = nullptr) noexcept;
    Status set(std::size_t index, int value) noexcept;
    Status get(std::size_t index, int *out_value) const noexcept;
    Status find(int value, std::size_t *out_index) const noexcept;

    std::size_t size() const noexcept
    {
        return length_;
    }
    bool empty() const noexcept
    {
        return size() == 0;
    }

  private:
    struct SListNode
    {
        int data;               /* Stored value. */
        struct SListNode *next; /* Next node. */
    };

    SListNode head_{};
    std::size_t length_{};
};
} // namespace ds

#endif
