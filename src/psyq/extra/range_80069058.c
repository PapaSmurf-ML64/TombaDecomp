#include "retail_pad.h"

extern void (*D_80097510)(s32);
extern void (*D_80097514)(PadState *);
extern PadState *D_80097544;
extern s32 D_80097548;
extern s32 D_80097550;
extern s32 D_80097554;
extern s32 D_80097558;
extern s32 D_80097560;
extern s32 D_80097564;
extern volatile u16 *D_80097574;
extern s32 D_80097578;
extern s32 D_8009B2E0[];
extern s32 D_8009B2F0[2];

extern s32 func_800692E8(PadState *pad);
extern void func_800694FC(PadState *pad);
extern void SysDeqIntRP(s32 priority, void *handler);
extern void SysEnqIntRP(s32 priority, void *handler);

/* VBlank interrupt callback that polls enabled controller ports. */
s32 func_80069058(void) {
    D_80097578 = 1;
    if (D_80097560) {
        if (D_8009B2F0[0] < 150)
            D_8009B2F0[0]++;
    }
    if (!D_80097564) {
        if (D_8009B2F0[1] < 150)
            D_8009B2F0[1]++;
    }
    if (D_80097548 && D_80097560 <= D_80097564) {
        D_80097554 = 0;
        D_80097550 = D_80097560;
        if (!func_800692E8(&D_80097544[D_80097560]))
            D_80097510(0xFFFF);
        D_80097558 = 0;
        while (D_80097550 <= D_80097564) {
            func_800694FC(&D_80097544[D_80097550]);
        }
        D_80097574[7] = 0x88;
    }
    return 0;
}

/* Return and clear the VBlank interrupt flag. */
s32 func_800691C4(void) {
    s32 flag = D_80097578;

    D_80097578 = 0;
    return flag;
}

/* Register the VBlank interrupt handler and reset both controller ports. */
void func_800691D8(void) {
    volatile u32 *irq;
    s32 *cnt;
    s32 *handler = D_8009B2E0;
    s32 b;

    D_80097548 = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, handler);
    SysEnqIntRP(2, handler);
    irq = D_80097570;
    irq[0] = ~1;
    irq[1] |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    D_80097514(&D_80097544[0]);
    D_80097514(&D_80097544[1]);
    /* Prevent cse2 from folding cnt into separate symbol stores; dead branch disappears before combine. */
    b = 0;
    if (handler == (s32 *)1) {
        if (handler != (s32 *)1)
            b = 1;
    } else {
        if (handler == (s32 *)1)
            b = 1;
    }
    cnt = D_8009B2F0;
    if (b)
        cnt = 0;
    cnt[1] = 0;
    cnt[0] = 0;
    D_80097548 = 1;
}
