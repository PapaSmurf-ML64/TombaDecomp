#include "common.h"

u32 _spu_write(void *data, u32 size);

/* Limit the write to usable sound RAM and mark a polled transfer pending. */
u32 SpuWrite(void *data, u32 size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_write(data, size);
    if (!D_80097C80) {
        D_80097C7C = 0;
    }
    return size;
}
