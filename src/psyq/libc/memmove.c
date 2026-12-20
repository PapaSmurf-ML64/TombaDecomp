#include "common.h"

/* Copy overlapping ranges. The forward path returns the advanced destination. */
void *memmove(void *dest, const void *src, u32 size) {
    u8 *out = dest;
    const u8 *in = src;

    if (out >= in) {
        while ((int)size-- > 0)
            out[size] = in[size];
    } else {
        while ((int)size-- > 0)
            *out++ = *in++;
    }
    return out;
}
