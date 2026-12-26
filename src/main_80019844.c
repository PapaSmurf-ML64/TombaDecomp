#include "common.h"
#include "script.h"

#define STARTUP_STATE(task) (*(u16 *)((u8 *)(task) + 0x48))
#define STARTUP_TIMER(task) (((s16 *)(task)->pad50)[4])
#define STARTUP_BRIGHTNESS(task) (((s16 *)(task)->pad50)[5])
#define TITLE_SELECTION (sp_CurThread->pad50[0x19])
#define TITLE_POSITION (sp_CurThread->pad50[0x1A])
#define TITLE_TARGET (sp_CurThread->pad50[0x1B])

extern OptPosition g_StartupOptPos[];
extern u8 g_PrimBuffers[];
void func_80018E3C(void);
void func_80019550(u8, s32);
void Startup_SubmitSprites(u8, s32);
void func_80019374(void);
void Startup_TaskLoop(void);
void func_800191C0(void);
void func_800174CC(void);
void func_80017534(void);
void Pool_ResetAll(void);
void Camera_Reset(void);
void Game_InitStateDefaults(void);
void func_800178B4(void);
void func_80017988(void);
void func_80017A14(void);
void Game_ResetWorkState(void);
void func_80017B80(void);
void func_80017C14(void);
void Player_Clear(void);
void PoolEC_Init(void);
void ActorPool_Init(void);
void ObjList2_Reset(void);
void PoolStack470_Init(void);
void PoolStack4F0_Init(void);
void ImageSlots_Init(void);
void func_80018DFC(void);
void func_80019244(void);

void Startup_IntroMovie(s32 *unused);
void Startup_AdvanceSequence(void);
void Title_OptionsMenu(void);
void Movie_PlayAndWait(void);
void Title_MenuUpdate(s32 *paused);

/* Dispatch startup tasks, returning to the menu on input during the movie. */
void Startup_RouteTask(void) {
    s32 paused;

    sp_ResetFlag = 1;
    sp_PauseFlag = 0;
    paused = 0;
    TITLE_SELECTION = 0;
    for (;;) {
        sp_FrameCount++;
        Pad_Read();
        if (STARTUP_STATE(sp_CurThread) >= 3 &&
#ifdef VERSION_JP
            (sp_PadPressed & 0x800) &&
#else
            (sp_PadPressed & 0x4008) &&
#endif
            STARTUP_STATE(sp_CurThread) != 4) {
            STARTUP_STATE(sp_CurThread) = 4;
            sp_CurThread->mode = 0;
            sp_CurThread->exitRequest = 0;
            paused = 1;
            Seq_PrepareStage(0);
            if (sp_MainState) {
                sp_MoviePlayFlag = 1;
            }
        }
        switch (STARTUP_STATE(sp_CurThread)) {
        case 0:
            Startup_IntroMovie(&paused);
            break;
        case 1:
            Startup_AdvanceSequence();
            break;
        case 2:
            Title_OptionsMenu();
            break;
        case 3:
            Movie_PlayAndWait();
            break;
        case 4:
            Title_MenuUpdate(&paused);
            break;
        }
        Thread_Yield(1);
    }
}

void optsub00_InstallHandlers(void);
void func_800E7D74(void);
#ifdef VERSION_JP
void func_8002073C(s32);
#endif

/* Run the introductory movie, show the timed screen and prepare the next movie. */
void Startup_IntroMovie(s32 *unused) {
    switch (sp_CurThread->mode) {
    case 0:
        switch (sp_CurThread->exitRequest) {
        case 0:
            SetDispMask(0);
            sp_LoadReady = 0;
#ifdef VERSION_JP
            func_8002073C(1);
#else
            Loader_QueueSound(1);
            Loader_QueueEntry(1, 1);
#endif
            sp_CurThread->exitRequest++;
            break;
        case 1:
            if (sp_LoadReady) {
                sp_CurThread->mode = 2;
                sp_CurThread->exitRequest = 0;
                optsub00_InstallHandlers();
            }
            break;
        }
        break;
    case 1:
        SetDispMask(0);
        optsub00_InstallHandlers();
        sp_CurThread->mode++;
        break;
    case 2:
#ifdef VERSION_EU
        sp_CurThread->mode++;
        Gfx_InitEnvs(255, 255, 255);
        sp_MainState = 1;
        sp_MovieId = 21;
        Thread_Open(1, Movie_Thread);
#else
        sp_MainState = 1;
        sp_MovieId = 21;
        sp_CurThread->mode++;
        Thread_Open(1, Movie_Thread);
#endif
        break;
    case 3:
        if (!sp_MainState) {
            sp_CurThread->mode++;
        }
        break;
    case 4:
        SetDispMask(0);
#ifdef VERSION_EU
        Gfx_InitHiResRegion(255, 255, 255, 12);
#else
        Gfx_InitHiResRegion(240, 240, 240);
#endif
        SetDispMask(1);
        sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
        func_800E7D74();
        STARTUP_TIMER(sp_CurThread) = 120;
        sp_CurThread->mode++;
        break;
    case 5:
        sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
        func_800E7D74();
        if (--STARTUP_TIMER(sp_CurThread) <= 0) {
            Seq_PrepareStage(0);
            SetDispMask(0);
            Gfx_InitEnvs(0, 0, 0);
            sp_LoadReady = 0;
#ifdef VERSION_JP
            func_8002073C(2);
#else
            Loader_QueueSound(2);
            Loader_QueueEntry(2, 1);
#endif
            sp_CurThread->mode++;
        }
        break;
    case 6:
        if (sp_LoadReady) {
            sp_CurThread->mode++;
            Movie_SeekAndStartCd(0);
        }
        break;
    case 7:
        STARTUP_STATE(sp_CurThread) = 3;
        sp_CurThread->mode = 0;
        break;
    }
}

