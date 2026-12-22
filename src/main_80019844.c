#include "common.h"
#include "agentC_script.h"
#include "agentS_obj.h"

#define STARTUP_STATE(task) (*(u16 *)((u8 *)(task) + 0x48))
#define STARTUP_TIMER(task) (((s16 *)(task)->pad50)[4])
#define STARTUP_BRIGHTNESS(task) (((s16 *)(task)->pad50)[5])
#define TITLE_SELECTION (D_1F8001D4->pad50[0x19])
#define TITLE_POSITION (D_1F8001D4->pad50[0x1A])
#define TITLE_TARGET (D_1F8001D4->pad50[0x1B])

extern OptPosition D_80076E40[];
extern u8 D_800B3188[];
void func_80018E3C(void);
void func_80019550(u8, s32);
void func_8001964C(u8, s32);
void func_80019374(void);
void func_800191E0(void);
void func_800191C0(void);
void func_800174CC(void);
void func_80017534(void);
void func_8001758C(void);
void func_80017734(void);
void func_800177D8(void);
void func_800178B4(void);
void func_80017988(void);
void func_80017A14(void);
void func_80017AE0(void);
void func_80017B80(void);
void func_80017C14(void);
void func_80017CA0(void);
void func_80017D70(void);
void func_80017E44(void);
void func_80017EEC(void);
void func_80017F88(void);
void func_80018094(void);
void func_80018D7C(void);
void func_80018DFC(void);
void func_80019244(void);

void func_800199B8(s32 *unused);
void func_80019CA4(void);
void func_8001A328(void);
void func_80019D78(void);
void func_80019E68(s32 *paused);

/* Dispatch startup tasks, returning to the menu on input during the movie. */
void func_80019844(void) {
    s32 paused;

    D_1F8001D1 = 1;
    D_1F8001D0 = 0;
    paused = 0;
    TITLE_SELECTION = 0;
    for (;;) {
        D_1F8001F8++;
        func_800223E0();
        if (STARTUP_STATE(D_1F8001D4) >= 3 &&
#ifdef VERSION_JP
            (D_1F8001FC & 0x800) &&
#else
            (D_1F8001FC & 0x4008) &&
#endif
            STARTUP_STATE(D_1F8001D4) != 4) {
            STARTUP_STATE(D_1F8001D4) = 4;
            D_1F8001D4->unk4A = 0;
            D_1F8001D4->unk4C = 0;
            paused = 1;
            func_80020C00(0);
            if (D_1F8001CC) {
                D_1F8001D3 = 1;
            }
        }
        switch (STARTUP_STATE(D_1F8001D4)) {
        case 0:
            func_800199B8(&paused);
            break;
        case 1:
            func_80019CA4();
            break;
        case 2:
            func_8001A328();
            break;
        case 3:
            func_80019D78();
            break;
        case 4:
            func_80019E68(&paused);
            break;
        }
        func_800171D4(1);
    }
}

void func_800E7D5C(void);
void func_800E7D74(void);
#ifdef VERSION_JP
void func_8002073C(s32);
#endif

