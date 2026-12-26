#include "common.h"
#include "script.h"

extern s32 g_SoundSubBankTable[];
extern u8 g_SoundInitialized;
s32 Seq_StartStage(s16);
extern s32 Sound_QueueCommand(s32, s32);
s32 Loader_PublishEntries(s32);
extern void Loader_Thread(void);
extern void func_8006E048(void);
extern void SsEnd(void);
extern void SpuSetKey(s32, s32);
extern void SsSeqSetVol(s16, s16, s16);
extern u8 g_MovieCdIndex[];
extern s16 g_MovieFileIndices[];
extern u8 g_CdFileTable[][8];
extern s32 SpuReserveReverbWorkArea(s32);
extern s32 SpuSetReverbDepth(void *);
extern u32 SpuSetReverbVoice(s32, u32);
extern s32 Sound_AllocVoice(s32);
extern s16 g_SfxVoiceIds[];
extern s16 g_BgmSeqId, g_BgmFadePaused, g_BgmSavedVol;
extern u8 sp_LoadBusy;
extern void Pool_ResetAll(void);
extern u8 g_SfxBankIndex[], g_SfxEntryIndex[];
extern Frame8 *g_SfxBankTable[];
typedef struct { s32 a, b; } IntPair;
extern IntPair g_LoaderRing[];
extern s32 sp_LoaderAllocPtr, sp_SoundLoadEnd, sp_RandSeed;
extern s32 g_SoundLoadTable[];
extern u16 g_SfxPitchOverride, g_SfxVolOverride;
/* Keep the transition flag and mode stores ordered. */
extern volatile u8 g_CardMenuBusy;
extern volatile u16 g_CardMenuCmd, g_CardMenuArg2;
extern u16 g_CardMenuArg1;
extern u16 sp_SavedThreadMode, sp_SavedThreadStep;
extern u8 g_SpuKeyStatus[];
extern s16 g_SfxVoiceQueue[], g_SfxQueuePriority[];
extern s16 g_SfxVoicePriority[];
extern u8 g_PrimBuffers[], g_MovieInputBuf1[], g_MovieOutputBuf0[], g_MovieOutputBuf1[];

extern u8 g_StageLoadedOnce, g_KeepBgmOnEntry;
#ifdef VERSION_JP
extern u8 g_JpStageStopBgmOnExit[];
void Loader_QueueEntry(s32);
#else
void Loader_QueueSound(s32);
void Loader_QueueEntry(s32, s32);
#endif
void Sound_StopAll(void);
s32 dspsub2_SaveLoadInput(void);
void dspsub2_DrawSaveScreen(void);

/* Load and update the post-title menu, then resume the game or restart the task. */
void PostTitle_Route(void) {
    s32 result;

    switch (sp_CurThread->mode) {
    case 0:
        SetDispMask(0);
#ifndef VERSION_JP
        Pad_ConfigPort0();
        sp_LoadReady = 0;
        Loader_QueueSound(3);
        Loader_QueueEntry(5, 1);
#else
        sp_LoadReady = 0;
        Loader_QueueEntry(5);
#endif
        sp_CurThread->mode++;
        break;
    case 1:
        if (sp_LoadReady) {
            CardMenu_Clear();
            /* Publish the menu mode before preparing playback. */
            do {
                g_CardMenuCmd = 5;
            } while (0);
            Seq_ReplacePrimary(0);
            SetDispMask(1);
            sp_CurThread->mode++;
        }
        break;
    case 2:
        sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
        result = dspsub2_SaveLoadInput();
        if (result == 1) {
            sp_CurThread->mode++;
        } else if (result == -1) {
            sp_CurThread->mode = 4;
        }
        dspsub2_DrawSaveScreen();
        Sound_Update();
        break;
    case 3:
        g_StageLoadedOnce = 0;
        g_KeepBgmOnEntry = 0;
        Seq_PrepareStage(0);
        *(u16 *)((u8 *)sp_CurThread + 0x48) = 1;
        sp_CurThread->mode = 1;
        sp_CurThread->exitRequest = 0;
        sp_CurThread->step = 0;
        break;
    case 4:
        Seq_PrepareStage(0);
        sp_PauseFlag = 0;
        *(u16 *)((u8 *)sp_CurThread + 0x48) = 1;
        sp_CurThread->mode = 0;
        sp_CurThread->exitRequest = 0;
        sp_CurThread->step = 0;
        Thread_ExitWithResult((int)Startup_RouteTask);
        break;
    }
}

extern void Game_InitialLoad(void), Game_DispatchMode(void), Game_RunMode1Countdown(void), Game_RunMode0Countdown(void);
/* Dispatch on the current thread context mode (unk4A). */
void Task_DispatchMode(void)
{
    switch (sp_CurThread->mode) {
    case 0: Game_InitialLoad(); break;
    case 1: Game_DispatchMode(); break;
    case 2: Game_RunMode1Countdown(); break;
    case 3: Game_RunMode0Countdown(); break;
    }
}

extern u8 sp_DebugSkipIntro;
extern u16 g_LoadedStage, g_LoadedArea, g_LoadedEntry;
void Stage_PrepareLoad(s16 flags);
void Display_TickAlternatingSeq(void);

/* Load the initial stage and movie, handle skip input and select the first game mode. */
void Game_InitialLoad(void) {
    u8 *flag;

    switch (sp_CurThread->exitRequest) {
#ifdef VERSION_JP
    case 0:
        if (sp_DebugSkipIntro) {
            sp_CurThread->exitRequest = 5;
        } else {
            g_LoadWaitFrames = 0;
            sp_LoadReady = 0;
            Stage_PrepareLoad(1);
            sp_CurThread->exitRequest++;
        }
        break;
    case 1:
        Display_TickAlternatingSeq();
        if (sp_LoadReady) {
            sp_CurThread->exitRequest++;
        }
        break;
    case 2:
        sp_MainState = 1;
        sp_MovieId = 1;
        Thread_Open(1, Movie_Thread);
        sp_CurThread->exitRequest++;
        break;
    case 3:
        if (!sp_MainState) {
            sp_CurThread->exitRequest = 5;
        } else if (sp_PadPressed & 0x800) {
            sp_MoviePlayFlag = 1;
            sp_CurThread->exitRequest = 4;
        }
        break;
    case 4:
        if (!sp_MainState) {
            sp_CurThread->exitRequest = 5;
        }
        break;
    case 5:
#else
    case 0:
        Loader_QueueEntry(9, 1);
        sp_CurThread->exitRequest++;
        break;
    case 1:
        if (sp_LoadReady) {
            sp_CurThread->exitRequest++;
        }
        break;
    case 2:
        if (sp_DebugSkipIntro) {
            sp_CurThread->exitRequest = 7;
        } else {
            g_LoadWaitFrames = 0;
            sp_LoadReady = 0;
            Stage_PrepareLoad(1);
            sp_CurThread->exitRequest++;
        }
        break;
    case 3:
        Display_TickAlternatingSeq();
        if (sp_LoadReady) {
            sp_CurThread->exitRequest++;
        }
        break;
    case 4:
        sp_MainState = 1;
        sp_MovieId = 1;
        Thread_Open(1, Movie_Thread);
        sp_CurThread->exitRequest++;
        break;
    case 5:
        if (!sp_MainState) {
            sp_CurThread->exitRequest = 7;
        } else if (sp_PadPressed & 0x4008) {
            sp_MoviePlayFlag = 1;
            sp_PadPressed = 0;
            sp_CurThread->exitRequest = 6;
        }
        break;
    case 6:
        if (!sp_MainState) {
            sp_CurThread->exitRequest = 7;
        }
        break;
    case 7:
#endif
        flag = &g_StageLoadedOnce;
        *flag = 1;
        /* Keep the initial mode store ahead of the startup flag check. */
        do {
            sp_CurThread->exitRequest = 1;
        } while (0);
        if (sp_DebugSkipIntro) {
            sp_CurThread->exitRequest = 0;
            *flag = 0;
        }
        sp_CurThread->mode = 1;
        sp_CurThread->step = 0;
        do {
            g_LoadedStage = g_Stage;
            g_LoadedArea = g_Area;
            g_LoadedEntry = g_AreaEntry;
        } while (0);
        break;
    }
}

void Game_Mode0(void);
void Pause_MenuUpdate(void);
void ActorPool_Dispatch(void);
void Game_Mode1Frame(void);
void Game_Mode2Frame(void);
extern u8 sp_DebugQuickExit;
void Game_Mode1Init(void);
void Game_Mode2Init(void);
void Menu_SaveBackground(void);
void Info_RunTask(void);
void Info2_RunTask(void);
void Info3_RunTask(void);
void Stage_LoadDestination(void);
void Task_ResetFlagsAndEnterMode3(void);

/* Dispatch the active game mode and apply a pending transition once loading finishes. */
void Game_DispatchMode(void) {
    s16 pending;

    switch (sp_CurThread->exitRequest) {
    case 0: Game_Mode0(); break;
    case 1: Game_Mode1Init(); break;
    case 2: Game_Mode2Init(); break;
    case 3: Menu_SaveBackground(); break;
    case 4: Info_RunTask(); break;
    case 5: Info2_RunTask(); break;
    case 6: Info3_RunTask(); break;
    case 7: Stage_LoadDestination(); break;
    case 8: Task_ResetFlagsAndEnterMode3(); break;
    }
    pending = sp_PendingThreadMode;
    if (pending >= 0 && sp_LoadReady) {
        sp_CurThread->exitRequest = pending;
        sp_CurThread->step = sp_PendingThreadStep;
        sp_PendingThreadMode = -1;
    }
}

/* Advance context sub-state, reset all pools, clear sp_LoadBusy. */
void Task_AdvanceStepAndResetPools(void) { sp_CurThread->step++; Pool_ResetAll(); sp_LoadBusy = 0; }

