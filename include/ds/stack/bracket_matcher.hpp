#ifndef DS_STACK_BRACKET_MATCHER_HPP
#define DS_STACK_BRACKET_MATCHER_HPP

#include <string_view>

#include "ds/common/status.hpp"

namespace ds
{
class BracketMatcher
{
    public:
    // Check (), [], and {}; ignore all other characters.
    // Empty input is balanced.
    // out_matched must not be null and ramains unchanged on failure.
    static Status match(std::string_view text, bool *out_matched) noexcept;
};
} // namespace ds

#endif
