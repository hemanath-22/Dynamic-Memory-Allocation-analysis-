#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================
   HOT ALLOCATION SITE
   ========================================================= */

void hot_malloc_site()
{
    for (int i = 0; i < 10000; i++)
    {
        int *arr =
            (int *)malloc(256 * sizeof(int));

        if (arr != NULL)
        {
            arr[0] = i;
            free(arr);
        }
    }
}

/* =========================================================
   HOT CALLOC SITE
   ========================================================= */

void hot_calloc_site()
{
    for (int i = 0; i < 5000; i++)
    {
        char *buffer =
            (char *)calloc(128, sizeof(char));

        if (buffer != NULL)
        {
            strcpy(buffer, "VTune profiling");

            free(buffer);
        }
    }
}

/* =========================================================
   REALLOC HEAVY SITE
   ========================================================= */

void hot_realloc_site()
{
    char *ptr =
        (char *)malloc(32);

    if (ptr == NULL)
        return;

    for (int i = 0; i < 2000; i++)
    {
        ptr = (char *)realloc(
            ptr,
            32 + (i * 8));

        if (ptr == NULL)
            return;
    }

    free(ptr);
}

/* =========================================================
   MEMORY LEAK SITE
   ========================================================= */

void memory_leak_site()
{
    for (int i = 0; i < 1000; i++)
    {
        int *leak =
            (int *)malloc(512);

        if (leak != NULL)
        {
            leak[0] = i;
        }

        /*
           intentionally leaked
        */
    }
}

/* =========================================================
   MIXED ALLOCATION SITE
   ========================================================= */

void mixed_allocations()
{
    for (int i = 0; i < 3000; i++)
    {
        int *a =
            (int *)malloc(64);

        int *b =
            (int *)calloc(16, sizeof(int));

        if (a != NULL && b != NULL)
        {
            a[0] = i;
            b[0] = i * 2;
        }

        free(a);
        free(b);
    }
}

/* =========================================================
   MAIN
   ========================================================= */

int main()
{
    printf("===== VTUNE TEST STARTED =====\n");

    hot_malloc_site();

    hot_calloc_site();

    hot_realloc_site();

    mixed_allocations();

    memory_leak_site();

    printf("===== VTUNE TEST FINISHED =====\n");

    return 0;
}
