#include "ds/stack/shared_stack.hpp"

namespace ds
{
SharedStack::SharedStack() noexcept
{
    left_size_ = 0;
    right_size_ = 0;
}

void SharedStack::clear() noexcept
{
    left_size_ = 0;
    right_size_ = 0;
}

Status SharedStack::push(SharedStackSide side, int value) noexcept
{
    if ((side != SharedStackSide::LEFT && side != SharedStackSide::RIGHT))
    {
        return Status::INVALID_ARGUMENT;
    }

    if (left_size_ + right_size_ == CAPACITY)
    {
        return Status::FULL;
    }

    if (side == SharedStackSide::LEFT)
    {
        data_[left_size_] = value;
        ++left_size_;
    }
    else
    {
        std::size_t index = CAPACITY - 1 - right_size_;
        data_[index] = value;
        ++right_size_;
    }

    return Status::OK;
}

Status SharedStack::pop(SharedStackSide side, int *out_value) noexcept
{
    if ((side != SharedStackSide::LEFT && side != SharedStackSide::RIGHT))
    {
        return Status::INVALID_ARGUMENT;
    }

    if (side == SharedStackSide::LEFT)
    {
        if (left_size_ == 0)
        {
            return Status::EMPTY;
        }

        --left_size_;

        if (out_value != nullptr)
        {
            *out_value = data_[left_size_];
        }
    }
    else
    {
        if (right_size_ == 0)
        {
            return Status::EMPTY;
        }

        --right_size_;
        std::size_t index = CAPACITY - 1 - right_size_;

        if (out_value != nullptr)
        {
            *out_value = data_[index];
        }
    }

    return Status::OK;
}

Status SharedStack::peek(SharedStackSide side, int *out_value) const noexcept
{
    if (out_value == nullptr || (side != SharedStackSide::LEFT && side != SharedStackSide::RIGHT))
    {
        return Status::INVALID_ARGUMENT;
    }

    if (side == SharedStackSide::LEFT)
    {
        if (left_size_ == 0)
        {
            return Status::EMPTY;
        }

        *out_value = data_[left_size_ - 1];
    }
    else
    {
        if (right_size_ == 0)
        {
            return Status::EMPTY;
        }

        std::size_t index = CAPACITY - right_size_;
        *out_value = data_[index];
    }

    return Status::OK;
}
} // namespace ds
