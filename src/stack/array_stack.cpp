#include "ds/stack/array_stack.hpp"

namespace ds
{
ArrayStack::ArrayStack() noexcept
{
    size_ = 0;
}

void ArrayStack::clear() noexcept
{
    size_ = 0;
}

Status ArrayStack::push(int value) noexcept
{
    if (size_ == CAPACITY)
    {
        return Status::FULL;
    }

    data_[size_] = value;
    ++size_;

    return Status::OK;
}

Status ArrayStack::pop(int *out_value) noexcept
{
    if (size_ == 0)
    {
        return Status::EMPTY;
    }

    --size_;

    if (out_value != nullptr)
    {
        *out_value = data_[size_];
    }

    return Status::OK;
}

Status ArrayStack::peek(int *out_value) const noexcept
{
    if (out_value == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    if (size_ == 0)
    {
        return Status::EMPTY;
    }

    *out_value = data_[size_ - 1];
    return Status::OK;
}
} // namespace ds
