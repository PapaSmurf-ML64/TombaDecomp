#include "common.h"
#include "script.h"

extern unsigned short g_Pad1PrevRaw;
extern short g_Pad1StateFlag, g_Pad1PollFlag;

extern unsigned char sp_DebugFlagC4, sp_DebugFlagC5, sp_LoadBusy, sp_CamFollowMode, sp_LoadedOverlayId, sp_LoadedAreaEntry;
extern short sp_FrameTimerAux;
extern volatile s16 sp_VSyncTick;

/* Thread slots are STask (include/globals.h): +0 state, +4 thread id, +8 sp, +C entry, +10 gp (probably). */
extern void ChangeTh(int);


#define THREAD_SLOTS ((STask *)0x801FD800) /* fixed thread-slot table, no symbol in the original */
extern int CloseTh(int);
extern int OpenTh(void *, int, int);
extern int GetGp(void);
extern void Thread_SaveEntryAfterDrawSync(int *, int);

extern void **sp_ObjList2;
extern short sp_ObjList2Count;
extern void *g_ObjList4Buf[], *g_ObjList5Buf[];
extern void **sp_ObjList4, **sp_ObjList5, **sp_ObjList5Saved;
extern void **sp_PoolECFree, **sp_Pool6CFree, **sp_PoolD4bFree, **sp_ObjPool10Free, **sp_Pool214Free, **sp_ObjList1;
extern void **sp_ObjList3, **sp_ObjList6, **sp_ObjList7;
extern short sp_PoolECAvail, sp_ActorPoolAvail, sp_PoolD4bAvail, sp_Pool214Avail, sp_ObjPool10Avail, sp_ObjList6Count, sp_ObjList7Count, sp_ObjList1Count, sp_ObjList3Count;
extern void **sp_ObjList3Saved;
extern short sp_ObjList3SavedCount;
extern void ImageSlots_Init(void);
extern void Player_Clear(void), PoolEC_Init(void), ActorPool_Init(void), ObjList2_Reset(void), Pool8C_Init(void), PoolStack470_Init(void), PoolD4b_Init(void), PoolStack4F0_Init(void), ModelList_Clear(void), ObjPool10_ResetWithLists(void), Block38B8_Clear(void), ObjPool10_Init(void), HudState_Clear(void);
extern u8 g_ObjPool10[][0x3C];
extern void *g_ObjPool10FreeStack[];
extern short sp_ObjList4Count, sp_ObjList5SavedCount, sp_ObjList5Count;

#ifdef VERSION_EU
extern u16 sp_CardSlotIdx;
#endif

/* Set startup defaults in scratchpad and game-state globals. */
void Game_SetStartupDefaults(void)
{
#ifndef VERSION_JP
    g_RawPad1Buttons = 0xFFFF;
    g_Pad1PrevRaw = 0xFFFF;
    sp_LoadedAreaEntry = 0xFF;
    sp_LoadedOverlayId = 0xFF;
#endif
#ifdef VERSION_EU
    g_ScreenOffsetX = 4;
#endif
    sp_FrameTime = 0;
    sp_FrameTimerAux = 0;
    sp_DebugPaused = 0;
    sp_VSyncTick = 0;
    sp_FrameCount = 0;
    sp_MainState = 0;
    sp_PauseFlag = 0;
    sp_ResetFlag = 0;
    sp_LoadReady = 0;
    sp_LoadBusy = 0;
    sp_MoviePlayFlag = 0;
    sp_FadeLevel = 0;
    sp_DebugFlagC4 = 0;
    sp_DebugFlagC5 = 0;
    sp_CamFollowMode = 0;
#ifndef VERSION_JP
    g_Pad2RawButtons = 0;
    g_Pad2HeldPrev = 0;
    g_Pad1StateFlag = 0;
    g_Pad1PollFlag = 0;
#ifdef VERSION_EU
    g_ScreenOffsetY = 12;
    sp_CardSlotIdx &= 1;
#else
    g_ScreenOffsetX = 0;
    g_ScreenOffsetY = 8;
#endif
#endif
}

extern short sp_CamDistZ, sp_CamRotX, sp_CamRotY, sp_CamPosZ;
void SetGeomOffset(s32, s32);
void Gfx_InitEnvs(u8, u8, u8);

/* Initialize projection, camera and lighting, then clear VRAM and both ordering tables. */
void Gfx_Init(void) {
    GteMatrix *m = (GteMatrix *)&sp_BaseCamMatrix;
    TileRect rect;

#ifdef VERSION_EU
    SetGeomOffset(160, 128);
#else
    SetGeomOffset(160, 112);
#endif
    SetGeomScreen(544);
    m->m[0][0] = 0x1000;
    m->m[0][1] = 0;
    m->m[0][2] = 0;
    m->m[1][0] = 0;
    m->m[1][1] = 0x1000;
    m->m[1][2] = 0;
    m->m[2][0] = 0;
    m->m[2][1] = 0;
    m->m[2][2] = 0x1000;
    m->t[0] = m->t[1] = m->t[2] = 0;
    Gte_CopyBaseCameraMatrix(&sp_ViewCam.mat);
    sp_CamRotX = 0;
    sp_CamRotY = 0;
    sp_CamDistZ = -544;
    sp_CamPosX = 0;
    sp_CamPosY = 0;
    sp_CamPosZ = 0;
    Gte_InitObjLighting((u8 *)&sp_GoverLight);
    Gfx_InitEnvs(96, 151, 255);

    rect.x = 0;
    rect.y = 0;
    rect.w = 1024;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    ClearOTagR(g_FrameBuffers[0].ot, 0x328);
    ClearOTagR(g_FrameBuffers[1].ot, 0x328);
    sp_CurBufIdx = 0;
    sp_CurFrameBuffer = (u8 *)g_FrameBuffers;
}

extern u8 g_DrawEnv0[];
extern u8 g_DrawEnv0Dtd, g_DrawEnv0Dfe, g_DrawEnv0Isbg;
extern u8 g_DrawEnv1Dtd, g_DrawEnv1Dfe, g_DrawEnv1Isbg;
void *SetDefDrawEnv(void *env, s32 x, s32 y, s32 w, s32 h);

/* Configure alternating 320 by 224 (256 in PAL) draw and display regions. */
void Gfx_InitEnvs(u8 r, u8 g, u8 b) {
    u8 *draw = g_DrawEnv0;
    u8 *disp;

#ifdef VERSION_EU
    SetDefDrawEnv(draw, 384, 256, 320, 256);
    disp = draw - 0x14;
    SetDefDispEnv(disp, 704, 256, 320, 256);
    SetDefDrawEnv(draw + 0xD10, 704, 256, 320, 256);
    SetDefDispEnv(draw + 0xCFC, 384, 256, 320, 256);
    g_DispEnv0ScreenW = 256;
    g_DispEnv0ScreenH = 256;
    g_DispEnv1ScreenW = 256;
    g_DispEnv1ScreenH = 256;
#elif defined(VERSION_JP)
    SetDefDrawEnv(draw, 384, 256, 320, 224);
    disp = draw - 0x14;
    SetDefDispEnv(disp, 704, 256, 320, 224);
    SetDefDrawEnv(draw + 0xD10, 704, 256, 320, 224);
    SetDefDispEnv(draw + 0xCFC, 384, 256, 320, 224);
    g_DispEnv0ScreenX = 0;
    g_DispEnv0ScreenY = 8;
    g_DispEnv0ScreenW = 256;
    g_DispEnv0ScreenH = 224;
    g_DispEnv1ScreenX = 0;
    g_DispEnv1ScreenY = 8;
    g_DispEnv1ScreenW = 256;
    g_DispEnv1ScreenH = 224;
#else
    SetDefDrawEnv(draw, 384, 256, 320, 224);
    disp = draw - 0x14;
    SetDefDispEnv(disp, 704, 256, 320, 224);
    SetDefDrawEnv(draw + 0xD10, 704, 256, 320, 224);
    SetDefDispEnv(draw + 0xCFC, 384, 256, 320, 224);
    {
        /* Finish the width stores before fetching the display offsets. */
        register s16 width __asm__("$3") = 256;
        g_DispEnv0ScreenW = width;
        g_DispEnv1ScreenW = width;
    }
    g_DispEnv0ScreenH = 224;
    g_DispEnv1ScreenH = 224;
#endif
    g_DrawEnv0Isbg = g_DrawEnv1Isbg = 1;
    g_DrawEnv0Dtd = g_DrawEnv1Dtd = 1;
    g_DrawEnv0Dfe = g_DrawEnv1Dfe = 0;
    g_BgColorR0 = r;
    g_BgColorG0 = g;
    g_BgColorB0 = b;
    g_BgColorR1 = r;
    g_BgColorG1 = g;
    g_BgColorB1 = b;
#ifndef VERSION_JP
    g_DispEnv0ScreenX = g_ScreenOffsetX;
    g_DispEnv0ScreenY = g_ScreenOffsetY;
    g_DispEnv1ScreenX = g_ScreenOffsetX;
    g_DispEnv1ScreenY = g_ScreenOffsetY;
#endif
    PutDispEnv(disp);
    PutDrawEnv(draw);
}

