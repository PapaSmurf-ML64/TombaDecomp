#include "common.h"
#include "script.h"

extern u8 g_BgColorR0, g_BgColorG0, g_BgColorB0;
extern u8 sp_LoadBusy;
void ImageSlots_Init(void);
void func_80019244(void);
#ifdef VERSION_JP
void Score_ResetJp(void);
#endif

void Startup_ClearVramAndRoute(void);

/* Reset the display and task state, then update input and run one state per frame. */
void Startup_FrameDispatch(void) {
    STask *task = sp_CurThread;

    sp_ResetFlag = 0;
    sp_PauseFlag = 1;
    *(u16 *)((u8 *)task + 0x48) = 0;
    task->mode = 0;
    task->exitRequest = 0;
    task->step = 0;
    *((u8 *)task + 0x6A) = 0;
    g_BgColorR0 = 0;
    g_BgColorG0 = 0;
    g_BgColorB0 = 0;
    g_BgColorR1 = 0;
    g_BgColorG1 = 0;
    g_BgColorB1 = 0;
    sp_PendingThreadMode = -1;
    sp_PendingThreadStep = 0;
    g_LoadWaitFrames = 0;
    sp_LoadReady = 0;
    g_StageOffset = 0;
#ifndef VERSION_JP
    Gte_InitObjLighting((u8 *)&sp_GoverLight);
    sp_PadPressed = 0;
#endif
    for (;;) {
        Pad_Read();
        switch (*(u16 *)((u8 *)sp_CurThread + 0x48)) {
        case 0:
            Startup_ClearVramAndRoute();
            break;
        case 1:
            Task_DispatchMode();
            break;
        case 2:
            PostTitle_Route();
            break;
        }
        Thread_Yield(1);
    }
}


/* Clear a VRAM strip, wait one update, then select the next task mode. */
void Startup_ClearVramAndRoute(void) {
#ifndef VERSION_JP
    TileRect rect;
#endif
    STask *task = sp_CurThread;
    s16 *delay = (s16 *)((u8 *)task + 0x5A);

    switch (task->mode) {
    case 0:
        *delay = 1;
        task->mode++;
#ifdef VERSION_JP
        Game_InitStateDefaults();
        Score_ResetJp();
#else
        rect.x = 0;
        rect.y = 0;
        rect.w = 64;
        rect.h = 256;
        ClearImage(&rect, 0, 0, 0);
        Game_InitStateDefaults();
#endif
        sp_LoadBusy = 0;
        break;
    case 1:
        if (--*delay <= 0) {
            task->mode++;
        }
        break;
    case 2:
        task->exitRequest = 0;
        task->step = 0;
        if (*((u8 *)task + 0x68)) {
            *(u16 *)((u8 *)task + 0x48) = 2;
        } else {
            *(u16 *)((u8 *)task + 0x48) = 1;
        }
        task->mode = 0;
        break;
    }
}
