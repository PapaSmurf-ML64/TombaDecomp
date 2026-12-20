#include "common.h"

void _SpuInit(s32 mode);

/* Initialize the SPU in normal mode. */
void func_800740B4(void) {
    _SpuInit(0);
}
