#include "ds/linear_list/singly_linked_list.hpp"

#include <new>

namespace ds
{
SList::SList() noexcept
{
    head_.data = 0;
    head_.next = nullptr;
    length_ = 0;
}

void SList::clear() noexcept
{
    SListNode *current = head_.next;

    while (current != nullptr)
    {
        /* Save the next pointer before freeing the current node. */
        SListNode *next = current->next;

        delete current;
        current = next;
    }

    head_.next = nullptr;
    length_ = 0;
}

SList::~SList() noexcept
{
    clear();
}

Status SList::insert(std::size_t index, int value) noexcept
{
    if (index > length_)
    {
        return Status::RANGE;
    }

    /*
     * Starting at the sentinel, advance index times to reach
     * the predecessor of the insertion position.
     */
    SListNode *previous = &head_;

    for (std::size_t i = 0; i < index; ++i)
    {
        previous = previous->next;
    }

    SListNode *node = new (std::nothrow) SListNode{};

    if (node == nullptr)
    {
        return Status::ALLOC;
    }

    node->data = value;

    /*
     * Link the new node to the old successor first,
     * then link the predecessor to the new node.
     */
    node->next = previous->next;
    previous->next = node;

    ++length_;

    return Status::OK;
}

Status SList::erase(std::size_t index, int *out_value) noexcept
{
    if (index >= length_)
    {
        return Status::RANGE;
    }

    SListNode *previous = &head_;

    for (std::size_t i = 0; i < index; ++i)
    {
        previous = previous->next;
    }

    SListNode *removed = previous->next;

    if (out_value != nullptr)
    {
        *out_value = removed->data;
    }

    /* Unlink before freeing; do not access removed afterward. */
    previous->next = removed->next;
    delete removed;

    --length_;

    return Status::OK;
}

Status SList::set(std::size_t index, int value) noexcept
{
    if (index >= length_)
    {
        return Status::RANGE;
    }

    SListNode *current = head_.next;

    for (std::size_t i = 0; i < index; ++i)
    {
        current = current->next;
    }

    current->data = value;
    return Status::OK;
}

Status SList::get(std::size_t index, int *out_value) const noexcept
{
    if (out_value == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    if (index >= length_)
    {
        return Status::RANGE;
    }

    const SListNode *current = head_.next;

    for (std::size_t i = 0; i < index; ++i)
    {
        current = current->next;
    }

    *out_value = current->data;

    return Status::OK;
}

Status SList::find(int value, std::size_t *out_index) const noexcept
{
    if (out_index == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    const SListNode *current = head_.next;
    std::size_t index = 0;

    while (current != nullptr)
    {
        if (current->data == value)
        {
            *out_index = index;
            return Status::OK;
        }

        current = current->next;
        ++index;
    }

    return Status::NOT_FOUND;
}
} // namespace ds