/* Advance the display startup sequence and reset the task state. */
void Startup_AdvanceSequence(void) {
    STask *task = sp_CurThread;
    u16 state = task->mode;

    switch (state) {
    case 0:
        SetDispMask(0);
        sp_LoadReady = 0;
#ifdef VERSION_JP
        func_8002073C(2);
#else
        Loader_QueueSound(2);
        Loader_QueueEntry(2, 1);
#endif
        sp_CurThread->mode++;
        break;
    case 1:
        if (sp_LoadReady != 0) {
            task->mode = state + 1;
            Movie_SeekAndStartCd(0);
        }
        break;
    case 2:
        *(u16 *)((u8 *)task + 0x48) = 4;
        task->mode = 0;
        break;
    }
}

/* Start the movie thread, wait for completion and transition to mode 4. */
void Movie_PlayAndWait(void) {
#ifdef VERSION_EU
    TileRect r;
#endif
    switch (sp_CurThread->mode) {
    case 0:
#ifdef VERSION_EU
        SetDispMask(0);
        Gfx_InitEnvs(0, 0, 0);
        sp_CurThread->mode++;
        r.x = 0x180;
        r.y = 0x100;
        r.w = 0x280;
        r.h = 0x100;
        ClearImage(&r, 0, 0, 0);
        break;
    case 1:
        sp_MainState = 1;
        sp_MovieId = 0;
        Thread_Open(1, Movie_Thread);
        sp_CurThread->mode++;
        break;
    case 2:
        if (sp_MainState == 0) {
            sp_CurThread->mode++;
        }
        break;
    case 3:
        Seq_PrepareStage(0);
        STARTUP_STATE(sp_CurThread) = 4;
        sp_CurThread->mode = 0;
        break;
#else
        SetDispMask(0);
        Gfx_InitEnvs(0, 0, 0);
        sp_MainState = 1;
        sp_MovieId = 0;
        sp_CurThread->mode++;
        Thread_Open(1, Movie_Thread);
        break;
    case 1:
        if (sp_MainState == 0) {
            sp_CurThread->mode++;
        }
        break;
    case 2:
        Seq_PrepareStage(0);
        STARTUP_STATE(sp_CurThread) = 4;
        sp_CurThread->mode = 0;
        break;
#endif
    }
}

extern u16 g_TitleCursorPositions[];
void Startup_FrameDispatch(void);
void optsub00_ResetTitleBounce(void);
void optsub00_DrawTitle(s32 *paused);
void optsub00_DrawTextKind6(s16 x, s16 y, s32 idx);
void optsub00_DrawPalettePreview(s32 start, s32 mode);

#ifdef VERSION_JP
const char g_JpTitleOptionStr[] = "  OPTION  ";
const char g_JpTitleLoadStr[] = "LOAD START";
const char g_JpTitleNewStr[] = "NEW  START";
extern u8 *g_JpTitleMenuLabels[];
extern u8 g_JpTitleMenuCoords[][2];
#endif