extern s8 g_StageSelectRow;
extern u16 g_MaxEntryLimit;
extern u8 g_DebugTextBuf[];
s32 sprintf(char *, const char *, ...);
void Stage_SetSubModeFromTable(void);

/* Display the stage and area selector, then continue or load the selected location. */
void Stage_AreaSelector(void) {
    u16 *stage;
    u8 *loaded;
    s16 request;
    /* Keep the table index in v0 while updating the selected area. */
    register u16 stageIndex __asm__("$2");

    if (!((u8 *)sp_CurThread)[0x68] && sp_DebugSkipIntro) {
#ifdef VERSION_JP
        if (sp_PadPressed & 0x1000) {
            g_StageSelectRow = (g_StageSelectRow - 1) & 1;
        }
        if (sp_PadPressed & 0x4000) {
            g_StageSelectRow = (g_StageSelectRow + 1) & 1;
        }
        if (g_StageSelectRow) {
            if (sp_PadPressed & 0x8000) {
                u16 *value = &g_Area;
                if ((s16)--*value <= 0) {
                    *value = 0;
                }
            } else if (sp_PadPressed & 0x2000) {
                u16 *value = &g_Area;
                stageIndex = g_Stage;
                if (++*value > (u16)g_StageAreaCounts[stageIndex] - 1) {
                    *value = g_StageAreaCounts[stageIndex] - 1;
                }
            }
        } else {
            if (sp_PadPressed & 0x8000) {
                u16 *value = &g_Stage;
                if ((s16)--*value <= 0) {
                    *value = 0;
                }
            } else if (sp_PadPressed & 0x2000) {
                /* Load the maximum into v1 before storing the increment through a0. */
                register u16 *value __asm__("$4") = &g_Stage;
                register u16 maximum __asm__("$3") = g_MaxEntryLimit;
                if (maximum < ++*value) {
                    *value = maximum;
                }
            }
        }
#else
        if (sp_PadPressed & 0x10) {
            g_StageSelectRow = (g_StageSelectRow - 1) & 1;
        }
        if (sp_PadPressed & 0x40) {
            g_StageSelectRow = (g_StageSelectRow + 1) & 1;
        }
        if (g_StageSelectRow) {
            if (sp_PadPressed & 0x80) {
                u16 *value = &g_Area;
                if ((s16)--*value <= 0) {
                    *value = 0;
                }
            } else if (sp_PadPressed & 0x20) {
                u16 *value = &g_Area;
                stageIndex = g_Stage;
                if (++*value > (u16)g_StageAreaCounts[stageIndex] - 1) {
                    *value = g_StageAreaCounts[stageIndex] - 1;
                }
            }
        } else {
            if (sp_PadPressed & 0x80) {
                u16 *value = &g_Stage;
                if ((s16)--*value <= 0) {
                    *value = 0;
                }
            } else if (sp_PadPressed & 0x20) {
                /* Load the maximum into v1 before storing the increment through a0. */
                register u16 *value __asm__("$4") = &g_Stage;
                register u16 maximum __asm__("$3") = g_MaxEntryLimit;
                if (maximum < ++*value) {
                    *value = maximum;
                }
            }
        }
#endif
        stage = &g_Stage;
        sprintf((char *)g_DebugTextBuf, "AREA SELECT = %02d", *stage);
        Text_DrawGlyphs8(32, 96, 0, g_DebugTextBuf);
        sprintf((char *)g_DebugTextBuf, "SECTION SELECT = %02d", g_Area);
        Text_DrawGlyphs8(32, 104, 0, g_DebugTextBuf);
        sprintf((char *)g_DebugTextBuf, "*");
        Text_DrawGlyphs8(24, (g_StageSelectRow + 12) * 8, (sp_VSyncTick & 12) >> 2, g_DebugTextBuf);
        g_NextStage = *stage;
        g_NextArea = g_Area;
        g_NextEntry = g_AreaEntry;
#ifdef VERSION_JP
        if (!(sp_PadPressed & 0x820)) {
            return;
        }
#else
        if (!(sp_PadPressed & 0x2008)) {
            return;
        }
#endif
        if (*stage < 2 && g_Area != 0) {
            ((u8 *)&g_GameState)[0x49] = 1;
        }
        if (*(s32 *)&g_Stage) {
            g_EvClearTheFog = 255;
            g_AreaEnteredFlag = 1;
        }
    }
    loaded = &g_StageLoadedOnce;
    request = 1;
    if (!*loaded) {
        *loaded = 1;
    } else if (g_Stage == g_LoadedStage) {
        if (g_Area == g_LoadedArea) {
            Stage_SetSubModeFromTable();
            return;
        }
        request = 0;
    }
    Stage_PrepareLoad(request);
    g_LoadWaitFrames = 0;
    sp_CurThread->step++;
}

/* Run mode 0, including stage selection and the timed transition to a new area. */
void Game_Mode0(void) {
    u8 *loaded;
    s16 request;

    switch (sp_CurThread->step) {
#ifdef VERSION_JP
    case 0:
        sp_CurThread->step++;
        Pool_ResetAll();
        sp_LoadBusy = 0;
        break;
    case 1:
        Stage_AreaSelector();
        break;
    case 3:
        Sound_StopAll();
        sp_CurThread->step++;
        Pool_ResetAll();
        sp_LoadBusy = 0;
        *(s16 *)&sp_CurThread->pad50[0xE] = 120;
        break;
    case 4:
        Text_DrawGlyphs8(0x60, 0x60, 0, "TRY AGAIN...");
        if (--*(s16 *)&sp_CurThread->pad50[0xE] != 0) {
            break;
        }
        loaded = &g_StageLoadedOnce;
        request = 1;
        if (!*loaded) {
            *loaded = 1;
        } else if (g_Stage == g_LoadedStage) {
            if (g_Area == g_LoadedArea) {
                Stage_SetSubModeFromTable();
                break;
            }
            request = 0;
        }
        Stage_PrepareLoad(request);
        g_LoadWaitFrames = 0;
        sp_CurThread->step++;
        break;
    case 2:
    case 5:
        Display_TickAlternatingSeq();
        break;
#else
    case 0:
        Loader_QueueEntry(9, 1);
        sp_CurThread->step++;
        break;
    case 1:
        if (sp_LoadReady) {
            sp_CurThread->step++;
        }
        break;
    case 2:
        sp_CurThread->step++;
        Pool_ResetAll();
        sp_LoadBusy = 0;
        break;
    case 3:
        Stage_AreaSelector();
        break;
    case 5:
        Sound_StopAll();
        sp_CurThread->step++;
        Pool_ResetAll();
        sp_LoadBusy = 0;
        *(s16 *)&sp_CurThread->pad50[0xE] = 120;
        *(s16 *)&sp_CurThread->pad50[0x14] = 0;
        break;
    case 6:
        *(s16 *)&sp_CurThread->pad50[0x14] = (*(s16 *)&sp_CurThread->pad50[0x14] + 12) & 255;
        Gfx_DrawVideoModeBars(*(s16 *)&sp_CurThread->pad50[0x14]);
        if (--*(s16 *)&sp_CurThread->pad50[0xE] != 0) {
            break;
        }
        loaded = &g_StageLoadedOnce;
        request = 1;
        if (!*loaded) {
            *loaded = 1;
        } else if (g_Stage == g_LoadedStage) {
            if (g_Area == g_LoadedArea) {
                Stage_SetSubModeFromTable();
                break;
            }
            request = 0;
        }
        Stage_PrepareLoad(request);
        g_LoadWaitFrames = 0;
        sp_CurThread->step++;
        break;
    case 4:
    case 7:
        Display_TickAlternatingSeq();
        break;
#endif
    }
}

extern u8 sp_DebugNoGameOver;

/* Initialize mode 1 and route frame completion to a stage restart or mode 8. */
void Game_Mode1Init(void) {
    u32 *counter;
    volatile u16 *held;
    u8 *remaining;
    STask *ctx = sp_CurThread;

    switch (sp_CurThread->step) {
    case 0:
        Pool_ResetAll();
        Game_ResetWorkState();
        sp_LoadBusy = 1;
        sp_CurThread->step++;
        Player_SetEntryPosition();
        Camera_InitArea();
#ifdef VERSION_JP
        if (g_Stage == 6 && g_Area < 2) {
            x06_ResetEventCountersArmUpdate();
        } else {
            Hud_Init();
        }
#else
        if (*(s32 *)&g_Stage == 6) {
            x06_ResetEventCountersArmUpdate();
        } else {
            Hud_Init();
        }
#endif
        Stage_SpawnAreaObjects();
        if (g_KeepBgmOnEntry != 1) {
            Seq_StartStageDefault();
        }
        g_PadHeldPrev = 0;
        g_PadHeld[0] = g_PadHeldPrev;
        sp_PadPressed = 0;
        ((u8 *)&g_GameState)[0x49] = 1;
        break;
    case 1:
        counter = &g_PlayTimeFrames;
        *counter = *counter + 1;
        Game_Mode1Frame();
        if (g_GameState.unk0 == 2) {
            sp_CurThread->step++;
            Seq_PrepareStage(1);
        }
        if (sp_DebugQuickExit) {
            held = g_PadHeld;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                sp_CurThread->step = 3;
            }
        }
        break;
    case 2:
        if (!sp_DebugNoGameOver) {
            remaining = &g_PlayerLives;
            if (!--*remaining) {
                ctx->step = 3;
                goto save_stage;
            }
        }
        /* Finish both task stores before loading the replacement count. */
        do {
            ctx->exitRequest = 0;
#ifdef VERSION_JP
            ctx->step = 3;
#else
            ctx->step = 5;
#endif
        } while (0);
        g_HudHealth = g_MaxHealth;
        g_AreaEntry = 0;
        g_NextEntry = 0;
save_stage:
        g_PlayerOutfit = 0;
        g_HudState[0x5D] = 0;
        g_KeepBgmOnEntry = 0;
        g_BgColorR0 = 0;
        g_BgColorG0 = 0;
        g_BgColorB0 = 0;
        g_BgColorR1 = 0;
        g_BgColorG1 = 0;
        g_BgColorB1 = 0;
        g_LoadedStage = g_Stage;
        g_LoadedArea = g_Area;
        g_LoadedEntry = g_AreaEntry;
        break;
    case 3:
        g_BgColorR0 = 0;
        g_BgColorG0 = 0;
        g_BgColorB0 = 0;
        g_BgColorR1 = 0;
        g_BgColorG1 = 0;
        g_BgColorB1 = 0;
        sp_CurThread->exitRequest = 8;
        sp_CurThread->step = 0;
        break;
    }
}

