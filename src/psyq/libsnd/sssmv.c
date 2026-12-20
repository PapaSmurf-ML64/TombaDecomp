#include "common.h"

/* Scale both master volume channels and select them for the SPU update. */
void SsSetMVol(s16 left, s16 right) {
    struct {
        u32 mask;
        s16 left, right;
        u8 unk08[32];
    } attr;

    attr.mask = 3;
    attr.left = left * 129;
    attr.right = right * 129;
    SpuSetCommonAttr(&attr);
}
