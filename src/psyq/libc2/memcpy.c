#include "common.h"

/* Copy bytes forward and return the original destination pointer. */
void *memcpy(void *dest, const void *src, u32 count) {
    void *start;

    if (!dest)
        return 0;
    start = dest;
    while ((s32)count > 0) {
        *(u8 *)dest = *(const u8 *)src;
        src = (const u8 *)src + 1;
        dest = (u8 *)dest + 1;
        count--;
    }
    return start;
}
