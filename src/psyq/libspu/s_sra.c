#include "common.h"


typedef struct {
    u32 mask;
    u16 values[32];
} ReverbRegs;

/* Write the selected reverb registers, or all of them if the mask is zero. */
void _spu_setReverbAttr(ReverbRegs *attr) {
    u32 mask = attr->mask;
    s32 all = mask == 0;

#define WRITE_REVERB(i) \
    if (all || (mask & (1U << (i)))) { \
        D_80097C48[224 + (i)] = attr->values[i]; \
    }

    WRITE_REVERB(0)
    WRITE_REVERB(1)
    WRITE_REVERB(2)
    WRITE_REVERB(3)
    WRITE_REVERB(4)
    WRITE_REVERB(5)
    WRITE_REVERB(6)
    WRITE_REVERB(7)
    WRITE_REVERB(8)
    WRITE_REVERB(9)
    WRITE_REVERB(10)
    WRITE_REVERB(11)
    WRITE_REVERB(12)
    WRITE_REVERB(13)
    WRITE_REVERB(14)
    WRITE_REVERB(15)
    WRITE_REVERB(16)
    WRITE_REVERB(17)
    WRITE_REVERB(18)
    WRITE_REVERB(19)
    WRITE_REVERB(20)
    WRITE_REVERB(21)
    WRITE_REVERB(22)
    WRITE_REVERB(23)
    WRITE_REVERB(24)
    WRITE_REVERB(25)
    WRITE_REVERB(26)
    WRITE_REVERB(27)
    WRITE_REVERB(28)
    WRITE_REVERB(29)
    WRITE_REVERB(30)
    WRITE_REVERB(31)
#undef WRITE_REVERB
}
