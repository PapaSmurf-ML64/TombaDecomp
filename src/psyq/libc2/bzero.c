#include "common.h"

/* Clear a positive byte count and return the start of the cleared range. */
void *bzero(void *dest, int count) {
    void *start;

    if (!dest)
        return 0;
    if (count <= 0)
        return 0;
    start = dest;
    while (count > 0) {
        *(u8 *)dest = 0;
        dest = (u8 *)dest + 1;
        count--;
    }
    return start;
}
