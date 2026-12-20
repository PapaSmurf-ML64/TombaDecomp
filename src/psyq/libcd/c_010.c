#include "common.h"

extern u32 D_800A3060, D_8009C960, D_800A302C;

/* Record the three stream mask parameters. */
void StSetMask(u32 a, u32 b, u32 c) {
    D_800A3060 = a;
    D_8009C960 = b;
    D_800A302C = c;
}
