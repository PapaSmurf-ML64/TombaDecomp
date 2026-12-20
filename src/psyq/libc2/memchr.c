#include "common.h"

/* Locate the first byte equal to the low byte of value in a positive range. */
void *memchr(const void *src, int value, int count) {
    const u8 *p = src;

    if (!src)
        return 0;
    if (count <= 0)
        return 0;
    while (--count >= 0) {
        if (*p++ == (u8)value)
            return (void *)(p - 1);
    }
    return 0;
}
