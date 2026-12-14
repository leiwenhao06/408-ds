#include "ds/linear_list/doubly_linked_list.hpp"

#include <new>

namespace ds
{
DList::DList() noexcept
{
    head_.data = 0;
    head_.prior = nullptr;
    head_.next = nullptr;
    length_ = 0;
}

void DList::clear() noexcept
{
    DListNode *current = head_.next;

    while (current != nullptr)
    {
        DListNode *next = current->next;
        delete current;
        current = next;
    }

    head_.next = nullptr;
    length_ = 0;
}

DList::~DList() noexcept
{
    clear();
}

Status DList::insert(std::size_t index, int value) noexcept
{
    if (index > length_)
    {
        return Status::RANGE;
    }

    /* Find the predecessor; index 0 uses the sentinel node. */
    DListNode *previous = &head_;

    for (std::size_t i = 0; i < index; ++i)
    {
        previous = previous->next;
    }

    DListNode *node = new (std::nothrow) DListNode{};

    if (node == nullptr)
    {
        return Status::ALLOC;
    }

    node->data = value;
    node->prior = previous;
    node->next = previous->next;

    if (node->next != nullptr)
    {
        node->next->prior = node;
    }

    previous->next = node;
    ++length_;

    return Status::OK;
}

Status DList::erase(std::size_t index, int *out_value) noexcept
{
    if (index >= length_)
    {
        return Status::RANGE;
    }

    /* Walk from the first data node to the node to remove. */
    DListNode *removed = head_.next;

    for (std::size_t i = 0; i < index; ++i)
    {
        removed = removed->next;
    }

    if (out_value != nullptr)
    {
        *out_value = removed->data;
    }

    removed->prior->next = removed->next;

    if (removed->next != nullptr)
    {
        removed->next->prior = removed->prior;
    }

    delete removed;
    --length_;

    return Status::OK;
}

Status DList::set(std::size_t index, int value) noexcept
{
    if (index >= length_)
    {
        return Status::RANGE;
    }

    DListNode *current = head_.next;

    for (std::size_t i = 0; i < index; ++i)
    {
        current = current->next;
    }

    current->data = value;
    return Status::OK;
}

Status DList::get(std::size_t index, int *out_value) const noexcept
{
    if (out_value == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    if (index >= length_)
    {
        return Status::RANGE;
    }

    const DListNode *current = head_.next;

    for (std::size_t i = 0; i < index; ++i)
    {
        current = current->next;
    }

    *out_value = current->data;
    return Status::OK;
}

Status DList::find(int value, std::size_t *out_index) const noexcept
{
    if (out_index == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    const DListNode *current = head_.next;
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
