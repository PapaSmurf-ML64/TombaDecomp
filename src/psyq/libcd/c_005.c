#include "common.h"

extern u32 D_800A3028, D_8009BC78, D_8009C9FC, D_8009C95C;
extern void (*D_8009C85C)(void), (*D_8009C860)(void);

void StSetMask(u32 a, u32 b, u32 c);

/* Set the stream mask, mode bit and callbacks, then start with fresh counters. */
void StSetStream(s32 mode, s32 start, s32 end, void (*before)(void), void (*after)(void)) {
    StSetMask(1, start, end);
    D_800A3028 = 0;
    D_8009C85C = before;
    D_8009BC78 = mode & 1;
    D_8009C9FC = 0;
    D_8009C95C = 0;
    D_8009BC74 = 0;
    D_8009B69C = 0;
    D_8009C860 = after;
}