/* Process the mode 1 input shortcut before updating the frame. */
void Game_Mode1Frame(void) {
    sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
    if (sp_FadeLevel == 2) {
        if (!sp_MainState) {
            sp_FadeLevel = 0;
#ifndef VERSION_JP
        } else if (sp_AreaExitRequest == 1) {
            if ((sp_MovieId == 5 || sp_MovieId == 7 || sp_MovieId == 8) &&
                (sp_PadPressed & 0x4008)) {
                sp_MoviePlayFlag = 1;
                sp_AreaExitRequest = 0;
            }
#endif
        }
    }
    Pause_MenuUpdate();
    if (!sp_FadeLevel) {
        sp_FrameCount++;
        Player_Update();
        Hud_UpdatePerFrame();
        if (!sp_FadeLevel) {
            Script_TickStageEntry();
            ActorPool_Dispatch();
#ifdef VERSION_JP
            Stage_RunAreaCallback();
#endif
            ObjPool10_Update();
            ObjPool10_RunHandlers();
            Contact_RunPlayerPasses();
        }
    }
    if (sp_FadeLevel != 1) {
        Camera_UpdateWorkIfActive();
    }
    if (!sp_FadeLevel) {
#ifndef VERSION_JP
        Stage_RunAreaCallback();
#endif
        PoolD4b_Update();
    }
    if (sp_FadeLevel != 2) {
        Render_Frame();
    } else {
        Pool_InitHeads();
    }
    Sound_Update();
}

/* Initialize mode 2, run each frame and allow the held-button exit. */
void Game_Mode2Init(void) {
    volatile u16 *held;
    u32 *counter;
    u8 unused[8]; /* Preserve the original frame size. */

    switch (sp_CurThread->step) {
    case 0:
        Pool_ResetAll();
        Game_ResetWorkState();
        sp_LoadBusy = 1;
        Player_SetEntryPosition();
        Camera_InitArea();
        Stage_SpawnAreaObjects();
        Hud_Init();
#ifdef VERSION_JP
        g_HudState[0] = 0;
        if (g_KeepBgmOnEntry != 1 || *(s32 *)&g_Stage == 0x30000) {
            Seq_StartStageDefault();
        }
        sp_CurThread->step++;
#else
        g_HudState[0] = 2;
        if (g_KeepBgmOnEntry != 1 || *(s32 *)&g_Stage == 0x30000) {
            Seq_StartStageDefault();
        }
        /* Keep the step update ahead of the held-button reset. */
        do {
            sp_CurThread->step++;
            sp_PadPressed = 0;
        } while (0);
        g_PadHeldPrev = 0;
        g_PadHeld[0] = g_PadHeldPrev;
#endif
        break;
    case 1:
        counter = &g_PlayTimeFrames;
        *counter = *counter + 1;
        Game_Mode2Frame();
        if (sp_DebugQuickExit) {
            held = g_PadHeld;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                sp_CurThread->step = 2;
            }
        }
        break;
    case 2:
        g_BgColorR0 = 0;
        g_BgColorG0 = 0;
        g_BgColorB0 = 0;
        g_BgColorR1 = 0;
        g_BgColorG1 = 0;
        g_BgColorB1 = 0;
        sp_CurThread->exitRequest = 8;
        sp_CurThread->step = 0;
        break;
    }
}

/* Save mode 2 and enter menu 6 on a pending request, then run the frame. */
void Game_Mode2Frame(void) {
    sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
    if (sp_FadeLevel == 2 && !sp_MainState) {
        sp_FadeLevel = 0;
    }
    Pause_MenuUpdate();
    if (g_PauseMenuMode[0] == 255) {
        u16 mode, step;
        STask *ctx = sp_CurThread;

        g_PauseMenuMode[0] = 0;
        mode = ctx->exitRequest;
        step = ctx->step;
        /* Keep both saved task reads ahead of the menu setup stores. */
        do {
            g_CardMenuCmd = 6;
            g_CardMenuArg1 = 0;
            g_CardMenuArg2 = 0;
            g_CardMenuState[0] = 0;
            ctx->exitRequest = 3;
        } while (0);
        ctx->step = 0;
        sp_SavedThreadMode = mode;
        sp_SavedThreadStep = step;
    }
    if (!sp_FadeLevel) {
        sp_FrameCount++;
        Player_Update();
        Hud_UpdatePerFrame();
        if (!sp_FadeLevel) {
            Script_TickStageEntry();
            ObjPool10_Update();
            ActorPool_Dispatch();
#ifdef VERSION_JP
            Stage_RunAreaCallback();
            PoolD4b_Update();
#endif
            ObjPool10_RunHandlers();
            Contact_RunPlayerPasses();
        }
    }
    if (sp_FadeLevel != 1) {
        Camera_UpdateWorkIfActive();
    }
#ifndef VERSION_JP
    if (!sp_FadeLevel) {
        Stage_RunAreaCallback();
        PoolD4b_Update();
    }
#endif
    if (sp_FadeLevel != 2) {
        Render_Frame();
    } else {
        Pool_InitHeads();
    }
    Sound_Update();
}

extern u8 g_BgClearR, g_BgClearG, g_BgClearB;
extern s16 *g_StageAreaFileIds[];
void StoreImage(void *, void *);
void FlushCache(void);
void Menu_OverlayUpdate(void);

