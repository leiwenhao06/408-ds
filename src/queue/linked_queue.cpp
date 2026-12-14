#include "ds/queue/linked_queue.hpp"

#include <new>

namespace ds
{
LinkedQueue::LinkedQueue() noexcept
{
    head_.data = 0;
    head_.next = nullptr;
    rear_ = &head_;
    size_ = 0;
}

void LinkedQueue::clear() noexcept
{
    LinkedQueueNode *current = head_.next;

    while (current != nullptr)
    {
        LinkedQueueNode *next = current->next;
        delete current;
        current = next;
    }

    head_.next = nullptr;
    rear_ = &head_;
    size_ = 0;
}

LinkedQueue::~LinkedQueue() noexcept
{
    clear();
}

Status LinkedQueue::enqueue(int value) noexcept
{
    LinkedQueueNode *node = new (std::nothrow) LinkedQueueNode{};

    if (node == nullptr)
    {
        return Status::ALLOC;
    }

    node->data = value;
    node->next = nullptr;

    rear_->next = node;
    rear_ = node;
    ++size_;

    return Status::OK;
}

Status LinkedQueue::dequeue(int *out_value) noexcept
{
    if (head_.next == nullptr)
    {
        return Status::EMPTY;
    }

    LinkedQueueNode *removed = head_.next;

    if (out_value != nullptr)
    {
        *out_value = removed->data;
    }

    head_.next = removed->next;

    /* The queue becomes empty when its last data node is removed. */
    if (rear_ == removed)
    {
        rear_ = &head_;
    }

    delete removed;
    --size_;

    return Status::OK;
}

Status LinkedQueue::peek(int *out_value) const noexcept
{
    if (out_value == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    if (head_.next == nullptr)
    {
        return Status::EMPTY;
    }

    *out_value = head_.next->data;
    return Status::OK;
}
} // namespace ds