/* Run the introductory movie, show the timed screen and prepare the next movie. */
void func_800199B8(s32 *unused) {
    switch (D_1F8001D4->unk4A) {
    case 0:
        switch (D_1F8001D4->unk4C) {
        case 0:
            SetDispMask(0);
            D_1F8001CE = 0;
#ifdef VERSION_JP
            func_8002073C(1);
#else
            func_800223A0(1);
            func_800222B8(1, 1);
#endif
            D_1F8001D4->unk4C++;
            break;
        case 1:
            if (D_1F8001CE) {
                D_1F8001D4->unk4A = 2;
                D_1F8001D4->unk4C = 0;
                func_800E7D5C();
            }
            break;
        }
        break;
    case 1:
        SetDispMask(0);
        func_800E7D5C();
        D_1F8001D4->unk4A++;
        break;
    case 2:
#ifdef VERSION_EU
        D_1F8001D4->unk4A++;
        func_80016C4C(255, 255, 255);
        D_1F8001CC = 1;
        D_1F8001CD = 21;
        func_80017154(1, func_8001F1C0);
#else
        D_1F8001CC = 1;
        D_1F8001CD = 21;
        D_1F8001D4->unk4A++;
        func_80017154(1, func_8001F1C0);
#endif
        break;
    case 3:
        if (!D_1F8001CC) {
            D_1F8001D4->unk4A++;
        }
        break;
    case 4:
        SetDispMask(0);
#ifdef VERSION_EU
        func_80016DDC(255, 255, 255, 12);
#else
        func_80016DDC(240, 240, 240);
#endif
        SetDispMask(1);
        D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
        func_800E7D74();
        STARTUP_TIMER(D_1F8001D4) = 120;
        D_1F8001D4->unk4A++;
        break;
    case 5:
        D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
        func_800E7D74();
        if (--STARTUP_TIMER(D_1F8001D4) <= 0) {
            func_80020C00(0);
            SetDispMask(0);
            func_80016C4C(0, 0, 0);
            D_1F8001CE = 0;
#ifdef VERSION_JP
            func_8002073C(2);
#else
            func_800223A0(2);
            func_800222B8(2, 1);
#endif
            D_1F8001D4->unk4A++;
        }
        break;
    case 6:
        if (D_1F8001CE) {
            D_1F8001D4->unk4A++;
            func_8001F158(0);
        }
        break;
    case 7:
        STARTUP_STATE(D_1F8001D4) = 3;
        D_1F8001D4->unk4A = 0;
        break;
    }
}

/* Advance the display startup sequence and reset the task state. */
void func_80019CA4(void) {
    STask *task = D_1F8001D4;
    u16 state = task->unk4A;

    switch (state) {
    case 0:
        SetDispMask(0);
        D_1F8001CE = 0;
#ifdef VERSION_JP
        func_8002073C(2);
#else
        func_800223A0(2);
        func_800222B8(2, 1);
#endif
        D_1F8001D4->unk4A++;
        break;
    case 1:
        if (D_1F8001CE != 0) {
            task->unk4A = state + 1;
            func_8001F158(0);
        }
        break;
    case 2:
        *(u16 *)((u8 *)task + 0x48) = 4;
        task->unk4A = 0;
        break;
    }
}

/* Start the movie thread, wait for completion and transition to mode 4. */
void func_80019D78(void) {
#ifdef VERSION_EU
    TileRect r;
#endif
    switch (D_1F8001D4->unk4A) {
    case 0:
#ifdef VERSION_EU
        SetDispMask(0);
        func_80016C4C(0, 0, 0);
        D_1F8001D4->unk4A++;
        r.x = 0x180;
        r.y = 0x100;
        r.w = 0x280;
        r.h = 0x100;
        ClearImage(&r, 0, 0, 0);
        break;
    case 1:
        D_1F8001CC = 1;
        D_1F8001CD = 0;
        func_80017154(1, func_8001F1C0);
        D_1F8001D4->unk4A++;
        break;
    case 2:
        if (D_1F8001CC == 0) {
            D_1F8001D4->unk4A++;
        }
        break;
    case 3:
        func_80020C00(0);
        STARTUP_STATE(D_1F8001D4) = 4;
        D_1F8001D4->unk4A = 0;
        break;
#else
        SetDispMask(0);
        func_80016C4C(0, 0, 0);
        D_1F8001CC = 1;
        D_1F8001CD = 0;
        D_1F8001D4->unk4A++;
        func_80017154(1, func_8001F1C0);
        break;
    case 1:
        if (D_1F8001CC == 0) {
            D_1F8001D4->unk4A++;
        }
        break;
    case 2:
        func_80020C00(0);
        STARTUP_STATE(D_1F8001D4) = 4;
        D_1F8001D4->unk4A = 0;
        break;
#endif
    }
}

extern u16 D_80076E80[];
void func_8001A51C(void);
void func_800E7DA4(void);
void func_800E7DDC(s32 *paused);
void func_800E889C(s16 x, s16 y, s32 idx);
void func_800E8E78(s32 start, s32 mode);

#ifdef VERSION_JP
const char D_8001007C[] = "  OPTION  ";
const char D_80010088[] = "LOAD START";
const char D_80010094[] = "NEW  START";
extern u8 *D_80071434[];
extern u8 D_80071440[][2];
#endif

