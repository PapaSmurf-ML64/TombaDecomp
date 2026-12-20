#include "common.h"

/* Copy bytes forward and return the original source pointer. */
void *bcopy(void *src, void *dest, int count) {
    void *start;

    if (!src)
        return 0;
    start = src;
    while (count > 0) {
        *(u8 *)dest = *(u8 *)src;
        src = (u8 *)src + 1;
        dest = (u8 *)dest + 1;
        count--;
    }
    return start;
}
