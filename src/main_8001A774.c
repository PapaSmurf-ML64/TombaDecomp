#include "common.h"
#include "script.h"

extern s32 D_8007912C[];
extern u8 D_80077FA8;
s32 func_80020778(s16);
extern s32 func_80020EEC(s32, s32);
s32 func_80021D70(s32);
extern void func_80021340(void);
extern void func_8006E048(void);
extern void SsEnd(void);
extern void SpuSetKey(s32, s32);
extern void SsSeqSetVol(s16, s16, s16);
extern u8 D_8007775C[];
extern s16 D_80078F80[];
extern u8 D_800791A0[][8];
extern s32 SpuReserveReverbWorkArea(s32);
extern s32 SpuSetReverbDepth(void *);
extern u32 SpuSetReverbVoice(s32, u32);
extern s32 func_8001FF28(s32);
extern s16 D_800A3030[];
extern s16 D_800A2790, D_8009B074, D_8009B078;
extern u8 D_1F8001CF;
extern void func_8001758C(void);
extern u8 D_800778E4[], D_800778E5[];
extern Frame8 *D_80077AEC[];
typedef struct { s32 a, b; } IntPair;
extern IntPair D_8009E748[];
extern s32 D_1F800298, D_1F8002AC, D_1F800200;
extern s32 D_80078EB0[];
extern u16 D_800A2818, D_8009C9F8;
/* Keep the transition flag and mode stores ordered. */
extern volatile u8 D_800A3941;
extern volatile u16 D_800A3952, D_800A3956;
extern u16 D_800A3954;
extern u16 D_1F8003B8, D_1F8003BA;
extern u8 D_8009E438[];
extern s16 D_800A3050[], D_8009BC48[];
extern s16 D_8009BC28[];
extern u8 D_800B3188[], D_800C3188[], D_800D3188[], D_800D5188[];

extern u8 D_8009BCDC, D_8009BCCF;
#ifdef VERSION_JP
extern u8 D_80071694[];
void func_800222B8(s32);
#else
void func_800223A0(s32);
void func_800222B8(s32, s32);
#endif
void func_80020FAC(void);
s32 func_800E9438(void);
void func_800E9EF8(void);