/* Update the title menu, animating the selection and timing out to the movie. */
void func_80019E68(s32 *paused) {
    STask *task;
#ifdef VERSION_JP
    s32 i;

    switch (D_1F8001D4->unk4A) {
    case 0:
        SetDispMask(0);
        D_1F8001D4->unk4A++;
        /* fall through */
    case 1:
        if (!D_1F8001CC) {
            func_80016C4C(0, 0, 0);
            D_1F8001D4->unk4A++;
        }
        break;
    case 2:
        func_800E7DA4();
        SetDispMask(1);
        func_80020AF0(0);
        func_80023AA4(56, 192, 0, (u8 *)"@1997 WHOOPEE CAMP Co.,Ltd.");
        TITLE_SELECTION = 0;
        STARTUP_TIMER(D_1F8001D4) = 972;
        D_1F8001D4->unk4A++;
        break;
    case 3:
        task = D_1F8001D4;
        D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
        if (--STARTUP_TIMER(task) <= 0) {
            task->unk4A++;
        }
        func_800E7DDC(paused);
        if (D_8009C9D8[0]) {
            STARTUP_TIMER(D_1F8001D4) = 972;
        }
        if ((D_1F8001FC & 0x1000) && TITLE_SELECTION != 0) {
            TITLE_SELECTION--;
            func_8001FFE8(8);
        }
        if ((D_1F8001FC & 0x4000) && TITLE_SELECTION < 2) {
            TITLE_SELECTION++;
            func_8001FFE8(8);
        }
        if (D_1F8001FC & 0x800) {
            func_80020C00(0);
            switch (TITLE_SELECTION) {
            case 0:
                D_1F8001D4->pad50[0x18] = 0;
                func_800204E0(10, 10);
                func_800172C4((int)func_8001A51C);
                break;
            case 1:
                D_1F8001D4->pad50[0x18] = 1;
                func_800204E0(10, 10);
                func_800172C4((int)func_8001A51C);
                break;
            case 2:
                STARTUP_STATE(D_1F8001D4) = 2;
                D_1F8001D4->unk4A = 0;
                func_800204E0(10, 10);
                break;
            }
        }
        func_80023AA4(56, 192, 0, (u8 *)"@1997 WHOOPEE CAMP Co.,Ltd.");
        for (i = 0; i < 3; i++) {
            func_80023AA4(D_80071440[i][0] * 8, D_80071440[i][1] * 8,
                          (i == TITLE_SELECTION) ? 3 : 0, D_80071434[i]);
        }
        if (D_1F8001F8 & 8) {
            func_80023AA4(80, 144, 0, (u8 *)"PUSH [START] BUTTON");
        }
        func_8001F6D4();
        break;
    case 4:
        func_80020C00(0);
        *paused = 0;
        STARTUP_STATE(D_1F8001D4) = 3;
        D_1F8001D4->unk4A = 0;
        break;
    }
#else
    s32 step;

    switch (D_1F8001D4->unk4A) {
    case 0:
        SetDispMask(0);
        D_1F8001D4->unk4C = 0;
        D_1F8001D4->unk4A++;
        /* fall through */
    case 1:
        if (!D_1F8001CC) {
            func_80016C4C(0, 0, 0);
            D_1F8001D4->unk4A++;
        }
        break;
    case 2:
        func_800E7DA4();
        SetDispMask(1);
        func_80020AF0(0);
#ifdef VERSION_EU
        D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
        func_800E889C(48, 208, 1);
#else
        func_800E889C(48, 192, 1);
#endif
        TITLE_SELECTION = 0;
        TITLE_POSITION = D_80076E80[TITLE_SELECTION];
        TITLE_TARGET = D_80076E80[TITLE_SELECTION];
        STARTUP_TIMER(D_1F8001D4) = 972;
        D_1F8001D4->unk4A++;
        break;
    case 3:
        task = D_1F8001D4;
        D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
        if (--STARTUP_TIMER(task) <= 0) {
            task->unk4A++;
        }
        func_800E7DDC(paused);
        if (D_8009C9D8[0]) {
            STARTUP_TIMER(D_1F8001D4) = 972;
        }
        switch (D_1F8001D4->unk4C) {
        case 0:
            if ((D_1F8001FC & 0x80) && TITLE_SELECTION != 0) {
                TITLE_SELECTION--;
                TITLE_TARGET = D_80076E80[TITLE_SELECTION];
                D_1F8001D4->unk4C++;
                func_8001FFE8(8);
            }
            if ((D_1F8001FC & 0x20) && TITLE_SELECTION < 2) {
                TITLE_SELECTION++;
                TITLE_TARGET = D_80076E80[TITLE_SELECTION];
                D_1F8001D4->unk4C++;
                func_8001FFE8(8);
            }
            if (D_1F8001FC & 0x4008) {
                func_80020C00(0);
                switch (TITLE_SELECTION) {
                case 0:
                    D_1F8001D4->pad50[0x18] = 0;
                    func_800204E0(10, 10);
                    func_800172C4((int)func_8001A51C);
                    break;
                case 1:
                    D_1F8001D4->pad50[0x18] = 1;
                    func_800204E0(10, 10);
                    func_800172C4((int)func_8001A51C);
                    break;
                case 2:
                    STARTUP_STATE(D_1F8001D4) = 2;
                    D_1F8001D4->unk4A = 0;
                    func_800204E0(10, 10);
                    break;
                }
            }
            break;
        case 1:
            if (TITLE_POSITION != TITLE_TARGET) {
                step = TITLE_POSITION < TITLE_TARGET ? 4 : -4;
                TITLE_POSITION += step;
                if (TITLE_TARGET == TITLE_POSITION) {
                    D_1F8001D4->unk4C--;
                }
            }
            break;
        }
#ifdef VERSION_EU
        func_800E889C(48, 208, 1);
        if (D_1F8001F8 & 32) {
#if defined(VERSION_EU_SLOT_1)
            func_800E889C(8, 160, 0);
#elif defined(VERSION_EU_SLOT_2) || defined(VERSION_EU_SLOT_7) || defined(VERSION_EU_SLOT_8)
            func_800E889C(32, 160, 0);
#elif defined(VERSION_EU_SLOT_3)
            func_800E889C(24, 160, 0);
#elif defined(VERSION_EU_SLOT_6)
            func_800E889C(48, 160, 0);
#else
            func_800E889C(56, 160, 0);
#endif
        }
#else
        func_800E889C(48, 192, 1);
        if (D_1F8001F8 & 32) {
            func_800E889C(56, 144, 0);
        }
#endif
        func_800E8E78(TITLE_POSITION, TITLE_SELECTION);
        func_8001F6D4();
        break;
    case 4:
        func_80020C00(0);
        *paused = 0;
        STARTUP_STATE(D_1F8001D4) = 3;
        D_1F8001D4->unk4A = 0;
        break;
    }
#endif
}