/* Save two VRAM regions and the background color around a menu overlay. */
void Menu_SaveBackground(void) {
    DrawEnvBuf env;
    TileRect rect;
    u16 mode;
    s32 file;

    switch (sp_CurThread->step) {
    case 0: {
#ifdef VERSION_JP
        sp_LoadBusy = 1;
        ((u8 *)sp_CurThread)[0x6A] = 0;
        SetDispMask(0);
        rect.x = 288;
        rect.y = 480;
        rect.w = 48;
        rect.h = 31;
        StoreImage(&rect, (void *)0x801FB000);
        rect.x = 128;
        rect.y = 511;
        rect.w = 256;
        rect.h = 1;
        StoreImage(&rect, (void *)0x801FBBA0);
        GetDrawEnv(&env);
        g_BgClearR = env.unk16[3];
        g_BgClearG = env.unk16[4];
        g_BgClearB = env.unk16[5];
        sp_CurThread->step++;
#else
        /* Pair the menu colors with the later task and blue values in the same registers. */
        register u8 r __asm__("a0");
        register u8 g __asm__("v1");
        register u8 b __asm__("v0");
        register STask *task __asm__("a0");
        register u8 blue __asm__("v1");
        register u16 step __asm__("v0");
        u8 red, green;

        sp_LoadBusy = 1;
        ((u8 *)sp_CurThread)[0x6A] = 0;
        /* The two fixed VRAM backups are contiguous and have no retail symbols. */
        SetDispMask(0);
        rect.x = 288;
        rect.y = 480;
        rect.w = 48;
        rect.h = 31;
        StoreImage(&rect, (void *)0x801FB000);
        rect.x = 128;
        rect.y = 511;
        rect.w = 256;
        rect.h = 1;
        StoreImage(&rect, (void *)0x801FBBA0);
        GetDrawEnv(&env);
        /* Keep the first two reads ahead of the menu color writes. */
        do {
            red = env.unk16[3];
            green = env.unk16[4];
        } while (0);
        r = 248;
        g_BgColorR0 = r;
        g_BgColorR1 = r;
        task = sp_CurThread;
        g = 200;
        g_BgColorG0 = g;
        g_BgColorG1 = g;
        blue = env.unk16[5];
        b = 192;
        g_BgColorB0 = b;
        g_BgColorB1 = b;
        step = task->step;
        g_BgClearR = red;
        g_BgClearG = green;
        g_BgClearB = blue;
        task->step = step + 1;
#endif
        break;
    }
    case 1:
        sp_LoadReady = 0;
        switch (*(s16 *)&g_CardMenuCmd) {
        case 0:
        case 1:
        case 2:
        case 6:
            file = 3;
            goto load;
        case 4:
#ifdef VERSION_JP
        case 5:
            file = 4;
            goto load;
#else
            file = 4;
            goto load;
        case 5:
            file = 5;
            goto load;
#endif
        case 7:
            file = 6;
            goto load;
        case 3:
            file = 7;
            goto load;
        default:
            break;
        }
        sp_CurThread->step++;
        break;
    case 2:
        if (sp_LoadReady) {
#ifndef VERSION_JP
            EnterCriticalSection();
            FlushCache();
            ExitCriticalSection();
#endif
            mode = *(u16 *)&g_CardMenuCmd;
            CardMenu_Clear();
            *(u16 *)&g_CardMenuCmd = mode;
            SetDispMask(1);
            sp_CurThread->step++;
        }
        break;
    case 3:
        Menu_OverlayUpdate();
#ifdef VERSION_JP
        if (sp_DebugQuickExit && (g_PadHeld[0] & 0x800) && (g_PadHeld[0] & 8)) {
#else
        if (sp_DebugQuickExit && (g_PadHeld[0] & 8) && (g_PadHeld[0] & 0x800)) {
#endif
            sp_CurThread->step = 6;
        }
        break;
    case 4: {
        /* Keep the stage lookup in separate registers while restoring the colors. */
        register s32 stage __asm__("v1");
        register s32 offset __asm__("a2");
        register s32 area __asm__("v0");
#ifdef VERSION_JP
        /* Keep green in a0 so blue stays in a1 across the interleaved stage lookup. */
        register u8 savedG __asm__("a0");
        u8 savedR, savedB;
#else
        u8 savedR, savedG, savedB;
#endif

        SetDispMask(0);
        rect.x = 288;
        rect.y = 480;
        rect.w = 48;
        rect.h = 31;
        LoadImage(&rect, (void *)0x801FB000);
        rect.x = 128;
        rect.y = 511;
        rect.w = 256;
        rect.h = 1;
        LoadImage(&rect, (void *)0x801FBBA0);
#ifdef VERSION_JP
        do {
            savedR = g_BgClearR;
            savedG = g_BgClearG;
        } while (0);
        do {
            stage = g_Stage;
            offset = g_StageOffset;
            savedB = g_BgClearB;
        } while (0);
        do {
            stage += offset;
            g_BgColorR0 = savedR;
            g_BgColorR1 = savedR;
        } while (0);
        do {
            area = g_Area;
            stage <<= 2;
            g_BgColorG0 = savedG;
            g_BgColorB0 = savedB;
            g_BgColorG1 = savedG;
            g_BgColorB1 = savedB;
        } while (0);
        do {
            file = (*(s16 **)((u8 *)g_StageAreaFileIds + stage))[area];
        } while (0);
        sp_LoadReady = 0;
#else
        /* The single-pass blocks interleave the file lookup with the display writes. */
        do {
            savedR = g_BgClearR;
            savedG = g_BgClearG;
            savedB = g_BgClearB;
        } while (0);
        do {
            stage = g_Stage;
            offset = g_StageOffset;
            sp_LoadReady = 0;
        } while (0);
        do {
            stage += offset;
            g_BgColorR0 = savedR;
            g_BgColorR1 = savedR;
        } while (0);
        do {
            area = g_Area;
            stage <<= 2;
            g_BgColorG0 = savedG;
            g_BgColorB0 = savedB;
            g_BgColorG1 = savedG;
            g_BgColorB1 = savedB;
        } while (0);
        file = (*(s16 **)((u8 *)g_StageAreaFileIds + stage))[area];
#endif
    }
load:
#ifdef VERSION_JP
        Loader_QueueEntry(file);
#else
        Loader_QueueEntry(file, 1);
#endif
        sp_CurThread->step++;
        break;
    case 5:
        if (sp_LoadReady) {
#ifndef VERSION_JP
            EnterCriticalSection();
            FlushCache();
            ExitCriticalSection();
#endif
            SetDispMask(1);
            sp_FadeLevel = 0;
            sp_CurThread->exitRequest = sp_SavedThreadMode;
            sp_CurThread->step = sp_SavedThreadStep;
        }
        break;
    case 6:
        sp_CurThread->exitRequest = 8;
        sp_CurThread->step = 0;
        break;
#ifndef VERSION_JP
    case 7:
        g_StageLoadedOnce = 0;
        g_KeepBgmOnEntry = 0;
        Seq_PrepareStage(0);
        g_BgColorR0 = 0;
        g_BgColorG0 = 0;
        g_BgColorB0 = 0;
        g_BgColorR1 = 0;
        g_BgColorG1 = 0;
        g_BgColorB1 = 0;
        ((u8 *)sp_CurThread)[0x68] = 1;
        *(u16 *)((u8 *)sp_CurThread + 0x48) = 1;
        sp_CurThread->mode = 1;
        sp_CurThread->exitRequest = 0;
        sp_CurThread->step = 0;
        break;
#endif
    }
}

s32 dspsub_MenuUpdate(void);
void dspsub_DrawScreen(void);

/* Run the active menu overlay, draw it while active, and advance the exit step. */
void Menu_OverlayUpdate(void) {
    s32 result;
#ifndef VERSION_JP
    s16 mode;
#endif
    /* Keep the primitive address mask in the first argument register for mode 7. */
    register u32 mask __asm__("$4") = 0xFFFFFF;

    sp_FrameCount++;
    sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & mask);
    /* The active overlay must select a mode in 0..7 to supply a result. */
    switch (*(s16 *)&g_CardMenuCmd) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
        result = dspsub_MenuUpdate();
#ifdef VERSION_JP
        dspsub_DrawScreen();
#else
        if (!result) {
            dspsub_DrawScreen();
        }
#endif
        break;
    case 4:
    case 5:
        result = dspsub2_SaveLoadInput();
#ifdef VERSION_JP
        dspsub2_DrawSaveScreen();
#else
        if (!result) {
            dspsub2_DrawSaveScreen();
        }
#endif
        break;
    case 7:
#ifdef VERSION_JP
        result = dspsub3_MenuUpdate(mask);
        dspsub3_DrawScreen();
#else
        result = dspsub3_MenuUpdate(mask);
        if (!result) {
            dspsub3_DrawScreen();
        }
#endif
        break;
    }
#ifdef VERSION_JP
    if (result == 2) {
        SetDispMask(0);
        sp_CurThread->step = 1;
    } else if (result) {
        sp_CurThread->step++;
    }
#else
    mode = *(s16 *)&g_CardMenuCmd;
    if (mode == 5 && result == 1) {
        sp_CurThread->step = 7;
    } else if (mode != 5 && result == 2) {
        SetDispMask(0);
        sp_CurThread->step = 1;
    } else if (result) {
        sp_CurThread->step++;
    }
#endif
    Sound_Update();
}

extern volatile u16 g_PadHeldPrev;
void Info_Frame(void);
void Info2_Frame(void);
void Info3_Frame(void);

/* Run the info task with its kind-5 actor. */
void Info_RunTask(void) {
    Obj *obj;
    s32 padding[2]; /* Preserve the original stack frame. */
    /* Keep the frame counter address live across the increment. */
    register u32 *counter __asm__("$2");
    volatile u16 *held;

    switch (sp_CurThread->step) {
    case 0:
        Pool_ResetAll();
        Game_ResetWorkState();
        Player_SetEntryPosition();
        Camera_InitArea();
        Stage_SpawnAreaObjects();
        Hud_Init();
        g_HudState[0] = 0;
        sp_LoadBusy = 1;
        if (g_KeepBgmOnEntry != 1) {
            Seq_StartStageDefault();
        }
        sp_CurThread->step++;
        obj = (Obj *)Pool214_Alloc();
        if (obj) {
            obj->active = 1;
            obj->type = 5;
            obj->subtype = 0;
            obj->x.h.i = 0;
            obj->y.h.i = 0;
            obj->z.h.i = 0;
        }
#ifndef VERSION_JP
        g_PadHeldPrev = 0;
        g_PadHeld[0] = g_PadHeldPrev;
        sp_PadPressed = 0;
#endif
        break;
    case 1:
        counter = &g_PlayTimeFrames;
        *counter = *counter + 1;
        Info_Frame();
        if (sp_DebugQuickExit) {
            held = g_PadHeld;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                sp_CurThread->step = 3;
            }
        }
        break;
    case 2:
    case 3:
        g_BgColorR0 = 0;
        g_BgColorG0 = 0;
        g_BgColorB0 = 0;
        g_BgColorR1 = 0;
        g_BgColorG1 = 0;
        g_BgColorB1 = 0;
        sp_CurThread->exitRequest = 8;
        sp_CurThread->step = 0;
        break;
    }
}

/* Update one frame with the info overlay. */
void Info_Frame(void) {
    sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
    Pause_MenuUpdate();
    if (!sp_FadeLevel) {
        sp_FrameCount++;
        Player_Update();
        if (!sp_FadeLevel) {
            Script_TickStageEntry();
            ActorPool_Dispatch();
#ifdef VERSION_JP
            PoolD4b_Update();
#endif
            ObjPool10_RunHandlers();
            info_CheckPlayerContacts();
        }
    }
    if (sp_FadeLevel != 1) {
        Camera_UpdateWorkIfActive();
    }
    if (!sp_FadeLevel) {
#ifdef VERSION_JP
        info_SortActorsByY();
        ObjPool10_Update();
#else
        PoolD4b_Update();
        if (!sp_FadeLevel) {
            info_SortActorsByY();
            ObjPool10_Update();
        }
#endif
    }
    if (sp_FadeLevel != 2) {
        Render_Frame();
    } else {
        Pool_InitHeads();
    }
    Sound_Update();
}

/* Run the info2 task with its kind-10 actor. */
void Info2_RunTask(void) {
    Obj *obj;
    s32 padding[2]; /* Preserve the original stack frame. */
    /* Keep the frame counter address live across the increment. */
    register u32 *counter __asm__("$2");
    volatile u16 *held;

    switch (sp_CurThread->step) {
    case 0:
        Pool_ResetAll();
        Game_ResetWorkState();
        Player_SetEntryPosition();
        Camera_InitArea();
        Stage_SpawnAreaObjects();
        Hud_Init();
        g_HudState[0] = 0;
        sp_LoadBusy = 1;
        if (g_KeepBgmOnEntry != 1) {
            Seq_StartStageDefault();
        }
        sp_CurThread->step++;
        obj = (Obj *)Pool214_Alloc();
        if (obj) {
            obj->active = 1;
            obj->type = 10;
            obj->subtype = 0;
            obj->x.h.i = 0;
            obj->y.h.i = 0;
            obj->z.h.i = 0;
        }
#ifndef VERSION_JP
        g_PadHeldPrev = 0;
        g_PadHeld[0] = g_PadHeldPrev;
        sp_PadPressed = 0;
#endif
        break;
    case 1:
        counter = &g_PlayTimeFrames;
        *counter = *counter + 1;
        Info2_Frame();
        if (sp_DebugQuickExit) {
            held = g_PadHeld;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                sp_CurThread->step = 3;
            }
        }
        break;
    case 2:
    case 3:
        g_BgColorR0 = 0;
        g_BgColorG0 = 0;
        g_BgColorB0 = 0;
        g_BgColorR1 = 0;
        g_BgColorG1 = 0;
        g_BgColorB1 = 0;
        sp_CurThread->exitRequest = 8;
        sp_CurThread->step = 0;
        break;
    }
}

