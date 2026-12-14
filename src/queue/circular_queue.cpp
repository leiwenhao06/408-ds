#include "ds/queue/circular_queue.hpp"

namespace ds
{
CircularQueue::CircularQueue() noexcept
{
    front_ = 0;
    size_ = 0;
}

void CircularQueue::clear() noexcept
{
    front_ = 0;
    size_ = 0;
}

Status CircularQueue::enqueue(int value) noexcept
{
    if (size_ == CAPACITY)
    {
        return Status::FULL;
    }

    std::size_t rear = (front_ + size_) % CAPACITY;

    data_[rear] = value;
    ++size_;

    return Status::OK;
}

Status CircularQueue::dequeue(int *out_value) noexcept
{
    if (size_ == 0)
    {
        return Status::EMPTY;
    }

    if (out_value != nullptr)
    {
        *out_value = data_[front_];
    }

    front_ = (front_ + 1) % CAPACITY;
    --size_;

    return Status::OK;
}

Status CircularQueue::peek(int *out_value) const noexcept
{
    if (out_value == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    if (size_ == 0)
    {
        return Status::EMPTY;
    }

    *out_value = data_[front_];
    return Status::OK;
}
} // namespace ds
