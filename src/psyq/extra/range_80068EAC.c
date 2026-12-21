#include "retail_pad.h"

extern void (*D_80097514)(PadState *);
extern PadState *D_80097544;
extern s32 D_80097548;
extern s32 D_80097560;
extern s32 D_80097564;
extern void *D_8009B2E4[];
extern s32 D_8009B2F0[2];

extern s32 func_80068FF0(void);
extern s32 func_80069058(void);

/* Enable or disable polling on controller ports 0 and 1, returning the previous mask. */
s32 func_80068EAC(s32 mask) {
    s32 prev = (D_80097564 << 1) | (D_80097560 == 0);

    if (prev != mask) {
        /* Identical-arm branch collapses in jump2 while bumping prev's global_alloc n_refs
         * priority ahead of &D_8009B2F0[0] so prev stays in $s1. */
        if (prev == 0)
            D_80097548 = 0;
        else
            D_80097548 = 0;
        if (mask & 1) {
            D_80097560 = 0;
            if (D_8009B2F0[0] >= 150)
                D_80097514(&D_80097544[0]);
            D_8009B2F0[0] = 0;
        } else {
            D_80097560 = 1;
        }
        if (mask & 2) {
            D_80097564 = 1;
            if (D_8009B2F0[1] >= 150)
                D_80097514(&D_80097544[1]);
            D_8009B2F0[1] = 0;
        } else {
            D_80097564 = 0;
        }
        D_80097548 = 1;
    }
    return prev;
}

/* Initialize the VBlank interrupt handler record. */
void func_80068FC4(void) {
    void **p;
    s32 x;
    /* Prevent cse2 from folding p into separate symbol stores; dead branch disappears before combine. */
    s32 b = 0;

    if (x == 1) {
        if (x != 1)
            b = 1;
    } else {
        if (x == 1)
            b = 1;
    }
    p = D_8009B2E4;
    if (b)
        p = 0;
    p[0] = func_80069058;
    p[1] = func_80068FF0;
    p[-1] = 0;
    p[2] = 0;
}
