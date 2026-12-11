#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "ds/common/status.h"

_Static_assert(__STDC_VERSION__ >= 201112L, "C11 or later is required");

int main(void)
{
    int *values = malloc(3 * sizeof(*values));
    if (values == NULL)
    {
        fputs("FAIL: allocation failed\n", stderr);
        return EXIT_FAILURE;
    }

    values[0] = 1;
    values[1] = 2;
    values[2] = 3;
    assert(values[0] + values[1] + values[2] == 6);
    assert(DS_OK == 0);
    free(values);
    puts("PASS: environment (C11, headers, assertions, allocation)");
    return EXIT_SUCCESS;
}