/* Update one frame with the info2 overlay. */
void Info2_Frame(void) {
    sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
    Pause_MenuUpdate();
    if (!sp_FadeLevel) {
        sp_FrameCount++;
        Player_Update();
        if (!sp_FadeLevel) {
            ActorPool_Dispatch();
#ifdef VERSION_JP
            PoolD4b_Update();
#endif
            ObjPool10_RunHandlers();
            info2_CheckPlayerContacts();
        }
    }
    if (sp_FadeLevel != 1) {
        Camera_UpdateWorkIfActive();
    }
    if (!sp_FadeLevel) {
#ifdef VERSION_JP
        info2_SortActorsByY();
        ObjPool10_Update();
#else
        PoolD4b_Update();
        if (!sp_FadeLevel) {
            info2_SortActorsByY();
            ObjPool10_Update();
        }
#endif
    }
    if (sp_FadeLevel != 2) {
        Render_Frame();
    } else {
        Pool_InitHeads();
    }
    Sound_Update();
}

/* Run the info3 task with its kind-13 actor. */
void Info3_RunTask(void) {
    Obj *obj;
    s32 padding[2]; /* Preserve the original stack frame. */
    /* Keep the frame counter address live across the increment. */
    register u32 *counter __asm__("$2");
    volatile u16 *held;

    switch (sp_CurThread->step) {
    case 0:
        Pool_ResetAll();
        Game_ResetWorkState();
        Player_SetEntryPosition();
        Camera_InitArea();
        Stage_SpawnAreaObjects();
        Hud_Init();
        g_HudState[0] = 0;
        sp_LoadBusy = 1;
        if (g_KeepBgmOnEntry != 1) {
            Seq_StartStageDefault();
        }
        sp_CurThread->step++;
        obj = (Obj *)Pool214_Alloc();
        if (obj) {
            obj->active = 1;
            obj->type = 13;
            obj->subtype = 0;
            obj->x.h.i = 0;
            obj->y.h.i = 0;
            obj->z.h.i = 0;
        }
#ifndef VERSION_JP
        g_PadHeldPrev = 0;
        g_PadHeld[0] = g_PadHeldPrev;
        sp_PadPressed = 0;
#endif
        break;
    case 1:
        counter = &g_PlayTimeFrames;
        *counter = *counter + 1;
        Info3_Frame();
        if (sp_DebugQuickExit) {
            held = g_PadHeld;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                sp_CurThread->step = 3;
            }
        }
        break;
    case 2:
    case 3:
        g_BgColorR0 = 0;
        g_BgColorG0 = 0;
        g_BgColorB0 = 0;
        g_BgColorR1 = 0;
        g_BgColorG1 = 0;
        g_BgColorB1 = 0;
        sp_CurThread->exitRequest = 8;
        sp_CurThread->step = 0;
        break;
    }
}

/* Update one frame with the info3 overlay. */
void Info3_Frame(void) {
    sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
    Pause_MenuUpdate();
    if (!sp_FadeLevel) {
        sp_FrameCount++;
        Player_Update();
        if (!sp_FadeLevel) {
            ActorPool_Dispatch();
#ifdef VERSION_JP
            Stage_RunAreaCallback();
            PoolD4b_Update();
#endif
            ObjPool10_RunHandlers();
            info3_CheckPlayerContacts();
        }
    }
    if (sp_FadeLevel != 1) {
        Camera_UpdateWorkIfActive();
    }
    if (!sp_FadeLevel) {
#ifdef VERSION_JP
        ObjPool10_Update();
#else
        Stage_RunAreaCallback();
        PoolD4b_Update();
        if (!sp_FadeLevel) {
            ObjPool10_Update();
        }
#endif
    }
    if (sp_FadeLevel != 2) {
        Render_Frame();
    } else {
        Pool_InitHeads();
    }
    Sound_Update();
}

void Gfx_DrawCheckerboard(s32, s32);

/* Initialize and tick the alternating display sequence. */
void Display_TickAlternatingSeq(void) {
#ifdef VERSION_JP
    switch (g_LoadWaitFrames) {
    case 0: {
        s16 *sequence = (s16 *)((u8 *)sp_CurThread + 0x60);

        sequence[1] = 4;
        sequence[2] = 0x60;
        sequence[0] = 0;
        sequence[3] = 0x1E;
        Text_DrawGlyphs8(0x60, 0x60, 0, "NOW LOADING");
        g_LoadWaitFrames++;
        break;
    }
    case 1: {
        s16 *sequence = (s16 *)((u8 *)sp_CurThread + 0x60);

        Text_DrawGlyphs8(sequence[2], 0x60, sequence[0], "NOW LOADING");
        if (--*(s16 *)((u8 *)sp_CurThread + 0x62) == 0) {
            *(s16 *)((u8 *)sp_CurThread + 0x62) = 4;
            *(s16 *)((u8 *)sp_CurThread + 0x60) = (*(s16 *)((u8 *)sp_CurThread + 0x60) + 2) & 2;
        }
        if (*(s16 *)((u8 *)sp_CurThread + 0x66) == 0) {
            *(s16 *)((u8 *)sp_CurThread + 0x64) -= 2;
            if (*(s16 *)((u8 *)sp_CurThread + 0x64) < -0x58) {
                *(s16 *)((u8 *)sp_CurThread + 0x64) = 0x168;
            }
        } else {
            *(s16 *)((u8 *)sp_CurThread + 0x66) -= 1;
        }
        break;
    }
    }
#else
    switch (g_LoadWaitFrames) {
    case 0: {
        s16 *sequence = (s16 *)((u8 *)sp_CurThread + 0x60);
        s32 pattern;

        /* Keep the pattern reload after the initialization store. */
        *(volatile s16 *)&sequence[1] = 0;
        pattern = sequence[1];
        sequence[0] = 0xF;
        sequence[2] = 0;
        Gfx_DrawCheckerboard(pattern, 0);
        g_LoadWaitFrames++;
        /* fall through */
    }
    case 1: {
        s16 *sequence = (s16 *)((u8 *)sp_CurThread + 0x60);
        s16 phase;
        s32 pattern;

        if (--sequence[0] == 0) {
            sequence[0] = 0xF;
            sequence[1] ^= 1;
        }
        sequence = (s16 *)((u8 *)sp_CurThread + 0x60);
        phase = (sequence[2] + 0xC) & 0xFF;
        pattern = sequence[1];
        sequence[2] = phase;
        Gfx_DrawCheckerboard(pattern, phase);
        break;
    }
    }
#endif
}

/* Remap special stages and areas and report a change to the stage offset. */
s32 Stage_RemapArea(void) {
    s32 changed = 0;
    u8 *flags;
    /* Reuse the stage register for the flag byte so the offset store can use v1. */
    register u8 value __asm__("$2");
    register u16 stage __asm__("$2");

    switch (g_Stage) {
    case STAGE_DWARF_FOREST_PURIFIED:
        if (g_StageOffset != 6) {
            changed = 1;
        }
        stage = 1;
        g_Stage = stage;
        flags = &g_EvilPigsDefeated;
        value = *flags;
        g_StageOffset = 6;
        *flags = value | 1;
        break;
    case STAGE_DWARF_FOREST:
        if (g_EvilPigsDefeated & 1) {
            if (g_StageOffset != 6) {
                changed = 1;
            }
            g_StageOffset = 6;
        } else {
            goto clear;
        }
        break;
    case STAGE_HIDDEN_VILLAGE:
        if (g_Area == 2) {
            goto clear;
        }
        if (g_StageOffset != 17) {
            changed = 1;
        }
        g_StageOffset = 17;
        g_Stage = 2;
        break;
    case STAGE_DWARF_VILLAGE:
        if (g_StageOffset) {
            changed = 1;
        }
        g_StageOffset = 0;
        if ((g_EvilPigsDefeated & 1) && g_Area < 2) {
            g_StageOffset = 17;
            g_Stage = 2;
        }
        break;
    case STAGE_PHOENIX_MOUNTAIN:
        if (g_StageOffset) {
            changed = 1;
        }
        g_StageOffset = 0;
        if ((g_EvilPigsDefeated & 2) && g_Area < 2) {
            g_Area += 4;
        }
        break;
    case STAGE_HAUNTED_MANSION_PURIFIED:
        if (g_StageOffset != 8) {
            changed = 1;
        }
        stage = 4;
        g_Stage = stage;
        flags = &g_EvilPigsDefeated;
        value = *flags;
        g_StageOffset = 8;
        *flags = value | 8;
        break;
    case STAGE_HAUNTED_MANSION:
        if (g_EvilPigsDefeated & 8) {
            if (g_StageOffset != 8) {
                changed = 1;
            }
            g_StageOffset = 8;
            break;
        }
    case STAGE_VILLAGE_OF_ALL_BEGINNINGS:
    case STAGE_DIRT_MOTOCROSS:
    case STAGE_MANSION_EXTERIOR:
    case STAGE_MUSHROOM_FOREST:
    case STAGE_LUMBERJACK_FACTORY:
    case STAGE_CHARITY_SQUARE:
    case STAGE_EVIL_PIG_LAIR:
    case STAGE_UNUSED_15:
    case STAGE_CLOCK_TOWER:
    case STAGE_IRON_CASTLE:
    case STAGE_Y_CROSSING:
clear:
        if (g_StageOffset) {
            changed = 1;
        }
        g_StageOffset = 0;
        break;
    case STAGE_BACCUS_VILLAGE:
        if (g_StageOffset) {
            changed = 1;
        }
        g_StageOffset = 0;
        if ((g_EvilPigsDefeated & 16) && g_Area < 2) {
            g_Area += 2;
        }
        break;
    case STAGE_DEEP_JUNGLE:
        if (g_StageOffset) {
            changed = 1;
        }
        g_StageOffset = 0;
        if ((g_EvilPigsDefeated & 0x40) && g_Area == 3) {
            g_Area = 7;
        }
        if ((g_EvilPigsDefeated & 0x20) && g_Area < 3) {
            g_Area += 4;
        }
        break;
    }
    return changed;
}

