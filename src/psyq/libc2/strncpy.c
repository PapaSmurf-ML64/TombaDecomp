#include "common.h"

/* Copy count bytes, padding with zeroes after the source terminator. */
char *strncpy(char *dest, const char *src, int count) {
    char *start;
    int i;

    if (!dest || !src)
        return 0;
    start = dest;
    for (i = 0; i < count; i++) {
        if (!(*dest++ = *src++)) {
            /* Enter at the increment because the terminator was already copied. */
            goto checkPadding;
        pad:
            *dest++ = 0;
        checkPadding:
            if (++i < count)
                goto pad;
            break;
        }
    }
    return start;
}
