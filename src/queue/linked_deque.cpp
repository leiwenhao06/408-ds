#include "ds/queue/linked_deque.hpp"

#include <new>

namespace ds
{
LinkedDeque::LinkedDeque() noexcept
{
    head_.prev = nullptr;
    head_.next = &tail_;
    tail_.prev = &head_;
    tail_.next = nullptr;
    size_ = 0;
}

void LinkedDeque::clear() noexcept
{
    LinkedDequeNode *current = head_.next;

    while (current != &tail_)
    {
        LinkedDequeNode *next = current->next;
        delete current;
        current = next;
    }

    head_.next = &tail_;
    tail_.prev = &head_;
    size_ = 0;
}

LinkedDeque::~LinkedDeque() noexcept
{
    clear();
}

Status LinkedDeque::push_front(int value) noexcept
{
    LinkedDequeNode *node = new (std::nothrow) LinkedDequeNode{};

    if (node == nullptr)
    {
        return Status::ALLOC;
    }

    node->data = value;
    node->prev = &head_;
    node->next = head_.next;

    head_.next->prev = node;
    head_.next = node;
    ++size_;

    return Status::OK;
}

Status LinkedDeque::push_back(int value) noexcept
{
    LinkedDequeNode *node = new (std::nothrow) LinkedDequeNode{};

    if (node == nullptr)
    {
        return Status::ALLOC;
    }

    node->data = value;
    node->prev = tail_.prev;
    node->next = &tail_;

    tail_.prev->next = node;
    tail_.prev = node;
    ++size_;

    return Status::OK;
}

Status LinkedDeque::pop_front(int *out_value) noexcept
{
    if (size_ == 0)
    {
        return Status::EMPTY;
    }

    LinkedDequeNode *removed = head_.next;

    if (out_value != nullptr)
    {
        *out_value = removed->data;
    }

    head_.next = removed->next;
    removed->next->prev = &head_;

    delete removed;
    --size_;

    return Status::OK;
}

Status LinkedDeque::pop_back(int *out_value) noexcept
{
    if (size_ == 0)
    {
        return Status::EMPTY;
    }

    LinkedDequeNode *removed = tail_.prev;

    if (out_value != nullptr)
    {
        *out_value = removed->data;
    }

    tail_.prev = removed->prev;
    removed->prev->next = &tail_;

    delete removed;
    --size_;

    return Status::OK;
}

Status LinkedDeque::peek_front(int *out_value) const noexcept
{
    if (out_value == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    if (size_ == 0)
    {
        return Status::EMPTY;
    }

    *out_value = head_.next->data;
    return Status::OK;
}

Status LinkedDeque::peek_back(int *out_value) const noexcept
{
    if (out_value == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    if (size_ == 0)
    {
        return Status::EMPTY;
    }

    *out_value = tail_.prev->data;
    return Status::OK;
}
} // namespace ds