extern u8 *g_StageThreadModes[];
void SoundBank_LoadAndWait(s32);
s32 Audio_SelectStageMusic(s32);
void SoundBank_LoadHeader(s32, s32, s32);
void Loader_Start(void);

/* Save the destination, queue its resources and select the stage-entry script. */
void Stage_PrepareLoad(s16 flags) {
#ifdef VERSION_JP
    flags |= Stage_RemapArea() & 255;
    sp_PendingThreadMode = g_StageThreadModes[g_Stage + g_StageOffset][g_Area];
    sp_PendingThreadStep = 0;
    g_LoadedStage = g_Stage;
    g_LoadedArea = g_Area;
    g_LoadedEntry = g_AreaEntry;
    SoundBank_LoadHeader(g_Stage + g_StageOffset, g_Area, flags);
    Stage_SelectEntryEvent();
#else
    /* Keep the stage pair in s0 across calls and the change flag in s1.
       Walking the pair prevents a separate area address. The area and
       mode otherwise swap registers during the table lookup. */
    register u16 *cursor __asm__("s0");
    u16 stage;
    register u16 area __asm__("a1");
    u16 *location;
    register s32 mode __asm__("a2");
    register s32 changed __asm__("s1");

    changed = Stage_RemapArea() & 255;
    location = &g_Stage;
    cursor = location;
    stage = *cursor++;
    area = *cursor;
    /* Add the area first to keep the original operand order. */
    mode = *(u8 *)((u32)area + (u32)g_StageThreadModes[stage + g_StageOffset]);
    sp_PendingThreadMode = mode;
    sp_PendingThreadStep = 0;
    g_LoadedStage = stage;
    g_LoadedArea = area;
    g_LoadedEntry = g_AreaEntry;
    SoundBank_LoadAndWait(stage + g_StageOffset);
    if (Audio_SelectStageMusic(flags) != -1) {
        g_KeepBgmOnEntry = 2;
    }
    {
        /* Keep the reread stage in v0 and the adjustment in a0. */
        register u16 nextStage __asm__("v0");
        cursor = location;
        nextStage = *cursor++;
        area = *cursor;
        SoundBank_LoadHeader(nextStage + g_StageOffset, area, (s16)(flags | changed));
    }
    Stage_SelectEntryEvent();
    Loader_Start();
#endif
}

/* Probably: look up a byte from the stage table and set it as the context sub-mode. */
void Stage_SetSubModeFromTable(void) {
    u8 *t = g_StageThreadModes[g_Stage + g_StageOffset];
    t += g_Area;
    sp_CurThread->exitRequest = *t;
    sp_CurThread->step = 0;
}

/* Load the requested stage and area, then run the transition for selected changes. */
void Stage_LoadDestination(void) {
    /* Use one base for g_Stage through g_NextEntry when copying the destination. */
    struct StageTransition {
        u16 stage, area;
        u8 pad04[0x1E];
        u16 entry;
        u8 pad24[0x410];
        u16 nextStage, nextArea;
        u8 pad438[8];
        u16 nextEntry;
    } *location;
    s32 changed, remapped;

    switch (sp_CurThread->step) {
#ifdef VERSION_JP
    case 0:
        sp_CurThread->step++;
        g_KeepBgmOnEntry = 1;
        ((u8 *)&g_GameState)[0x49] = 1;
        break;
    case 1:
        location = (struct StageTransition *)&g_Stage;
        changed = location->stage != g_NextStage;
        sp_CurThread->step = 2;
        if (changed) {
            g_KeepBgmOnEntry = 2;
            Sound_StopAll();
            do {
                sp_CurThread->step = 3;
            } while (0);
            if (g_NextStage == 0) {
                if (g_NextArea == 1 || g_NextArea == 2) {
                    ((u8 *)&g_GameState)[0x49] = 1;
                }
            } else if (g_NextStage == 1) {
                if (g_NextArea == 1) {
                    ((u8 *)&g_GameState)[0x49] = 1;
                }
            } else {
                ((u8 *)&g_GameState)[0x49] = 0;
            }
        } else if (g_JpStageStopBgmOnExit[location->stage]) {
            g_KeepBgmOnEntry = 2;
            Sound_StopAll();
        }
        location->stage = location->nextStage;
        location->area = location->nextArea;
        location->entry = location->nextEntry;
        remapped = Stage_RemapArea() & 255;
        sp_PendingThreadMode = g_StageThreadModes[g_Stage + g_StageOffset][g_Area];
        sp_PendingThreadStep = 0;
        g_LoadedStage = g_Stage;
        g_LoadedArea = g_Area;
        g_LoadedEntry = g_AreaEntry;
        SoundBank_LoadHeader(g_Stage + g_StageOffset, g_Area, remapped | changed);
        Stage_SelectEntryEvent();
        g_LoadWaitFrames = 0;
        break;
    case 2:
        Display_TickAlternatingSeq();
        break;
    case 3:
        Display_TickAlternatingSeq();
        break;
#else
    case 0:
        Loader_QueueEntry(9, 1);
        sp_CurThread->step++;
        break;
    case 1:
        if (sp_LoadReady) {
            sp_CurThread->step++;
        }
        break;
    case 2: {
        /* Keep the step in v1 and finish its update before setting the flags. */
        register STask *ctx __asm__("$2") = sp_CurThread;
        ctx->step++;
        do {
            g_KeepBgmOnEntry = 1;
            /* Byte at 8009BCE9 within the global state block. */
            ((u8 *)&g_GameState)[0x49] = 1;
        } while (0);
        break;
    }
    case 3:
        location = (struct StageTransition *)&g_Stage;
        changed = location->stage != g_NextStage;
        sp_CurThread->step = 4;
        if (changed) {
            g_KeepBgmOnEntry = 2;
            Sound_StopAll();
            /* Advance the step before reading the destination again. */
            do {
                sp_CurThread->step = 5;
            } while (0);
            if (g_NextStage == 0) {
                if (g_NextArea == 1 || g_NextArea == 2) {
                    ((u8 *)&g_GameState)[0x49] = 1;
                }
            } else if (g_NextStage == 1) {
                if (g_NextArea == 1) {
                    ((u8 *)&g_GameState)[0x49] = 1;
                }
            } else {
                ((u8 *)&g_GameState)[0x49] = 0;
            }
        } else if (location->stage == 2 && g_Area + g_NextArea == 1) {
            sp_CurThread->step = 5;
        }
        location->stage = location->nextStage;
        location->area = location->nextArea;
        location->entry = location->nextEntry;
        remapped = Stage_RemapArea() & 255;
        sp_PendingThreadMode = g_StageThreadModes[g_Stage + g_StageOffset][g_Area];
        sp_PendingThreadStep = 0;
        g_LoadedStage = g_Stage;
        g_LoadedArea = g_Area;
        g_LoadedEntry = g_AreaEntry;
        SoundBank_LoadAndWait(g_Stage + g_StageOffset);
        if (Audio_SelectStageMusic(changed) != -1) {
            g_KeepBgmOnEntry = 2;
        }
        SoundBank_LoadHeader(g_Stage + g_StageOffset, g_Area, remapped | changed);
        Stage_SelectEntryEvent();
        Loader_Start();
        g_LoadWaitFrames = 0;
        break;
    case 5:
        Display_TickAlternatingSeq();
        break;
#endif
    }
}

/* Reset some flags and switch context mode to 3. */
void Task_ResetFlagsAndEnterMode3(void)
{
#ifdef VERSION_JP
    switch (sp_CurThread->step) {
    case 0:
        sp_LoadBusy = 1;
        *(s16 *)((u8 *)sp_CurThread + 0x5E) = 1;
        sp_CurThread->step++;
        break;
    case 1:
        if (--*(s16 *)((u8 *)sp_CurThread + 0x5E) <= 0) {
            sp_CurThread->step++;
        }
        break;
    case 2:
        sp_CurThread->mode = 3;
        sp_CurThread->exitRequest = 0;
        break;
    }
#else
    sp_LoadBusy = 1;
    g_BgColorR0 = 0; g_BgColorG0 = 0; g_BgColorB0 = 0;
    g_BgColorR1 = 0; g_BgColorG1 = 0; g_BgColorB1 = 0;
    sp_CurThread->mode = 3;
    sp_CurThread->exitRequest = 0;
#endif
}

