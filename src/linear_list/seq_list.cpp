#include "ds/linear_list/seq_list.hpp"

namespace ds
{
SeqList::SeqList() noexcept
{
    length_ = 0;
}

void SeqList::clear() noexcept
{
    length_ = 0;
}

Status SeqList::insert(std::size_t index, int value) noexcept
{
    if (index > length_)
    {
        return Status::RANGE;
    }

    if (length_ == CAPACITY)
    {
        return Status::FULL;
    }

    /* Shift elements right from the end to make room at index. */
    for (std::size_t i = length_; i > index; --i)
    {
        data_[i] = data_[i - 1];
    }

    data_[index] = value;
    ++length_;

    return Status::OK;
}

Status SeqList::erase(std::size_t index, int *out_value) noexcept
{
    if (index >= length_)
    {
        return Status::RANGE;
    }

    if (out_value != nullptr)
    {
        *out_value = data_[index];
    }

    /* Shift elements left to overwrite the removed element. */
    for (std::size_t i = index; i + 1 < length_; ++i)
    {
        data_[i] = data_[i + 1];
    }

    --length_;
    return Status::OK;
}

Status SeqList::set(std::size_t index, int value) noexcept
{
    if (index >= length_)
    {
        return Status::RANGE;
    }

    data_[index] = value;
    return Status::OK;
}

Status SeqList::get(std::size_t index, int *out_value) const noexcept
{
    if (out_value == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    if (index >= length_)
    {
        return Status::RANGE;
    }

    *out_value = data_[index];
    return Status::OK;
}

Status SeqList::find(int value, std::size_t *out_index) const noexcept
{
    if (out_index == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    for (std::size_t i = 0; i < length_; ++i)
    {
        if (data_[i] == value)
        {
            *out_index = i;
            return Status::OK;
        }
    }

    return Status::NOT_FOUND;
}
} // namespace ds
