#include "common.h"

/* Copy a terminated string, returning null if either pointer is null. */
char *strcpy(char *dest, const char *src) {
    char *start;

    if (!dest)
        return 0;
    start = dest;
    if (!src)
        return 0;
    while ((*dest++ = *src++) != 0)
        ;
    return start;
}