/* Load and update the post-title menu, then resume the game or restart the task. */
void func_8001A774(void) {
    s32 result;

    switch (D_1F8001D4->mode) {
    case 0:
        SetDispMask(0);
#ifndef VERSION_JP
        func_80028CE4();
        D_1F8001CE = 0;
        func_800223A0(3);
        func_800222B8(5, 1);
#else
        D_1F8001CE = 0;
        func_800222B8(5);
#endif
        D_1F8001D4->mode++;
        break;
    case 1:
        if (D_1F8001CE) {
            func_8001821C();
            /* Publish the menu mode before preparing playback. */
            do {
                D_800A3952 = 5;
            } while (0);
            func_80020AF0(0);
            SetDispMask(1);
            D_1F8001D4->mode++;
        }
        break;
    case 2:
        D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
        result = func_800E9438();
        if (result == 1) {
            D_1F8001D4->mode++;
        } else if (result == -1) {
            D_1F8001D4->mode = 4;
        }
        func_800E9EF8();
        func_8001F6D4();
        break;
    case 3:
        D_8009BCDC = 0;
        D_8009BCCF = 0;
        func_80020C00(0);
        *(u16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
        D_1F8001D4->mode = 1;
        D_1F8001D4->exitRequest = 0;
        D_1F8001D4->step = 0;
        break;
    case 4:
        func_80020C00(0);
        D_1F8001D0 = 0;
        *(u16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
        D_1F8001D4->mode = 0;
        D_1F8001D4->exitRequest = 0;
        D_1F8001D4->step = 0;
        func_800172C4((int)func_80019844);
        break;
    }
}

extern void func_8001A9F0(void), func_8001AC00(void), func_8001D2F0(void), func_8001D480(void);
/* Dispatch on the current thread context mode (unk4A). */
void func_8001A954(void)
{
    switch (D_1F8001D4->mode) {
    case 0: func_8001A9F0(); break;
    case 1: func_8001AC00(); break;
    case 2: func_8001D2F0(); break;
    case 3: func_8001D480(); break;
    }
}

extern u8 D_1F8001B4;
extern u16 D_8009C610, D_8009C612, D_8009C614;
void func_8001CE80(s16 flags);
void func_8001CA84(void);

/* Load the initial stage and movie, handle skip input and select the first game mode. */
void func_8001A9F0(void) {
    u8 *flag;

    switch (D_1F8001D4->exitRequest) {
#ifdef VERSION_JP
    case 0:
        if (D_1F8001B4) {
            D_1F8001D4->exitRequest = 5;
        } else {
            D_8009EB4C = 0;
            D_1F8001CE = 0;
            func_8001CE80(1);
            D_1F8001D4->exitRequest++;
        }
        break;
    case 1:
        func_8001CA84();
        if (D_1F8001CE) {
            D_1F8001D4->exitRequest++;
        }
        break;
    case 2:
        D_1F8001CC = 1;
        D_1F8001CD = 1;
        func_80017154(1, func_8001F1C0);
        D_1F8001D4->exitRequest++;
        break;
    case 3:
        if (!D_1F8001CC) {
            D_1F8001D4->exitRequest = 5;
        } else if (D_1F8001FC & 0x800) {
            D_1F8001D3 = 1;
            D_1F8001D4->exitRequest = 4;
        }
        break;
    case 4:
        if (!D_1F8001CC) {
            D_1F8001D4->exitRequest = 5;
        }
        break;
    case 5:
#else
    case 0:
        func_800222B8(9, 1);
        D_1F8001D4->exitRequest++;
        break;
    case 1:
        if (D_1F8001CE) {
            D_1F8001D4->exitRequest++;
        }
        break;
    case 2:
        if (D_1F8001B4) {
            D_1F8001D4->exitRequest = 7;
        } else {
            D_8009EB4C = 0;
            D_1F8001CE = 0;
            func_8001CE80(1);
            D_1F8001D4->exitRequest++;
        }
        break;
    case 3:
        func_8001CA84();
        if (D_1F8001CE) {
            D_1F8001D4->exitRequest++;
        }
        break;
    case 4:
        D_1F8001CC = 1;
        D_1F8001CD = 1;
        func_80017154(1, func_8001F1C0);
        D_1F8001D4->exitRequest++;
        break;
    case 5:
        if (!D_1F8001CC) {
            D_1F8001D4->exitRequest = 7;
        } else if (D_1F8001FC & 0x4008) {
            D_1F8001D3 = 1;
            D_1F8001FC = 0;
            D_1F8001D4->exitRequest = 6;
        }
        break;
    case 6:
        if (!D_1F8001CC) {
            D_1F8001D4->exitRequest = 7;
        }
        break;
    case 7:
#endif
        flag = &D_8009BCDC;
        *flag = 1;
        /* Keep the initial mode store ahead of the startup flag check. */
        do {
            D_1F8001D4->exitRequest = 1;
        } while (0);
        if (D_1F8001B4) {
            D_1F8001D4->exitRequest = 0;
            *flag = 0;
        }
        D_1F8001D4->mode = 1;
        D_1F8001D4->step = 0;
        do {
            D_8009C610 = D_8009BCC8;
            D_8009C612 = D_8009BCCA;
            D_8009C614 = D_8009BCEA;
        } while (0);
        break;
    }
}

void func_8001B0A4(void);
void func_8001D6C0(void);
void func_8001DFD4(void);
void func_8001B5A8(void);
void func_8001B944(void);
extern u8 D_1F8001C2;
void func_8001B2B4(void);
void func_8001B780(void);
void func_8001BB1C(void);
void func_8001C104(void);
void func_8001C434(void);
void func_8001C75C(void);
void func_8001CFCC(void);
void func_8001D29C(void);

/* Dispatch the active game mode and apply a pending transition once loading finishes. */
void func_8001AC00(void) {
    s16 pending;

    switch (D_1F8001D4->exitRequest) {
    case 0: func_8001B0A4(); break;
    case 1: func_8001B2B4(); break;
    case 2: func_8001B780(); break;
    case 3: func_8001BB1C(); break;
    case 4: func_8001C104(); break;
    case 5: func_8001C434(); break;
    case 6: func_8001C75C(); break;
    case 7: func_8001CFCC(); break;
    case 8: func_8001D29C(); break;
    }
    pending = D_1F8001DC;
    if (pending >= 0 && D_1F8001CE) {
        D_1F8001D4->exitRequest = pending;
        D_1F8001D4->step = D_1F8001DE;
        D_1F8001DC = -1;
    }
}

/* Advance context sub-state, reset all pools, clear D_1F8001CF. */
void func_8001AD1C(void) { D_1F8001D4->step++; func_8001758C(); D_1F8001CF = 0; }

extern s8 D_8009B6A8;
extern u16 D_8007B290;
extern u8 D_800A1588[];
s32 sprintf(char *, const char *, ...);
void func_8001CF7C(void);

/* Display the stage and area selector, then continue or load the selected location. */
void func_8001AD58(void) {
    u16 *stage;
    u8 *loaded;
    s16 request;
    /* Keep the table index in v0 while updating the selected area. */
    register u16 stageIndex __asm__("$2");

    if (!((u8 *)D_1F8001D4)[0x68] && D_1F8001B4) {
#ifdef VERSION_JP
        if (D_1F8001FC & 0x1000) {
            D_8009B6A8 = (D_8009B6A8 - 1) & 1;
        }
        if (D_1F8001FC & 0x4000) {
            D_8009B6A8 = (D_8009B6A8 + 1) & 1;
        }
        if (D_8009B6A8) {
            if (D_1F8001FC & 0x8000) {
                u16 *value = &D_8009BCCA;
                if ((s16)--*value <= 0) {
                    *value = 0;
                }
            } else if (D_1F8001FC & 0x2000) {
                u16 *value = &D_8009BCCA;
                stageIndex = D_8009BCC8;
                if (++*value > (u16)D_8007B294[stageIndex] - 1) {
                    *value = D_8007B294[stageIndex] - 1;
                }
            }
        } else {
            if (D_1F8001FC & 0x8000) {
                u16 *value = &D_8009BCC8;
                if ((s16)--*value <= 0) {
                    *value = 0;
                }
            } else if (D_1F8001FC & 0x2000) {
                /* Load the maximum into v1 before storing the increment through a0. */
                register u16 *value __asm__("$4") = &D_8009BCC8;
                register u16 maximum __asm__("$3") = D_8007B290;
                if (maximum < ++*value) {
                    *value = maximum;
                }
            }
        }
#else
        if (D_1F8001FC & 0x10) {
            D_8009B6A8 = (D_8009B6A8 - 1) & 1;
        }
        if (D_1F8001FC & 0x40) {
            D_8009B6A8 = (D_8009B6A8 + 1) & 1;
        }
        if (D_8009B6A8) {
            if (D_1F8001FC & 0x80) {
                u16 *value = &D_8009BCCA;
                if ((s16)--*value <= 0) {
                    *value = 0;
                }
            } else if (D_1F8001FC & 0x20) {
                u16 *value = &D_8009BCCA;
                stageIndex = D_8009BCC8;
                if (++*value > (u16)D_8007B294[stageIndex] - 1) {
                    *value = D_8007B294[stageIndex] - 1;
                }
            }
        } else {
            if (D_1F8001FC & 0x80) {
                u16 *value = &D_8009BCC8;
                if ((s16)--*value <= 0) {
                    *value = 0;
                }
            } else if (D_1F8001FC & 0x20) {
                /* Load the maximum into v1 before storing the increment through a0. */
                register u16 *value __asm__("$4") = &D_8009BCC8;
                register u16 maximum __asm__("$3") = D_8007B290;
                if (maximum < ++*value) {
                    *value = maximum;
                }
            }
        }
#endif
        stage = &D_8009BCC8;
        sprintf((char *)D_800A1588, "AREA SELECT = %02d", *stage);
        func_80023AA4(32, 96, 0, D_800A1588);
        sprintf((char *)D_800A1588, "SECTION SELECT = %02d", D_8009BCCA);
        func_80023AA4(32, 104, 0, D_800A1588);
        sprintf((char *)D_800A1588, "*");
        func_80023AA4(24, (D_8009B6A8 + 12) * 8, (D_1F8001F6 & 12) >> 2, D_800A1588);
        D_8009C0FC = *stage;
        D_8009C0FE = D_8009BCCA;
        D_8009C108 = D_8009BCEA;
#ifdef VERSION_JP
        if (!(D_1F8001FC & 0x820)) {
            return;
        }
#else
        if (!(D_1F8001FC & 0x2008)) {
            return;
        }
#endif
        if (*stage < 2 && D_8009BCCA != 0) {
            ((u8 *)&D_8009BCA0)[0x49] = 1;
        }
        if (*(s32 *)&D_8009BCC8) {
            D_8009C10E = 255;
            D_8009C617 = 1;
        }
    }
    loaded = &D_8009BCDC;
    request = 1;
    if (!*loaded) {
        *loaded = 1;
    } else if (D_8009BCC8 == D_8009C610) {
        if (D_8009BCCA == D_8009C612) {
            func_8001CF7C();
            return;
        }
        request = 0;
    }
    func_8001CE80(request);
    D_8009EB4C = 0;
    D_1F8001D4->step++;
}

/* Run mode 0, including stage selection and the timed transition to a new area. */
void func_8001B0A4(void) {
    u8 *loaded;
    s16 request;

    switch (D_1F8001D4->step) {
#ifdef VERSION_JP
    case 0:
        D_1F8001D4->step++;
        func_8001758C();
        D_1F8001CF = 0;
        break;
    case 1:
        func_8001AD58();
        break;
    case 3:
        func_80020FAC();
        D_1F8001D4->step++;
        func_8001758C();
        D_1F8001CF = 0;
        *(s16 *)&D_1F8001D4->pad50[0xE] = 120;
        break;
    case 4:
        func_80023AA4(0x60, 0x60, 0, "TRY AGAIN...");
        if (--*(s16 *)&D_1F8001D4->pad50[0xE] != 0) {
            break;
        }
        loaded = &D_8009BCDC;
        request = 1;
        if (!*loaded) {
            *loaded = 1;
        } else if (D_8009BCC8 == D_8009C610) {
            if (D_8009BCCA == D_8009C612) {
                func_8001CF7C();
                break;
            }
            request = 0;
        }
        func_8001CE80(request);
        D_8009EB4C = 0;
        D_1F8001D4->step++;
        break;
    case 2:
    case 5:
        func_8001CA84();
        break;
#else
    case 0:
        func_800222B8(9, 1);
        D_1F8001D4->step++;
        break;
    case 1:
        if (D_1F8001CE) {
            D_1F8001D4->step++;
        }
        break;
    case 2:
        D_1F8001D4->step++;
        func_8001758C();
        D_1F8001CF = 0;
        break;
    case 3:
        func_8001AD58();
        break;
    case 5:
        func_80020FAC();
        D_1F8001D4->step++;
        func_8001758C();
        D_1F8001CF = 0;
        *(s16 *)&D_1F8001D4->pad50[0xE] = 120;
        *(s16 *)&D_1F8001D4->pad50[0x14] = 0;
        break;
    case 6:
        *(s16 *)&D_1F8001D4->pad50[0x14] = (*(s16 *)&D_1F8001D4->pad50[0x14] + 12) & 255;
        func_80023E44(*(s16 *)&D_1F8001D4->pad50[0x14]);
        if (--*(s16 *)&D_1F8001D4->pad50[0xE] != 0) {
            break;
        }
        loaded = &D_8009BCDC;
        request = 1;
        if (!*loaded) {
            *loaded = 1;
        } else if (D_8009BCC8 == D_8009C610) {
            if (D_8009BCCA == D_8009C612) {
                func_8001CF7C();
                break;
            }
            request = 0;
        }
        func_8001CE80(request);
        D_8009EB4C = 0;
        D_1F8001D4->step++;
        break;
    case 4:
    case 7:
        func_8001CA84();
        break;
#endif
    }
}

extern u8 D_1F8001BB;

/* Initialize mode 1 and route frame completion to a stage restart or mode 8. */
void func_8001B2B4(void) {
    u32 *counter;
    volatile u16 *held;
    u8 *remaining;
    STask *ctx = D_1F8001D4;

    switch (D_1F8001D4->step) {
    case 0:
        func_8001758C();
        func_80017AE0();
        D_1F8001CF = 1;
        D_1F8001D4->step++;
        func_800243E8();
        func_800246B0();
#ifdef VERSION_JP
        if (D_8009BCC8 == 6 && D_8009BCCA < 2) {
            func_8011AF40();
        } else {
            func_80028EF4();
        }
#else
        if (*(s32 *)&D_8009BCC8 == 6) {
            func_8011AF40();
        } else {
            func_80028EF4();
        }
#endif
        func_80059F7C();
        if (D_8009BCCF != 1) {
            func_8002065C();
        }
        D_8009C9DC = 0;
        D_8009C9D8[0] = D_8009C9DC;
        D_1F8001FC = 0;
        ((u8 *)&D_8009BCA0)[0x49] = 1;
        break;
    case 1:
        counter = &D_8009BCD0;
        *counter = *counter + 1;
        func_8001B5A8();
        if (D_8009BCA0.unk0 == 2) {
            D_1F8001D4->step++;
            func_80020C00(1);
        }
        if (D_1F8001C2) {
            held = D_8009C9D8;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                D_1F8001D4->step = 3;
            }
        }
        break;
    case 2:
        if (!D_1F8001BB) {
            remaining = &D_8009BCE8;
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
        D_8009BCD8 = D_8009BCD9;
        D_8009BCEA = 0;
        D_8009C108 = 0;
save_stage:
        D_8009BCF8 = 0;
        D_800B0770[0x5D] = 0;
        D_8009BCCF = 0;
        D_8009D6DD = 0;
        D_8009D6DE = 0;
        D_8009D6DF = 0;
        D_8009E3ED = 0;
        D_8009E3EE = 0;
        D_8009E3EF = 0;
        D_8009C610 = D_8009BCC8;
        D_8009C612 = D_8009BCCA;
        D_8009C614 = D_8009BCEA;
        break;
    case 3:
        D_8009D6DD = 0;
        D_8009D6DE = 0;
        D_8009D6DF = 0;
        D_8009E3ED = 0;
        D_8009E3EE = 0;
        D_8009E3EF = 0;
        D_1F8001D4->exitRequest = 8;
        D_1F8001D4->step = 0;
        break;
    }
}

/* Process the mode 1 input shortcut before updating the frame. */
void func_8001B5A8(void) {
    D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
    if (D_1F8001C6 == 2) {
        if (!D_1F8001CC) {
            D_1F8001C6 = 0;
#ifndef VERSION_JP
        } else if (D_1F8003D0 == 1) {
            if ((D_1F8001CD == 5 || D_1F8001CD == 7 || D_1F8001CD == 8) &&
                (D_1F8001FC & 0x4008)) {
                D_1F8001D3 = 1;
                D_1F8003D0 = 0;
            }
#endif
        }
    }
    func_8001D6C0();
    if (!D_1F8001C6) {
        D_1F8001F8++;
        func_80034524();
        func_80029008();
        if (!D_1F8001C6) {
            func_8003C9D4();
            func_8001DFD4();
#ifdef VERSION_JP
            func_8002DA2C();
#endif
            func_8003438C();
            func_8005A074();
            func_80055BA0();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
    if (!D_1F8001C6) {
#ifndef VERSION_JP
        func_8002DA2C();
#endif
        func_8002DB3C();
    }
    if (D_1F8001C6 != 2) {
        func_80046264();
    } else {
        func_80017614();
    }
    func_8001F6D4();
}

/* Initialize mode 2, run each frame and allow the held-button exit. */
void func_8001B780(void) {
    volatile u16 *held;
    u32 *counter;
    u8 unused[8]; /* Preserve the original frame size. */

    switch (D_1F8001D4->step) {
    case 0:
        func_8001758C();
        func_80017AE0();
        D_1F8001CF = 1;
        func_800243E8();
        func_800246B0();
        func_80059F7C();
        func_80028EF4();
#ifdef VERSION_JP
        D_800B0770[0] = 0;
        if (D_8009BCCF != 1 || *(s32 *)&D_8009BCC8 == 0x30000) {
            func_8002065C();
        }
        D_1F8001D4->step++;
#else
        D_800B0770[0] = 2;
        if (D_8009BCCF != 1 || *(s32 *)&D_8009BCC8 == 0x30000) {
            func_8002065C();
        }
        /* Keep the step update ahead of the held-button reset. */
        do {
            D_1F8001D4->step++;
            D_1F8001FC = 0;
        } while (0);
        D_8009C9DC = 0;
        D_8009C9D8[0] = D_8009C9DC;
#endif
        break;
    case 1:
        counter = &D_8009BCD0;
        *counter = *counter + 1;
        func_8001B944();
        if (D_1F8001C2) {
            held = D_8009C9D8;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                D_1F8001D4->step = 2;
            }
        }
        break;
    case 2:
        D_8009D6DD = 0;
        D_8009D6DE = 0;
        D_8009D6DF = 0;
        D_8009E3ED = 0;
        D_8009E3EE = 0;
        D_8009E3EF = 0;
        D_1F8001D4->exitRequest = 8;
        D_1F8001D4->step = 0;
        break;
    }
}

/* Save mode 2 and enter menu 6 on a pending request, then run the frame. */
void func_8001B944(void) {
    D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
    if (D_1F8001C6 == 2 && !D_1F8001CC) {
        D_1F8001C6 = 0;
    }
    func_8001D6C0();
    if (D_8009C10B[0] == 255) {
        u16 mode, step;
        STask *ctx = D_1F8001D4;

        D_8009C10B[0] = 0;
        mode = ctx->exitRequest;
        step = ctx->step;
        /* Keep both saved task reads ahead of the menu setup stores. */
        do {
            D_800A3952 = 6;
            D_800A3954 = 0;
            D_800A3956 = 0;
            D_800A3940[0] = 0;
            ctx->exitRequest = 3;
        } while (0);
        ctx->step = 0;
        D_1F8003B8 = mode;
        D_1F8003BA = step;
    }
    if (!D_1F8001C6) {
        D_1F8001F8++;
        func_80034524();
        func_80029008();
        if (!D_1F8001C6) {
            func_8003C9D4();
            func_8003438C();
            func_8001DFD4();
#ifdef VERSION_JP
            func_8002DA2C();
            func_8002DB3C();
#endif
            func_8005A074();
            func_80055BA0();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
#ifndef VERSION_JP
    if (!D_1F8001C6) {
        func_8002DA2C();
        func_8002DB3C();
    }
#endif
    if (D_1F8001C6 != 2) {
        func_80046264();
    } else {
        func_80017614();
    }
    func_8001F6D4();
}

extern u8 D_8009B000, D_8009B004, D_8009B008;
extern s16 *D_80076FAC[];
void StoreImage(void *, void *);
void FlushCache(void);
void func_8001BF90(void);

/* Save two VRAM regions and the background color around a menu overlay. */
void func_8001BB1C(void) {
    DrawEnvBuf env;
    TileRect rect;
    u16 mode;
    s32 file;

    switch (D_1F8001D4->step) {
    case 0: {
#ifdef VERSION_JP
        D_1F8001CF = 1;
        ((u8 *)D_1F8001D4)[0x6A] = 0;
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
        D_8009B000 = env.unk16[3];
        D_8009B004 = env.unk16[4];
        D_8009B008 = env.unk16[5];
        D_1F8001D4->step++;
#else
        /* Pair the menu colors with the later task and blue values in the same registers. */
        register u8 r __asm__("a0");
        register u8 g __asm__("v1");
        register u8 b __asm__("v0");
        register STask *task __asm__("a0");
        register u8 blue __asm__("v1");
        register u16 step __asm__("v0");
        u8 red, green;

        D_1F8001CF = 1;
        ((u8 *)D_1F8001D4)[0x6A] = 0;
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
        D_8009D6DD = r;
        D_8009E3ED = r;
        task = D_1F8001D4;
        g = 200;
        D_8009D6DE = g;
        D_8009E3EE = g;
        blue = env.unk16[5];
        b = 192;
        D_8009D6DF = b;
        D_8009E3EF = b;
        step = task->step;
        D_8009B000 = red;
        D_8009B004 = green;
        D_8009B008 = blue;
        task->step = step + 1;
#endif
        break;
    }
    case 1:
        D_1F8001CE = 0;
        switch (*(s16 *)&D_800A3952) {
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
        D_1F8001D4->step++;
        break;
    case 2:
        if (D_1F8001CE) {
#ifndef VERSION_JP
            EnterCriticalSection();
            FlushCache();
            ExitCriticalSection();
#endif
            mode = *(u16 *)&D_800A3952;
            func_8001821C();
            *(u16 *)&D_800A3952 = mode;
            SetDispMask(1);
            D_1F8001D4->step++;
        }
        break;
    case 3:
        func_8001BF90();
#ifdef VERSION_JP
        if (D_1F8001C2 && (D_8009C9D8[0] & 0x800) && (D_8009C9D8[0] & 8)) {
#else
        if (D_1F8001C2 && (D_8009C9D8[0] & 8) && (D_8009C9D8[0] & 0x800)) {
#endif
            D_1F8001D4->step = 6;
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
            savedR = D_8009B000;
            savedG = D_8009B004;
        } while (0);
        do {
            stage = D_8009BCC8;
            offset = D_8009EBA0;
            savedB = D_8009B008;
        } while (0);
        do {
            stage += offset;
            D_8009D6DD = savedR;
            D_8009E3ED = savedR;
        } while (0);
        do {
            area = D_8009BCCA;
            stage <<= 2;
            D_8009D6DE = savedG;
            D_8009D6DF = savedB;
            D_8009E3EE = savedG;
            D_8009E3EF = savedB;
        } while (0);
        do {
            file = (*(s16 **)((u8 *)D_80076FAC + stage))[area];
        } while (0);
        D_1F8001CE = 0;
#else
        /* The single-pass blocks interleave the file lookup with the display writes. */
        do {
            savedR = D_8009B000;
            savedG = D_8009B004;
            savedB = D_8009B008;
        } while (0);
        do {
            stage = D_8009BCC8;
            offset = D_8009EBA0;
            D_1F8001CE = 0;
        } while (0);
        do {
            stage += offset;
            D_8009D6DD = savedR;
            D_8009E3ED = savedR;
        } while (0);
        do {
            area = D_8009BCCA;
            stage <<= 2;
            D_8009D6DE = savedG;
            D_8009D6DF = savedB;
            D_8009E3EE = savedG;
            D_8009E3EF = savedB;
        } while (0);
        file = (*(s16 **)((u8 *)D_80076FAC + stage))[area];
#endif
    }
load:
#ifdef VERSION_JP
        func_800222B8(file);
#else
        func_800222B8(file, 1);
#endif
        D_1F8001D4->step++;
        break;
    case 5:
        if (D_1F8001CE) {
#ifndef VERSION_JP
            EnterCriticalSection();
            FlushCache();
            ExitCriticalSection();
#endif
            SetDispMask(1);
            D_1F8001C6 = 0;
            D_1F8001D4->exitRequest = D_1F8003B8;
            D_1F8001D4->step = D_1F8003BA;
        }
        break;
    case 6:
        D_1F8001D4->exitRequest = 8;
        D_1F8001D4->step = 0;
        break;
#ifndef VERSION_JP
    case 7:
        D_8009BCDC = 0;
        D_8009BCCF = 0;
        func_80020C00(0);
        D_8009D6DD = 0;
        D_8009D6DE = 0;
        D_8009D6DF = 0;
        D_8009E3ED = 0;
        D_8009E3EE = 0;
        D_8009E3EF = 0;
        ((u8 *)D_1F8001D4)[0x68] = 1;
        *(u16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
        D_1F8001D4->mode = 1;
        D_1F8001D4->exitRequest = 0;
        D_1F8001D4->step = 0;
        break;
#endif
    }
}

s32 func_800EEBBC(void);
void func_800EEE84(void);

/* Run the active menu overlay, draw it while active, and advance the exit step. */
void func_8001BF90(void) {
    s32 result;
#ifndef VERSION_JP
    s16 mode;
#endif
    /* Keep the primitive address mask in the first argument register for mode 7. */
    register u32 mask __asm__("$4") = 0xFFFFFF;

    D_1F8001F8++;
    D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & mask);
    /* The active overlay must select a mode in 0..7 to supply a result. */
    switch (*(s16 *)&D_800A3952) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
        result = func_800EEBBC();
#ifdef VERSION_JP
        func_800EEE84();
#else
        if (!result) {
            func_800EEE84();
        }
#endif
        break;
    case 4:
    case 5:
        result = func_800E9438();
#ifdef VERSION_JP
        func_800E9EF8();
#else
        if (!result) {
            func_800E9EF8();
        }
#endif
        break;
    case 7:
#ifdef VERSION_JP
        result = func_800ECED8(mask);
        func_800ED0B8();
#else
        result = func_800ECED8(mask);
        if (!result) {
            func_800ED0B8();
        }
#endif
        break;
    }
#ifdef VERSION_JP
    if (result == 2) {
        SetDispMask(0);
        D_1F8001D4->step = 1;
    } else if (result) {
        D_1F8001D4->step++;
    }
#else
    mode = *(s16 *)&D_800A3952;
    if (mode == 5 && result == 1) {
        D_1F8001D4->step = 7;
    } else if (mode != 5 && result == 2) {
        SetDispMask(0);
        D_1F8001D4->step = 1;
    } else if (result) {
        D_1F8001D4->step++;
    }
#endif
    func_8001F6D4();
}

extern volatile u16 D_8009C9DC;
void func_8001C2E8(void);
void func_8001C618(void);
void func_8001C940(void);

/* Run the info task with its kind-5 actor. */
void func_8001C104(void) {
    Obj *obj;
    s32 padding[2]; /* Preserve the original stack frame. */
    /* Keep the frame counter address live across the increment. */
    register u32 *counter __asm__("$2");
    volatile u16 *held;

    switch (D_1F8001D4->step) {
    case 0:
        func_8001758C();
        func_80017AE0();
        func_800243E8();
        func_800246B0();
        func_80059F7C();
        func_80028EF4();
        D_800B0770[0] = 0;
        D_1F8001CF = 1;
        if (D_8009BCCF != 1) {
            func_8002065C();
        }
        D_1F8001D4->step++;
        obj = (Obj *)func_80018614();
        if (obj) {
            obj->active = 1;
            obj->type = 5;
            obj->subtype = 0;
            obj->x.h.i = 0;
            obj->y.h.i = 0;
            obj->z.h.i = 0;
        }
#ifndef VERSION_JP
        D_8009C9DC = 0;
        D_8009C9D8[0] = D_8009C9DC;
        D_1F8001FC = 0;
#endif
        break;
    case 1:
        counter = &D_8009BCD0;
        *counter = *counter + 1;
        func_8001C2E8();
        if (D_1F8001C2) {
            held = D_8009C9D8;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                D_1F8001D4->step = 3;
            }
        }
        break;
    case 2:
    case 3:
        D_8009D6DD = 0;
        D_8009D6DE = 0;
        D_8009D6DF = 0;
        D_8009E3ED = 0;
        D_8009E3EE = 0;
        D_8009E3EF = 0;
        D_1F8001D4->exitRequest = 8;
        D_1F8001D4->step = 0;
        break;
    }
}

/* Update one frame with the info overlay. */
void func_8001C2E8(void) {
    D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
    func_8001D6C0();
    if (!D_1F8001C6) {
        D_1F8001F8++;
        func_80034524();
        if (!D_1F8001C6) {
            func_8003C9D4();
            func_8001DFD4();
#ifdef VERSION_JP
            func_8002DB3C();
#endif
            func_8005A074();
            func_800EB804();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
    if (!D_1F8001C6) {
#ifdef VERSION_JP
        func_800EAED4();
        func_8003438C();
#else
        func_8002DB3C();
        if (!D_1F8001C6) {
            func_800EAED4();
            func_8003438C();
        }
#endif
    }
    if (D_1F8001C6 != 2) {
        func_80046264();
    } else {
        func_80017614();
    }
    func_8001F6D4();
}

/* Run the info2 task with its kind-10 actor. */
void func_8001C434(void) {
    Obj *obj;
    s32 padding[2]; /* Preserve the original stack frame. */
    /* Keep the frame counter address live across the increment. */
    register u32 *counter __asm__("$2");
    volatile u16 *held;

    switch (D_1F8001D4->step) {
    case 0:
        func_8001758C();
        func_80017AE0();
        func_800243E8();
        func_800246B0();
        func_80059F7C();
        func_80028EF4();
        D_800B0770[0] = 0;
        D_1F8001CF = 1;
        if (D_8009BCCF != 1) {
            func_8002065C();
        }
        D_1F8001D4->step++;
        obj = (Obj *)func_80018614();
        if (obj) {
            obj->active = 1;
            obj->type = 10;
            obj->subtype = 0;
            obj->x.h.i = 0;
            obj->y.h.i = 0;
            obj->z.h.i = 0;
        }
#ifndef VERSION_JP
        D_8009C9DC = 0;
        D_8009C9D8[0] = D_8009C9DC;
        D_1F8001FC = 0;
#endif
        break;
    case 1:
        counter = &D_8009BCD0;
        *counter = *counter + 1;
        func_8001C618();
        if (D_1F8001C2) {
            held = D_8009C9D8;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                D_1F8001D4->step = 3;
            }
        }
        break;
    case 2:
    case 3:
        D_8009D6DD = 0;
        D_8009D6DE = 0;
        D_8009D6DF = 0;
        D_8009E3ED = 0;
        D_8009E3EE = 0;
        D_8009E3EF = 0;
        D_1F8001D4->exitRequest = 8;
        D_1F8001D4->step = 0;
        break;
    }
}

/* Update one frame with the info2 overlay. */
void func_8001C618(void) {
    D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
    func_8001D6C0();
    if (!D_1F8001C6) {
        D_1F8001F8++;
        func_80034524();
        if (!D_1F8001C6) {
            func_8001DFD4();
#ifdef VERSION_JP
            func_8002DB3C();
#endif
            func_8005A074();
            func_800ECEEC();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
    if (!D_1F8001C6) {
#ifdef VERSION_JP
        func_800EC588();
        func_8003438C();
#else
        func_8002DB3C();
        if (!D_1F8001C6) {
            func_800EC588();
            func_8003438C();
        }
#endif
    }
    if (D_1F8001C6 != 2) {
        func_80046264();
    } else {
        func_80017614();
    }
    func_8001F6D4();
}

/* Run the info3 task with its kind-13 actor. */
void func_8001C75C(void) {
    Obj *obj;
    s32 padding[2]; /* Preserve the original stack frame. */
    /* Keep the frame counter address live across the increment. */
    register u32 *counter __asm__("$2");
    volatile u16 *held;

    switch (D_1F8001D4->step) {
    case 0:
        func_8001758C();
        func_80017AE0();
        func_800243E8();
        func_800246B0();
        func_80059F7C();
        func_80028EF4();
        D_800B0770[0] = 0;
        D_1F8001CF = 1;
        if (D_8009BCCF != 1) {
            func_8002065C();
        }
        D_1F8001D4->step++;
        obj = (Obj *)func_80018614();
        if (obj) {
            obj->active = 1;
            obj->type = 13;
            obj->subtype = 0;
            obj->x.h.i = 0;
            obj->y.h.i = 0;
            obj->z.h.i = 0;
        }
#ifndef VERSION_JP
        D_8009C9DC = 0;
        D_8009C9D8[0] = D_8009C9DC;
        D_1F8001FC = 0;
#endif
        break;
    case 1:
        counter = &D_8009BCD0;
        *counter = *counter + 1;
        func_8001C940();
        if (D_1F8001C2) {
            held = D_8009C9D8;
#ifdef VERSION_JP
            if ((*held & 0x800) && (*held & 8)) {
#else
            if ((*held & 8) && (*held & 0x800)) {
#endif
                D_1F8001D4->step = 3;
            }
        }
        break;
    case 2:
    case 3:
        D_8009D6DD = 0;
        D_8009D6DE = 0;
        D_8009D6DF = 0;
        D_8009E3ED = 0;
        D_8009E3EE = 0;
        D_8009E3EF = 0;
        D_1F8001D4->exitRequest = 8;
        D_1F8001D4->step = 0;
        break;
    }
}

/* Update one frame with the info3 overlay. */
void func_8001C940(void) {
    D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
    func_8001D6C0();
    if (!D_1F8001C6) {
        D_1F8001F8++;
        func_80034524();
        if (!D_1F8001C6) {
            func_8001DFD4();
#ifdef VERSION_JP
            func_8002DA2C();
            func_8002DB3C();
#endif
            func_8005A074();
            func_800EB5B8();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
    if (!D_1F8001C6) {
#ifdef VERSION_JP
        func_8003438C();
#else
        func_8002DA2C();
        func_8002DB3C();
        if (!D_1F8001C6) {
            func_8003438C();
        }
#endif
    }
    if (D_1F8001C6 != 2) {
        func_80046264();
    } else {
        func_80017614();
    }
    func_8001F6D4();
}

void func_80023CE0(s32, s32);

/* Initialize and tick the alternating display sequence. */
void func_8001CA84(void) {
#ifdef VERSION_JP
    switch (D_8009EB4C) {
    case 0: {
        s16 *sequence = (s16 *)((u8 *)D_1F8001D4 + 0x60);

        sequence[1] = 4;
        sequence[2] = 0x60;
        sequence[0] = 0;
        sequence[3] = 0x1E;
        func_80023AA4(0x60, 0x60, 0, "NOW LOADING");
        D_8009EB4C++;
        break;
    }
    case 1: {
        s16 *sequence = (s16 *)((u8 *)D_1F8001D4 + 0x60);

        func_80023AA4(sequence[2], 0x60, sequence[0], "NOW LOADING");
        if (--*(s16 *)((u8 *)D_1F8001D4 + 0x62) == 0) {
            *(s16 *)((u8 *)D_1F8001D4 + 0x62) = 4;
            *(s16 *)((u8 *)D_1F8001D4 + 0x60) = (*(s16 *)((u8 *)D_1F8001D4 + 0x60) + 2) & 2;
        }
        if (*(s16 *)((u8 *)D_1F8001D4 + 0x66) == 0) {
            *(s16 *)((u8 *)D_1F8001D4 + 0x64) -= 2;
            if (*(s16 *)((u8 *)D_1F8001D4 + 0x64) < -0x58) {
                *(s16 *)((u8 *)D_1F8001D4 + 0x64) = 0x168;
            }
        } else {
            *(s16 *)((u8 *)D_1F8001D4 + 0x66) -= 1;
        }
        break;
    }
    }
#else
    switch (D_8009EB4C) {
    case 0: {
        s16 *sequence = (s16 *)((u8 *)D_1F8001D4 + 0x60);
        s32 pattern;

        /* Keep the pattern reload after the initialization store. */
        *(volatile s16 *)&sequence[1] = 0;
        pattern = sequence[1];
        sequence[0] = 0xF;
        sequence[2] = 0;
        func_80023CE0(pattern, 0);
        D_8009EB4C++;
        /* fall through */
    }
    case 1: {
        s16 *sequence = (s16 *)((u8 *)D_1F8001D4 + 0x60);
        s16 phase;
        s32 pattern;

        if (--sequence[0] == 0) {
            sequence[0] = 0xF;
            sequence[1] ^= 1;
        }
        sequence = (s16 *)((u8 *)D_1F8001D4 + 0x60);
        phase = (sequence[2] + 0xC) & 0xFF;
        pattern = sequence[1];
        sequence[2] = phase;
        func_80023CE0(pattern, phase);
        break;
    }
    }
#endif
}

/* Remap special stages and areas and report a change to the stage offset. */
s32 func_8001CB54(void) {
    s32 changed = 0;
    u8 *flags;
    /* Reuse the stage register for the flag byte so the offset store can use v1. */
    register u8 value __asm__("$2");
    register u16 stage __asm__("$2");

    switch (D_8009BCC8) {
    case 7:
        if (D_8009EBA0 != 6) {
            changed = 1;
        }
        stage = 1;
        D_8009BCC8 = stage;
        flags = &D_8009C62B;
        value = *flags;
        D_8009EBA0 = 6;
        *flags = value | 1;
        break;
    case 1:
        if (D_8009C62B & 1) {
            if (D_8009EBA0 != 6) {
                changed = 1;
            }
            D_8009EBA0 = 6;
        } else {
            goto clear;
        }
        break;
    case 19:
        if (D_8009BCCA == 2) {
            goto clear;
        }
        if (D_8009EBA0 != 17) {
            changed = 1;
        }
        D_8009EBA0 = 17;
        D_8009BCC8 = 2;
        break;
    case 2:
        if (D_8009EBA0) {
            changed = 1;
        }
        D_8009EBA0 = 0;
        if ((D_8009C62B & 1) && D_8009BCCA < 2) {
            D_8009EBA0 = 17;
            D_8009BCC8 = 2;
        }
        break;
    case 3:
        if (D_8009EBA0) {
            changed = 1;
        }
        D_8009EBA0 = 0;
        if ((D_8009C62B & 2) && D_8009BCCA < 2) {
            D_8009BCCA += 4;
        }
        break;
    case 12:
        if (D_8009EBA0 != 8) {
            changed = 1;
        }
        stage = 4;
        D_8009BCC8 = stage;
        flags = &D_8009C62B;
        value = *flags;
        D_8009EBA0 = 8;
        *flags = value | 8;
        break;
    case 4:
        if (D_8009C62B & 8) {
            if (D_8009EBA0 != 8) {
                changed = 1;
            }
            D_8009EBA0 = 8;
            break;
        }
    case 0:
    case 6:
    case 8:
    case 9:
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
clear:
        if (D_8009EBA0) {
            changed = 1;
        }
        D_8009EBA0 = 0;
        break;
    case 5:
        if (D_8009EBA0) {
            changed = 1;
        }
        D_8009EBA0 = 0;
        if ((D_8009C62B & 16) && D_8009BCCA < 2) {
            D_8009BCCA += 2;
        }
        break;
    case 10:
        if (D_8009EBA0) {
            changed = 1;
        }
        D_8009EBA0 = 0;
        if ((D_8009C62B & 0x40) && D_8009BCCA == 3) {
            D_8009BCCA = 7;
        }
        if ((D_8009C62B & 0x20) && D_8009BCCA < 3) {
            D_8009BCCA += 4;
        }
        break;
    }
    return changed;
}

extern u8 *D_80077084[];
void func_80021C24(s32);
s32 func_8001DE24(s32);
void func_80021CC8(s32, s32, s32);
void func_80021BF4(void);

/* Save the destination, queue its resources and select the stage-entry script. */
void func_8001CE80(s16 flags) {
#ifdef VERSION_JP
    flags |= func_8001CB54() & 255;
    D_1F8001DC = D_80077084[D_8009BCC8 + D_8009EBA0][D_8009BCCA];
    D_1F8001DE = 0;
    D_8009C610 = D_8009BCC8;
    D_8009C612 = D_8009BCCA;
    D_8009C614 = D_8009BCEA;
    func_80021CC8(D_8009BCC8 + D_8009EBA0, D_8009BCCA, flags);
    func_8003C78C();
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

    changed = func_8001CB54() & 255;
    location = &D_8009BCC8;
    cursor = location;
    stage = *cursor++;
    area = *cursor;
    /* Add the area first to keep the original operand order. */
    mode = *(u8 *)((u32)area + (u32)D_80077084[stage + D_8009EBA0]);
    D_1F8001DC = mode;
    D_1F8001DE = 0;
    D_8009C610 = stage;
    D_8009C612 = area;
    D_8009C614 = D_8009BCEA;
    func_80021C24(stage + D_8009EBA0);
    if (func_8001DE24(flags) != -1) {
        D_8009BCCF = 2;
    }
    {
        /* Keep the reread stage in v0 and the adjustment in a0. */
        register u16 nextStage __asm__("v0");
        cursor = location;
        nextStage = *cursor++;
        area = *cursor;
        func_80021CC8(nextStage + D_8009EBA0, area, (s16)(flags | changed));
    }
    func_8003C78C();
    func_80021BF4();
#endif
}

/* Probably: look up a byte from the stage table and set it as the context sub-mode. */
void func_8001CF7C(void) {
    u8 *t = D_80077084[D_8009BCC8 + D_8009EBA0];
    t += D_8009BCCA;
    D_1F8001D4->exitRequest = *t;
    D_1F8001D4->step = 0;
}

/* Load the requested stage and area, then run the transition for selected changes. */
void func_8001CFCC(void) {
    /* Use one base for D_8009BCC8 through D_8009C108 when copying the destination. */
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

    switch (D_1F8001D4->step) {
#ifdef VERSION_JP
    case 0:
        D_1F8001D4->step++;
        D_8009BCCF = 1;
        ((u8 *)&D_8009BCA0)[0x49] = 1;
        break;
    case 1:
        location = (struct StageTransition *)&D_8009BCC8;
        changed = location->stage != D_8009C0FC;
        D_1F8001D4->step = 2;
        if (changed) {
            D_8009BCCF = 2;
            func_80020FAC();
            do {
                D_1F8001D4->step = 3;
            } while (0);
            if (D_8009C0FC == 0) {
                if (D_8009C0FE == 1 || D_8009C0FE == 2) {
                    ((u8 *)&D_8009BCA0)[0x49] = 1;
                }
            } else if (D_8009C0FC == 1) {
                if (D_8009C0FE == 1) {
                    ((u8 *)&D_8009BCA0)[0x49] = 1;
                }
            } else {
                ((u8 *)&D_8009BCA0)[0x49] = 0;
            }
        } else if (D_80071694[location->stage]) {
            D_8009BCCF = 2;
            func_80020FAC();
        }
        location->stage = location->nextStage;
        location->area = location->nextArea;
        location->entry = location->nextEntry;
        remapped = func_8001CB54() & 255;
        D_1F8001DC = D_80077084[D_8009BCC8 + D_8009EBA0][D_8009BCCA];
        D_1F8001DE = 0;
        D_8009C610 = D_8009BCC8;
        D_8009C612 = D_8009BCCA;
        D_8009C614 = D_8009BCEA;
        func_80021CC8(D_8009BCC8 + D_8009EBA0, D_8009BCCA, remapped | changed);
        func_8003C78C();
        D_8009EB4C = 0;
        break;
    case 2:
        func_8001CA84();
        break;
    case 3:
        func_8001CA84();
        break;
#else
    case 0:
        func_800222B8(9, 1);
        D_1F8001D4->step++;
        break;
    case 1:
        if (D_1F8001CE) {
            D_1F8001D4->step++;
        }
        break;
    case 2: {
        /* Keep the step in v1 and finish its update before setting the flags. */
        register STask *ctx __asm__("$2") = D_1F8001D4;
        ctx->step++;
        do {
            D_8009BCCF = 1;
            /* Byte at 8009BCE9 within the global state block. */
            ((u8 *)&D_8009BCA0)[0x49] = 1;
        } while (0);
        break;
    }
    case 3:
        location = (struct StageTransition *)&D_8009BCC8;
        changed = location->stage != D_8009C0FC;
        D_1F8001D4->step = 4;
        if (changed) {
            D_8009BCCF = 2;
            func_80020FAC();
            /* Advance the step before reading the destination again. */
            do {
                D_1F8001D4->step = 5;
            } while (0);
            if (D_8009C0FC == 0) {
                if (D_8009C0FE == 1 || D_8009C0FE == 2) {
                    ((u8 *)&D_8009BCA0)[0x49] = 1;
                }
            } else if (D_8009C0FC == 1) {
                if (D_8009C0FE == 1) {
                    ((u8 *)&D_8009BCA0)[0x49] = 1;
                }
            } else {
                ((u8 *)&D_8009BCA0)[0x49] = 0;
            }
        } else if (location->stage == 2 && D_8009BCCA + D_8009C0FE == 1) {
            D_1F8001D4->step = 5;
        }
        location->stage = location->nextStage;
        location->area = location->nextArea;
        location->entry = location->nextEntry;
        remapped = func_8001CB54() & 255;
        D_1F8001DC = D_80077084[D_8009BCC8 + D_8009EBA0][D_8009BCCA];
        D_1F8001DE = 0;
        D_8009C610 = D_8009BCC8;
        D_8009C612 = D_8009BCCA;
        D_8009C614 = D_8009BCEA;
        func_80021C24(D_8009BCC8 + D_8009EBA0);
        if (func_8001DE24(changed) != -1) {
            D_8009BCCF = 2;
        }
        func_80021CC8(D_8009BCC8 + D_8009EBA0, D_8009BCCA, remapped | changed);
        func_8003C78C();
        func_80021BF4();
        D_8009EB4C = 0;
        break;
    case 5:
        func_8001CA84();
        break;
#endif
    }
}

/* Reset some flags and switch context mode to 3. */
void func_8001D29C(void)
{
#ifdef VERSION_JP
    switch (D_1F8001D4->step) {
    case 0:
        D_1F8001CF = 1;
        *(s16 *)((u8 *)D_1F8001D4 + 0x5E) = 1;
        D_1F8001D4->step++;
        break;
    case 1:
        if (--*(s16 *)((u8 *)D_1F8001D4 + 0x5E) <= 0) {
            D_1F8001D4->step++;
        }
        break;
    case 2:
        D_1F8001D4->mode = 3;
        D_1F8001D4->exitRequest = 0;
        break;
    }
#else
    D_1F8001CF = 1;
    D_8009D6DD = 0; D_8009D6DE = 0; D_8009D6DF = 0;
    D_8009E3ED = 0; D_8009E3EE = 0; D_8009E3EF = 0;
    D_1F8001D4->mode = 3;
    D_1F8001D4->exitRequest = 0;
#endif
}

/* Run mode 1 and start sequence playback at the 60-frame mark. */
void func_8001D2F0(void) {
    STask *task;
    s16 remaining;

    switch (D_1F8001D4->exitRequest) {
#ifdef VERSION_JP
    case 0:
        *(s16 *)((u8 *)D_1F8001D4 + 0x5C) = 600;
        D_1F8001D4->exitRequest++;
        break;
    case 1:
        func_80023AA4(0x60, 0x60, 0, " GAME OVER ");
        task = D_1F8001D4;
        remaining = --*(s16 *)((u8 *)task + 0x5C);
        if (remaining == -1) {
            task->exitRequest++;
        } else if (remaining == 60) {
            func_80020C00(1);
        }
        func_8001F6D4();
        break;
    case 2:
        func_80020FAC();
        D_1F8001D0 = 0;
        *(s16 *)((u8 *)D_1F8001D4 + 0x48) = 0;
        D_1F8001D4->mode = 0;
        D_1F8001D4->exitRequest = 0;
        D_1F8001D4->step = 0;
        func_800172C4((int)func_80019844);
        break;
#else
    case 0:
        *(s16 *)((u8 *)D_1F8001D4 + 0x5C) = 240;
        D_1F8001D4->step = 0;
        D_1F8001D4->exitRequest++;
        D_1F8001CE = 0;
        func_800222B8(0x5D, 1);
        break;
    case 1:
        if (D_1F8001CE) {
            D_1F8001D4->exitRequest++;
        }
        break;
    case 2:
        func_800E7E68();
        task = D_1F8001D4;
        remaining = --*(s16 *)((u8 *)task + 0x5C);
        if (remaining == -1) {
            task->exitRequest++;
        } else {
            if (remaining > 60 && (D_1F8001FC & 0x6008)) {
                *(s16 *)((u8 *)task + 0x5C) = 60;
            }
            if (*(s16 *)((u8 *)D_1F8001D4 + 0x5C) == 60) {
                func_80020C00(1);
            }
        }
        func_8001F6D4();
        break;
    case 3:
        func_80020FAC();
        D_1F8001D0 = 0;
        *(s16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
        D_1F8001D4->mode = 0;
        D_1F8001D4->exitRequest = 0;
        D_1F8001D4->step = 0;
        func_800172C4((int)func_80019844);
        break;
#endif
    }
}

/* Run mode 0 and allow input to end the countdown below 200 frames. */
void func_8001D480(void) {
#ifndef VERSION_JP
    STask *task;
    s16 remaining;
#endif

    switch (D_1F8001D4->exitRequest) {
#ifdef VERSION_JP
    case 0:
        func_80020C00(0);
        *(s16 *)((u8 *)D_1F8001D4 + 0x5C) = 90;
        D_1F8001D4->exitRequest++;
        func_80020FAC();
        break;
    case 1:
        func_80023AA4(0x60, 0x60, 0, " GAME OVER ");
        if (--*(s16 *)((u8 *)D_1F8001D4 + 0x5C) <= 0) {
            D_1F8001D4->exitRequest++;
        }
        break;
    case 2:
        *(s16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
        D_1F8001D4->mode = 0;
        D_1F8001D4->exitRequest = 0;
        D_1F8001D4->step = 0;
        D_1F8001D0 = 0;
        func_800172C4((int)func_80019844);
        break;
#else
    case 0:
        func_80028CE4();
        func_80020C00(0);
        *(s16 *)((u8 *)D_1F8001D4 + 0x5C) = 240;
        D_1F8001D4->step = 0;
        D_1F8001D4->exitRequest++;
        func_80020FAC();
        D_1F8001CE = 0;
        func_800222B8(0x5D, 1);
        break;
    case 1:
        if (D_1F8001CE) {
            SetDispMask(1);
            D_1F8001D4->exitRequest++;
        }
        break;
    case 2:
        func_800E7CDC();
        task = D_1F8001D4;
        remaining = --*(s16 *)((u8 *)task + 0x5C);
        if (remaining == -1) {
            task->exitRequest++;
        } else if (remaining < 200 && (D_1F8001FC & 0x6008)) {
            *(s16 *)((u8 *)task + 0x5C) = 0;
        }
        break;
    case 3:
        *(s16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
        D_1F8001D4->mode = 0;
        D_1F8001D4->exitRequest = 0;
        D_1F8001D4->step = 0;
        D_1F8001D0 = 0;
        func_800172C4((int)func_80019844);
        break;
#endif
    }
}

/* Save the current task substates and start the mode transition. */
void func_8001D610(s32 mode) {
    volatile STask *ctx = D_1F8001D4;
    u16 previous_state = ctx->exitRequest;
    u16 previous_step = ctx->step;

    D_800A3940[0] = 0;
    D_800A3941 = 0;
    D_800A3952 = mode;
    D_800A3956 = 0;
    ctx->exitRequest = 3;
    ctx->step = 0;
    D_1F8003B8 = previous_state;
    D_1F8003BA = previous_step;
}

#ifndef VERSION_JP
/* Set D_800A3952..56, switch context to state 3, and call func_80020058(10,10) (probably play a sound). */
void func_8001D668(u16 a, u16 b, u16 c)
{
    D_800A3952 = a; D_800A3954 = b; D_800A3956 = c;
    D_800A3940[0] = 0;
    D_1F8001D4->exitRequest = 3; D_1F8001D4->step = 0;
    func_80020058(10, 10);
}
#endif

extern u8 D_8009BCDD, D_800A5462, D_1F8001B8;
void func_80021180(s32 unused);

/* Handle pause menu input, submenu transitions and confirmation dialogs. */
void func_8001D6C0(void) {
#ifdef VERSION_JP
    switch (D_1F8001C6) {
    case 0:
        if (!D_8009C10A && D_8009BCA2 && D_8009C618 == 1 && !D_8009BCA7 &&
            (D_800A5462 == 1 || (D_800A539C == 1 && D_800A539D < 32))) {
            if (D_1F8001FC & 0x800) {
                D_1F8001C6 = 1;
                D_8009C10B[0] = 0;
                func_8001FFE8(41);
            } else if (!D_1F8001B8 && (D_1F8001FC & D_1F8003CA)) {
                D_1F8001C6 = 1;
                D_8009C10B[0] = 4;
                func_8001FFE8(41);
            }
        }
        break;
    case 1:
        if ((D_1F8001FC & 0x800) || (D_1F8001FC & D_1F8003C6)) {
            D_1F8001C6 = 0;
            D_8009C10B[0] = 0;
        } else if (D_1F8001FC & D_1F8003C8) {
            func_80021180(0);
            D_1F8003B8 = D_1F8001D4->exitRequest;
            D_1F8003BA = D_1F8001D4->step;
            switch (D_8009C10B[0]) {
            case 0:
                D_800A3952 = 1;
                D_800A3956 = 4;
                D_800A3954 = 0;
                D_800A3940[0] = 0;
                D_1F8001D4->exitRequest = 3;
                D_1F8001D4->step = 0;
                func_80020058(10, 10);
                break;
            case 1:
                D_800A3952 = 2;
                D_800A3956 = 5;
                D_800A3954 = 0;
                D_800A3940[0] = 0;
                D_1F8001D4->exitRequest = 3;
                D_1F8001D4->step = 0;
                func_80020058(10, 10);
                break;
            case 2:
                D_800A3956 = 6;
                *(u16 *)&D_800A3952 = 0;
                D_800A3954 = 0;
                D_800A3940[0] = 0;
                D_1F8001D4->exitRequest = 3;
                D_1F8001D4->step = 0;
                func_80020058(10, 10);
                break;
            case 3:
                D_800A3952 = 3;
                D_800A3954 = 0;
                D_800A3956 = 7;
                D_800A3940[0] = 0;
                D_1F8001D4->exitRequest = 3;
                D_1F8001D4->step = 0;
                func_80020058(10, 10);
                break;
            case 4:
                D_800A3952 = 7;
                D_800A3956 = 4;
                D_800A3954 = 0;
                D_800A3940[0] = 0;
                D_1F8001D4->exitRequest = 3;
                D_1F8001D4->step = 0;
                func_80020058(10, 10);
                break;
            }
        } else if (D_8009C10B[0] < 4) {
            if ((D_1F8001FC & 0x1000) && D_8009C10B[0] != 0) {
                D_8009C10B[0]--;
                func_8001FFE8(8);
            }
            if ((D_1F8001FC & 0x4000) && D_8009C10B[0] < 3) {
                D_8009C10B[0]++;
                func_8001FFE8(8);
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

    if (D_1F8003CE | D_1F8001CC) {
        return;
    }
    switch (D_1F8001C6) {
    case 0:
        if (D_8009BCDD != 0 && D_8009BCDD != 16) {
            return;
        }
        if ((D_1F8001FC & 8) || D_8009EB58[0]) {
            D_1F8001C6 = 1;
            D_8009C10B[0] = 0;
            D_1F8003CD = 1;
            func_80021180(0);
            func_8001FFE8(41);
        } else if (!D_8009C10A && D_8009BCA2 && D_8009C618 == 1 && !D_8009BCA7 &&
                   (D_800A5462 == 1 || (D_800A539C == 1 && D_800A539D < 32))) {
            if (D_1F8001FC & 1) {
                D_1F8001C6 = 1;
                D_8009C10B[0] = 0;
                D_1F8003CD = 0;
                func_80021180(0);
                func_8001FFE8(41);
            } else if (!D_1F8001B8 && (D_1F8001FC & D_1F8003CA)) {
                D_1F8001C6 = 1;
                D_8009C10B[0] = 4;
                D_1F8003CD = 0;
                func_80021180(0);
                task = D_1F8001D4;
                /* A halfword cursor and plain menu writes keep the mode and
                   step loads together and the second sound argument late. */
                saved = &task->exitRequest;
                mode = *saved++;
                step = *saved;
                *(u16 *)&D_800A3952 = 7;
                *(u16 *)&D_800A3956 = 4;
                D_800A3954 = 0;
                D_800A3940[0] = 0;
                task->exitRequest = 3;
                task->step = 0;
                D_1F8003B8 = mode;
                D_1F8003BA = step;
                func_80020058(10, 10);
            }
        }
        break;
    case 1:
        switch (D_1F8003CD) {
        case 0:
            mask = 0x2001;
            break;
        case 1:
            mask = 0x2000;
            break;
        }
        if (D_1F8003CD < 2 && (D_1F8001FC & mask)) {
            D_1F8001FC = 0;
            D_1F8001C6 = 0;
            D_8009C10B[0] = 0;
            return;
        }
        /* Reuse the switch constant for the case 0 menu ID. */
        one = 1;
        switch (D_1F8003CD) {
        case 0:
            if (D_1F8001FC & 8) {
                D_1F8001C6 = 1;
                D_8009C10B[0] = 0;
                D_1F8003CD = 1;
                func_8001FFE8(41);
            } else if (D_1F8001FC & 0x4000) {
                D_1F8003B8 = D_1F8001D4->exitRequest;
                D_1F8003BA = D_1F8001D4->step;
                choice = D_8009C10B[0];
                /* Plain writes to the menu ID in cases 0 and 2 let GCC
                   share the transition code across all four cases. */
                switch (choice) {
                case 0:
                    D_800A3956 = 4;
                    *(u16 *)&D_800A3952 = one;
                    D_800A3954 = 0;
                    D_800A3940[0] = 0;
                    D_1F8001D4->exitRequest = 3;
                    D_1F8001D4->step = 0;
                    func_80020058(10, 10);
                    break;
                case 1:
                    D_800A3952 = 2;
                    D_800A3956 = 5;
                    D_800A3954 = 0;
                    D_800A3940[0] = 0;
                    D_1F8001D4->exitRequest = 3;
                    D_1F8001D4->step = 0;
                    func_80020058(10, 10);
                    break;
                case 2:
                    D_800A3956 = 6;
                    *(u16 *)&D_800A3952 = 0;
                    D_800A3954 = 0;
                    D_800A3940[0] = 0;
                    D_1F8001D4->exitRequest = 3;
                    D_1F8001D4->step = 0;
                    func_80020058(10, 10);
                    break;
                case 3:
                    D_800A3956 = 7;
                    D_800A3952 = choice;
                    D_800A3954 = 0;
                    D_800A3940[0] = 0;
                    D_1F8001D4->exitRequest = 3;
                    D_1F8001D4->step = 0;
                    func_80020058(10, 10);
                    break;
                }
            } else if ((D_1F8001FC & 0x10) && D_8009C10B[0] > 0) {
                D_8009C10B[0]--;
                func_8001FFE8(8);
            } else if ((D_1F8001FC & 0x40) && D_8009C10B[0] < 3) {
                D_8009C10B[0]++;
                func_8001FFE8(8);
            }
            break;
        case 1:
            if (D_1F8001FC & 0x4008) {
                switch (D_8009C10B[0]) {
                case 0:
                    D_1F8001FC = 0;
                    D_1F8001C6 = 0;
                    D_8009C10B[0] = 0;
                    break;
                case 1:
                    func_80020058(10, 10);
                    D_1F8003CD = 2;
                    D_8009C10B[0] = 1;
                    break;
                case 2:
                    func_80020058(10, 10);
                    D_1F8003CD = 3;
                    D_8009C10B[0] = 1;
                    break;
                }
            } else if ((D_1F8001FC & 0x10) && D_8009C10B[0] > 0) {
                D_8009C10B[0]--;
                func_8001FFE8(8);
            } else if ((D_1F8001FC & 0x40) && D_8009C10B[0] < 2) {
                D_8009C10B[0]++;
                func_8001FFE8(8);
            }
            break;
        case 2:
        case 3:
            if (D_1F8001FC & 0x4008) {
                if (D_8009C10B[0] == 0) {
                    if (D_1F8003CD == 2) {
                        SetDispMask(0);
                        func_80020FAC();
                        *(s16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
                        D_1F8001D4->mode = 3;
                        D_1F8001D4->exitRequest = 3;
                    } else {
                        func_80020058(10, 10);
                        /* Keep both task reads ahead of the menu writes. */
                        ctx = D_1F8001D4;
                        savedMode = ctx->exitRequest;
                        savedStep = ctx->step;
                        D_800A3952 = 5;
                        D_800A3940[0] = 0;
                        D_800A3941 = 0;
                        D_800A3956 = 0;
                        ctx->exitRequest = 3;
                        ctx->step = 0;
                        D_1F8003B8 = savedMode;
                        D_1F8003BA = savedStep;
                    }
                    return;
                }
                if (D_8009C10B[0] == 1) {
                    goto cancel;
                }
            }
            if (D_1F8001FC & 0x2000) {
            cancel:
                if (D_1F8003CD == 2) {
                    D_8009C10B[0] = 1;
                } else {
                    D_8009C10B[0] = 2;
                }
                D_1F8003CD = 1;
            } else if ((D_1F8001FC & 0x20) && D_8009C10B[0] == 0) {
                D_8009C10B[0]++;
                func_8001FFE8(8);
            } else if ((D_1F8001FC & 0x80) && D_8009C10B[0] == 1) {
                D_8009C10B[0]--;
                func_8001FFE8(8);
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
extern u8 *D_8007716C[];
extern u8 D_800771BC[], D_800771C4[], D_800771D0[];

typedef struct {
    u16 stage, area;
} StageArea;

/* Queue the stage audio when it changes and the extra area entry on selected stages. */
s32 func_8001DE24(s32 force) {
    StageArea *location = (StageArea *)&D_8009BCC8;
    s32 stage = location->stage + D_8009EBA0;
    u8 *table = D_8007716C[stage];
    u8 entry;
    s32 result = -1;

    table += D_8009BCCA;
    entry = *table;
    if (entry == 9 && (D_8009C62B & 2)) {
        entry = 10;
    }
    if (entry == 11 && (D_8009C62B & 4)) {
        entry = 12;
    }
    if (D_1F8003D3 != entry || force) {
        func_800223A0(entry);
        result = entry;
        func_80020FAC();
        D_1F8003D3 = entry;
    }
    if (stage == 1 || stage == 7) {
        func_800205C4();
        func_800223A0(D_800771BC[location->area]);
    } else if (stage == 10 && location->area != 3 && location->area != 7) {
        func_800205C4();
        func_800223A0(D_800771C4[location->area]);
    } else if (stage == 12) {
        func_800205C4();
        func_800223A0(D_800771D0[location->area]);
    }
    return result;
}
#endif

extern void (*D_800772BC[])(u8 *);
extern void (*D_8007C6B0[])(u8 *);
extern void (*D_8007D30C[])(u8 *);
extern void (*D_8007E8A8[])(u8 *);

/* Dispatch active actors by pool class and object type. */
void func_8001DFD4(void) {
    u8 *obj = D_800A5970[0];
    u8 *type = obj + 2;

    for (D_1F800198 = 0; D_1F800198 < 200; D_1F800198++) {
        if (obj[0]) {
            switch (type[0x1A] & 0x7F) {
            case 2:
                D_800772BC[*type](obj);
                break;
            case 3:
                D_8007C6B0[*type](obj);
                break;
            case 4:
                D_8007D30C[*type](obj);
                break;
            case 5:
                D_8007E8A8[*type](obj);
                break;
            }
        }
        type += 0xD4;
        obj += 0xD4;
    }
}

