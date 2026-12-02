#include <stdio.h>

#include "ds/common/status.h"

int main(void)
{
    const DsStatus status = DS_OK;

    /* Set a breakpoint here and inspect status in VS Code. */
    printf("408-ds: C11 build and run OK (status=%d).\n", (int)status);
    printf("C standard: %ld; pointer size: %zu bytes.\n",
           (long)__STDC_VERSION__, sizeof(void *));
    return 0;
}
