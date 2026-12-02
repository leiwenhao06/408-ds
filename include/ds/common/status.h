#ifndef DS_COMMON_STATUS_H
#define DS_COMMON_STATUS_H

/* Operations return a status; retrieved values use output parameters. */
typedef enum {
    DS_OK = 0,
    DS_ERR_INVALID_ARGUMENT,
    DS_ERR_RANGE,
    DS_ERR_EMPTY,
    DS_ERR_FULL,
    DS_ERR_ALLOC,
    DS_ERR_NOT_FOUND
} DsStatus;

#endif
