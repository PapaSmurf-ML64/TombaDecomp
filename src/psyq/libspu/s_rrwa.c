#include "common.h"

extern s32 D_800977EC;
extern u32 D_800977F0;

s32 _SpuIsInAllocateArea_(u32 address);

/* Reserve the reverb work area only if it does not overlap an allocation. */
s32 SpuReserveReverbWorkArea(s32 reserve) {
    if (reserve && !_SpuIsInAllocateArea_(D_800977F0)) {
        D_800977EC = 1;
        return 1;
    }
    D_800977EC = 0;
    return 0;
}
