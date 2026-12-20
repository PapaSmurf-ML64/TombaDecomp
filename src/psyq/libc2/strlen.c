#include "common.h"

/* Count characters up to the terminator. A null pointer gives zero. */
u32 strlen(const char *s) {
    u32 length = 0;

    if (!s)
        return 0;
    while (*s++)
        length++;
    return length;
}