/* Run mode 1 and start sequence playback at the 60-frame mark. */
void Game_RunMode1Countdown(void) {
    STask *task;
    s16 remaining;

    switch (sp_CurThread->exitRequest) {
#ifdef VERSION_JP
    case 0:
        *(s16 *)((u8 *)sp_CurThread + 0x5C) = 600;
        sp_CurThread->exitRequest++;
        break;
    case 1:
        Text_DrawGlyphs8(0x60, 0x60, 0, " GAME OVER ");
        task = sp_CurThread;
        remaining = --*(s16 *)((u8 *)task + 0x5C);
        if (remaining == -1) {
            task->exitRequest++;
        } else if (remaining == 60) {
            Seq_PrepareStage(1);
        }
        Sound_Update();
        break;
    case 2:
        Sound_StopAll();
        sp_PauseFlag = 0;
        *(s16 *)((u8 *)sp_CurThread + 0x48) = 0;
        sp_CurThread->mode = 0;
        sp_CurThread->exitRequest = 0;
        sp_CurThread->step = 0;
        Thread_ExitWithResult((int)Startup_RouteTask);
        break;
#else
    case 0:
        *(s16 *)((u8 *)sp_CurThread + 0x5C) = 240;
        sp_CurThread->step = 0;
        sp_CurThread->exitRequest++;
        sp_LoadReady = 0;
        Loader_QueueEntry(0x5D, 1);
        break;
    case 1:
        if (sp_LoadReady) {
            sp_CurThread->exitRequest++;
        }
        break;
    case 2:
        gover_Mode1();
        task = sp_CurThread;
        remaining = --*(s16 *)((u8 *)task + 0x5C);
        if (remaining == -1) {
            task->exitRequest++;
        } else {
            if (remaining > 60 && (sp_PadPressed & 0x6008)) {
                *(s16 *)((u8 *)task + 0x5C) = 60;
            }
            if (*(s16 *)((u8 *)sp_CurThread + 0x5C) == 60) {
                Seq_PrepareStage(1);
            }
        }
        Sound_Update();
        break;
    case 3:
        Sound_StopAll();
        sp_PauseFlag = 0;
        *(s16 *)((u8 *)sp_CurThread + 0x48) = 1;
        sp_CurThread->mode = 0;
        sp_CurThread->exitRequest = 0;
        sp_CurThread->step = 0;
        Thread_ExitWithResult((int)Startup_RouteTask);
        break;
#endif
    }
}

/* Run mode 0 and allow input to end the countdown below 200 frames. */
void Game_RunMode0Countdown(void) {
#ifndef VERSION_JP
    STask *task;
    s16 remaining;
#endif

    switch (sp_CurThread->exitRequest) {
#ifdef VERSION_JP
    case 0:
        Seq_PrepareStage(0);
        *(s16 *)((u8 *)sp_CurThread + 0x5C) = 90;
        sp_CurThread->exitRequest++;
        Sound_StopAll();
        break;
    case 1:
        Text_DrawGlyphs8(0x60, 0x60, 0, " GAME OVER ");
        if (--*(s16 *)((u8 *)sp_CurThread + 0x5C) <= 0) {
            sp_CurThread->exitRequest++;
        }
        break;
    case 2:
        *(s16 *)((u8 *)sp_CurThread + 0x48) = 1;
        sp_CurThread->mode = 0;
        sp_CurThread->exitRequest = 0;
        sp_CurThread->step = 0;
        sp_PauseFlag = 0;
        Thread_ExitWithResult((int)Startup_RouteTask);
        break;
#else
    case 0:
        Pad_ConfigPort0();
        Seq_PrepareStage(0);
        *(s16 *)((u8 *)sp_CurThread + 0x5C) = 240;
        sp_CurThread->step = 0;
        sp_CurThread->exitRequest++;
        Sound_StopAll();
        sp_LoadReady = 0;
        Loader_QueueEntry(0x5D, 1);
        break;
    case 1:
        if (sp_LoadReady) {
            SetDispMask(1);
            sp_CurThread->exitRequest++;
        }
        break;
    case 2:
        gover_Mode0();
        task = sp_CurThread;
        remaining = --*(s16 *)((u8 *)task + 0x5C);
        if (remaining == -1) {
            task->exitRequest++;
        } else if (remaining < 200 && (sp_PadPressed & 0x6008)) {
            *(s16 *)((u8 *)task + 0x5C) = 0;
        }
        break;
    case 3:
        *(s16 *)((u8 *)sp_CurThread + 0x48) = 1;
        sp_CurThread->mode = 0;
        sp_CurThread->exitRequest = 0;
        sp_CurThread->step = 0;
        sp_PauseFlag = 0;
        Thread_ExitWithResult((int)Startup_RouteTask);
        break;
#endif
    }
}

/* Save the current task substates and start the mode transition. */
void Task_SaveSubstatesAndTransition(s32 mode) {
    volatile STask *ctx = sp_CurThread;
    u16 previous_state = ctx->exitRequest;
    u16 previous_step = ctx->step;

    g_CardMenuState[0] = 0;
    g_CardMenuBusy = 0;
    g_CardMenuCmd = mode;
    g_CardMenuArg2 = 0;
    ctx->exitRequest = 3;
    ctx->step = 0;
    sp_SavedThreadMode = previous_state;
    sp_SavedThreadStep = previous_step;
}

#ifndef VERSION_JP
/* Set g_CardMenuCmd..56, switch context to state 3, and call Sound_Play(10,10) (probably play a sound). */
void Task_TriggerMode3WithSound(u16 a, u16 b, u16 c)
{
    g_CardMenuCmd = a; g_CardMenuArg1 = b; g_CardMenuArg2 = c;
    g_CardMenuState[0] = 0;
    sp_CurThread->exitRequest = 3; sp_CurThread->step = 0;
    Sound_Play(10, 10);
}
#endif

extern u8 g_AreaTransitionState, g_PlayerMenuReady, sp_DebugDisableMenu;
void Sound_KeyOffSfxVoices(s32 unused);

