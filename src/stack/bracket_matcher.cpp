#include "ds/stack/bracket_matcher.hpp"

#include "ds/stack/linked_stack.hpp"

namespace ds
{
Status BracketMatcher::match(std::string_view text, bool *out_matched) noexcept
{
    if (out_matched == nullptr)
    {
        return Status::INVALID_ARGUMENT;
    }

    LinkedStack stack;

    for (char ch : text)
    {
        if (ch == '(' || ch == '[' || ch == '{')
        {
            const Status status = stack.push(ch);

            if (status != Status::OK)
            {
                return status;
            }

            continue;
        }

        if (ch != ')' && ch != ']' && ch != '}')
        {
            continue;
        }

        int opening = 0;
        const Status status = stack.pop(&opening);

        if (status == Status::EMPTY)
        {
            *out_matched = false;
            return Status::OK;
        }

        if (status != Status::OK)
        {
            return status;
        }

        const bool is_pair =
            (opening == '(' && ch == ')') ||
            (opening == '[' && ch == ']') ||
            (opening == '{' && ch == '}');

        if (!is_pair)
        {
            *out_matched = false;
            return Status::OK;
        }
    }

    *out_matched = stack.empty();
    return Status::OK;
}
} // namespace ds
