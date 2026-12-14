#include "ds/stack/linked_stack.hpp"

#include <new>

namespace ds
{
LinkedStack::LinkedStack() noexcept
{
    top_ = nullptr;
    size_ = 0;
}

void LinkedStack::clear() noexcept
{
    LinkedStackNode *current = top_;

    while (current != nullptr)
    {
        LinkedStackNode *next = current->next;
        delete current;
        current = next;
    }

    top_ = nullptr;
    size_ = 0;
}

LinkedStack::~LinkedStack() noexcept
{
    clear();
}

Status LinkedStack::push(int value) noexcept
{
    LinkedStackNode *node = new (std::nothrow) LinkedStackNode{};

    if (node == nullptr)
    {
        return Status::ALLOC;
    }

    node->data = value;
    node->next = top_;
    top_ = node;
    ++size_;

    return Status::OK;
}

Status LinkedStack::pop(int *out_value) noexcept
{
    if (top_ == nullptr)
    {
        return Status::EMPTY;
    }

    LinkedStackNode *removed = top_;

    if (out_value != nullptr)
    {
        *out_value = removed->data;
    }

    top_ = removed->next;
    delete removed;
    --size_;

    return Status::OK;
}

Status LinkedStack::peek(int *out_value) const noexcept
{
    if (out_value == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    if (top_ == nullptr)
    {
        return Status::EMPTY;
    }

    *out_value = top_->data;
    return Status::OK;
}
} // namespace ds
