#include "common.h"

/* Double-buffered frame: reverse ordering table + display/draw environments (0xD10 bytes). */
typedef struct {
    u32 ot[0x328];   /* 0x000: ordering table, 808 entries, cleared with ClearOTagR */
    u8 disp[0x14];   /* 0xCA0: DISPENV */
    u8 draw[0x5C];   /* 0xCB4: DRAWENV */
} FrameBuffer;

extern FrameBuffer *D_1F8001E4;   /* buffer being drawn this frame */
extern FrameBuffer D_8009CA10[2];

void PutDispEnv(void *);
void PutDrawEnv(void *);
void func_80016F5C(void *);
void DrawOTag(void *);
void ClearOTagR(void *, s32);

extern s32 D_1F8002A0, D_1F8001D8;
extern u8 D_1F8001BD, D_1F8001BE, D_1F8001BF;
extern u16 D_1F8001EA, D_1F8001EC;
extern s16 D_8009AFE8[];
extern u8 D_800A1890[];
extern u8 *D_8009C8A8;

void __main(void);
void SetVideoMode(s32);
void ResetCallback(void);
void func_80016A18(void);
void ResetGraph(s32);
void SetGraphDebug(s32);
void func_8006329C(void);
void CdInit(void);
void func_80016AF4(void);
void GsSetOrign(s32, s32);
void func_800211A4(void);
void SetDefDispEnv(void *, s32, s32, s32, s32);
void func_80019020(void);
void func_80028728(void);
void func_80016FD8(void);
void func_800170F8(s32, void (*)(void));
void func_800191E0(void);
void func_80017374(void);
void func_80017024(void);
void VSync(s32);
void func_80016940(void);
void func_800173B0(void);

/* Initialize the console, start the main thread and pace frame updates. */
void func_800163B0(void) {
    u8 mode;
    volatile u16 *buttons; /* Re-read active-low input for each direction test. */

    __main();
    SetDispMask(0);
    SetVideoMode(0);
    ResetCallback();
    func_80016A18();
    ResetGraph(0);
    SetGraphDebug(0);
    func_8006329C();
    CdInit();
    mode = 0x80;
    while (!CdControl(14, &mode, NULL)) {
        /* Retry until the drive accepts the mode command. */
    }
    DecDCTReset(0);
    D_1F8002A0 = 0;
    D_1F80029C = 0;
    func_80016AF4();
    GsSetOrign(1, 1);
    func_800211A4();
    SetDefDispEnv(D_8009AFE8, 0, 0, 512, 240);
    func_80019020();
    func_80028728();
    func_80016FD8();
    func_800170F8(0, func_800191E0);
    EnterCriticalSection();
    D_1F8001D8 = OpenEvent(0xF2000003, 2, 0x1000, func_80017374);
    ExitCriticalSection();
    buttons = &D_8009EB5A;
    EnableEvent(D_1F8001D8);
    SetDispMask(1);

    for (;;) {
        D_1F8001E8 = 0;
        if (D_1F8001F0 <= 0x4000) {
            D_8009C8A8 = D_800A1890 + D_1F8001F4 * 0x780;
            func_80017024();
        }
        if (D_1F8001EC) {
            DrawSync(0);
        }
        while (D_1F8001E8 < D_1F8001EA) {
            /* The event callback increments the tick counter. */
        }
        if (!D_1F8001EC) {
            ResetGraph(1);
        }

        if (D_1F8001BD && (D_1F8001D1 | D_1F8001D0)) {
            while (~*buttons & 0x200) {
                if (~*buttons & 0x80) {
                    D_8009AFE8[0] -= 4;
                }
                if (~*buttons & 0x20) {
                    D_8009AFE8[0] += 4;
                }
                if (~*buttons & 0x10) {
                    D_8009AFE8[1] -= 4;
                }
                if (~*buttons & 0x40) {
                    D_8009AFE8[1] += 4;
                }
                VSync(0);
                PutDispEnv(D_8009AFE8);
            }
        }

        switch (D_1F8001CC) {
        case 0:
        case 1:
            if (D_1F8001F0 <= 0x4000) {
                func_80016940();
                func_800173B0();
            }
            break;
        case 2:
            break;
        case 3:
            D_1F8001CC = 2;
            if (D_1F8001F0 <= 0x4000) {
                func_80016940();
                func_800173B0();
            }
            break;
        }

        if (D_1F8001BF) {
            if (!D_1F8001CC && (D_1F8001D1 | D_1F8001D0) && D_1F8001CE == 1) {
                if (D_1F8001FC & 0x400) {
                    D_1F8001F0 = 0x8000 - D_1F8001F0;
                }
            }
        } else if (D_1F8001BE) {
            if (!D_1F8001CC && (D_1F8001D1 | D_1F8001D0) && D_1F8001CE == 1) {
                if (D_1F8001FC & 0x400) {
                    D_1F8001EE = 1 - D_1F8001EE;
                    D_1F8001F0 = D_1F8001EE << 15;
                }
                if (D_1F8001EE) {
                    D_1F8001F0 = 0x8000;
                    if (D_1F8001FC & 0x100) {
                        D_1F8001F0 = 0;
                    }
                } else if (D_1F8001FC & 0x100) {
                    D_1F8001F0 = (~D_1F8001F0 & 0x4000) | (D_1F8001F0 & 0xBFFF);
                    if (!(D_1F8001F0 & 0x4000)) {
                        D_1F8001F0 &= 0xFFF0;
                    }
                } else if (D_1F8001F0 & 0x4000) {
                    D_1F8001F0 = (D_1F8001F0 + 1) & 0xFFF3;
                }
            }
        }
    }
}

/* Flip the double buffer: swap build/draw frames, apply the new display and draw
 * environments, draw the previous frame's OT (func_80016F5C probably pre-processes it)
 * and clear the new frame's OT. */
void func_80016940(void) {
    FrameBuffer *prev;
    s16 idx;

    D_1F8001F4 = idx = 1 - D_1F8001F4;
    prev = (FrameBuffer *)D_1F8001E0;
    D_1F8001E0 = (u8 *)&D_8009CA10[idx];
    D_1F8001E4 = prev;
    PutDispEnv(((FrameBuffer *)D_1F8001E0)->disp);
    PutDrawEnv(((FrameBuffer *)D_1F8001E0)->draw);
    func_80016F5C(&D_1F8001E4->ot[0x327]);
    DrawOTag(&D_1F8001E4->ot[0x327]);
    ClearOTagR(((FrameBuffer *)D_1F8001E0)->ot, 0x328);
}
