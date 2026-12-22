#include "retail_pad.h"

extern void (*D_80097510)(s32);
extern void (*D_80097514)(PadState *);
extern s32 (*D_80097518)(PadState *, s32);
extern void (*D_8009751C)(PadState *);
extern void (*D_80097520)(PadState *, u8 *, s32);
extern PadState *(*D_80097524)(s32);
extern void (*D_80097534)(PadState *);
extern PadState *D_80097544;
extern s32 D_80097548;
extern s32 D_8009755C;
extern u8 D_8009B310[2][0x23];
extern u8 D_8009B358[2][0x23];
extern PadState D_8009B3A0[2];

extern void bzero(void *ptr, s32 len);
extern void func_80068FC4(void);
extern void func_8006AB4C(PadState *pad);
extern void func_8006ABB4(s32 status);
extern void func_8006ACA8(PadState *pad);
extern s32 func_8006ACB8(PadState *pad, s32 flag);
extern void func_8006AD74(PadState *pad);
extern void func_8006AFF0(PadState *pad, u8 *buf, s32 size);
extern PadState *func_8006B028(s32 port);
extern void func_8006B04C(void);

/* Initialize the two root controller port states and register the libpad callbacks. */
void func_8006A9EC(u8 *res0, u8 *res1) {
    /* Pin res0/res1 to $s1/$s2 so global_alloc assigns $s0 to the D_8009B3A0 base pointer. */
    register u8 *r0 asm("$17") = res0;
    register u8 *r1 asm("$18") = res1;
    s32 i;
    s32 j;
    s32 dummy;
    s32 block;
    PadState *pad;
    u8 *align;

    D_80097548 = 0;
    D_8009755C = 0;
    func_8006B04C();
    /* Block cse2 from folding &D_8009B3A0 into individual symbol loads and stores. */
    block = 0;
    if (dummy == 1) {
        if (dummy != 1) {
            block = 1;
        }
    } else {
        if (dummy == 1) {
            block = 1;
        }
    }
    pad = D_8009B3A0;
    if (block) {
        pad = 0;
    }
    D_80097510 = func_8006ABB4;
    D_80097514 = func_8006AB4C;
    D_80097518 = func_8006ACB8;
    D_8009751C = func_8006AD74;
    D_80097520 = func_8006AFF0;
    D_80097524 = func_8006B028;
    D_80097544 = pad;
    D_80097534 = func_8006ACA8;
    bzero(pad, sizeof(D_8009B3A0));
    pad[0].result = r0;
    pad[1].result = r1;
    for (i = 0; i < 2; i++, pad++) {
        pad->children = 0;
        pad->parent = pad;
        pad->result[0] = 0xFF;
        pad->result[1] = 0;
        pad->response = D_8009B310[i];
        pad->tx = D_8009B358[i];
        align = pad->alignment;
        for (j = 5; j >= 0; j--) {
            *align++ = 0xFF;
        }
    }
    func_80068FC4();
    D_80097548 = 1;
}
