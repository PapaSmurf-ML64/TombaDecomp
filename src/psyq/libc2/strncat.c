#include "common.h"

/* Append at most count bytes and terminate the destination. */
char *strncat(char *dest, const char *src, int count) {
    char *start;

    if (!dest)
        return 0;
    start = dest;
    if (!src)
        return 0;
    while (*dest++)
        ;
    dest--;
    while ((*dest++ = *src++) != 0) {
        if (--count < 0) {
            dest[-1] = 0;
            break;
        }
    }
    return start;
}