/* Configure both buffers to use the same 640 by 480 (512 in PAL) region. */
#ifdef VERSION_EU
void Gfx_InitHiResRegion(u8 r, u8 g, u8 b, u8 y) {
#else
void Gfx_InitHiResRegion(u8 r, u8 g, u8 b) {
#endif
    u8 *draw = g_DrawEnv0;
    u8 *disp;

#ifdef VERSION_EU
    SetDefDrawEnv(draw, 384, 0, 640, 512);
    disp = draw - 0x14;
    SetDefDispEnv(disp, 384, 0, 640, 512);
    SetDefDrawEnv(draw + 0xD10, 384, 0, 640, 512);
    SetDefDispEnv(draw + 0xCFC, 384, 0, 640, 512);
    g_DispEnv0ScreenX = 0;
    g_DispEnv0ScreenY = y;
    g_DispEnv0ScreenW = 256;
    g_DispEnv0ScreenH = 256;
    g_DispEnv1ScreenX = 0;
    g_DispEnv1ScreenY = y;
    g_DispEnv1ScreenW = 256;
    g_DispEnv1ScreenH = 256;
#else
    SetDefDrawEnv(draw, 384, 0, 640, 480);
    disp = draw - 0x14;
    SetDefDispEnv(disp, 384, 0, 640, 480);
    SetDefDrawEnv(draw + 0xD10, 384, 0, 640, 480);
    SetDefDispEnv(draw + 0xCFC, 384, 0, 640, 480);
    g_DispEnv0ScreenX = 0;
    g_DispEnv0ScreenY = 0;
    g_DispEnv0ScreenW = 256;
    g_DispEnv0ScreenH = 240;
    g_DispEnv1ScreenX = 0;
    g_DispEnv1ScreenY = 0;
    g_DispEnv1ScreenW = 256;
    g_DispEnv1ScreenH = 240;
#endif
    g_DrawEnv0Isbg = g_DrawEnv1Isbg = 1;
    g_DrawEnv0Dtd = g_DrawEnv1Dtd = 1;
    g_DrawEnv0Dfe = g_DrawEnv1Dfe = 1;
    g_BgColorR0 = r;
    g_BgColorG0 = g;
    g_BgColorB0 = b;
    g_BgColorR1 = r;
    g_BgColorG1 = g;
    g_BgColorB1 = b;
    PutDispEnv(disp);
    PutDrawEnv(draw);
}

/* Skip consecutive ordering-table links to the preceding word. */
void Gfx_CompactOTLinks(void *ot) {
    s32 count = 0x327;
    u32 *cursor = (u32 *)((u32)ot & 0xFFFFFF);
    u32 *start;
    /* Keep the loaded link in a1 and its expected address in v1 in both scans. */
    register u32 *link asm("a1");
    register u32 *prev asm("v1");

    for (;;) {
next:
        /* The single pass keeps GCC from merging the two cursor updates. */
        do {
            link = (u32 *)*cursor;
            prev = cursor - 1;
            if (link != prev) {
                if (!count--) {
                    return;
                }
                cursor = prev;
                goto next;
            }
        } while (0);
        start = cursor;
        if (!count--) {
            return;
        }
        cursor--;
        for (;;) {
            register u32 *inner asm("a1");

            inner = (u32 *)*cursor;
            prev = cursor - 1;
            if (inner == prev) {
                if (!count--) {
                    return;
                }
                cursor = inner;
                continue;
            }
            break;
        }
        *start = (u32)cursor;
        if (!count--) {
            return;
        }
        cursor--;
    }
}

/* Initialise the 3 thread slots: clear state, assign 2KB stacks from 0x801FE400, and set the BIOS TCB SR (0x40000404) for each. */
void Thread_InitSlots(void)
{
    char *tcb = *(char **)0x110;
    STask *slot = THREAD_SLOTS;
    int i;
    for (i = 0; i < 3; i++) {
        tcb += 0xC0;
        slot->state = 0;
        slot->stack = 0x801FE400 + i * 0x800;
        *(int *)(tcb + 0x94) = 0x40000404;
        slot++;
    }
}

/* Run the thread slots: start (OpenTh) slots in state 3, then switch to every slot in state 2/3 (state becomes 4 = running). */
void Thread_Schedule(void)
{
    for (sp_CurThread = (STask *)THREAD_SLOTS; (u32)sp_CurThread < (u32)&THREAD_SLOTS[3]; sp_CurThread++) {
        switch ((u16)sp_CurThread->state) {
        case 3:
            EnterCriticalSection();
            sp_CurThread->thread = OpenTh((void *)sp_CurThread->result, sp_CurThread->stack, sp_CurThread->gp);
            ExitCriticalSection();
        case 2:
            sp_CurThread->state = 4;
            ChangeTh(sp_CurThread->thread);
            break;
        }
    }
}

/* Save the entry point and GP for the thread slot, then open the thread. */
void Thread_SetEntryAndOpen(int idx, void (*entry)(void))
{
    Thread_SaveEntryAfterDrawSync(&THREAD_SLOTS[idx].result, (s32)entry);
    Thread_Open(idx, (void *)THREAD_SLOTS[idx].result);
}

/* Open a BIOS thread for slot idx running func, with the slot stack (unk8) and gp (unk10); marks slot as state 2. */
void Thread_Open(int idx, void *func)
{
    THREAD_SLOTS[idx].state = 2;
    EnterCriticalSection();
    THREAD_SLOTS[idx].thread = OpenTh(func, THREAD_SLOTS[idx].stack, THREAD_SLOTS[idx].gp);
    ExitCriticalSection();
}

/* Store the current thread slot’s argument, set state 1 and switch to the main thread. */
void Thread_Yield(short arg0)
{
    STask *p = sp_CurThread;
    p->sleep = arg0;
    p->state = 1;
    ChangeTh(0xFF000000);
}

/* Kill the current thread: mark slot free, CloseTh it and switch back to the main thread (0xFF000000). */
void Thread_ExitSelf(void)
{
    sp_CurThread->state = 0;
    EnterCriticalSection();
    CloseTh(sp_CurThread->thread);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

/* Close the selected thread and clear its slot if active. */
void Thread_Close(int idx)
{
    STask *slot = &THREAD_SLOTS[idx];

    if (slot->state != 0) {
        slot->state = 0;
        EnterCriticalSection();
        CloseTh(THREAD_SLOTS[idx].thread);
        ExitCriticalSection();
    }
}

/* Like Thread_ExitSelf but stores a result value in slot+0xC and marks state 3 before closing. */
void Thread_ExitWithResult(int arg)
{
    sp_CurThread->state = 3;
    sp_CurThread->result = arg;
    EnterCriticalSection();
    CloseTh(sp_CurThread->thread);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

/* Set flag 0x10 (probably "paused") on thread slot idx. */
void Thread_Pause(int idx) { THREAD_SLOTS[idx].state |= 0x10; }

/* Clear flag 0x10 on thread slot idx. */
void Thread_Resume(int idx) { THREAD_SLOTS[idx].state &= ~0x10; }

#ifdef VERSION_JP
extern u16 sp_Pad2Pressed;
extern volatile u32 g_JpPad1RawHeld;
extern volatile u16 g_JpPad2RawHeld;
extern volatile u16 g_JpPad1RawPrev;
extern volatile u16 g_JpPad2RawPrev;
extern u16 g_JpPad2RawPressed;
u32 PadRead(s32);
#endif

/* Advance both scratchpad tick counters (and poll PadRead in JP). */
void Timer_Tick(void) {
#ifdef VERSION_JP
    volatile u16 *pad = (volatile u16 *)&g_JpPad1RawHeld;
    u16 old1, cur1, old2, cur2, tick;

    g_JpPad1RawPrev = *pad;
    g_JpPad2RawPrev = g_JpPad2RawHeld;
    *(volatile u32 *)pad = PadRead(1);
    old1 = g_JpPad1RawPrev;
    cur1 = *pad;
    old2 = g_JpPad2RawPrev;
    cur2 = g_JpPad2RawHeld;
    tick = sp_VSyncTick + 1;
    sp_VSyncCount = sp_VSyncCount + 1;
    (void)sp_VSyncCount;
    sp_Pad2Pressed = cur1 & ~old1;
    g_JpPad2RawPressed = cur2 & ~old2;
    sp_VSyncTick = tick;
#else
    u16 tick;

    sp_VSyncCount = sp_VSyncCount + 1;
    tick = sp_VSyncTick;
    /* Keep the original discarded scratchpad read. */
    (void)sp_VSyncCount;
    sp_VSyncTick = tick + 1;
#endif
}

/* Tick sleeping threads: state 1 slots count down unk2 and become state 2 (runnable) at 0. */
void Thread_TickSleepers(void)
{
    STask *s;
    for (s = THREAD_SLOTS; s < THREAD_SLOTS + 3; s++) {
        if (s->state == 1 && --s->sleep == 0)
            s->state = 2;
    }
}

/* Save the thread entry point and current GP after DrawSync. */
void Thread_SaveEntryAfterDrawSync(int *slot, int entry)
{
    DrawSync(0);
    slot[0] = entry;
    slot[1] = GetGp();
}

#ifdef VERSION_JP
s32 OpenTIM(void *data);
s32 ReadTIM(TimImage *image);

/* Load both pixel and CLUT data from a TIM image into VRAM. */
void Gfx_LoadTimJp(void *data)
{
    TimImage image;

    OpenTIM(data);
    ReadTIM(&image);
    DrawSync(0);
    LoadImage(image.pixelRect, image.pixelData);
    if (image.mode & 8) {
        LoadImage(image.clutRect, image.clutData);
    }
    DrawSync(0);
}

/* Load only CLUT data from a TIM image into VRAM. */
void Gfx_LoadTimClutJp(void *data)
{
    TimImage image;

    OpenTIM(data);
    ReadTIM(&image);
    DrawSync(0);
    if (image.mode & 8) {
        LoadImage(image.clutRect, image.clutData);
    }
    DrawSync(0);
}
#endif

/* LoadImage wrapper taking the RECT as four shorts. */
void Gfx_LoadImageXYWH(void *p, short x, short y, short w, short h)
{
    TileRect r;
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, p);
}

s32 OpenTIM(void *data);
s32 ReadTIM(TimImage *image);

/* Load a TIM's palette and pixels at the requested VRAM coordinates. */
void Gfx_LoadTim(data, pixelX, pixelY, clutX, clutY)
    void *data;
    s16 pixelX, pixelY;
    s32 clutX, clutY;
{
    TimImage image;
    s16 paletteX = clutX;
    u16 paletteY = clutY;
    TimImage *tim = &image;

    if (OpenTIM(data) == 0 && ReadTIM(tim) != 0) {
        image.pixelRect->x = pixelX;
        image.pixelRect->y = pixelY;
        image.clutRect->x = paletteX;
        image.clutRect->y = paletteY;
        if ((image.mode & 8) != 0 && (s16)clutX >= 0) {
            LoadImage(image.clutRect, image.clutData);
        }
        if (pixelX >= 0) {
            LoadImage(tim->pixelRect, tim->pixelData);
        }
    }
}

/* Reset all object pools / work areas. */
void Pool_ResetAll(void)
{
    Player_Clear();
    PoolEC_Init();
    ActorPool_Init();
    ObjList2_Reset();
    Pool8C_Init();
    PoolStack470_Init();
    PoolD4b_Init();
    PoolStack4F0_Init();
    ModelList_Clear();
    ObjPool10_ResetWithLists();
    Block38B8_Clear();
    ObjPool10_Init();
    HudState_Clear();
    CardMenu_Clear();
}

extern u8 g_ObjList1Buf[], g_ObjList7Buf[];
extern void *g_ObjList6Buf[];
extern void **sp_ObjList1Saved, **sp_ObjList7Saved, **sp_ObjList6Saved;
extern s16 sp_ObjList1SavedCount, sp_ObjList7SavedCount, sp_ObjList6SavedCount;

/* Initialize the pools and clear the counters for both display buffers. */
void Pool_InitHeads(void)
{
    void **pool = g_ObjList6Buf;

    sp_ObjList1 = (void **)g_ObjList1Buf;
    sp_ObjList1Saved = (void **)g_ObjList1Buf;
    sp_ObjList2 = (void **)g_ActorPool;
    sp_VisList = (void **)g_ActorPool;
    sp_ObjList3 = g_ObjList3Buf;
    sp_ObjList3Saved = g_ObjList3Buf;
    sp_ObjList4 = g_ObjList4Buf;
    sp_ObjList4Saved = g_ObjList4Buf;
    sp_ObjList7 = (void **)g_ObjList7Buf;
    sp_ObjList7Saved = (void **)g_ObjList7Buf;
    sp_ObjList5 = g_ObjList5Buf;
    sp_ObjList5Saved = g_ObjList5Buf;
    sp_ObjList1SavedCount = 0;
    sp_ObjList1Count = 0;
    sp_VisListCount = 0;
    sp_ObjList2Count = 0;
    sp_ObjList3SavedCount = 0;
    sp_ObjList3Count = 0;
    sp_ObjList4SavedCount = 0;
    sp_ObjList4Count = 0;
    sp_ObjList7SavedCount = 0;
    sp_ObjList7Count = 0;
    sp_ObjList5SavedCount = 0;
    sp_ObjList5Count = 0;
    sp_ObjList6 = pool;
    sp_ObjList6Saved = pool;
    sp_ObjList6SavedCount = 0;
    sp_ObjList6Count = 0;
}

#ifndef VERSION_JP
extern int sp_RandSeed;
extern unsigned char sp_PlayerMenuLock;
/* Reset camera/scratchpad state (camera offsets, RNG seed 0x45, misc flags). */
void Camera_Reset(void)
{
    Gte_CopyBaseCameraMatrix(&sp_ViewCam.mat);
    sp_CamDistZ = -0x220;
    sp_CamPosX = 0xA0;
#ifdef VERSION_EU
    sp_CamPosY = -0x80;
#else
    sp_CamPosY = -0x78;
#endif
    sp_RandSeed = 0x45;
    sp_CamRotX = 0;
    sp_CamRotY = 0;
    sp_CamPosZ = 0;
    sp_PlayerMenuLock = 0;
    sp_FadeTarget = 0;
    sp_ScreenFlashFlag = 0;
    sp_LoadedOverlayId = 0xFF;
    sp_LoadedAreaEntry = 0xFF;
    g_StageOffset = 0;
}
#else
extern int sp_RandSeed;
#endif

extern u8 sp_DebugGiveItems, sp_DebugSkipStartItems;
extern u8 g_StartupEventState, g_Inv100YearOldBell, g_InvFunkyParasol, g_InvWoodBoomerang, g_InvStoneBoomerang, g_InvIronBoomerang;
extern u8 g_InvBlackjack, g_InvNormalPants, g_InvGrapple, g_InvGrapplejack;

/* Initialize the camera, stage defaults and starting item list. */
void Game_InitStateDefaults(void) {
    u16 *stage = &g_Stage;
#ifdef VERSION_JP
    /* Keep value in v0 and state in v1 so the camera stores and defaults schedule identically to JP. */
    register s32 value __asm__("v0");
    register u32 state __asm__("v1");
    u32 skipList;
    s32 enabled;

    memset(stage, 0, 0x988);
    memset(g_PlayerTempFlags, 0, 0x2C);
    Gte_CopyBaseCameraMatrix(&sp_ViewCam.mat);
    state = (u16)g_ControlScheme;
    value = -544;
    sp_ViewCam.h[5] = value;
    value = 160;
    sp_ViewCam.h[7] = value;
    value = -120;
    sp_ViewCam.h[9] = value;
    value = 3;
    sp_ViewCam.h[1] = 0;
    sp_ViewCam.h[3] = 0;
    sp_ViewCam.h[11] = 0;
    *stage = 0;
    do {
        skipList = sp_DebugSkipStartItems;
        enabled = 1;
    } while (0);
    g_PlayerLives = value;
    g_LastSaveSlot = 0xFF;
    g_SaveHeaderMarker = 9;
    g_MaxHealth = 4;
    g_HudHealth = 4;
    g_MotocrossTime1st = 0x5DA;
    g_MotocrossTime2nd = 0x639;
    g_Area = 0;
    g_PauseMenuMode[0] = 0;
    g_SavePlayFlag = enabled;
    g_LeafButterflyDelivered = enabled;
    g_EventFlags[0] = enabled;
    g_MotocrossTime3rd = 0x691;
    g_FlagInitState = state;

    if (!skipList) {
        if (sp_DebugGiveItems) {
            g_MenuItemList[0] = 27;
            g_MenuItemList[1] = 33;
            g_MenuItemList[2] = 34;
            g_MenuItemList[3] = 21;
            g_MenuItemList[4] = 22;
            g_MenuItemList[5] = 23;
            g_MenuItemList[6] = 32;
            g_MenuItemList[7] = 29;
            g_MenuItemList[8] = 24;
            g_MenuItemList[9] = 28;
            g_MenuItemList[10] = 5;
            g_MenuItemList[11] = 6;
            g_MenuItemList[12] = 36;
            g_MenuItemList[13] = 20;
            g_InventoryTotal = 14;
            g_InvBlackjack = enabled;
            g_InvGrapple = enabled;
            g_InvGrapplejack = enabled;
            g_InvWoodBoomerang = enabled;
            g_InvStoneBoomerang = enabled;
            g_InvIronBoomerang = enabled;
            g_InvDashingPants = enabled;
            g_InvNormalPants = enabled;
            g_InvJumpingPants = enabled;
            g_InvFlashPants = enabled;
            g_Inv100YearOldBell = enabled;
            g_Inv100YearOldKey = enabled;
            g_Inv1000YearOldKey = enabled;
            g_InvFunkyParasol = enabled;
            g_InventoryDirtyFlags = 0x8000;
        } else {
            g_MenuItemList[0] = 27;
            g_MenuItemList[1] = 32;
            g_InventoryTotal = 2;
            g_InvBlackjack = enabled;
            g_InvNormalPants = enabled;
            g_InventoryDirtyFlags = 0x8000;
        }
    }
    sp_FadeTarget = 0;
    sp_RandSeed = 0x45;
#else
    /* Reuse the seed and sentinel registers for the two defaults loaded next.
       The separate blocks keep the scratchpad reads after the camera stores. */
    register s32 value __asm__("v0");
    register u32 state __asm__("v1");
    u32 skipList;
    s32 enabled;

    memset(stage, 0, 0x988);
    memset(g_PlayerTempFlags, 0, 0x2C);
    Gte_CopyBaseCameraMatrix(&sp_ViewCam.mat);
    sp_ViewCam.h[5] = -544;
    sp_ViewCam.h[7] = 160;
#ifdef VERSION_EU
    sp_ViewCam.h[9] = -128;
#else
    sp_ViewCam.h[9] = -120;
#endif

    do {
        value = 0x45;
        state = 0xFF;
        sp_RandSeed = value;
        value = 3;
        sp_ViewCam.h[1] = 0;
        sp_ViewCam.h[3] = 0;
        sp_ViewCam.h[11] = 0;
        sp_LoadedOverlayId = state;
        sp_LoadedAreaEntry = state;
        g_AdventurePoints = 0;
        *stage = 0;
        g_LastSaveSlot = state;
        g_StartupEventState = state;
    } while (0);
    do {
        state = (u16)g_ControlScheme;
        skipList = sp_DebugSkipStartItems;
        enabled = 1;
    } while (0);

    g_PlayerLives = value;
    g_SaveHeaderMarker = 9;
    g_MaxHealth = 4;
    g_HudHealth = 4;
    sp_PlayerMenuLock = 0;
    sp_FadeTarget = 0;
    sp_ScreenFlashFlag = 0;
    g_StageOffset = 0;
    g_Area = 0;
    g_PauseMenuMode[0] = 0;
    g_SavePlayFlag = enabled;
    g_LeafButterflyDelivered = enabled;
    g_EventFlags[0] = enabled;
    g_MotocrossTime1st = 0x5DA;
    g_MotocrossTime2nd = 0x639;
    g_MotocrossTime3rd = 0x691;
    g_FlagInitState = state;

    if (!skipList) {
        if (sp_DebugGiveItems) {
            g_MenuItemList[0] = 27;
            g_MenuItemList[1] = 33;
            g_MenuItemList[2] = 34;
            g_MenuItemList[3] = 21;
            g_MenuItemList[4] = 22;
            g_MenuItemList[5] = 23;
            g_MenuItemList[6] = 32;
            g_MenuItemList[7] = 29;
            g_MenuItemList[8] = 24;
            g_MenuItemList[9] = 28;
            g_MenuItemList[10] = 5;
            g_MenuItemList[11] = 6;
            g_MenuItemList[12] = 36;
            g_MenuItemList[13] = 20;
            g_InventoryTotal = 14;
            g_InvBlackjack = enabled;
            g_InvGrapple = enabled;
            g_InvGrapplejack = enabled;
            g_InvWoodBoomerang = enabled;
            g_InvStoneBoomerang = enabled;
            g_InvIronBoomerang = enabled;
            g_InvDashingPants = enabled;
            g_InvNormalPants = enabled;
            g_InvJumpingPants = enabled;
            g_InvFlashPants = enabled;
            g_Inv100YearOldBell = enabled;
            g_Inv100YearOldKey = enabled;
            g_Inv1000YearOldKey = enabled;
            g_InvFunkyParasol = enabled;
            g_InventoryDirtyFlags = 0x8000;
        } else {
            g_MenuItemList[0] = 27;
            g_MenuItemList[1] = 32;
            g_InventoryTotal = 2;
            g_InvBlackjack = enabled;
            g_InvNormalPants = enabled;
            g_InventoryDirtyFlags = 0x8000;
        }
    }
#endif
}

extern u8 g_PlayerTempFlags[], sp_AreaExitRequest, g_HudDigitSlots[];
void Script_ReloadStageEntry(void);

/* Reset work state and unpack the low eight decimal digits, most significant first. */
void Game_ResetWorkState(void) {
    u8 *digits;
    u32 value;

    memset(g_PlayerTempFlags, 0, 0x2C);
    sp_FadeLevel = 0;
#ifndef VERSION_JP
    g_GameState.areaTransitionState = 1;
    sp_AreaExitRequest = 0;
    g_PlayerInteractHit = 0;
#endif
    Script_ReloadStageEntry();
#ifndef VERSION_JP
    Seq_RestoreVolume();
#endif

    value = g_GameState.adventurePoints;
    digits = g_HudDigitSlots;
    *digits++ = value / 10000000 % 10;
    *digits++ = value / 1000000 % 10;
    *digits++ = value / 100000 % 10;
    *digits++ = value / 10000 % 10;
    *digits++ = value / 1000 % 10;
    *digits++ = value / 100 % 10;
    *digits++ = value / 10 % 10;
    /* Keep the final increment for the same division scheduling as the earlier digits. */
    *digits++ = value % 10;
}

/* Clear work area g_Player (0x168 bytes in JP, 0x178 in US/EU). */
#ifdef VERSION_JP
void Player_Clear(void) { memset(&g_Player, 0, 0x168); }
#else
void Player_Clear(void) { memset(&g_Player, 0, 0x178); }
#endif

/* Init pool 0x1F800210: 10 objects of 0x3C bytes at g_ObjPool10. */
void ObjPool10_Init(void)
{
    int i;
    u8 *p;
    for (i = 0; i < 10; i++)
        memset(g_ObjPool10[i], 0, 0x3C);
    p = g_ObjPool10[9];
    sp_ObjPool10Free = g_ObjPool10FreeStack;
    for (i = 0; i < 10; i++) {
        *--sp_ObjPool10Free = p;
        p -= 0x3C;
    }
    sp_ObjPool10Avail = 10;
}

/* Init pool 0x1F800204: 4 objects of 0xEC bytes at g_PoolEC (type byte 1); reset the 0x1F800218 list. */
void PoolEC_Init(void)
{
    int i;
    u8 *p;
    for (i = 0; i < 4; i++)
        memset(g_PoolEC[i], 0, 0xEC);
    p = g_PoolEC[3];
    sp_PoolECFree = (void **)g_CameraWork;
    for (i = 0; i < 4; i++) {
        p[0x1C] = 1;
        *--sp_PoolECFree = p;
        p -= 0xEC;
    }
    sp_PoolECAvail = 4;
    sp_ObjList1 = (void **)g_ObjList1Buf;
    sp_ObjList1Saved = (void **)g_ObjList1Buf;
    sp_ObjList1SavedCount = 0;
    sp_ObjList1Count = 0;
}

/* Init pool 0x1F800208: 200 objects of 0xD4 bytes at g_ActorPool (main actor pool). */
void ActorPool_Init(void)
{
    int i;
    u8 *p;
    for (i = 0; i < 200; i++)
        memset(g_ActorPool[i], 0, 0xD4);
    p = g_ActorPool[199];
    sp_Pool6CFree = (void **)g_Pool6C;
    for (i = 0; i < 200; i++) {
        p[0x1C] = 0;
        *--sp_Pool6CFree = p;
        p -= 0xD4;
    }
    sp_ActorPoolAvail = 200;
}

/* Reset the object list heads sp_ObjList2 and sp_VisList to g_ActorPool and clear the counters sp_VisListCount and sp_ObjList2Count. */
void ObjList2_Reset(void)
{
    sp_ObjList2 = (void **)g_ActorPool;
    sp_VisList = (void **)g_ActorPool;
    sp_VisListCount = 0;
    sp_ObjList2Count = 0;
}

/* Init pool 0x1F800220 and mark the 8 g_ScorePopupPool entries (0x8C bytes each) unused. */
void Pool8C_Init(void)
{
    int i;
    sp_ObjList3 = g_ObjList3Buf;
    sp_ObjList3Saved = g_ObjList3Buf;
    sp_ObjList3SavedCount = 0;
    sp_ObjList3Count = 0;
    for (i = 7; i >= 0; i--)
        g_ScorePopupPool[i].active = -1;
    ImageSlots_Init();
}

/* Init free-list stack 0x1F800224 (g_ObjList4Buf). */
void PoolStack470_Init(void)
{
    sp_ObjList4 = g_ObjList4Buf;
    sp_ObjList4Saved = g_ObjList4Buf;
    sp_ObjList4SavedCount = 0;
    sp_ObjList4Count = 0;
}

extern u8 g_PoolD4b[45][0xD4];
extern u8 g_PoolD4bFreeStack[];
extern void Gfx_BuildSpriteUVTable(void);
/* Init pool 0x1F80020C: 45 objects of 0xD4 bytes at g_PoolD4b (type byte 8); reset the 0x1F800230 list. */
void PoolD4b_Init(void)
{
    int i;
    u8 *p;
    for (i = 0; i < 45; i++)
        memset(g_PoolD4b[i], 0, 0xD4);
    p = g_PoolD4b[44];
    sp_PoolD4bFree = (void **)g_PoolD4bFreeStack;
    for (i = 0; i < 45; i++) {
        p[0x1C] = 8;
        *--sp_PoolD4bFree = p;
        p -= 0xD4;
    }
    sp_PoolD4bAvail = 45;
    sp_ObjList7 = (void **)g_ObjList7Buf;
    sp_ObjList7Saved = (void **)g_ObjList7Buf;
    sp_ObjList7SavedCount = 0;
    sp_ObjList7Count = 0;
    Gfx_BuildSpriteUVTable();
}

/* Init free-list stack 0x1F800228 (g_ObjList5Buf). */
void PoolStack4F0_Init(void)
{
    sp_ObjList5 = g_ObjList5Buf;
    sp_ObjList5Saved = g_ObjList5Buf;
    sp_ObjList5SavedCount = 0;
    sp_ObjList5Count = 0;
}

/* Clear g_CameraWork (0x84 bytes). */
void Block38B8_Clear(void) { memset(g_CameraWork, 0, 0x84); }

/* Clear g_ModelList (0x10C bytes in JP, 0x16C in US/EU). */
#ifdef VERSION_JP
void ModelList_Clear(void) { memset(g_ModelList, 0, 0x10C); }
#else
void ModelList_Clear(void) { memset(g_ModelList, 0, 0x16C); }
#endif

extern u8 g_Pool214Tail[];

/* Clear the 10-entry object pool and initialize both free lists. */
void ObjPool10_ResetWithLists(void) {
    s32 i = 0;
    u8 *obj = g_Pool6C;
    for (; i < 10; i++, obj += 0x6C) {
        memset(obj, 0, 0x6C);
    }

    {
        u8 *tail = g_Pool214Tail;
        sp_Pool214Free = g_Pool214Stack;
        for (i = 0; i < 10; i++) {
            tail[0x1C] = 7;
            *--sp_Pool214Free = tail;
            tail -= 0x6C;
        }
    }

    sp_Pool214Avail = 10;
    sp_ObjList6 = g_ObjList6Buf;
    sp_ObjList6Saved = g_ObjList6Buf;
    sp_ObjList6SavedCount = 0;
    sp_ObjList6Count = 0;
}

/* Clear g_HudState (0x68 bytes). */
void HudState_Clear(void) { memset(g_HudState, 0, 0x68); }

/* Clear g_CardMenuState (0x70 bytes). */
void CardMenu_Clear(void) { memset(g_CardMenuState, 0, 0x70); }

/* Allocate from pool 0x1F800204; sets up the double-buffered pointer pair at +0x40/+0x44. */
void *PoolEC_Alloc(void)
{
    short n = sp_PoolECAvail;
    void **sp;
    u8 *o;
    if (n > 0) {
        sp = sp_PoolECFree;
        sp_PoolECAvail = n - 1;
        sp_PoolECFree = sp + 1;
        o = *sp;

        if (!(sp_FadeTarget & 1)) {
            *(u8 **)(o + 0x40) = o + 0x10;
            *(u8 **)(o + 0x44) = o + 0x18;
        } else {
            *(u8 **)(o + 0x44) = o + 0x10;
            *(u8 **)(o + 0x40) = o + 0x18;
        }
        return o;
    }
    return 0;
}

/* Pops an object from the 0x1F800208 pool and tags its type byte (+0x1C). */
#define POOL208_ALLOC(type)                                 \
    {                                                       \
        short n = sp_ActorPoolAvail;                               \
        void **sp;                                          \
        u8 *o;                                              \
        if (n > 0) {                                        \
            sp = sp_Pool6CFree;                                \
            sp_ActorPoolAvail = n - 1;                             \
            sp_Pool6CFree = sp + 1;                            \
            o = *sp;                                        \
            o[0x1C] = type;                                 \
            if (!(sp_FadeTarget & 1)) {                        \
                *(u8 **)(o + 0x40) = o + 0x10;              \
                *(u8 **)(o + 0x44) = o + 0x18;              \
            } else {                                        \
                *(u8 **)(o + 0x44) = o + 0x10;              \
                *(u8 **)(o + 0x40) = o + 0x18;              \
            }                                               \
            return o;                                       \
        }                                                   \
        return 0;                                           \
    }
/* Allocate an actor from pool 0x1F800208 with type byte (+0x1C) = type. */
u8 *Actor_Alloc(u8 type) POOL208_ALLOC(type)

/* Allocate actor of type 2. */
void *Actor_AllocEnemy(void)
{
    u8 type = 2;
    POOL208_ALLOC(type)
}

/* Allocate actor of type 3. */
void *Actor_AllocEffect(void)
{
    u8 type = 3;
    POOL208_ALLOC(type)
}

/* Allocate actor of type 4. */
void *Actor_AllocProp(void)
{
    u8 type = 4;
    POOL208_ALLOC(type)
}

/* Allocate actor of type 5. */
u8 *Actor_AllocItem(void)
{
    u8 type = 5;
    POOL208_ALLOC(type)
}

/* Allocate from pool 0x1F80020C (double-buffered pointers like PoolEC_Alloc). */
u8 *PoolD4b_Alloc(void)
{
    short n = sp_PoolD4bAvail;
    void **sp;
    u8 *o;
    if (n > 0) {
        sp = sp_PoolD4bFree;
        sp_PoolD4bAvail = n - 1;
        sp_PoolD4bFree = sp + 1;
        o = *sp;

        if (!(sp_FadeTarget & 1)) {
            *(u8 **)(o + 0x40) = o + 0x10;
            *(u8 **)(o + 0x44) = o + 0x18;
        } else {
            *(u8 **)(o + 0x44) = o + 0x10;
            *(u8 **)(o + 0x40) = o + 0x18;
        }
        return o;
    }
    return 0;
}

/* Allocate from pool 0x1F800214 (double-buffered pointers like PoolEC_Alloc). */
u8 *Pool214_Alloc(void)
{
    short n = sp_Pool214Avail;
    void **sp;
    u8 *o;
    if (n > 0) {
        sp = sp_Pool214Free;
        sp_Pool214Avail = n - 1;
        sp_Pool214Free = sp + 1;
        o = *sp;

        if (!(sp_FadeTarget & 1)) {
            *(u8 **)(o + 0x40) = o + 0x10;
            *(u8 **)(o + 0x44) = o + 0x18;
        } else {
            *(u8 **)(o + 0x44) = o + 0x10;
            *(u8 **)(o + 0x40) = o + 0x18;
        }
        return o;
    }
    return 0;
}

/* Allocate from pool 0x1F800210 (returns NULL when empty). */
void *ObjPool10_Alloc(void)
{
    short n = sp_ObjPool10Avail;
    void **sp;
    if (n > 0) {
        sp = sp_ObjPool10Free;
        sp_ObjPool10Avail = n - 1;
        sp_ObjPool10Free = sp + 1;
        return *sp;
    }
    return 0;
}

/* Free object back to pool 0x1F800204. */
void PoolEC_Free(PoolObj *p)
{
    p->hdr0 = 0;
    p->hdr1 = 0;
    p->hdr2 = 0;
    p->hdr3 = 0;
    p->dispatchList &= 0x7F;
    sp_PoolECAvail++;
    *--sp_PoolECFree = p;
}

/* Clear the actor and return it to the free stack. */
void Actor_FreeEnemy(Obj *obj) {
    /* Volatile stores preserve the order of the clears and pool reads. */
    volatile PoolObj *p = (PoolObj *)obj;
    s16 count;
    void **stack;

    p->hdr0 = 0;
    p->hdr1 = 0;
    p->hdr2 = 0;
    p->hdr3 = 0;
    p->dispatchList = 0;
    p->groundState = 0;
    p->wallFlags = 0;
    p->contactState = 0;
    p->statePad9F = 0;
    count = sp_ActorPoolAvail;
    stack = sp_Pool6CFree;
    sp_ActorPoolAvail = count + 1;
    sp_Pool6CFree = stack - 1;
    stack[-1] = obj;
}

/* Clear the actor and return it to the free stack. */
void Actor_FreeEffect(void *obj) {
    /* Volatile stores preserve the order of the clears and pool reads. */
    volatile PoolObj *p = (PoolObj *)obj;
    s16 count;
    void **stack;

    p->hdr0 = 0;
    p->hdr1 = 0;
    p->hdr2 = 0;
    p->hdr3 = 0;
    p->dispatchList = 0;
    p->groundState = 0;
    p->wallFlags = 0;
    p->contactState = 0;
    p->statePad9F = 0;
    count = sp_ActorPoolAvail;
    stack = sp_Pool6CFree;
    sp_ActorPoolAvail = count + 1;
    sp_Pool6CFree = stack - 1;
    stack[-1] = obj;
}

/* Clear the actor and return it to the free stack. */
void Actor_FreeProp(Obj *obj) {
    /* Volatile stores preserve the order of the clears and pool reads. */
    volatile PoolObj *p = (PoolObj *)obj;
    s16 count;
    void **stack;

    p->hdr0 = 0;
    p->hdr1 = 0;
    p->hdr2 = 0;
    p->hdr3 = 0;
    p->dispatchList = 0;
    p->groundState = 0;
    p->wallFlags = 0;
    p->contactState = 0;
    p->statePad9F = 0;
    count = sp_ActorPoolAvail;
    stack = sp_Pool6CFree;
    sp_ActorPoolAvail = count + 1;
    sp_Pool6CFree = stack - 1;
    stack[-1] = obj;
}

/* Free object back to pool 0x1F80020C. */
void PoolD4b_Free(PoolObj *p)
{
    p->hdr0 = 0;
    p->hdr1 = 0;
    p->hdr2 = 0;
    p->hdr3 = 0;
    p->groundState = 0;
    p->wallFlags = 0;
    p->dispatchList &= 0x7F;
    sp_PoolD4bAvail++;
    *--sp_PoolD4bFree = p;
}

/* Clear the actor and return it to the free stack. */
void Actor_FreeItem(void *obj) {
    /* Volatile stores preserve the order of the clears and pool reads. */
    volatile PoolObj *p = (PoolObj *)obj;
    s16 count;
    void **stack;

    p->hdr0 = 0;
    p->hdr1 = 0;
    p->hdr2 = 0;
    p->hdr3 = 0;
    p->dispatchList = 0;
    p->groundState = 0;
    p->wallFlags = 0;
    p->contactState = 0;
    p->statePad9F = 0;
    count = sp_ActorPoolAvail;
    stack = sp_Pool6CFree;
    sp_ActorPoolAvail = count + 1;
    sp_Pool6CFree = stack - 1;
    stack[-1] = obj;
}

/* Free object back to pool 0x1F800214. */
void Pool214_Free(void *obj)
{
    PoolObj *p = obj;
    p->hdr0 = 0;
    p->hdr1 = 0;
    p->hdr2 = 0;
    p->hdr3 = 0;
    p->dispatchList &= 0x7F;
    sp_Pool214Avail++;
    *--sp_Pool214Free = p;
}

/* Free object back to pool 0x1F800210. */
void ObjPool10_Free(s32 *p)
{
    p[0] = 0;
    p[1] = 0;
    sp_ObjPool10Avail++;
    *--sp_ObjPool10Free = p;
}

/* Return an object to the free stack selected by its pool type. */
void Obj_FreeByPoolType(PoolObj *obj) {
    switch (obj->dispatchList & 0x7F) {
    case 1:
        obj->hdr0 = 0;
        obj->hdr1 = 0;
        obj->hdr2 = 0;
        obj->hdr3 = 0;
        obj->dispatchList &= 0x7F;
        sp_PoolECAvail++;
        *--sp_PoolECFree = obj;
        break;
    case 2:
        {
            /* Clear the slot before publishing it on the free stack. */
            volatile PoolObj *p = (PoolObj *)obj;
            s16 count;
            void **stack;

            p->hdr0 = 0;
            p->hdr1 = 0;
            p->hdr2 = 0;
            p->hdr3 = 0;
            p->dispatchList = 0;
            p->groundState = 0;
            p->wallFlags = 0;
            p->contactState = 0;
            p->statePad9F = 0;
            count = sp_ActorPoolAvail;
            stack = sp_Pool6CFree;
            sp_ActorPoolAvail = count + 1;
            sp_Pool6CFree = stack - 1;
            stack[-1] = obj;
        }
        break;
    case 3:
        {
            /* Clear the slot before publishing it on the free stack. */
            volatile PoolObj *p = (PoolObj *)obj;
            s16 count;
            void **stack;

            p->hdr0 = 0;
            p->hdr1 = 0;
            p->hdr2 = 0;
            p->hdr3 = 0;
            p->dispatchList = 0;
            p->groundState = 0;
            p->wallFlags = 0;
            p->contactState = 0;
            p->statePad9F = 0;
            count = sp_ActorPoolAvail;
            stack = sp_Pool6CFree;
            sp_ActorPoolAvail = count + 1;
            sp_Pool6CFree = stack - 1;
            stack[-1] = obj;
        }
        break;
    case 4:
        {
            /* Clear the slot before publishing it on the free stack. */
            volatile PoolObj *p = (PoolObj *)obj;
            s16 count;
            void **stack;

            p->hdr0 = 0;
            p->hdr1 = 0;
            p->hdr2 = 0;
            p->hdr3 = 0;
            p->dispatchList = 0;
            p->groundState = 0;
            p->wallFlags = 0;
            p->contactState = 0;
            p->statePad9F = 0;
            count = sp_ActorPoolAvail;
            stack = sp_Pool6CFree;
            sp_ActorPoolAvail = count + 1;
            sp_Pool6CFree = stack - 1;
            stack[-1] = obj;
        }
        break;
    case 5:
        {
            /* Clear the slot before publishing it on the free stack. */
            volatile PoolObj *p = (PoolObj *)obj;
            s16 count;
            void **stack;

            p->hdr0 = 0;
            p->hdr1 = 0;
            p->hdr2 = 0;
            p->hdr3 = 0;
            p->dispatchList = 0;
            p->groundState = 0;
            p->wallFlags = 0;
            p->contactState = 0;
            p->statePad9F = 0;
            count = sp_ActorPoolAvail;
            stack = sp_Pool6CFree;
            sp_ActorPoolAvail = count + 1;
            sp_Pool6CFree = stack - 1;
            stack[-1] = obj;
        }
        break;
    case 7:
        obj->hdr0 = 0;
        obj->hdr1 = 0;
        obj->hdr2 = 0;
        obj->hdr3 = 0;
        obj->dispatchList &= 0x7F;
        sp_Pool214Avail++;
        *--sp_Pool214Free = obj;
        break;
    case 8:
        obj->hdr0 = 0;
        obj->hdr1 = 0;
        obj->hdr2 = 0;
        obj->hdr3 = 0;
        obj->groundState = 0;
        obj->wallFlags = 0;
        obj->dispatchList &= 0x7F;
        sp_PoolD4bAvail++;
        *--sp_PoolD4bFree = obj;
        break;
    }
}

/* Push p onto free stack 0x1F800218. */
void ObjList1_Push(void *p)
{
    *--sp_ObjList1 = p;
    sp_ObjList1Count++;
}

/* Push p onto free stack 0x1F80021C. */
void ObjList2_Push(void *p)
{
    *--sp_ObjList2 = p;
    sp_ObjList2Count++;
}

/* Push p onto free stack 0x1F800220 (capacity 0x56). */
void ObjList3_Push(void *p)
{
    if (sp_ObjList3Count < 0x56) {
        *--sp_ObjList3 = p;
        sp_ObjList3Count++;
    }
}

/* Push p onto free stack 0x1F800224. */
void ObjList4_Push(void *p)
{
    *--sp_ObjList4 = p;
    sp_ObjList4Count++;
}

/* Push p onto free stack 0x1F800230. */
void ObjList7_Push(void *p)
{
    *--sp_ObjList7 = p;
    sp_ObjList7Count++;
}

/* Push p onto free stack 0x1F800228. */
void ObjList5_Push(void *p)
{
    *--sp_ObjList5 = p;
    sp_ObjList5Count++;
}

/* Push p onto free stack 0x1F80022C. */
void ObjList6_Push(void *p)
{
    *--sp_ObjList6 = p;
    sp_ObjList6Count++;
}

/* Initialize 60 slots and clear the four group entries. */
void ImageSlots_Init(void) {
    s32 x = 0;
    s32 y = 0x6A;
    s32 i;

    for (i = 0; i < 60; i++) {
        g_ImageSlots[i].x = x;
        x += 4;
        g_ImageSlots[i].id = -1;
        g_ImageSlots[i].mask = 0;
        g_ImageSlots[i].y = y;
        g_ImageSlots[i].advance = 4;
        g_ImageSlots[i].height = 16;
        g_ImageSlots[i].flags = 0;
        g_ImageSlots[i].attr = 0;
        if (x > 60) {
            x = 0;
            y += 16;
        }
    }
    for (i = 0; i < 4; i++) {
        g_TextListHeaders[i].count = -1;
        g_TextListHeaders[i].state = -1;
    }
}

/* Build a 48-cell sprite UV table. */
void Gfx_BuildSpriteUVTable(void)
{
    int u = 0;
#ifdef VERSION_JP
    int v = 0xAA;
#else
    int v = 0x9E;
#endif
    int i;
    for (i = 0; i < 48; i++) {
        g_SpriteUVTable[i].u = u;
#ifdef VERSION_JP
        u += 5;
#else
        u += 4;
#endif
        g_SpriteUVTable[i].itemId = -1;
        g_SpriteUVTable[i].refCount = 0;
        g_SpriteUVTable[i].v = v;
#ifdef VERSION_JP
        g_SpriteUVTable[i].w = 5;
        g_SpriteUVTable[i].h = 0x14;
#else
        g_SpriteUVTable[i].w = 4;
        g_SpriteUVTable[i].h = 0x18;
#endif
        g_SpriteUVTable[i].flags = 0;
        g_SpriteUVTable[i].attr = 0;
        if (u >= 0x3C) {
            u = 0;
#ifdef VERSION_JP
            v += 0x14;
#else
            v += 0x18;
#endif
        }
    }
}

extern ScriptHeader *sp_ScriptHeader, *sp_ScriptHeader1;

/* Reset the active stage-entry context and reload supported area scripts. */
void Script_ReloadStageEntry(void) {
    if (g_EntrySoundEvent) {
        Script_Reset(&g_MainScriptCtx);
        switch (g_Stage) {
        case 0:
            switch (g_Area) {
            case 0:
            case 1:
            case 2:
                Script_Attach(sp_ScriptHeader, &g_MainScriptCtx);
                Script_Start(&g_MainScriptCtx, 0);
                break;
            }
            break;
        case 1:
            switch (g_Area) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                Script_Attach(sp_ScriptHeader, &g_MainScriptCtx);
                Script_Start(&g_MainScriptCtx, 0);
                break;
            }
            break;
        case 2:
            switch (g_Area) {
            case 0:
                Script_Attach(sp_ScriptHeader1, &g_MainScriptCtx);
                Script_Start(&g_MainScriptCtx, 0);
                break;
            case 1:
            case 2:
                Script_Attach(sp_ScriptHeader, &g_MainScriptCtx);
                Script_Start(&g_MainScriptCtx, 0);
                break;
            }
            break;
        }
    }
}

extern void InitCARD(s32 mode);
extern void StartCARD(void);
extern void _bu_init(void);

extern s32 g_CardSwEvEnd;
extern s32 g_CardSwEvError;
extern s32 g_CardSwEvTimeout;
extern s32 g_CardSwEvNew;
extern s32 g_CardHwEvEnd;
extern s32 g_CardHwEvError;
extern s32 g_CardHwEvTimeout;
extern s32 g_CardHwEvNew;

/* Initialize the memory card driver and enable its BIOS events. */
void Card_Init(void) {
    EnterCriticalSection();
    g_CardSwEvEnd = OpenEvent(0xF4000001, 0x4, 0x2000, NULL);
    g_CardSwEvError = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    g_CardSwEvTimeout = OpenEvent(0xF4000001, 0x100, 0x2000, NULL);
    g_CardSwEvNew = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    g_CardHwEvEnd = OpenEvent(0xF0000011, 0x4, 0x2000, NULL);
    g_CardHwEvError = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    g_CardHwEvTimeout = OpenEvent(0xF0000011, 0x100, 0x2000, NULL);
    g_CardHwEvNew = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
#ifdef VERSION_JP
    InitCARD(1);
#else
    InitCARD(0);
#endif
    ExitCriticalSection();
    StartCARD();
    _bu_init();

    EnableEvent(g_CardSwEvEnd);
    EnableEvent(g_CardSwEvError);
    EnableEvent(g_CardSwEvTimeout);
    EnableEvent(g_CardSwEvNew);
    EnableEvent(g_CardHwEvEnd);
    EnableEvent(g_CardHwEvError);
    EnableEvent(g_CardHwEvTimeout);
    EnableEvent(g_CardHwEvNew);
}

extern u8 g_PrimBuffers[];
extern u8 g_StartupTextStr0[], g_StartupTextStr1[], sp_DebugFlags[];
void Loader_QueueSound(s32);
#ifdef VERSION_JP
void Loader_QueueEntry(s32);
#else
void Loader_QueueEntry(s32, s32);
#endif
void Startup_SubmitSprites(u8 color, s32 flag);

/* Startup uses task halfword 0x48 and three title-menu bytes at 0x69-0x6B. */
#define STARTUP_STATE(task) (*(u16 *)((u8 *)(task) + 0x48))
#define STARTUP_TIMER(task) (((s16 *)(task)->pad50)[4])
#define STARTUP_BRIGHTNESS(task) (((s16 *)(task)->pad50)[5])
#define TITLE_SELECTION (sp_CurThread->pad50[0x19])
#define TITLE_POSITION (sp_CurThread->pad50[0x1A])
#define TITLE_TARGET (sp_CurThread->pad50[0x1B])

#ifdef VERSION_EU
extern void Pad_EnableAnalogModeEu(void);
#endif

/* Fade the startup sprites in and out, then hand off to the movie and menu task. */
void Startup_TaskLoop(void) {
    STask *task;

    g_BgColorR0 = 0;
    g_BgColorG0 = 0;
    g_BgColorB0 = 0;
    g_BgColorR1 = 0;
    g_BgColorG1 = 0;
    g_BgColorB1 = 0;
    sp_ResetFlag = 0;
    sp_PauseFlag = 0;
    g_ControlScheme = 0;
    g_TextSpeed = 1;
    g_SoundMode = 0;
    Camera_CopyStageParamsToScratch();
#ifdef VERSION_JP
    STARTUP_STATE(sp_CurThread) = 0;
#else
    STARTUP_STATE(sp_CurThread) = 9;
#endif
    sp_CurThread->mode = 0;
    sp_CurThread->exitRequest = 0;
    SetDispMask(0);
    for (;;) {
        switch (STARTUP_STATE(sp_CurThread)) {
        case 0:
            sp_LoadReady = 0;
#ifdef VERSION_JP
            Loader_QueueEntry(0);
#else
            Loader_QueueSound(0);
            Loader_QueueSound(1);
            Loader_QueueEntry(0, 1);
#endif
            sp_DebugFlagC4 = 0;
            sp_DebugFlagC5 = 0;
            memset(sp_DebugFlags, 0, 36);
            STARTUP_STATE(sp_CurThread)++;
            break;
        case 1:
            if (sp_LoadReady) {
                Movie_SeekAndStartCd(21);
                STARTUP_STATE(sp_CurThread) = 4;
            }
            break;
        case 2:
            SetDispMask(1);
            STARTUP_TIMER(sp_CurThread) = 120;
            STARTUP_STATE(sp_CurThread)++;
            break;
        case 3:
            task = sp_CurThread;
            sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
            if (--STARTUP_TIMER(task) == -1) {
                STARTUP_STATE(task)++;
            }
            Text_DrawGlyphs8(80, 96, 0, g_StartupTextStr0);
            Text_DrawGlyphs8(80, 112, 0, g_StartupTextStr1);
            break;
        case 4:
            STARTUP_STATE(sp_CurThread) = 0;
            sp_CurThread->mode = 1;
            sp_CurThread->exitRequest = 0;
            Thread_ExitWithResult((int)Startup_RouteTask);
            break;
#ifndef VERSION_JP
        case 9:
            SetDispMask(0);
            sp_LoadReady = 0;
            Loader_QueueEntry(94, 1);
            STARTUP_STATE(sp_CurThread) = 10;
            break;
        case 10:
            if (sp_LoadReady) {
                SetDispMask(0);
#ifdef VERSION_EU
                Gfx_InitHiResRegion(0, 0, 0, 0);
#else
                Gfx_InitHiResRegion(0, 0, 0);
#endif
                SetDispMask(1);
                STARTUP_TIMER(sp_CurThread) = 240;
                STARTUP_STATE(sp_CurThread) = 11;
                sp_CurThread->mode = 0;
            }
            break;
        case 11:
            task = sp_CurThread;
            sp_NextPrim = (u8 *)((u32)(g_PrimBuffers + sp_CurBufIdx * 0xC000) & 0xFFFFFF);
            switch (task->mode) {
            case 0:
                STARTUP_BRIGHTNESS(task) = 1;
                task->mode++;
                break;
            case 1:
                if (++STARTUP_BRIGHTNESS(task) >= 128) {
                    STARTUP_TIMER(task) = 180;
                    task->mode++;
                }
                break;
            case 2:
                if (--STARTUP_TIMER(task) == -1) {
                    task->mode++;
#ifdef VERSION_EU
                    Pad_EnableAnalogModeEu();
#endif
                }
                break;
            case 3:
                if (--STARTUP_BRIGHTNESS(task) == 0) {
                    SetDispMask(0);
                    Gfx_InitEnvs(0, 0, 0);
                    sp_ResetFlag = 0;
                    sp_VSyncTick = 0;
                    STARTUP_STATE(sp_CurThread) = 0;
                    sp_CurThread->mode = 0;
                }
                break;
            }
            if (STARTUP_STATE(sp_CurThread) == 11) {
                Startup_SubmitSprites(sp_CurThread->pad50[10], 1);
            }
            break;
#endif
        }
        Thread_Yield(1);
    }
}

#ifndef VERSION_JP
extern OptPosition g_StartupOptPos[];

/* Submit startup sprites and draw-mode packets to ordering-table entry 1. */
void Startup_SubmitSprites(u8 color, s32 flag) {
    OptSprite *prim;
    OptTag *mode;
    OptPosition *p = g_StartupOptPos;
    OptSprite *sprite = (OptSprite *)SCR;

    while (p->x != -1) {
        sprite->tag.len = 4;
        sprite->code = 0x64;
        sprite->r = color;
        sprite->g = color;
        sprite->b = color;
        sprite->x = p->x;
        sprite->y = p->y;
        sprite->u = p->u;
        sprite->v = p->v;
        sprite->w = p->w;
        sprite->h = p->h;
        sprite->clut = GetClut(p->clutX, p->clutY);
        prim = (OptSprite *)sp_NextPrim;
        *prim = *sprite;
        sp_NextPrim += sizeof(*prim);
        prim->tag.addr = ((OptTag *)sp_CurFrameBuffer)[1].addr;
        ((OptTag *)sp_CurFrameBuffer)[1].addr = (u32)prim;

        mode = (OptTag *)sp_NextPrim;
        SetDrawMode(mode, flag, 0, p->page, NULL);
        mode->addr = ((OptTag *)sp_CurFrameBuffer)[1].addr;
        ((OptTag *)sp_CurFrameBuffer)[1].addr = (u32)mode;
        sp_NextPrim += 12;
        p++;
    }
}
#endif