void func_800E75C4(void);
s32 func_800E75CC(void);
s32 func_800E7960(void);
s32 func_800E7A48(void);

/* Load the options overlay, run the menu and reload the startup resources. */
void func_8001A328(void) {
    D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
    switch (D_1F8001D4->unk4A) {
    case 0:
        func_80020C00(0);
        SetDispMask(0);
        D_1F8001CE = 0;
#ifdef VERSION_JP
        func_8002073C(8);
#else
        func_800223A0(3);
        func_800222B8(8, 1);
#endif
        D_1F8001D4->unk4A++;
        break;
    case 1:
        if (D_1F8001CE) {
            SetDispMask(1);
            func_800E75C4();
            func_80020AF0(0);
            D_1F8001D4->unk4C = 0;
            D_1F8001D4->unk4A++;
        }
        break;
    case 2:
        switch (D_1F8001D4->unk4C) {
        case 0:
            D_1F8001D4->unk4E = 0;
            D_1F8001D4->unk4C++;
            /* fall through */
        case 1:
            if (func_800E75CC()) {
                D_1F8001D4->unk4A++;
            }
            break;
        case 2:
            func_800E7960();
            break;
#ifndef VERSION_JP
        case 3:
            func_800E7A48();
            break;
#endif
        }
        break;
    case 3:
        func_80020C00(0);
        SetDispMask(0);
        D_1F8001CE = 0;
#ifdef VERSION_JP
        func_8002073C(2);
#else
        func_800223A0(2);
        func_800222B8(2, 1);
#endif
        D_1F8001D4->unk4A++;
        break;
    case 4:
        if (D_1F8001CE) {
            STARTUP_STATE(D_1F8001D4) = 4;
            D_1F8001D4->unk4A = 0;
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

