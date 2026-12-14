#ifndef DS_LINEAR_LIST_SEQ_LIST_HPP
#define DS_LINEAR_LIST_SEQ_LIST_HPP

#include <cstddef>

#include "ds/common/status.hpp"

namespace ds
{
// Construction creates an empty container; clear() makes it reusable.
// Removal output pointers may be null; peek/get/find output pointers are required.
class SeqList
{
  public:
    static constexpr std::size_t CAPACITY = 100;

    SeqList() noexcept;
    void clear() noexcept;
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
    int data_[CAPACITY]{};
    std::size_t length_{};
};
} // namespace ds

#endif
