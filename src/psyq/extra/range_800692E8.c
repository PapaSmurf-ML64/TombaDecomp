#include "retail_pad.h"

/* Timer 2 hardware registers. */
#define TIMER2_COUNT (*(volatile u16 *)0x1F801120)
#define TIMER2_MODE (*(volatile u16 *)0x1F801124)
#define TIMER2_TARGET (*(volatile u16 *)0x1F801128)

typedef struct {
    s32 x;
} PortCount;

extern void (*D_80097510)(s32);
extern void (*D_80097530)(PadState *);
extern void (*D_80097534)(PadState *);
extern s32 D_80097550;
extern s32 D_80097554;
extern PortCount D_80097568[2];
extern volatile u16 *D_80097574;
extern s32 (*D_80097594[])(PadState *);
extern u32 D_8009B6A4;
extern u32 D_8009FD80;

extern s32 func_800699D0(void);
extern void func_80069A60(void);
extern void func_8006B4CC(s32 timeout);
extern s32 func_8006B4EC(void);

/* Reset SIO0, select the active controller port, flush pending state, and start a transfer. */
s32 func_800692E8(PadState *pad) {
    volatile u16 *joy = D_80097574;
    s32 v;
    /* Keep D_80097568 base in $v1 before bltz (copied into $s1 for the loop) while
     * reading the initial count through PortCount so combine avoids a dead spill slot. */
    register s32 *tab asm("$3");
    s32 x;
    s32 b = 0;

    joy[5] = 0x40;
    joy[5] = 0;
    joy[4] = 0xD;
    joy[7] = 0x88;
    func_8006B4CC(pad->type == 8 ? 0x50 : 0x91);
    {
        /* Keep D_80097574 in $a0 so the port control value uses $v1. */
        register volatile u16 *joy2 asm("$4") = D_80097574;
        joy2[5] = D_80097550 ? 0x3003 : 0x1003;
    }
    v = D_80097568[D_80097550].x;
    if (x == 1) {
        if (x != 1)
            b = 1;
    } else {
        if (x == 1)
            b = 1;
    }
    tab = (s32 *)D_80097568;
    if (b)
        tab = 0;
    if (v >= 0) {
        if (v > 0) {
            /* Keep the hoisted table base in $s1 while pad stays in $s0. */
            register s32 *cnt asm("$17") = tab;
            do {
                D_80097530(&pad->children[--cnt[D_80097550]]);
            } while (cnt[D_80097550] > 0);
        }
        if (((s32 *)D_80097568)[D_80097550] == 0) {
            ((s32 *)D_80097568)[D_80097550] = -1;
            D_80097530(pad);
            D_80097534(pad);
        }
    }
    joy = D_80097574;
    if (joy[2] & 0x200) {
        joy[5] |= 0x10;
        if (joy[2] & 0x200) {
            *(volatile u8 *)joy = 1;
            func_80069A60();
            (void)*(volatile u8 *)D_80097574;
            return 0;
        }
        D_80097570[0] = ~0x80;
    }
    if (pad->unk4A[6] && pad->request.fields.command)
        return 0;
    pad->response[0] = 0;
    return 1;
}

/* Dispatch the next transfer-step callback and handle ACK timeout or completion. */
void func_800694FC(PadState *pad) {
    s32 *step;
    /* Keep the step index in $v1 so the function pointer loads into $v0. */
    register s32 idx asm("$3");
    s32 (*fn)(PadState *);
    s32 res;
    s32 x;
    /* Prevent cse2 from folding &D_80097554 into separate symbol load/store pairs. */
    s32 b = 0;

    if (x == 1) {
        if (x != 1)
            b = 1;
    } else {
        if (x == 1)
            b = 1;
    }
    step = &D_80097554;
    if (b)
        step = 0;
    idx = *step;
    fn = D_80097594[idx];
    *step = idx + 1;
    res = fn(pad);
    if (res >= 0) {
        if (D_80097554) {
            func_8006B4CC(0x3C);
            if (!func_800699D0())
                D_80097510(-3);
        }
        if (D_80097554 >= 5)
            D_80097554--;
    } else {
        D_80097510(res);
    }
}

/* Exchange one byte over SIO0 with timeout handling, or send an inverted leading byte. */
s32 func_800695C4(PadState *pad, s32 data) {
    s32 rx;
    s32 type;
    u16 baud;

    if (data < 0) {
        rx = *(volatile u8 *)D_80097574;
        pad->rxIndex = 0xFF;
        pad->txIndex = 1;
        pad->tx[0] = ~data;
        while (!(D_80097574[2] & 1))
            ;
        while (!func_8006B4EC())
            ;
        *(volatile u8 *)D_80097574 = ~data;
    } else {
        baud = 0x88;
        type = pad->response[0];
        if ((type >> 4) == 8 && pad->rxIndex >= 9)
            baud = 0x22;
        D_8009FD80 = 0x1AE;
        D_8009B6A4 = TIMER2_COUNT;
        while (!(D_80097574[2] & 2))
            ;
        rx = *(volatile u8 *)D_80097574;
        D_80097574[7] = baud;
        while (!(D_80097570[0] & 0x80)) {
            if (func_8006B4EC())
                return -20;
        }
        *(volatile u8 *)D_80097574 = data;
        pad->txIndex++;
        pad->response[pad->rxIndex] = rx;
        pad->rxIndex++;
    }
    return rx;
}

/* Exchange a subsequent byte over SIO0 with inline Timer 2 ACK timeout polling. */
s32 func_8006979C(PadState *pad, s32 data) {
    s32 rx;
    s32 type;
    u16 baud;
    s32 idx;

    baud = 0x88;
    type = pad->response[0];
    if ((type >> 4) == 8 && pad->rxIndex >= 9)
        baud = 0x22;
    while (!(D_80097574[2] & 2))
        ;
    func_8006B4CC(0x190);
    rx = *(volatile u8 *)D_80097574;
    if (pad->rxIndex != 0 || (rx >> 4) != 8) {
        /* Identical-arm branch collapses in jump2 while bumping baud's n_refs
         * priority ahead of rx so baud stays in $s1 and rx in $s2. */
        if (baud == 0)
            D_80097574[7] = baud;
        else
            D_80097574[7] = baud;
    } else {
        D_80097574[7] = 0x22;
    }
    while (!(D_80097570[0] & 0x80)) {
        u32 now = TIMER2_COUNT;
        if (now < D_8009B6A4) {
            if (TIMER2_TARGET)
                now += TIMER2_TARGET;
            else
                now += 0x10000;
        }
        if (TIMER2_MODE & 0x200) {
            if (now - D_8009B6A4 >= D_8009FD80)
                return -2;
        }
        if (((now - D_8009B6A4) >> 3) >= D_8009FD80)
            return -2;
    }
    if (pad->type != 8 && D_80097554 == 2) {
        func_8006B4CC(0x3C);
        while (!func_8006B4EC())
            ;
    }
    *(volatile u8 *)D_80097574 = data;
    idx = pad->rxIndex;
    pad->txIndex++;
    if (idx != 0xFF)
        pad->response[pad->rxIndex] = rx;
    pad->rxIndex++;
    return rx;
}