/* Handle pause menu input, submenu transitions and confirmation dialogs. */
void Pause_MenuUpdate(void) {
#ifdef VERSION_JP
    switch (sp_FadeLevel) {
    case 0:
        if (!g_TransitionActive && g_GameplayActive && g_PlayerControlMode == 1 && !g_InputLocked &&
            (g_PlayerMenuReady == 1 || (g_PlayerState == 1 && g_PlayerSubstate < 32))) {
            if (sp_PadPressed & 0x800) {
                sp_FadeLevel = 1;
                g_PauseMenuMode[0] = 0;
                Sound_PlayGetChannel(41);
            } else if (!sp_DebugDisableMenu && (sp_PadPressed & sp_BtnMenu)) {
                sp_FadeLevel = 1;
                g_PauseMenuMode[0] = 4;
                Sound_PlayGetChannel(41);
            }
        }
        break;
    case 1:
        if ((sp_PadPressed & 0x800) || (sp_PadPressed & sp_BtnJump)) {
            sp_FadeLevel = 0;
            g_PauseMenuMode[0] = 0;
        } else if (sp_PadPressed & sp_BtnCancel) {
            Sound_KeyOffSfxVoices(0);
            sp_SavedThreadMode = sp_CurThread->exitRequest;
            sp_SavedThreadStep = sp_CurThread->step;
            switch (g_PauseMenuMode[0]) {
            case 0:
                g_CardMenuCmd = 1;
                g_CardMenuArg2 = 4;
                g_CardMenuArg1 = 0;
                g_CardMenuState[0] = 0;
                sp_CurThread->exitRequest = 3;
                sp_CurThread->step = 0;
                Sound_Play(10, 10);
                break;
            case 1:
                g_CardMenuCmd = 2;
                g_CardMenuArg2 = 5;
                g_CardMenuArg1 = 0;
                g_CardMenuState[0] = 0;
                sp_CurThread->exitRequest = 3;
                sp_CurThread->step = 0;
                Sound_Play(10, 10);
                break;
            case 2:
                g_CardMenuArg2 = 6;
                *(u16 *)&g_CardMenuCmd = 0;
                g_CardMenuArg1 = 0;
                g_CardMenuState[0] = 0;
                sp_CurThread->exitRequest = 3;
                sp_CurThread->step = 0;
                Sound_Play(10, 10);
                break;
            case 3:
                g_CardMenuCmd = 3;
                g_CardMenuArg1 = 0;
                g_CardMenuArg2 = 7;
                g_CardMenuState[0] = 0;
                sp_CurThread->exitRequest = 3;
                sp_CurThread->step = 0;
                Sound_Play(10, 10);
                break;
            case 4:
                g_CardMenuCmd = 7;
                g_CardMenuArg2 = 4;
                g_CardMenuArg1 = 0;
                g_CardMenuState[0] = 0;
                sp_CurThread->exitRequest = 3;
                sp_CurThread->step = 0;
                Sound_Play(10, 10);
                break;
            }
        } else if (g_PauseMenuMode[0] < 4) {
            if ((sp_PadPressed & 0x1000) && g_PauseMenuMode[0] != 0) {
                g_PauseMenuMode[0]--;
                Sound_PlayGetChannel(8);
            }
            if ((sp_PadPressed & 0x4000) && g_PauseMenuMode[0] < 3) {
                g_PauseMenuMode[0]++;
                Sound_PlayGetChannel(8);
            }
        }
        break;
    case 2:
        break;
    }
#else
    s16 mask;
    STask *task;
    u16 mode, step;
    u16 *saved;
    volatile STask *ctx;
    u16 savedMode, savedStep;
    /* Keep the selection in a2 for the submenu dispatch and case 3 store. */
    register s32 choice asm("a2");
    s32 one;

    if (sp_PlayerMenuLock | sp_MainState) {
        return;
    }
    switch (sp_FadeLevel) {
    case 0:
        if (g_AreaTransitionState != 0 && g_AreaTransitionState != 16) {
            return;
        }
        if ((sp_PadPressed & 8) || g_RawPadBuf[0]) {
            sp_FadeLevel = 1;
            g_PauseMenuMode[0] = 0;
            sp_SubMenuState = 1;
            Sound_KeyOffSfxVoices(0);
            Sound_PlayGetChannel(41);
        } else if (!g_TransitionActive && g_GameplayActive && g_PlayerControlMode == 1 && !g_InputLocked &&
                   (g_PlayerMenuReady == 1 || (g_PlayerState == 1 && g_PlayerSubstate < 32))) {
            if (sp_PadPressed & 1) {
                sp_FadeLevel = 1;
                g_PauseMenuMode[0] = 0;
                sp_SubMenuState = 0;
                Sound_KeyOffSfxVoices(0);
                Sound_PlayGetChannel(41);
            } else if (!sp_DebugDisableMenu && (sp_PadPressed & sp_BtnMenu)) {
                sp_FadeLevel = 1;
                g_PauseMenuMode[0] = 4;
                sp_SubMenuState = 0;
                Sound_KeyOffSfxVoices(0);
                task = sp_CurThread;
                /* A halfword cursor and plain menu writes keep the mode and
                   step loads together and the second sound argument late. */
                saved = &task->exitRequest;
                mode = *saved++;
                step = *saved;
                *(u16 *)&g_CardMenuCmd = 7;
                *(u16 *)&g_CardMenuArg2 = 4;
                g_CardMenuArg1 = 0;
                g_CardMenuState[0] = 0;
                task->exitRequest = 3;
                task->step = 0;
                sp_SavedThreadMode = mode;
                sp_SavedThreadStep = step;
                Sound_Play(10, 10);
            }
        }
        break;
    case 1:
        switch (sp_SubMenuState) {
        case 0:
            mask = 0x2001;
            break;
        case 1:
            mask = 0x2000;
            break;
        }
        if (sp_SubMenuState < 2 && (sp_PadPressed & mask)) {
            sp_PadPressed = 0;
            sp_FadeLevel = 0;
            g_PauseMenuMode[0] = 0;
            return;
        }
        /* Reuse the switch constant for the case 0 menu ID. */
        one = 1;
        switch (sp_SubMenuState) {
        case 0:
            if (sp_PadPressed & 8) {
                sp_FadeLevel = 1;
                g_PauseMenuMode[0] = 0;
                sp_SubMenuState = 1;
                Sound_PlayGetChannel(41);
            } else if (sp_PadPressed & 0x4000) {
                sp_SavedThreadMode = sp_CurThread->exitRequest;
                sp_SavedThreadStep = sp_CurThread->step;
                choice = g_PauseMenuMode[0];
                /* Plain writes to the menu ID in cases 0 and 2 let GCC
                   share the transition code across all four cases. */
                switch (choice) {
                case 0:
                    g_CardMenuArg2 = 4;
                    *(u16 *)&g_CardMenuCmd = one;
                    g_CardMenuArg1 = 0;
                    g_CardMenuState[0] = 0;
                    sp_CurThread->exitRequest = 3;
                    sp_CurThread->step = 0;
                    Sound_Play(10, 10);
                    break;
                case 1:
                    g_CardMenuCmd = 2;
                    g_CardMenuArg2 = 5;
                    g_CardMenuArg1 = 0;
                    g_CardMenuState[0] = 0;
                    sp_CurThread->exitRequest = 3;
                    sp_CurThread->step = 0;
                    Sound_Play(10, 10);
                    break;
                case 2:
                    g_CardMenuArg2 = 6;
                    *(u16 *)&g_CardMenuCmd = 0;
                    g_CardMenuArg1 = 0;
                    g_CardMenuState[0] = 0;
                    sp_CurThread->exitRequest = 3;
                    sp_CurThread->step = 0;
                    Sound_Play(10, 10);
                    break;
                case 3:
                    g_CardMenuArg2 = 7;
                    g_CardMenuCmd = choice;
                    g_CardMenuArg1 = 0;
                    g_CardMenuState[0] = 0;
                    sp_CurThread->exitRequest = 3;
                    sp_CurThread->step = 0;
                    Sound_Play(10, 10);
                    break;
                }
            } else if ((sp_PadPressed & 0x10) && g_PauseMenuMode[0] > 0) {
                g_PauseMenuMode[0]--;
                Sound_PlayGetChannel(8);
            } else if ((sp_PadPressed & 0x40) && g_PauseMenuMode[0] < 3) {
                g_PauseMenuMode[0]++;
                Sound_PlayGetChannel(8);
            }
            break;
        case 1:
            if (sp_PadPressed & 0x4008) {
                switch (g_PauseMenuMode[0]) {
                case 0:
                    sp_PadPressed = 0;
                    sp_FadeLevel = 0;
                    g_PauseMenuMode[0] = 0;
                    break;
                case 1:
                    Sound_Play(10, 10);
                    sp_SubMenuState = 2;
                    g_PauseMenuMode[0] = 1;
                    break;
                case 2:
                    Sound_Play(10, 10);
                    sp_SubMenuState = 3;
                    g_PauseMenuMode[0] = 1;
                    break;
                }
            } else if ((sp_PadPressed & 0x10) && g_PauseMenuMode[0] > 0) {
                g_PauseMenuMode[0]--;
                Sound_PlayGetChannel(8);
            } else if ((sp_PadPressed & 0x40) && g_PauseMenuMode[0] < 2) {
                g_PauseMenuMode[0]++;
                Sound_PlayGetChannel(8);
            }
            break;
        case 2:
        case 3:
            if (sp_PadPressed & 0x4008) {
                if (g_PauseMenuMode[0] == 0) {
                    if (sp_SubMenuState == 2) {
                        SetDispMask(0);
                        Sound_StopAll();
                        *(s16 *)((u8 *)sp_CurThread + 0x48) = 1;
                        sp_CurThread->mode = 3;
                        sp_CurThread->exitRequest = 3;
                    } else {
                        Sound_Play(10, 10);
                        /* Keep both task reads ahead of the menu writes. */
                        ctx = sp_CurThread;
                        savedMode = ctx->exitRequest;
                        savedStep = ctx->step;
                        g_CardMenuCmd = 5;
                        g_CardMenuState[0] = 0;
                        g_CardMenuBusy = 0;
                        g_CardMenuArg2 = 0;
                        ctx->exitRequest = 3;
                        ctx->step = 0;
                        sp_SavedThreadMode = savedMode;
                        sp_SavedThreadStep = savedStep;
                    }
                    return;
                }
                if (g_PauseMenuMode[0] == 1) {
                    goto cancel;
                }
            }
            if (sp_PadPressed & 0x2000) {
            cancel:
                if (sp_SubMenuState == 2) {
                    g_PauseMenuMode[0] = 1;
                } else {
                    g_PauseMenuMode[0] = 2;
                }
                sp_SubMenuState = 1;
            } else if ((sp_PadPressed & 0x20) && g_PauseMenuMode[0] == 0) {
                g_PauseMenuMode[0]++;
                Sound_PlayGetChannel(8);
            } else if ((sp_PadPressed & 0x80) && g_PauseMenuMode[0] == 1) {
                g_PauseMenuMode[0]--;
                Sound_PlayGetChannel(8);
            }
            break;
        }
        break;
    case 2:
        break;
    }
#endif
}

#ifndef VERSION_JP
extern u8 *g_StageSoundTables[];
extern u8 g_AreaSoundIdsA[], g_AreaSoundIdsB[], g_AreaSoundIdsC[];

typedef struct {
    u16 stage, area;
} StageArea;

/* Queue the stage audio when it changes and the extra area entry on selected stages. */
s32 Audio_SelectStageMusic(s32 force) {
    StageArea *location = (StageArea *)&g_Stage;
    s32 stage = location->stage + g_StageOffset;
    u8 *table = g_StageSoundTables[stage];
    u8 entry;
    s32 result = -1;

    table += g_Area;
    entry = *table;
    if (entry == 9 && (g_EvilPigsDefeated & 2)) {
        entry = 10;
    }
    if (entry == 11 && (g_EvilPigsDefeated & 4)) {
        entry = 12;
    }
    if (sp_LoadedAreaEntry != entry || force) {
        Loader_QueueSound(entry);
        result = entry;
        Sound_StopAll();
        sp_LoadedAreaEntry = entry;
    }
    if (stage == 1 || stage == 7) {
        Sound_KeyOffAll();
        Loader_QueueSound(g_AreaSoundIdsA[location->area]);
    } else if (stage == 10 && location->area != 3 && location->area != 7) {
        Sound_KeyOffAll();
        Loader_QueueSound(g_AreaSoundIdsB[location->area]);
    } else if (stage == 12) {
        Sound_KeyOffAll();
        Loader_QueueSound(g_AreaSoundIdsC[location->area]);
    }
    return result;
}
#endif

extern void (*g_EnemyHandlers[])(u8 *);
extern void (*g_EffectHandlers[])(u8 *);
extern void (*g_PropHandlers[])(u8 *);
extern void (*g_ItemObjHandlers[])(u8 *);

/* Dispatch active actors by pool class and object type. */
void ActorPool_Dispatch(void) {
    u8 *obj = g_ActorPool[0];
    u8 *type = obj + 2;

    for (sp_LoopIdx = 0; sp_LoopIdx < 200; sp_LoopIdx++) {
        if (obj[0]) {
            switch (type[0x1A] & 0x7F) {
            case ACTOR_CLASS_ENEMY:
                g_EnemyHandlers[*type](obj);
                break;
            case ACTOR_CLASS_EFFECT:
                g_EffectHandlers[*type](obj);
                break;
            case ACTOR_CLASS_PROP:
                g_PropHandlers[*type](obj);
                break;
            case ACTOR_CLASS_ITEM:
                g_ItemObjHandlers[*type](obj);
                break;
            }
        }
        type += 0xD4;
        obj += 0xD4;
    }
}

