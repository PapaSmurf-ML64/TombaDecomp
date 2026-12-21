#include "retail_pad.h"

extern s32 (*D_80097528)(PadState *);
extern void (*D_8009753C)(void);
extern void (*D_80097540)(void);
extern s32 D_8009754C;
extern s32 D_80097550;
extern s32 D_8009755C;
extern s32 D_80097560;
extern s32 D_80097588;
extern s32 D_80097590;

extern s32 func_800695C4(PadState *pad, s32 value);
extern s32 func_8006979C(PadState *pad, s32 value);

/* Start a controller transfer by running the setup callback and sending the header byte. */
s32 func_8006A40C(PadState *pad) {
    D_80097590 = D_80097528(pad);
    return func_800695C4(pad, -2);
}

/* Send the command byte after optional sync callbacks and child setup. */
s32 func_8006A44C(PadState *pad) {
    if (D_80097550 == D_80097560 && D_8009754C != 0) {
        D_80097540();
        D_8009753C();
    }
    if (D_80097590 != 0) {
        D_80097528(&pad->children[0]);
        D_80097528(&pad->children[1]);
    }
    /* volatile keeps the retail reload of command in the non-zero branch. */
    if (*(volatile u8 *)&pad->request.fields.command != 0) {
        return func_8006979C(pad, pad->request.fields.command);
    }
    return func_8006979C(pad, 0x42);
}

/* Send the third transfer byte and decode the controller ID and data length. */
s32 func_8006A524(PadState *pad) {
    s32 res;

    if (D_80097590 != 0) {
        D_80097528(&pad->children[2]);
        D_80097528(&pad->children[3]);
    }
    res = func_8006979C(pad, pad->request.fields.command ? 0 : D_8009755C);
    if (res < 0) {
        return res;
    }
    if ((res & 0xF0) == 0) {
        return -9;
    }
    D_80097588 = (res & 0xF) * 2;
    if (D_80097588 == 0) {
        D_80097588 = 32;
    }
    return 0;
}
