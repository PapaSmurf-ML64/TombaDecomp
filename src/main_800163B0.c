#include "common.h"

extern FrameBuffer *sp_DrawFrameBuffer;   /* buffer being drawn this frame */

void Gfx_CompactOTLinks(void *);
void DrawOTag(void *);

extern s32 sp_LoaderRingRead, sp_TimerEvent;
extern u8 sp_DebugDispAdjust, sp_DebugPauseToggle, sp_DebugStepMode;
extern s16 g_DebugDispEnv[];
extern u8 g_GlyphPrimBuf[];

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
void Loader_NopStub(void);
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
    Loader_NopStub();
    DecDCTReset(0);
    Gfx_Init();
    GsSetOrign(1, 1);
    Sound_Init();
    Card_Init();
    Thread_InitSlots();
    Thread_SetEntryAndOpen(0, Startup_TaskLoop);
    EnterCriticalSection();
    sp_TimerEvent = OpenEvent(0xF2000003, 2, 0x1000, Timer_Tick);
    ExitCriticalSection();
    EnableEvent(sp_TimerEvent);
    SetRCnt(0xF2000003, 1, 0x1000);
    StartRCnt(0xF2000003);
    SetDispMask(1);

    for (;;) {
        sp_VSyncCount = 0;
        ClearOTagR(((FrameBuffer *)sp_CurFrameBuffer)->ot, 0x328);
        if (sp_FrameTime <= 0x4000) {
            g_GlyphPrimPtr = g_GlyphPrimBuf + sp_CurBufIdx * 0x780;
            Thread_Schedule();
        }
        if (sp_DrawSyncEnable) {
            DrawSync(0);
        }
        while (sp_VSyncCount < sp_VSyncTarget) {
            /* The event callback increments the tick counter. */
        }
        if (!sp_DrawSyncEnable) {
            ResetGraph(1);
        }

        switch (sp_MainState) {
        case 0:
        case 1:
            if (sp_FrameTime <= 0x4000) {
                Gfx_FlipBuffers();
                Thread_TickSleepers();
            }
            break;
        case 2:
            break;
        case 3:
            sp_MainState = 2;
            if (sp_FrameTime <= 0x4000) {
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
    sp_LoaderRingRead = 0;
    sp_LoaderRingWrite = 0;
    Gfx_Init();
    GsSetOrign(1, 1);
    Sound_Init();
#ifdef VERSION_EU
    SetDefDispEnv(g_DebugDispEnv, 0, 0, 512, 256);
#else
    SetDefDispEnv(g_DebugDispEnv, 0, 0, 512, 240);
#endif
    Card_Init();
    Game_ResetFlagsAndReinit();
    Thread_InitSlots();
    Thread_SetEntryAndOpen(0, Startup_TaskLoop);
    EnterCriticalSection();
    sp_TimerEvent = OpenEvent(0xF2000003, 2, 0x1000, Timer_Tick);
    ExitCriticalSection();
    buttons = &g_RawPad1Buttons;
    EnableEvent(sp_TimerEvent);
    SetDispMask(1);

    for (;;) {
        sp_VSyncCount = 0;
        if (sp_FrameTime <= 0x4000) {
            g_GlyphPrimPtr = g_GlyphPrimBuf + sp_CurBufIdx * 0x780;
            Thread_Schedule();
        }
        if (sp_DrawSyncEnable) {
            DrawSync(0);
        }
        while (sp_VSyncCount < sp_VSyncTarget) {
            /* The event callback increments the tick counter. */
        }
        if (!sp_DrawSyncEnable) {
            ResetGraph(1);
        }

        if (sp_DebugDispAdjust && (sp_ResetFlag | sp_PauseFlag)) {
            while (~*buttons & 0x200) {
                if (~*buttons & 0x80) {
                    g_DebugDispEnv[0] -= 4;
                }
                if (~*buttons & 0x20) {
                    g_DebugDispEnv[0] += 4;
                }
                if (~*buttons & 0x10) {
                    g_DebugDispEnv[1] -= 4;
                }
                if (~*buttons & 0x40) {
                    g_DebugDispEnv[1] += 4;
                }
                VSync(0);
                PutDispEnv(g_DebugDispEnv);
            }
        }

        switch (sp_MainState) {
        case 0:
        case 1:
            if (sp_FrameTime <= 0x4000) {
                Gfx_FlipBuffers();
                Thread_TickSleepers();
            }
            break;
        case 2:
            break;
        case 3:
            sp_MainState = 2;
            if (sp_FrameTime <= 0x4000) {
                Gfx_FlipBuffers();
                Thread_TickSleepers();
            }
            break;
        }

        if (sp_DebugStepMode) {
            if (!sp_MainState && (sp_ResetFlag | sp_PauseFlag) && sp_LoadReady == 1) {
                if (sp_PadPressed & 0x400) {
                    sp_FrameTime = 0x8000 - sp_FrameTime;
                }
            }
        } else if (sp_DebugPauseToggle) {
            if (!sp_MainState && (sp_ResetFlag | sp_PauseFlag) && sp_LoadReady == 1) {
                if (sp_PadPressed & 0x400) {
                    sp_DebugPaused = 1 - sp_DebugPaused;
                    sp_FrameTime = sp_DebugPaused << 15;
                }
                if (sp_DebugPaused) {
                    sp_FrameTime = 0x8000;
                    if (sp_PadPressed & 0x100) {
                        sp_FrameTime = 0;
                    }
                } else if (sp_PadPressed & 0x100) {
                    sp_FrameTime = (~sp_FrameTime & 0x4000) | (sp_FrameTime & 0xBFFF);
                    if (!(sp_FrameTime & 0x4000)) {
                        sp_FrameTime &= 0xFFF0;
                    }
                } else if (sp_FrameTime & 0x4000) {
                    sp_FrameTime = (sp_FrameTime + 1) & 0xFFF3;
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
    sp_CurBufIdx = idx = sp_CurBufIdx ^ 1;
#else
    sp_CurBufIdx = idx = 1 - sp_CurBufIdx;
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
