#ifndef DS_COMMON_STATUS_HPP
#define DS_COMMON_STATUS_HPP

namespace ds
{
enum class Status
{
    OK = 0,
    INVALID_ARGUMENT,
    RANGE,
    EMPTY,
    FULL,
    ALLOC,
    NOT_FOUND
};
} // namespace ds

#endif