/* Update the title menu, animating the selection and timing out to the movie. */
void Title_MenuUpdate(s32 *paused) {
    STask *task;
#ifdef VERSION_JP
    s32 i;

    switch (sp_CurThread->mode) {
    case 0:
        SetDispMask(0);
        sp_CurThread->mode++;
        /* fall through */
    case 1:
        if (!sp_MainState) {
            Gfx_InitEnvs(0, 0, 0);
            sp_CurThread->mode++;
        }
        break;
    case 2:
        optsub00_ResetTitleBounce();
        SetDispMask(1);
        Seq_ReplacePrimary(0);
        Text_DrawGlyphs8(56, 192, 0, (u8 *)"@1997 WHOOPEE CAMP Co.,Ltd.");
        TITLE_SELECTION = 0;
        STARTUP_TIMER(sp_CurThread) = 972;
        sp_CurThread->mode++;
        break;
    case 3:
        task = sp_CurThread;
        sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
        if (--STARTUP_TIMER(task) <= 0) {
            task->mode++;
        }
        optsub00_DrawTitle(paused);
        if (g_PadHeld[0]) {
            STARTUP_TIMER(sp_CurThread) = 972;
        }
        if ((sp_PadPressed & 0x1000) && TITLE_SELECTION != 0) {
            TITLE_SELECTION--;
            Sound_PlayGetChannel(8);
        }
        if ((sp_PadPressed & 0x4000) && TITLE_SELECTION < 2) {
            TITLE_SELECTION++;
            Sound_PlayGetChannel(8);
        }
        if (sp_PadPressed & 0x800) {
            Seq_PrepareStage(0);
            switch (TITLE_SELECTION) {
            case 0:
                sp_CurThread->pad50[0x18] = 0;
                Sound_KeyOnNote(10, 10);
                Thread_ExitWithResult((int)Startup_FrameDispatch);
                break;
            case 1:
                sp_CurThread->pad50[0x18] = 1;
                Sound_KeyOnNote(10, 10);
                Thread_ExitWithResult((int)Startup_FrameDispatch);
                break;
            case 2:
                STARTUP_STATE(sp_CurThread) = 2;
                sp_CurThread->mode = 0;
                Sound_KeyOnNote(10, 10);
                break;
            }
        }
        Text_DrawGlyphs8(56, 192, 0, (u8 *)"@1997 WHOOPEE CAMP Co.,Ltd.");
        for (i = 0; i < 3; i++) {
            Text_DrawGlyphs8(g_JpTitleMenuCoords[i][0] * 8, g_JpTitleMenuCoords[i][1] * 8,
                          (i == TITLE_SELECTION) ? 3 : 0, g_JpTitleMenuLabels[i]);
        }
        if (sp_FrameCount & 8) {
            Text_DrawGlyphs8(80, 144, 0, (u8 *)"PUSH [START] BUTTON");
        }
        Sound_Update();
        break;
    case 4:
        Seq_PrepareStage(0);
        *paused = 0;
        STARTUP_STATE(sp_CurThread) = 3;
        sp_CurThread->mode = 0;
        break;
    }
#else
    s32 step;

    switch (sp_CurThread->mode) {
    case 0:
        SetDispMask(0);
        sp_CurThread->exitRequest = 0;
        sp_CurThread->mode++;
        /* fall through */
    case 1:
        if (!sp_MainState) {
            Gfx_InitEnvs(0, 0, 0);
            sp_CurThread->mode++;
        }
        break;
    case 2:
        optsub00_ResetTitleBounce();
        SetDispMask(1);
        Seq_ReplacePrimary(0);
#ifdef VERSION_EU
        sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
        optsub00_DrawTextKind6(48, 208, 1);
#else
        optsub00_DrawTextKind6(48, 192, 1);
#endif
        TITLE_SELECTION = 0;
        TITLE_POSITION = g_TitleCursorPositions[TITLE_SELECTION];
        TITLE_TARGET = g_TitleCursorPositions[TITLE_SELECTION];
        STARTUP_TIMER(sp_CurThread) = 972;
        sp_CurThread->mode++;
        break;
    case 3:
        task = sp_CurThread;
        sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
        if (--STARTUP_TIMER(task) <= 0) {
            task->mode++;
        }
        optsub00_DrawTitle(paused);
        if (g_PadHeld[0]) {
            STARTUP_TIMER(sp_CurThread) = 972;
        }
        switch (sp_CurThread->exitRequest) {
        case 0:
            if ((sp_PadPressed & 0x80) && TITLE_SELECTION != 0) {
                TITLE_SELECTION--;
                TITLE_TARGET = g_TitleCursorPositions[TITLE_SELECTION];
                sp_CurThread->exitRequest++;
                Sound_PlayGetChannel(8);
            }
            if ((sp_PadPressed & 0x20) && TITLE_SELECTION < 2) {
                TITLE_SELECTION++;
                TITLE_TARGET = g_TitleCursorPositions[TITLE_SELECTION];
                sp_CurThread->exitRequest++;
                Sound_PlayGetChannel(8);
            }
            if (sp_PadPressed & 0x4008) {
                Seq_PrepareStage(0);
                switch (TITLE_SELECTION) {
                case 0:
                    sp_CurThread->pad50[0x18] = 0;
                    Sound_KeyOnNote(10, 10);
                    Thread_ExitWithResult((int)Startup_FrameDispatch);
                    break;
                case 1:
                    sp_CurThread->pad50[0x18] = 1;
                    Sound_KeyOnNote(10, 10);
                    Thread_ExitWithResult((int)Startup_FrameDispatch);
                    break;
                case 2:
                    STARTUP_STATE(sp_CurThread) = 2;
                    sp_CurThread->mode = 0;
                    Sound_KeyOnNote(10, 10);
                    break;
                }
            }
            break;
        case 1:
            if (TITLE_POSITION != TITLE_TARGET) {
                step = TITLE_POSITION < TITLE_TARGET ? 4 : -4;
                TITLE_POSITION += step;
                if (TITLE_TARGET == TITLE_POSITION) {
                    sp_CurThread->exitRequest--;
                }
            }
            break;
        }
#ifdef VERSION_EU
        optsub00_DrawTextKind6(48, 208, 1);
        if (sp_FrameCount & 32) {
#if defined(VERSION_EU_SLOT_1)
            optsub00_DrawTextKind6(8, 160, 0);
#elif defined(VERSION_EU_SLOT_2) || defined(VERSION_EU_SLOT_7) || defined(VERSION_EU_SLOT_8)
            optsub00_DrawTextKind6(32, 160, 0);
#elif defined(VERSION_EU_SLOT_3)
            optsub00_DrawTextKind6(24, 160, 0);
#elif defined(VERSION_EU_SLOT_6)
            optsub00_DrawTextKind6(48, 160, 0);
#else
            optsub00_DrawTextKind6(56, 160, 0);
#endif
        }
#else
        optsub00_DrawTextKind6(48, 192, 1);
        if (sp_FrameCount & 32) {
            optsub00_DrawTextKind6(56, 144, 0);
        }
#endif
        optsub00_DrawPalettePreview(TITLE_POSITION, TITLE_SELECTION);
        Sound_Update();
        break;
    case 4:
        Seq_PrepareStage(0);
        *paused = 0;
        STARTUP_STATE(sp_CurThread) = 3;
        sp_CurThread->mode = 0;
        break;
    }
#endif
}

