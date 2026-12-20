#include "common.h"

extern volatile u16 *D_80097C48;
extern s16 D_800977FC, D_800977FE;

/* Write selected left and right reverb depths. A zero mask selects both. */
s32 SpuSetReverbDepth(void *settings) {
    typedef struct {
        u32 mask;
        s32 mode;
        s16 left, right;
    } ReverbAttr;
    ReverbAttr *attr = settings;
    u32 mask = attr->mask;
    s32 both = mask == 0;

    if (both || (mask & 2)) {
        D_80097C48[194] = attr->left;
        D_800977FC = attr->left;
    }
    if (both || (mask & 4)) {
        D_80097C48[195] = attr->right;
        D_800977FE = attr->right;
    }
    return 0;
}
