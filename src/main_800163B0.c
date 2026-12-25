#include "common.h"

extern FrameBuffer *sp_DrawFrameBuffer;   /* buffer being drawn this frame */

void Gfx_CompactOTLinks(void *);
void DrawOTag(void *);

extern s32 D_1F8002A0, D_1F8001D8;
extern u8 D_1F8001BD, D_1F8001BE, D_1F8001BF;
extern s16 D_8009AFE8[];
extern u8 D_800A1890[];

void __main(void);
s32 SetVideoMode(s32);
void Game_SetStartupDefaults(void);
void ResetGraph(s32);
s32 SetGraphDebug(s32);
void func_8006329C(void);
s32 CdInit(void);
void Gfx_Init(void);
void GsSetOrign(s32, s32);
void Sound_Init(void);
void Card_Init(void);
void Game_ResetFlagsAndReinit(void);
void Thread_InitSlots(void);
void Thread_SetEntryAndOpen(s32, void (*)(void));
void Startup_TaskLoop(void);
void Timer_Tick(void);
void Thread_Schedule(void);
void Gfx_FlipBuffers(void);
void Thread_TickSleepers(void);

#ifdef VERSION_JP
void PadInit(s32);
void func_8001FE14(void);
s32 SetRCnt(u32, u16, s32);
s32 StartRCnt(u32);
#endif

/* Initialize the console, start the main thread and pace frame updates. */
void Game_Main(void) {
    u8 mode;
#ifndef VERSION_JP
    volatile u16 *buttons; /* Re-read active-low input for each direction test. */
#endif

    __main();
    SetDispMask(0);
#ifdef VERSION_EU
    SetVideoMode(1);
#else
    SetVideoMode(0);
#endif
    ResetCallback();
    Game_SetStartupDefaults();
#ifdef VERSION_JP
    PadInit(0);
    ResetGraph(0);
    func_8006329C();
    CdInit();
    mode = 0x80;
    while (!CdControl(14, &mode, NULL)) {
        /* Retry until the drive accepts the mode command. */
    }
    func_8001FE14();
    DecDCTReset(0);
    Gfx_Init();
    GsSetOrign(1, 1);
    Sound_Init();
    Card_Init();
    Thread_InitSlots();
    Thread_SetEntryAndOpen(0, Startup_TaskLoop);
    EnterCriticalSection();
    D_1F8001D8 = OpenEvent(0xF2000003, 2, 0x1000, Timer_Tick);
    ExitCriticalSection();
    EnableEvent(D_1F8001D8);
    SetRCnt(0xF2000003, 1, 0x1000);
    StartRCnt(0xF2000003);
    SetDispMask(1);

    for (;;) {
        D_1F8001E8 = 0;
        ClearOTagR(((FrameBuffer *)sp_CurFrameBuffer)->ot, 0x328);
        if (D_1F8001F0 <= 0x4000) {
            D_8009C8A8 = D_800A1890 + D_1F8001F4 * 0x780;
            Thread_Schedule();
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

        switch (D_1F8001CC) {
        case 0:
        case 1:
            if (D_1F8001F0 <= 0x4000) {
                Gfx_FlipBuffers();
                Thread_TickSleepers();
            }
            break;
        case 2:
            break;
        case 3:
            D_1F8001CC = 2;
            if (D_1F8001F0 <= 0x4000) {
                Gfx_FlipBuffers();
                Thread_TickSleepers();
            }
            break;
        }
    }
#else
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
    Gfx_Init();
    GsSetOrign(1, 1);
    Sound_Init();
#ifdef VERSION_EU
    SetDefDispEnv(D_8009AFE8, 0, 0, 512, 256);
#else
    SetDefDispEnv(D_8009AFE8, 0, 0, 512, 240);
#endif
    Card_Init();
    Game_ResetFlagsAndReinit();
    Thread_InitSlots();
    Thread_SetEntryAndOpen(0, Startup_TaskLoop);
    EnterCriticalSection();
    D_1F8001D8 = OpenEvent(0xF2000003, 2, 0x1000, Timer_Tick);
    ExitCriticalSection();
    buttons = &D_8009EB5A;
    EnableEvent(D_1F8001D8);
    SetDispMask(1);

    for (;;) {
        D_1F8001E8 = 0;
        if (D_1F8001F0 <= 0x4000) {
            D_8009C8A8 = D_800A1890 + D_1F8001F4 * 0x780;
            Thread_Schedule();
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
                Gfx_FlipBuffers();
                Thread_TickSleepers();
            }
            break;
        case 2:
            break;
        case 3:
            D_1F8001CC = 2;
            if (D_1F8001F0 <= 0x4000) {
                Gfx_FlipBuffers();
                Thread_TickSleepers();
            }
            break;
        }

        if (D_1F8001BF) {
            if (!D_1F8001CC && (D_1F8001D1 | D_1F8001D0) && D_1F8001CE == 1) {
                if (sp_PadPressed & 0x400) {
                    D_1F8001F0 = 0x8000 - D_1F8001F0;
                }
            }
        } else if (D_1F8001BE) {
            if (!D_1F8001CC && (D_1F8001D1 | D_1F8001D0) && D_1F8001CE == 1) {
                if (sp_PadPressed & 0x400) {
                    D_1F8001EE = 1 - D_1F8001EE;
                    D_1F8001F0 = D_1F8001EE << 15;
                }
                if (D_1F8001EE) {
                    D_1F8001F0 = 0x8000;
                    if (sp_PadPressed & 0x100) {
                        D_1F8001F0 = 0;
                    }
                } else if (sp_PadPressed & 0x100) {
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
#endif
}

/* Flip the double buffer: swap build/draw frames, apply the new display and draw
 * environments, draw the previous frame's OT (Gfx_CompactOTLinks probably pre-processes it)
 * and clear the new frame's OT. */
void Gfx_FlipBuffers(void) {
    FrameBuffer *prev;
    s16 idx;

#ifdef VERSION_JP
    D_1F8001F4 = idx = D_1F8001F4 ^ 1;
#else
    D_1F8001F4 = idx = 1 - D_1F8001F4;
#endif
    prev = (FrameBuffer *)sp_CurFrameBuffer;
    sp_CurFrameBuffer = (u8 *)&g_FrameBuffers[idx];
    sp_DrawFrameBuffer = prev;
    PutDispEnv(((FrameBuffer *)sp_CurFrameBuffer)->disp);
    PutDrawEnv(((FrameBuffer *)sp_CurFrameBuffer)->draw);
    Gfx_CompactOTLinks(&sp_DrawFrameBuffer->ot[0x327]);
    DrawOTag(&sp_DrawFrameBuffer->ot[0x327]);
#ifndef VERSION_JP
    ClearOTagR(((FrameBuffer *)sp_CurFrameBuffer)->ot, 0x328);
#endif
}