void optsub00_Nop(void);
s32 optsub00_MainMenu(void);
s32 optsub00_SoundPageTask(void);
s32 optsub00_ScreenPosTask(void);

/* Load the options overlay, run the menu and reload the startup resources. */
void Title_OptionsMenu(void) {
    sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
    switch (sp_CurThread->mode) {
    case 0:
        Seq_PrepareStage(0);
        SetDispMask(0);
        sp_LoadReady = 0;
#ifdef VERSION_JP
        func_8002073C(8);
#else
        Loader_QueueSound(3);
        Loader_QueueEntry(8, 1);
#endif
        sp_CurThread->mode++;
        break;
    case 1:
        if (sp_LoadReady) {
            SetDispMask(1);
            optsub00_Nop();
            Seq_ReplacePrimary(0);
            sp_CurThread->exitRequest = 0;
            sp_CurThread->mode++;
        }
        break;
    case 2:
        switch (sp_CurThread->exitRequest) {
        case 0:
            sp_CurThread->step = 0;
            sp_CurThread->exitRequest++;
            /* fall through */
        case 1:
            if (optsub00_MainMenu()) {
                sp_CurThread->mode++;
            }
            break;
        case 2:
            optsub00_SoundPageTask();
            break;
#ifndef VERSION_JP
        case 3:
            optsub00_ScreenPosTask();
            break;
#endif
        }
        break;
    case 3:
        Seq_PrepareStage(0);
        SetDispMask(0);
        sp_LoadReady = 0;
#ifdef VERSION_JP
        func_8002073C(2);
#else
        Loader_QueueSound(2);
        Loader_QueueEntry(2, 1);
#endif
        sp_CurThread->mode++;
        break;
    case 4:
        if (sp_LoadReady) {
            STARTUP_STATE(sp_CurThread) = 4;
            sp_CurThread->mode = 0;
        }
        break;
    }
}

#undef STARTUP_STATE
#undef STARTUP_TIMER
#undef STARTUP_BRIGHTNESS
#undef TITLE_SELECTION
#undef TITLE_POSITION
#undef TITLE_TARGET

