#include "common.h"

/* Compare unsigned bytes, ordering null pointers before non-null strings. */
int strcmp(const char *a, const char *b) {
    if (!a || !b) {
        if (a == b)
            return 0;
        if (!a)
            return -1;
        return 1;
    }
    while (*a == *b++) {
        if (!*a++)
            return 0;
    }
    return (u8)*a - (u8)b[-1];
}
