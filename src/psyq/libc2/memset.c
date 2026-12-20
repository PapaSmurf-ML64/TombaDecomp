#include "common.h"

/* Fill a positive byte count and return the start of the filled range. */
void *memset(void *dest, int value, int count) {
    void *start;

    if (!dest)
        return 0;
    if (count <= 0)
        return 0;
    start = dest;
    while (count > 0) {
        *(u8 *)dest = value;
        dest = (u8 *)dest + 1;
        count--;
    }
    return start;
}
