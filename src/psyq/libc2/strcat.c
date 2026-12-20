#include "common.h"

extern u32 strlen(const char *);

/* Append a string unless either pointer is null or the strings share a terminator. */
char *strcat(char *dest, const char *src) {
    char *start;

    if (!dest || !src)
        return 0;
    if (dest + strlen(dest) != src + strlen(src)) {
        start = dest;
        while (*dest++)
            ;
        dest--;
        while ((*dest++ = *src++) != 0)
            ;
        return start;
    }
    return 0;
}
