#include "ds/linear_list/seq_list.h"

DsStatus seq_list_init(SeqList *list)
{
    if (list == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    list->length = 0;
    return DS_OK;
}

void seq_list_clear(SeqList *list)
{
    if (list != NULL)
    {
        list->length = 0;
    }
}

DsStatus seq_list_insert(SeqList *list, size_t index, int value)
{
    if (list == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index > list->length)
    {
        return DS_ERR_RANGE;
    }

    if (list->length == SEQ_LIST_CAPACITY)
    {
        return DS_ERR_FULL;
    }

    /* Shift elements right from the end to make room at index. */
    for (size_t i = list->length; i > index; --i)
    {
        list->data[i] = list->data[i - 1];
    }

    list->data[index] = value;
    ++list->length;

    return DS_OK;
}

DsStatus seq_list_erase(SeqList *list, size_t index, int *out_value)
{
    if (list == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index >= list->length)
    {
        return DS_ERR_RANGE;
    }

    if (out_value != NULL)
    {
        *out_value = list->data[index];
    }

    /* Shift elements left to overwrite the removed element. */
    for (size_t i = index; i + 1 < list->length; ++i)
    {
        list->data[i] = list->data[i + 1];
    }

    --list->length;
    return DS_OK;
}

DsStatus seq_list_set(SeqList *list, size_t index, int value)
{
    if (list == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index >= list->length)
    {
        return DS_ERR_RANGE;
    }

    list->data[index] = value;
    return DS_OK;
}

DsStatus seq_list_get(const SeqList *list, size_t index, int *out_value)
{
    if (list == NULL || out_value == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    if (index >= list->length)
    {
        return DS_ERR_RANGE;
    }

    *out_value = list->data[index];
    return DS_OK;
}

DsStatus seq_list_find(const SeqList *list, int value, size_t *out_index)
{
    if (list == NULL || out_index == NULL)
    {
        return DS_ERR_INVALID_ARGUMENT;
    }

    for (size_t i = 0; i < list->length; ++i)
    {
        if (list->data[i] == value)
        {
            *out_index = i;
            return DS_OK;
        }
    }

    return DS_ERR_NOT_FOUND;
}
