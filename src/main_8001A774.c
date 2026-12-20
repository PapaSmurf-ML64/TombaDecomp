#include "common.h"
#include "agentC_script.h"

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
extern s32 CdControlF(s32, void *);
extern u8 D_8007775C[];
extern s16 D_80078F80[];
extern u8 D_800791A0[][8];
extern void SpuReserveReverbWorkArea(s32);
extern void SpuSetReverbModeParam(void *);
extern void SpuSetReverb(s32);
extern void SpuSetReverbDepth(void *);
extern void SpuSetReverbVoice(s32, s32);
extern s32 func_8001FF28(s32);
extern s16 D_800A3030[];
extern s16 SsUtKeyOffV(s16);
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
void func_800223A0(s32);
void func_800222B8(s32, s32);
void func_80020FAC(void);
s32 func_800E9438(void);
void func_800E9EF8(void);

/* Load and update the post-title menu, then resume the game or restart the task. */
void func_8001A774(void) {
    s32 result;

    switch (D_1F8001D4->unk4A) {
    case 0:
        SetDispMask(0);
        func_80028CE4();
        D_1F8001CE = 0;
        func_800223A0(3);
        func_800222B8(5, 1);
        D_1F8001D4->unk4A++;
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
            D_1F8001D4->unk4A++;
        }
        break;
    case 2:
        D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
        result = func_800E9438();
        if (result == 1) {
            D_1F8001D4->unk4A++;
        } else if (result == -1) {
            D_1F8001D4->unk4A = 4;
        }
        func_800E9EF8();
        func_8001F6D4();
        break;
    case 3:
        D_8009BCDC = 0;
        D_8009BCCF = 0;
        func_80020C00(0);
        *(u16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
        D_1F8001D4->unk4A = 1;
        D_1F8001D4->unk4C = 0;
        D_1F8001D4->unk4E = 0;
        break;
    case 4:
        func_80020C00(0);
        D_1F8001D0 = 0;
        *(u16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
        D_1F8001D4->unk4A = 0;
        D_1F8001D4->unk4C = 0;
        D_1F8001D4->unk4E = 0;
        func_800172C4((int)func_80019844);
        break;
    }
}

extern void func_8001A9F0(void), func_8001AC00(void), func_8001D2F0(void), func_8001D480(void);
/* Dispatch on the current thread context mode (unk4A). */
void func_8001A954(void)
{
    switch (D_1F8001D4->unk4A) {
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

    switch (D_1F8001D4->unk4C) {
    case 0:
        func_800222B8(9, 1);
        D_1F8001D4->unk4C++;
        break;
    case 1:
        if (D_1F8001CE) {
            D_1F8001D4->unk4C++;
        }
        break;
    case 2:
        if (D_1F8001B4) {
            D_1F8001D4->unk4C = 7;
        } else {
            D_8009EB4C = 0;
            D_1F8001CE = 0;
            func_8001CE80(1);
            D_1F8001D4->unk4C++;
        }
        break;
    case 3:
        func_8001CA84();
        if (D_1F8001CE) {
            D_1F8001D4->unk4C++;
        }
        break;
    case 4:
        D_1F8001CC = 1;
        D_1F8001CD = 1;
        func_80017154(1, func_8001F1C0);
        D_1F8001D4->unk4C++;
        break;
    case 5:
        if (!D_1F8001CC) {
            D_1F8001D4->unk4C = 7;
        } else if (D_1F8001FC & 0x4008) {
            D_1F8001D3 = 1;
            D_1F8001FC = 0;
            D_1F8001D4->unk4C = 6;
        }
        break;
    case 6:
        if (!D_1F8001CC) {
            D_1F8001D4->unk4C = 7;
        }
        break;
    case 7:
        flag = &D_8009BCDC;
        *flag = 1;
        /* Keep the initial mode store ahead of the startup flag check. */
        do {
            D_1F8001D4->unk4C = 1;
        } while (0);
        if (D_1F8001B4) {
            D_1F8001D4->unk4C = 0;
            *flag = 0;
        }
        D_1F8001D4->unk4A = 1;
        D_1F8001D4->unk4E = 0;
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

    switch (D_1F8001D4->unk4C) {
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
        D_1F8001D4->unk4C = pending;
        D_1F8001D4->unk4E = D_1F8001DE;
        D_1F8001DC = -1;
    }
}

/* Advance context sub-state, reset all pools, clear D_1F8001CF. */
void func_8001AD1C(void) { D_1F8001D4->unk4E++; func_8001758C(); D_1F8001CF = 0; }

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
        if (!(D_1F8001FC & 0x2008)) {
            return;
        }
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
    D_1F8001D4->unk4E++;
}

/* Run mode 0, including stage selection and the timed transition to a new area. */
void func_8001B0A4(void) {
    u8 *loaded;
    s16 request;

    switch (D_1F8001D4->unk4E) {
    case 0:
        func_800222B8(9, 1);
        D_1F8001D4->unk4E++;
        break;
    case 1:
        if (D_1F8001CE) {
            D_1F8001D4->unk4E++;
        }
        break;
    case 2:
        D_1F8001D4->unk4E++;
        func_8001758C();
        D_1F8001CF = 0;
        break;
    case 3:
        func_8001AD58();
        break;
    case 5:
        func_80020FAC();
        D_1F8001D4->unk4E++;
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
        D_1F8001D4->unk4E++;
        break;
    case 4:
    case 7:
        func_8001CA84();
        break;
    }
}

extern u8 D_1F8001BB;

/* Initialize mode 1 and route frame completion to a stage restart or mode 8. */
void func_8001B2B4(void) {
    u32 *counter;
    volatile u16 *held;
    u8 *remaining;
    STask *ctx = D_1F8001D4;

    switch (D_1F8001D4->unk4E) {
    case 0:
        func_8001758C();
        func_80017AE0();
        D_1F8001CF = 1;
        D_1F8001D4->unk4E++;
        func_800243E8();
        func_800246B0();
        if (*(s32 *)&D_8009BCC8 == 6) {
            func_8011AF40();
        } else {
            func_80028EF4();
        }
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
            D_1F8001D4->unk4E++;
            func_80020C00(1);
        }
        if (D_1F8001C2) {
            held = D_8009C9D8;
            if ((*held & 8) && (*held & 0x800)) {
                D_1F8001D4->unk4E = 3;
            }
        }
        break;
    case 2:
        if (!D_1F8001BB) {
            remaining = &D_8009BCE8;
            if (!--*remaining) {
                ctx->unk4E = 3;
                goto save_stage;
            }
        }
        /* Finish both task stores before loading the replacement count. */
        do {
            ctx->unk4C = 0;
            ctx->unk4E = 5;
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
        D_1F8001D4->unk4C = 8;
        D_1F8001D4->unk4E = 0;
        break;
    }
}

/* Process the mode 1 input shortcut before updating the frame. */
void func_8001B5A8(void) {
    D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
    if (D_1F8001C6 == 2) {
        if (!D_1F8001CC) {
            D_1F8001C6 = 0;
        } else if (D_1F8003D0 == 1) {
            if ((D_1F8001CD == 5 || D_1F8001CD == 7 || D_1F8001CD == 8) &&
                (D_1F8001FC & 0x4008)) {
                D_1F8001D3 = 1;
                D_1F8003D0 = 0;
            }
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
            func_8003438C();
            func_8005A074();
            func_80055BA0();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
    if (!D_1F8001C6) {
        func_8002DA2C();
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

    switch (D_1F8001D4->unk4E) {
    case 0:
        func_8001758C();
        func_80017AE0();
        D_1F8001CF = 1;
        func_800243E8();
        func_800246B0();
        func_80059F7C();
        func_80028EF4();
        D_800B0770[0] = 2;
        if (D_8009BCCF != 1 || *(s32 *)&D_8009BCC8 == 0x30000) {
            func_8002065C();
        }
        /* Keep the step update ahead of the held-button reset. */
        do {
            D_1F8001D4->unk4E++;
            D_1F8001FC = 0;
        } while (0);
        D_8009C9DC = 0;
        D_8009C9D8[0] = D_8009C9DC;
        break;
    case 1:
        counter = &D_8009BCD0;
        *counter = *counter + 1;
        func_8001B944();
        if (D_1F8001C2) {
            held = D_8009C9D8;
            if ((*held & 8) && (*held & 0x800)) {
                D_1F8001D4->unk4E = 2;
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
        D_1F8001D4->unk4C = 8;
        D_1F8001D4->unk4E = 0;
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
        mode = ctx->unk4C;
        step = ctx->unk4E;
        /* Keep both saved task reads ahead of the menu setup stores. */
        do {
            D_800A3952 = 6;
            D_800A3954 = 0;
            D_800A3956 = 0;
            D_800A3940[0] = 0;
            ctx->unk4C = 3;
        } while (0);
        ctx->unk4E = 0;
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
            func_8005A074();
            func_80055BA0();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
    if (!D_1F8001C6) {
        func_8002DA2C();
        func_8002DB3C();
    }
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

    switch (D_1F8001D4->unk4E) {
    case 0: {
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
        step = task->unk4E;
        D_8009B000 = red;
        D_8009B004 = green;
        D_8009B008 = blue;
        task->unk4E = step + 1;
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
            file = 4;
            goto load;
        case 5:
            file = 5;
            goto load;
        case 7:
            file = 6;
            goto load;
        case 3:
            file = 7;
            goto load;
        default:
            break;
        }
        D_1F8001D4->unk4E++;
        break;
    case 2:
        if (D_1F8001CE) {
            EnterCriticalSection();
            FlushCache();
            ExitCriticalSection();
            mode = *(u16 *)&D_800A3952;
            func_8001821C();
            *(u16 *)&D_800A3952 = mode;
            SetDispMask(1);
            D_1F8001D4->unk4E++;
        }
        break;
    case 3:
        func_8001BF90();
        if (D_1F8001C2 && (D_8009C9D8[0] & 8) && (D_8009C9D8[0] & 0x800)) {
            D_1F8001D4->unk4E = 6;
        }
        break;
    case 4: {
        /* Keep the stage lookup in separate registers while restoring the colors. */
        register s32 stage __asm__("v1");
        register s32 offset __asm__("a2");
        register s32 area __asm__("v0");
        u8 savedR, savedG, savedB;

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
    }
load:
        func_800222B8(file, 1);
        D_1F8001D4->unk4E++;
        break;
    case 5:
        if (D_1F8001CE) {
            EnterCriticalSection();
            FlushCache();
            ExitCriticalSection();
            SetDispMask(1);
            D_1F8001C6 = 0;
            D_1F8001D4->unk4C = D_1F8003B8;
            D_1F8001D4->unk4E = D_1F8003BA;
        }
        break;
    case 6:
        D_1F8001D4->unk4C = 8;
        D_1F8001D4->unk4E = 0;
        break;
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
        D_1F8001D4->unk4A = 1;
        D_1F8001D4->unk4C = 0;
        D_1F8001D4->unk4E = 0;
        break;
    }
}

s32 func_800EEBBC(void);
void func_800EEE84(void);

/* Run the active menu overlay, draw it while active, and advance the exit step. */
void func_8001BF90(void) {
    s32 result;
    s16 mode;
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
        if (!result) {
            func_800EEE84();
        }
        break;
    case 4:
    case 5:
        result = func_800E9438();
        if (!result) {
            func_800E9EF8();
        }
        break;
    case 7:
        result = func_800ECED8(mask);
        if (!result) {
            func_800ED0B8();
        }
        break;
    }
    mode = *(s16 *)&D_800A3952;
    if (mode == 5 && result == 1) {
        D_1F8001D4->unk4E = 7;
    } else if (mode != 5 && result == 2) {
        SetDispMask(0);
        D_1F8001D4->unk4E = 1;
    } else if (result) {
        D_1F8001D4->unk4E++;
    }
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

    switch (D_1F8001D4->unk4E) {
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
        D_1F8001D4->unk4E++;
        obj = (Obj *)func_80018614();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 5;
            obj->unk3 = 0;
            obj->x.h.i = 0;
            obj->y.h.i = 0;
            obj->z.h.i = 0;
        }
        D_8009C9DC = 0;
        D_8009C9D8[0] = D_8009C9DC;
        D_1F8001FC = 0;
        break;
    case 1:
        counter = &D_8009BCD0;
        *counter = *counter + 1;
        func_8001C2E8();
        if (D_1F8001C2) {
            held = D_8009C9D8;
            if ((*held & 8) && (*held & 0x800)) {
                D_1F8001D4->unk4E = 3;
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
        D_1F8001D4->unk4C = 8;
        D_1F8001D4->unk4E = 0;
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
            func_8005A074();
            func_800EB804();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
    if (!D_1F8001C6) {
        func_8002DB3C();
        if (!D_1F8001C6) {
            func_800EAED4();
            func_8003438C();
        }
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

    switch (D_1F8001D4->unk4E) {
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
        D_1F8001D4->unk4E++;
        obj = (Obj *)func_80018614();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 10;
            obj->unk3 = 0;
            obj->x.h.i = 0;
            obj->y.h.i = 0;
            obj->z.h.i = 0;
        }
        D_8009C9DC = 0;
        D_8009C9D8[0] = D_8009C9DC;
        D_1F8001FC = 0;
        break;
    case 1:
        counter = &D_8009BCD0;
        *counter = *counter + 1;
        func_8001C618();
        if (D_1F8001C2) {
            held = D_8009C9D8;
            if ((*held & 8) && (*held & 0x800)) {
                D_1F8001D4->unk4E = 3;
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
        D_1F8001D4->unk4C = 8;
        D_1F8001D4->unk4E = 0;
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
            func_8005A074();
            func_800ECEEC();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
    if (!D_1F8001C6) {
        func_8002DB3C();
        if (!D_1F8001C6) {
            func_800EC588();
            func_8003438C();
        }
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

    switch (D_1F8001D4->unk4E) {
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
        D_1F8001D4->unk4E++;
        obj = (Obj *)func_80018614();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 13;
            obj->unk3 = 0;
            obj->x.h.i = 0;
            obj->y.h.i = 0;
            obj->z.h.i = 0;
        }
        D_8009C9DC = 0;
        D_8009C9D8[0] = D_8009C9DC;
        D_1F8001FC = 0;
        break;
    case 1:
        counter = &D_8009BCD0;
        *counter = *counter + 1;
        func_8001C940();
        if (D_1F8001C2) {
            held = D_8009C9D8;
            if ((*held & 8) && (*held & 0x800)) {
                D_1F8001D4->unk4E = 3;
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
        D_1F8001D4->unk4C = 8;
        D_1F8001D4->unk4E = 0;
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
            func_8005A074();
            func_800EB5B8();
        }
    }
    if (D_1F8001C6 != 1) {
        func_80029C48();
    }
    if (!D_1F8001C6) {
        func_8002DA2C();
        func_8002DB3C();
        if (!D_1F8001C6) {
            func_8003438C();
        }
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
}

/* Probably: look up a byte from the stage table and set it as the context sub-mode. */
void func_8001CF7C(void) {
    u8 *t = D_80077084[D_8009BCC8 + D_8009EBA0];
    t += D_8009BCCA;
    D_1F8001D4->unk4C = *t;
    D_1F8001D4->unk4E = 0;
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

    switch (D_1F8001D4->unk4E) {
    case 0:
        func_800222B8(9, 1);
        D_1F8001D4->unk4E++;
        break;
    case 1:
        if (D_1F8001CE) {
            D_1F8001D4->unk4E++;
        }
        break;
    case 2: {
        /* Keep the step in v1 and finish its update before setting the flags. */
        register STask *ctx __asm__("$2") = D_1F8001D4;
        ctx->unk4E++;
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
        D_1F8001D4->unk4E = 4;
        if (changed) {
            D_8009BCCF = 2;
            func_80020FAC();
            /* Advance the step before reading the destination again. */
            do {
                D_1F8001D4->unk4E = 5;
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
            D_1F8001D4->unk4E = 5;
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
    }
}

/* Reset some flags and switch context mode to 3. */
void func_8001D29C(void)
{
    D_1F8001CF = 1;
    D_8009D6DD = 0; D_8009D6DE = 0; D_8009D6DF = 0;
    D_8009E3ED = 0; D_8009E3EE = 0; D_8009E3EF = 0;
    D_1F8001D4->unk4A = 3;
    D_1F8001D4->unk4C = 0;
}


/* Run mode 1 and start sequence playback at the 60-frame mark. */
void func_8001D2F0(void) {
    STask *task;
    s16 remaining;

    switch (D_1F8001D4->unk4C) {
    case 0:
        *(s16 *)((u8 *)D_1F8001D4 + 0x5C) = 240;
        D_1F8001D4->unk4E = 0;
        D_1F8001D4->unk4C++;
        D_1F8001CE = 0;
        func_800222B8(0x5D, 1);
        break;
    case 1:
        if (D_1F8001CE) {
            D_1F8001D4->unk4C++;
        }
        break;
    case 2:
        func_800E7E68();
        task = D_1F8001D4;
        remaining = --*(s16 *)((u8 *)task + 0x5C);
        if (remaining == -1) {
            task->unk4C++;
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
        D_1F8001D4->unk4A = 0;
        D_1F8001D4->unk4C = 0;
        D_1F8001D4->unk4E = 0;
        func_800172C4((int)func_80019844);
        break;
    }
}

/* Run mode 0 and allow input to end the countdown below 200 frames. */
void func_8001D480(void) {
    STask *task;
    s16 remaining;

    switch (D_1F8001D4->unk4C) {
    case 0:
        func_80028CE4();
        func_80020C00(0);
        *(s16 *)((u8 *)D_1F8001D4 + 0x5C) = 240;
        D_1F8001D4->unk4E = 0;
        D_1F8001D4->unk4C++;
        func_80020FAC();
        D_1F8001CE = 0;
        func_800222B8(0x5D, 1);
        break;
    case 1:
        if (D_1F8001CE) {
            SetDispMask(1);
            D_1F8001D4->unk4C++;
        }
        break;
    case 2:
        func_800E7CDC();
        task = D_1F8001D4;
        remaining = --*(s16 *)((u8 *)task + 0x5C);
        if (remaining == -1) {
            task->unk4C++;
        } else if (remaining < 200 && (D_1F8001FC & 0x6008)) {
            *(s16 *)((u8 *)task + 0x5C) = 0;
        }
        break;
    case 3:
        *(s16 *)((u8 *)D_1F8001D4 + 0x48) = 1;
        D_1F8001D4->unk4A = 0;
        D_1F8001D4->unk4C = 0;
        D_1F8001D4->unk4E = 0;
        D_1F8001D0 = 0;
        func_800172C4((int)func_80019844);
        break;
    }
}

/* Save the current task substates and start the mode transition. */
void func_8001D610(s32 mode) {
    volatile STask *ctx = D_1F8001D4;
    u16 previous_state = ctx->unk4C;
    u16 previous_step = ctx->unk4E;

    D_800A3940[0] = 0;
    D_800A3941 = 0;
    D_800A3952 = mode;
    D_800A3956 = 0;
    ctx->unk4C = 3;
    ctx->unk4E = 0;
    D_1F8003B8 = previous_state;
    D_1F8003BA = previous_step;
}

/* Set D_800A3952..56, switch context to state 3, and call func_80020058(10,10) (probably play a sound). */
void func_8001D668(u16 a, u16 b, u16 c)
{
    D_800A3952 = a; D_800A3954 = b; D_800A3956 = c;
    D_800A3940[0] = 0;
    D_1F8001D4->unk4C = 3; D_1F8001D4->unk4E = 0;
    func_80020058(10, 10);
}

extern u8 D_8009BCDD, D_800A5462, D_1F8001B8;
void func_80021180(s32 unused);

/* Handle pause menu input, submenu transitions and confirmation dialogs. */
void func_8001D6C0(void) {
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
                saved = &task->unk4C;
                mode = *saved++;
                step = *saved;
                *(u16 *)&D_800A3952 = 7;
                *(u16 *)&D_800A3956 = 4;
                D_800A3954 = 0;
                D_800A3940[0] = 0;
                task->unk4C = 3;
                task->unk4E = 0;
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
                D_1F8003B8 = D_1F8001D4->unk4C;
                D_1F8003BA = D_1F8001D4->unk4E;
                choice = D_8009C10B[0];
                /* Plain writes to the menu ID in cases 0 and 2 let GCC
                   share the transition code across all four cases. */
                switch (choice) {
                case 0:
                    D_800A3956 = 4;
                    *(u16 *)&D_800A3952 = one;
                    D_800A3954 = 0;
                    D_800A3940[0] = 0;
                    D_1F8001D4->unk4C = 3;
                    D_1F8001D4->unk4E = 0;
                    func_80020058(10, 10);
                    break;
                case 1:
                    D_800A3952 = 2;
                    D_800A3956 = 5;
                    D_800A3954 = 0;
                    D_800A3940[0] = 0;
                    D_1F8001D4->unk4C = 3;
                    D_1F8001D4->unk4E = 0;
                    func_80020058(10, 10);
                    break;
                case 2:
                    D_800A3956 = 6;
                    *(u16 *)&D_800A3952 = 0;
                    D_800A3954 = 0;
                    D_800A3940[0] = 0;
                    D_1F8001D4->unk4C = 3;
                    D_1F8001D4->unk4E = 0;
                    func_80020058(10, 10);
                    break;
                case 3:
                    D_800A3956 = 7;
                    D_800A3952 = choice;
                    D_800A3954 = 0;
                    D_800A3940[0] = 0;
                    D_1F8001D4->unk4C = 3;
                    D_1F8001D4->unk4E = 0;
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
                        D_1F8001D4->unk4A = 3;
                        D_1F8001D4->unk4C = 3;
                    } else {
                        func_80020058(10, 10);
                        /* Keep both task reads ahead of the menu writes. */
                        ctx = D_1F8001D4;
                        savedMode = ctx->unk4C;
                        savedStep = ctx->unk4E;
                        D_800A3952 = 5;
                        D_800A3940[0] = 0;
                        D_800A3941 = 0;
                        D_800A3956 = 0;
                        ctx->unk4C = 3;
                        ctx->unk4E = 0;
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
}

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

extern s32 D_80077520[];
extern u8 D_80077540[], D_80077608[];
void func_8001E3EC(s32 i, s32 mode, s32 duration, s32 arg);
void func_8001ECD8(s32 i, s32 mode);
void func_80021110(void);

/* Select one of two audio tables and return the entry's cache status. */
u8 func_8001E118(s32 i, s32 alternate, s32 arg) {
    if (!alternate) {
        func_80029548(D_80077520[D_80077540[i]]);
        if (i != 10) {
            func_8001E3EC(i, 0, 60, arg);
            func_8001ECD8(i, 0);
            func_8001FFE8(42);
            func_8002E3B0(0);
        }
    } else {
        func_80029548(D_80077520[D_80077608[i]]);
        if (i != 10) {
            func_8001E3EC(i, 1, 1, arg);
            func_8001ECD8(i, 1);
            func_80020DDC(2);
            func_80021110();
        }
    }
    return D_8009C10C[i];
}

/* Start an uncached audio entry and record its activation. */
u8 func_8001E220(s32 i, s32 unused, s32 arg) {
    if (D_8009C10C[i] == 0) {
        if (i == 1) {
            if (*(s32 *)&D_8009BCC8 == 0) {
                D_8009C10D++;
            }
        } else {
            D_8009C10C[i]++;
        }
        func_80029548(D_80077520[D_80077540[i]]);
        if (i != 10) {
            func_8001E3EC(i, 0, 60, arg);
            func_8001ECD8(i, 0);
            func_8001FFE8(42);
            func_8002E3B0(0);
        }
    }
    return D_8009C10C[i];
}

/* Invalidate an audio entry and restart eligible streams in alternate mode. */
u8 func_8001E31C(s32 i, s32 arg) {
    u8 index;

    if (D_8009C10C[i] != 0xFF) {
        /* Publish the invalidation before loading the selected audio entry. */
        do {
            index = D_80077608[i];
            D_8009C10C[i] = 0xFF;
        } while (0);
        func_80029548(D_80077520[index]);
        if (i != 10) {
            func_8001E3EC(i, 1, 1, arg);
            func_8001ECD8(i, 1);
            func_80020DDC(2);
            func_80021110();
        }
    }
    return D_8009C10C[i];
}

/* Lookup byte table D_8009C10C[i]. */
u8 func_8001E3D8(s32 i) { return D_8009C10C[i]; }

extern s16 D_800A38C2;
extern u8 *D_1F80039C;
extern u8 *volatile D_1F80033C[];
extern u8 *D_800776D0[];
extern SVec2 D_800774F2;
extern s16 D_800774F8[], D_80077508[][2], D_8007750A[][2];
extern s8 **D_80139330;
extern s8 **D_8013CC1C;
extern s8 **D_80137998;
extern s8 **D_80132CAC;
extern s8 **D_80121BE0;
extern s8 **D_80118018;
extern s8 **D_8012CB9C;
extern s8 **D_80130DD8;
extern s8 **D_8011B4C8;
extern s8 **D_80118C38;
extern s8 **D_80119B44;
extern s8 **D_80128018;
extern s8 **D_8011A5CC;
extern s8 **D_8011B2A8;
extern s8 **D_8011BDC0;
extern s8 **D_800F077C;
extern s8 **D_800F00BC;
extern s8 **D_8011E3A0;
extern s8 **D_80102000;
extern s8 **D_80119334;
extern s8 **D_801177F8;

/* Create the objects listed for this index in the current stage and area. */
void func_8001E3EC(s32 i, s32 mode, s32 duration, s32 arg) {
    s16 x, y;
    u16 *data;
    /* Keep the masked halfword in v0 while forming the type index. */
    register s32 entry asm("v0");
    s32 count, first, special;
    s8 **table, *p;
    Obj *o;
    s32 type;

    if (i == 1) {
        x = D_800A53AA - D_800A38C2;
        y = D_800A53AE - D_1F8000F2;
        duration = 1;
    }
    data = (u16 *)D_1F80039C;
    data = (u16 *)((u8 *)data + data[4]);
    entry = D_800776D0[D_8009BCC8][i];
    data = (u16 *)((u8 *)data + *(entry == 255 ? data + 1 : data + entry));
    count = 0;
    /* Only stage and area pairs with a table are valid here. */
    switch (D_8009BCC8) {
    case 0: table = D_80139330; break;
    case 1: table = D_8013CC1C; break;
    case 2:
        switch (D_8009BCCA) {
        case 0: table = D_800F00BC; break;
        case 1: case 2: case 4: case 5: table = D_8011E3A0; break;
        case 3: table = D_800F077C; break;
        }
        break;
    case 3: table = D_80137998; break;
    case 4: table = D_80132CAC; break;
    case 5:
        switch (D_8009BCCA) {
        case 0: case 2: table = D_80102000; break;
        case 1: case 3: table = D_80119334; break;
        }
        break;
    case 6: table = D_80121BE0; break;
    case 7: table = D_80118018; break;
    case 8:
        switch (D_8009BCCA) {
        case 0: case 2: table = D_80102000; break;
        case 1: case 3: table = D_801177F8; break;
        }
        break;
    case 9: table = D_8012CB9C; break;
    case 10: table = D_80130DD8; break;
    case 11: table = D_8011B4C8; break;
    case 12: table = D_80118C38; break;
    case 13: table = D_80119B44; break;
    case 14: table = D_80128018; break;
    case 16: table = D_8011A5CC; break;
    case 17: table = D_8011B2A8; break;
    case 18: table = D_8011BDC0; break;
    case 19:
        switch (D_8009BCCA) {
        case 0: table = D_800F00BC; break;
        case 1: table = D_8011E3A0; break;
        case 2: table = D_80102000; break;
        }
        break;
    }
    first = 0;
    special = 0;
    p = table[i];
    D_8009BC9B = 1;
    for (; *p != -1; p += 4) {
        s16 *depth;
        u8 *state;
        SVec2 *pos;
        s32 one;

        o = (Obj *)func_80018594();
        /* Group these loop invariants so GCC hoists them in this order.
           Depth and state refer to player offsets 0x1A and 0x9E. */
        do {
            one = 1;
            pos = &D_800774F2;
            depth = &D_800A53B2;
            state = (u8 *)depth + 0x84;
            break;
        } while (1);
        if (o) {
            /* Separate byte stores from the shared halfword and comparison constant. */
            register s32 enabled asm("v0") = 1;
            o->unk0 = enabled;
            o->unk2 = enabled;
            o->unk3 = mode;
            o->unkD = enabled;
            o->unk8 = 0x7D16;
            o->unk1E = 0;
            o->unkF = -90;
            o->unk2E = one;
            /* Reuse v1 for flags and the slot address. The volatile slot is
               read twice, with v0 holding the first pointer across the reload. */
            {
                register s32 flags asm("v1") = o->unk1C;
                flags |= 0x80;
                o->unk1C = flags;
            }
            o->unk20 = duration;
            {
                register u8 *volatile *slot asm("v1") = D_1F80033C;
                register u8 *header asm("v0") = *slot;
                register u8 *base asm("v1") = *slot;
                *(u8 **)((u8 *)o + 0xA0) = base + *(s32 *)(header + 4);
            }
            if (i == one) {
                /* Keep Y in a0 across the saved stores. The single pass
                   keeps GCC from combining the two player depth reads. */
                register s32 fy asm("a0");
                s32 z, fx;
                do {
                    o->x.w = fx = (x - 160) << 16;
                    o->y.w = fy = y << 16;
                    o->z.w = (*depth + 10) << 16;
                    o->unk30 = fx;
                    o->unk34 = fy;
                    break;
                } while (1);
                z = *depth + 10;
                o->unk38 = z << 16;
            } else {
                o->x.w = pos->x << 16;
                o->y.w = pos->y << 16;
                o->z.w = 0;
                o->unk30 = pos->x << 16;
                o->unk34 = pos->y << 16;
                o->unk38 = 0;
            }
            o->unkC = count++;
            entry = *data++;
            type = p[3] & 15;
            *(u16 *)o->padBC = entry & 0xFFF;
            *(u16 *)((u8 *)o + 0xC0) = D_800774F8[type];
            o->unkC4 = p[1] * 10;
            *(u16 *)&o->unkC6 = p[2] * 14;
            *(u16 *)o->padC8 = D_80077508[type][0];
            *(u16 *)(o->padC8 + 2) = D_8007750A[type][0];
            *(u16 *)&o->unkCC = (u8)p[3];
            *(u16 *)(o->padCD + 1) = 0;
            if (D_8009C618 != 3 && !first) {
                if (arg) {
                    u8 *flag = &D_8009BCA7;
                    enabled = *flag;
                    *(u16 *)(o->padCD + 3) = enabled;
                    enabled = 1;
                    *flag = enabled;
                    D_8009BCAA = enabled;
                    if (arg != 4 && (!state[0] || state[0xE] < 2)) {
                        ((Obj *)(state - 0x9E))->unk4 = 5;
                        ((Obj *)(state - 0x9E))->unk5 = 0;
                        ((Obj *)(state - 0x9E))->unk6 = 0;
                        ((Obj *)(state - 0x9E))->unk7 = 0;
                    } else if (!D_8009BCA8) {
                        enabled = 1;
                        D_8009BCA6 = enabled;
                    }
                    *(u16 *)(o->padCD + 1) = arg;
                }
                *(u16 *)(o->padCD + 1) |= 0x8000;
                first = 1;
            }
            if (i == 15 && mode == one && !special) {
                special = 1;
                o->unkD2 = 39;
                *(u16 *)(o->padCD + 1) = 0x8002;
            } else {
                o->unkD2 = 0;
            }
        }
    }
}

typedef struct { u32 addr : 24; u32 len : 8; } SpriteLoadTag;

/* Reuse a cached sprite or upload four strips to the last free cell. */
s16 func_8001EA40(s32 item) {
    s16 slot = -1;
    s32 i, strip;
    u16 *src, *dest;
    u16 width, height, advance, attr;
    SpriteLoadTag *packet;
    TileRect rect;

    for (i = 0; i < 48; i++) {
        if (D_800AFF18[i].unk0 == item) {
            D_800AFF18[i].unk2++;
            return (s16)i;
        }
        if (D_800AFF18[i].unk0 == -1) {
            slot = i;
        }
    }
    if (slot == -1) {
        return -1;
    }
    D_800AFF18[slot].unk2 = 1;
    src = (u16 *)D_1F800398[1];
    dest = (u16 *)((item * 2) + (u32)src);
    src = (u16 *)((u8 *)src + dest[0x48]);
    width = *src++;
    height = *src++;
    advance = *src++;
    attr = *src++;
    D_800AFF18[slot].unk0 = item;
    D_800AFF18[slot].unk8 = 0;
    D_800AFF18[slot].w = advance;
    D_800AFF18[slot].h = height;
    D_800AFF18[slot].unk9 = attr;

    for (strip = 0; strip < 4; strip++) {
        packet = (SpriteLoadTag *)D_1F800164;
        rect.x = D_800AFF18[slot].u;
        rect.y = D_800AFF18[slot].v + strip * (height >> 2);
        rect.w = width;
        rect.h = height >> 2;
        SetDrawLoad(packet, &rect);
        dest = (u16 *)(packet + 4);
        for (i = 0; i < width * (height >> 2); i++) {
            *dest++ = *src++;
        }
        packet->addr = ((SpriteLoadTag *)D_1F8001E0)[1].addr;
        ((SpriteLoadTag *)D_1F8001E0)[1].addr = (u32)packet;
        D_1F800164 += 0x44;
    }
    return slot;
}

extern SVec2 D_80077720[];

/* Create one object per decimal digit, starting with the units digit. */
void func_8001ECD8(s32 i, s32 mode) {
    s32 digits[8];
    s32 value, count, j, n;
    Obj *obj;

    if (!mode) {
        value = D_80077520[D_80077540[i]];
    } else {
        value = D_80077520[D_80077608[i]];
    }
    if (!value) {
        return;
    }
    n = value;
    digits[0] = n % 10;
    n /= 10;
    digits[1] = n % 10;
    n /= 10;
    digits[2] = n % 10;
    n /= 10;
    digits[3] = n % 10;
    n /= 10;
    digits[4] = n % 10;
    n /= 10;
    digits[5] = n % 10;
    n /= 10;
    digits[6] = n % 10;
    n /= 10;
    digits[7] = n % 10;

    if (value < 10) {
        count = 1;
    } else if (value < 100) {
        count = 2;
    } else if (value < 1000) {
        count = 3;
    } else if (value < 10000) {
        count = 4;
    } else if (value < 100000) {
        count = 5;
    } else if (value < 1000000) {
        count = 6;
    } else if (value < 10000000) {
        count = 7;
    } else {
        count = 8;
    }
    for (j = 0; j < count; j++) {
        obj = func_800183E4();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x22;
            obj->unk3 = mode;
            obj->unkC = digits[j];
            obj->unkD = 1;
            obj->unk8 = 0x7D16;
            obj->unk2E = 1;
            obj->unkF = 0;
            obj->x.w = (count * 8 + 160 - j * 16) << 16;
            obj->y.w = 144 << 16;
            obj->z.w = 0;
            obj->unk1C |= 0x80;
            obj->unkB4 = D_80077720[mode].x;
            obj->unkB6 = D_80077720[mode].y;
        }
    }
}

typedef struct {
    u8 *input[2];
    s32 inputIndex;
    u8 *output[2];
    s32 outputIndex;
    TileRect display[2];
    s32 displayIndex;
    TileRect strip;
    s32 complete;
} MovieBuffer;

typedef struct {
    u8 pad0[8];
    u32 frame;
    u8 padC[4];
    u16 width, height;
} MovieFrameHeader;

extern s16 D_80077728[];
extern u8 D_80077758[];
s32 StGetNext(u32 **data, MovieFrameHeader **header);
s32 CdMix(void *mix);
s32 DecDCTvlc(void *data, void *dest);
void StFreeRing(void *data);

/* Submit a streamed movie frame to the alternating decoder buffers. */
s32 func_8001EFE8(MovieBuffer *buf) {
    /* Keep the descriptor in s1 while s0 holds the ring pointer. */
    register MovieBuffer *b __asm__("$17") = buf;
    u32 *data;
    MovieFrameHeader *header;
    u32 *frame;

    /* The single pass keeps the stream call in its own scheduling block. */
    do {
        if (StGetNext(&data, &header)) {
            frame = 0;
            break;
        }
        if (header->frame >= D_80077728[D_1F8001CD] - 3) {
            *(s16 *)((u8 *)D_1F8001D4 + 0x48) = 3;
            CdMix(D_80077758);
        }
        if (D_1F8001CD == 21 && !*((u8 *)D_1F8001D4 + 0x68) && header->frame >= 15) {
            func_80020AF0(0);
            *((u8 *)D_1F8001D4 + 0x68) = 1;
        }
        frame = data;
        b->display[0].w = b->display[1].w = header->width;
        b->display[0].h = b->display[1].h = header->height;
        b->strip.h = header->height;
    } while (0);

    if (!frame) {
        return 0;
    }
    b->inputIndex = 1 - b->inputIndex;
    DecDCTvlc(frame, b->input[b->inputIndex]);
    StFreeRing(frame);
    D_1F8001D4->unk4E = 1;
    return 1;
}

/* Set the indexed movie location and issue CD command 0x15 on success. */
void func_8001F158(s16 i)
{
    if (CdControl(2, D_800791A0[D_80078F80[D_8007775C[i]]], 0))
        CdControlF(0x15, 0);
}

extern TileRect D_8009B028[], D_8009B03C;
extern s32 D_8009B044;
/* Publish the buffer swap before reading the display index. */
extern volatile s32 D_8009B024, D_8009B038;
extern s16 D_8009B040, D_8009B042;
void DecDCTout(void *buffer, s32 words);
extern MovieBuffer D_8009B010;
extern s32 D_8009B018;
void func_8001F5D0(MovieBuffer *, s16, s16, s16, s32);
void func_8001F634(void *location);
void DecDCToutCallback(void (*callback)(void));
void DecDCTin(void *buffer, s32 mode);
void StUnSetRing(void);
void StClearRing(void);
s32 CdControlB(u8 command, void *param, void *result);

/* Stream and decode movie frames, then stop the CD and end the task. */
void func_8001F1C0(void) {
    /* Keep the three state constants in saved registers before loading b. */
    register s32 play __asm__("s1") = 1;
    register s32 run __asm__("s2") = 2;
    register s32 stop __asm__("s3") = 3;
    MovieBuffer *b = &D_8009B010;
    s32 display, state;
    STask *task = D_1F8001D4;

    D_1F8001CC = 1;
    *(u16 *)((u8 *)task + 0x48) = 0;
    task->unk4E = 0;
    *((u8 *)task + 0x68) = 0;
    for (;;) {
        if (D_1F8001D3 == play) {
            *(u16 *)((u8 *)D_1F8001D4 + 0x48) = stop;
            CdMix(D_80077758);
        }
        state = *(u16 *)((u8 *)D_1F8001D4 + 0x48);
        if (state == play) goto begin;
        if (state >= 2) goto upper;
        if (state == 0) goto init;
        goto yield;

upper:
        if (state == run) goto decode;
        if (state == stop) goto finish;
        goto yield;

init:
        func_8001F5D0(&D_8009B010, 384, 256, 704, 256);
        func_8001F634(D_800791A0[D_80078F80[D_8007775C[D_1F8001CD]]]);
        (*(u16 *)((u8 *)D_1F8001D4 + 0x48))++;
        while (!func_8001EFE8(&D_8009B010)) {}
        goto yield;

begin:
        D_1F8001CC = run;
        *(u16 *)((u8 *)D_1F8001D4 + 0x48) = run;

decode:
        while (!D_1F8001D4->unk4E) {
            func_8001EFE8(&D_8009B010);
        }
        DecDCTin(b->input[D_8009B018], 2);
        display = D_1F8001F4;
        b->displayIndex = display;
        b->strip.x = D_8009B028[display].x;
        b->strip.y = D_8009B028[display].y;
        /* Index from the descriptor first to preserve the address addition order. */
        DecDCTout(((MovieBuffer *)((u32)b + (D_8009B024 << 2)))->output[0],
                  b->strip.w * b->strip.h / 2);
        D_1F8001D4->unk4E = 0;
        while (!func_8001EFE8(b) && D_8009B044 != play) {}
        if (!D_8009B044) {
            do {} while (!b->complete);
        }
        SetDispMask(1);
        D_8009B044 = 0;
        D_1F8001CC = 3;
        D_1F8001E8 = 0;
        goto yield;

finish:
        DecDCToutCallback(0);
        StUnSetRing();
        StClearRing();
        CdControlB(9, 0, 0);
        D_1F8001CC = 0;
        D_1F8001D3 = 0;
        func_80017208();

yield:
        func_800171D4(1);
    }
}

/* Upload one movie strip, then request another or mark the frame complete. */
void func_8001F4D4(void) {
    TileRect *strip = &D_8009B03C;
    void **buffers = (void **)((u32)strip - 0x20);
    s32 next, display;
    /* Keep the advanced coordinate in one register across the display lookup. */
    register s16 x __asm__("$2");

    LoadImage(strip, buffers[D_8009B024]);
    next = 1 - D_8009B024;
    D_8009B024 = next;
    x = strip->x + 16;
    /* Publish the strip position before fetching the display rectangle. */
    *(volatile s16 *)&strip->x = x;
    display = D_8009B038;
    if (x < D_8009B028[display].x + D_8009B028[display].w) {
        DecDCTout(buffers[next], D_8009B040 * D_8009B042 / 2);
    } else {
        D_8009B044 = 1;
        strip->x = x - 16;
    }
}

/* Initialise both movie buffers and set the display positions and strip size. */
void func_8001F5D0(MovieBuffer *b, s16 x, s16 y, s16 z, s32 w)
{
    b->input[0] = D_800B3188;
    b->input[1] = D_800C3188;
    b->output[0] = D_800D3188;
    b->output[1] = D_800D5188;
    b->inputIndex = 0;
    b->outputIndex = 0;
    b->display[0].x = x;
    b->display[0].y = y;
    b->display[1].x = z;
    b->complete = 0;
    b->strip.w = 0x10;
    b->strip.h = 0xE0;
    b->display[1].y = w;
}

void StSetRing(void *buffer, s32 size);
void StSetStream(s32 mode, s32 start, s32 end, void (*before)(void), void (*after)(void));
s32 CdRead2(s32 mode);
extern u8 D_80077754[];

/* Configure the movie decoder and start reading from the supplied disc location. */
void func_8001F634(void *location) {
    register s32 read_mode; /* Keep the mode in a saved register across retries. */

    DecDCTReset(0);
    DecDCToutCallback(func_8001F4D4);
    CdMix(D_80077754);
    StSetRing(D_800D7188, 0x20);
    StSetStream(0, 1, -1, 0, 0);
    while (!CdControl(2, location, 0)) {
    }
    read_mode = 0x1C0;
    while (!CdRead2(read_mode)) {
    }
}

typedef struct {
    u16 command;
    u16 argument;
} SoundQueueEntry;

extern SoundQueueEntry D_800A3068[];
extern s16 D_8009C9F0, D_800A32F8, D_8009E638;

extern s16 D_8009B084, D_8009B080, D_8009B088, D_8009B090;
extern s16 D_8009B09C, D_8009B098, D_8009B0A0, D_8009B0A4, D_8009B094, D_8009B0A8;
extern s16 D_8009B0AC, D_8009B0B0, D_8009B0B4, D_8009B0B8, D_8009B0BC, D_8009B0C0;
extern s16 D_8009B07C, D_8009B08C;
extern void SsSeqStop(s16);
extern void SsSeqClose(s16);
extern s16 D_8009E430, D_800A3020;
void SpuGetAllKeysStatus(u8 *);
s16 SsUtChangePitch(s16, s16, s16, s16, s16, s16, s16);
s16 SsIsEos(s16, s16);
s32 func_8001FAE4(s32 command);
s32 func_8001FD20(u16 voice);
s32 func_8001FD80(s32 command);
s32 func_8001FDC4(s32 command);
s32 func_8001FE60(s32 command);
void func_80021148(void);

/* Refresh voice priorities, drain the sound queue and advance volume and pitch. */
void func_8001F6D4(void) {
    s32 i;
    u16 command;

    SpuGetAllKeysStatus(D_8009E438);
    for (i = 0; i < 24; i++) {
        if (!D_8009E438[i]) {
            D_8009BC28[i] = 15;
        }
    }
    while (D_8009C9F0) {
        command = D_800A3068[D_800A32F8].command;
        switch (command & 0xF000) {
        case 0:
            func_8001FAE4(command);
            break;
        case 0x1000:
            func_8001FD20(command & 0xFF);
            break;
        case 0x8000:
            func_8001FD80(command);
            break;
        case 0x9000:
            func_8001FDC4(command);
            break;
        case 0xA000:
            func_8001FE60(command);
            break;
        }
        D_800A32F8 = (D_800A32F8 + 1) & 0x7F;
        D_8009C9F0--;
    }

    if (!D_8009B074 && D_8009B07C) {
        if (--D_8009B080 == 0) {
            D_8009B080 = D_8009B084;
            if (D_8009B088 < 0) {
                D_8009B08C += D_8009B088;
                if (D_8009B08C <= 0) {
                    if (D_800A2790 != -1) {
                        SsSeqStop(D_800A2790);
                        SsSeqClose(D_800A2790);
                        D_800A2790 = -1;
                    }
                    D_8009B07C = 0;
                }
            } else if (D_8009B08C >= D_8009B090) {
                D_8009B07C = 0;
            }
            D_8009B078 = D_8009B08C;
        }
        SsSeqSetVol(D_800A2790, D_8009B08C, D_8009B08C);
    }
    if (D_8009B094) {
        if (--D_8009B098 == 0) {
            D_8009B098 = D_8009B09C;
            D_8009B0C0 += D_8009B0A0;
            if (D_8009B0C0 < 0) {
                D_8009B0C0 += 128;
                D_8009B0BC--;
            } else if (D_8009B0C0 >= 128) {
                D_8009B0C0 -= 128;
                D_8009B0BC++;
            }
            SsUtChangePitch(D_8009B0A8, D_8009B0AC, D_8009B0B0, D_8009B0B4,
                            D_8009B0B8, D_8009B0BC, D_8009B0C0);
        }
        if (--D_8009B0A4 == 0) {
            func_8001FD20(D_8009B0A8);
            D_8009B094 = 0;
        }
    }
    if (D_8009B074) {
        func_80021110();
        if (D_8009E430 != -1 && !SsIsEos(D_8009E430, 0)) {
            func_80021148();
        }
    }
}

extern s16 D_800A306A[], D_1F8003A8[];
extern s32 D_8009B070;
extern s16 SsUtKeyOnV(s16, s16, s16, s16, s32, s32, s32, s32);
Frame8 *func_8001FCE4(u16 i);

/* Start the queued sound if its priority permits, applying the requested overrides. */
s32 func_8001FAE4(s32 command) {
    u8 *sound = (u8 *)func_8001FCE4(command & 0x3FF);
    s16 voice = D_800A306A[D_800A32F8 * 2];
    s16 *priority;
    u8 requested;
    s32 current;

    D_8009E438[voice] = 1;
    D_800A3030[voice] = -1;
    priority = &D_8009BC28[voice];
    current = *priority;
    requested = sound[5];
    if (current < requested) {
        return -1;
    }
    *priority = requested;
    switch (command & 0xC00) {
    case 0:
        D_8009B070 = SsUtKeyOnV(voice, D_1F8003A8[sound[0]], sound[1], sound[2], sound[3], 0, sound[4], sound[4]);
        break;
    case 0x400:
        D_8009B070 = SsUtKeyOnV(voice, D_1F8003A8[sound[0]], sound[1], sound[2], (s16)D_800A2818, 0, sound[4], sound[4]);
        break;
    case 0x800:
        D_8009B070 = SsUtKeyOnV(voice, D_1F8003A8[sound[0]], sound[1], sound[2], sound[3], 0, (s16)D_8009C9F8, (s16)D_8009C9F8);
        break;
    case 0xC00:
        D_8009B070 = SsUtKeyOnV(voice, D_1F8003A8[sound[0]], sound[1], sound[2], (s16)D_800A2818, 0, (s16)D_8009C9F8, (s16)D_8009C9F8);
        break;
    }
    return D_8009B070;
}

/* Return the sound entry for sound id (two-level table). */
Frame8 *func_8001FCE4(u16 i) { return D_80077AEC[D_800778E4[i * 2]] + D_800778E5[i * 2]; }

/* Key off voice v if it is active; returns -1 if inactive. */
s32 func_8001FD20(u16 v)
{
    if (D_8009E438[v] != 0) {
        D_8009BC28[v] = 15;
        return SsUtKeyOffV(v);
    }
    return -1;
}

/* Set one of two sound params by command class (x & 0xF00). */
s32 func_8001FD80(s32 x)
{
    switch (x & 0xF00) {
    case 0: D_800A2818 = x & 0xFF; break;
    case 0x100: D_8009C9F8 = x & 0xFF; break;
    }
    return 0;
}

/* Set sequence params by command class (x & 0xF00); class 0x100 is sign-extended. */
s32 func_8001FDC4(s32 x)
{
    switch (x & 0xF00) {
    case 0:
        D_8009B084 = x & 0xFF;
        D_8009B080 = 1;
        break;
    case 0x100:
        x &= 0xFF;
        D_8009B088 = x;
        if (x >= 0x80) D_8009B088 = x | 0xFF00;
        break;
    case 0x200:
        D_8009B090 = x & 0xFF;
        break;
    }
    return 0;
}

extern s32 D_8009B070;
/* Set sequence params (second set) by command class (x & 0xF00). */
s32 func_8001FE60(s32 x)
{
    switch (x & 0xF00) {
    case 0:
        D_8009B09C = x & 0xFF;
        D_8009B098 = 1;
        break;
    case 0x100:
        x &= 0xFF;
        D_8009B0A0 = x;
        if (x >= 0x80) D_8009B0A0 = x | 0xFF00;
        break;
    case 0x200:
        D_8009B0A4 = x & 0xFF;
        break;
    case 0x300:
        D_8009B094 = 1;
        D_8009B0A8 = D_8009B070;
        break;
    }
    return 0;
}

/* Allocate an SPU voice 0x10..0x17: first free one, else one whose priority is >= the sound priority; -1 if none. */
s32 func_8001FF28(s32 id)
{
    s32 i;
    u8 prio;
    s32 k;
    for (i = 0x17; i >= 0x10; i--) {
        if (D_8009E438[i] == 0 && D_800A3050[i - 0x10] == -1)
            return i;
    }
    i = 0x17;
    k = (u16)id * 2;
    {
        Frame8 *f = D_80077AEC[D_800778E4[k]];
        f += D_800778E5[k];
        prio = ((u8 *)f)[5];
    }
    for (; i >= 0x10; i--) {
        if (D_8009BC48[i - 0x10] >= prio)
            return i;
    }
    return -1;
}

/* Play the sound and return its allocated channel. */
s32 func_8001FFE8(s32 id) {
    s32 channel = func_8001FF28(id);

    if (channel == -1) {
        return -1;
    }
    if (func_80020EEC((u16)id & 0x3FF, channel) != -1) {
        D_800A3030[channel] = id;
    }
    return channel;
}

/* Play sound id with param a (command 0x8000|a, then 0x400|id); returns channel or -1. */
s32 func_80020058(s32 id, s32 arg)
{
    s32 ch = func_8001FF28(id);
    if (ch == -1 || func_80020EEC((arg & 0xFF) | 0x8000, ch) == -1)
        return -1;
    if (func_80020EEC((id & 0x3FF) | 0x400, ch) != -1)
        D_800A3030[ch] = id;
    return ch;
}

/* Like func_80020058 with commands 0x8100 / 0x800. */
s32 func_800200EC(s32 id, s32 arg)
{
    s32 ch = func_8001FF28(id);
    if (ch == -1 || func_80020EEC((arg & 0xFF) | 0x8100, ch) == -1)
        return -1;
    if (func_80020EEC((id & 0x3FF) | 0x800, ch) != -1)
        D_800A3030[ch] = id;
    return ch;
}

/* Set both sound parameters and start playback on the selected channel. */
s32 func_80020180(s32 id, s32 first, s32 second) {
    u16 stage = D_8009BCC8;
    s32 channel;

    if ((stage == 2 || stage == 19) && id == 50) {
        id = 97;
    }
    channel = func_8001FF28(id);
    if (channel == -1 ||
        func_80020EEC((first & 0xFF) | 0x8000, channel) == -1 ||
        func_80020EEC((second & 0xFF) | 0x8100, channel) == -1) {
        return -1;
    }
    if (func_80020EEC((id & 0x3FF) | 0xC00, channel) != -1) {
        D_800A3030[channel] = id;
    }
    return channel;
}


/* Stop the previous pitch change and queue a new timed effect on an allocated voice. */
s32 func_80020264(s32 id, s32 interval, s32 step, s32 duration) {
    u16 sound;
    u8 *entry;
    s32 channel;

    if (D_8009B094) {
        u16 voice = D_8009B0A8;

        if (D_8009E438[voice]) {
            D_8009BC28[voice] = 15;
            SsUtKeyOffV(voice);
        }
        D_8009B094 = 0;
    }
    sound = id;
    entry = (u8 *)(D_80077AEC[D_800778E4[sound * 2]] + D_800778E5[sound * 2]);
    D_8009B0AC = D_1F8003A8[entry[0]];
    D_8009B0B0 = entry[1];
    D_8009B0B4 = D_8009B0BC = entry[3];
    D_8009B0B8 = D_8009B0C0 = 0;
    channel = func_8001FF28(id);
    if (channel == -1 ||
        func_80020EEC(id & 0x3FF, channel) == -1 ||
        func_80020EEC((interval & 0xFF) | 0xA000, channel) == -1 ||
        func_80020EEC((step & 0xFF) | 0xA100, channel) == -1 ||
        func_80020EEC((duration & 0xFF) | 0xA200, channel) == -1) {
        return -1;
    }
    if (func_80020EEC(0xA300, channel) != -1) {
        D_800A3030[channel] = sound;
    }
    return channel;
}

extern s16 D_1F8003A8[];
extern s16 SsUtKeyOnV(s16, s16, s16, s16, s32, s32, s32, s32);
/* Key on the voice allocated for sound id using its table entry (pitch from D_1F8003A8). */
s32 func_80020434(s32 id)
{
    s32 ch = func_8001FF28(id);
    u8 *e;
    id = (id & 0x3FF) * 2;
    e = (u8 *)(D_80077AEC[D_800778E4[id]] + D_800778E5[id]);
    return SsUtKeyOnV(ch, D_1F8003A8[e[0]], e[1], e[2], e[3], 0, e[4], e[4]);
}

/* Like func_80020434 but with an explicit note. */
s32 func_800204E0(s32 id, s16 note)
{
    s32 ch = func_8001FF28(id);
    u8 *e;
    id = (id & 0x3FF) * 2;
    e = (u8 *)(D_80077AEC[D_800778E4[id]] + D_800778E5[id]);
    return SsUtKeyOnV(ch, D_1F8003A8[e[0]], e[1], e[2], note, 0, e[4], e[4]);
}

/* Send sound command 0x1000|x. */
void func_8002059C(s32 x) { func_80020EEC((x & 0xFF) | 0x1000, x); }

extern s16 D_800A3050[], D_8009BC48[];
/* Key off all active voices 0x10..0x17. */
void func_800205C4(void)
{
    s32 i;
    for (i = 0x10; i < 0x18; i++) {
        if (D_8009E438[i]) {
            D_8009BC48[i - 0x10] = 15;
            D_800A3050[i - 0x10] = -1;
            SsUtKeyOffV(i);
        }
    }
}

/* func_80020778(-1). */
void func_8002065C(void) { func_80020778(-1); }

/* func_80020778(x). */
void func_8002067C(s16 x) { func_80020778(x); }

/* Apply the stage and area volume adjustments to a supplied value. */
s32 func_800206A0(s32 value) {
    switch (D_8009BCC8) {
    case 0:
    case 2:
        value += 5;
        break;
    case 6:
        switch (D_8009BCCA) {
        case 0:
            value -= 5;
            break;
        /* Separate equal cases preserve the original three-way dispatch. */
        case 1:
            value += 12;
            break;
        case 2:
            value += 12;
            break;
        }
        break;
    case 9:
        switch (D_8009BCCA) {
        case 0:
            value -= 11;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            value += 10;
            break;
        }
        break;
    }
    return value;
}

extern u16 D_80077B5C[];
s16 SsSeqOpen(void *data, s16 bank);
void SsSetMVol(s16 left, s16 right);
void SsSeqPlay(s16 id, u8 mode, s16 count);
extern s16 D_8009BC58, D_80077B8C[];
extern u8 D_80077D40[][4];
extern u8 D_80077CE8[][4], *D_80077C48[];
extern s32 D_80077C98[];
void func_800210A8(s32 mode, s16 depth);

/* Start the stage sequence with adjusted volume and area-specific reverb. */
s32 func_80020778(s16 depth) {
    /* Keep the fade target in v1 and copy a1 to s0 across SsSeqSetVol. */
    register s16 value __asm__("$16");
    register s32 adjusted __asm__("$5");
    register s32 target __asm__("$3");
    u16 *stage;

    if (D_800A2790 != -1) {
        SsSeqStop(D_800A2790);
        SsSeqClose(D_800A2790);
        D_800A2790 = -1;
    }
    D_8009B074 = 0;
    D_8009BC58 = D_1F8003A8[D_80077CE8[0][1]];
    D_800A2790 = SsSeqOpen(D_8009C998[D_80077CE8[0][0]], D_8009BC58);
    SsSetMVol(100, 100);
    stage = &D_8009BCC8;
    if (D_80077CE8[*stage][2]) {
        SsSeqSetVol(D_800A2790, 0, 0);
        D_8009B08C = 0;
        target = (s16)D_80077B5C[*stage];
        switch (D_8009BCC8) {
        case 0:
        case 2:
            target += 5;
            break;
        case 6:
            switch (D_8009BCCA) {
            case 0:
                target -= 5;
                break;
            /* Separate equal cases preserve the original three-way dispatch. */
            case 1:
                target += 12;
                break;
            case 2:
                target += 12;
                break;
            }
            break;
        case 9:
            switch (D_8009BCCA) {
            case 0:
                target -= 11;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                target += 10;
                break;
            }
            break;
        }
        D_8009B090 = target;
        D_8009B07C = 1;
    } else {
        adjusted = (s16)D_80077B5C[*stage];
        switch (D_8009BCC8) {
        case 0:
        case 2:
            adjusted += 5;
            break;
        case 6:
            switch (D_8009BCCA) {
            case 0:
                adjusted -= 5;
                break;
            /* Separate equal cases preserve the original three-way dispatch. */
            case 1:
                adjusted += 12;
                break;
            case 2:
                adjusted += 12;
                break;
            }
            break;
        case 9:
            switch (D_8009BCCA) {
            case 0:
                adjusted -= 11;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                adjusted += 10;
                break;
            }
            break;
        }
        value = adjusted;
        SsSeqSetVol(D_800A2790, value, value);
        D_8009B078 = value;
        D_8009B07C = 0;
    }
    if (depth < 0) {
        /* Keep the row and area separate from the shared stage index in a0. */
        register s32 area __asm__("$3") = D_8009BCCA;
        register u8 *row __asm__("$2") = D_80077C48[D_8009BCC8];
        func_800210A8(D_80077C98[D_8009BCC8], row[area] << 8);
    } else {
        func_800210A8(1, depth);
    }
    SsSeqPlay(D_800A2790, 1, 1);
    return 0;
}

/* Replace the primary sequence and save its playback volume. */
s32 func_80020AF0(s32 i) {
    s16 *volume;

    if (D_800A2790 != -1) {
        SsSeqStop(D_800A2790);
        SsSeqClose(D_800A2790);
        D_800A2790 = -1;
    }
    D_8009BC58 = D_1F8003A8[D_80077D40[i][1]];
    D_800A2790 = SsSeqOpen(D_8009C998[D_80077D40[i][0]], D_8009BC58);
    SsSetMVol(100, 100);
    {
        /* Set up the table base before scaling the saved index. */
        register s16 *table __asm__("$2") = D_80077B8C;
        volume = table + i;
    }
    SsSeqSetVol(D_800A2790, *volume, *volume);
    D_8009B078 = *volume;
    D_8009B07C = 0;
    SsSeqPlay(D_800A2790, 1, 1);
    return 0;
}

/* Prepare the stage's sequence playback or stop and close the active sequence. */
void func_80020C00(s32 start) {
    if (start) {
        s32 stage = D_8009BCC8;
        /* Keep the playback flags and table value in the retail registers. */
        register s32 active __asm__("$4") = 1;
        register s32 last __asm__("$3");

        D_8009B084 = active;
        D_8009B080 = active;
        D_8009B07C = active;
        last = D_80077B5C[stage];
        D_8009B088 = -1;
        D_8009B08C = last - 1;
    } else {
        if (D_800A2790 != -1) {
            SsSeqStop(D_800A2790);
            SsSeqClose(D_800A2790);
            D_800A2790 = -1;
        }
        D_8009B07C = 0;
    }
}


/* Restore the active sequence volume with the stage and area adjustments. */
void func_80020CB0(void) {
    s32 value;

    if (D_800A2790 == -1) {
        return;
    }
    /* The table lookup and adjustment read the stage independently. */
    value = (s16)D_80077B5C[D_8009BCA0.unk28];
    switch (D_8009BCC8) {
    case 0:
    case 2:
        value += 5;
        break;
    case 6:
        switch (D_8009BCCA) {
        case 0:
            value -= 5;
            break;
        /* Separate equal cases preserve the original three-way dispatch. */
        case 1:
            value += 12;
            break;
        case 2:
            value += 12;
            break;
        }
        break;
    case 9:
        switch (D_8009BCCA) {
        case 0:
            value -= 11;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            value += 10;
            break;
        }
        break;
    }
    SsSeqSetVol(D_800A2790, value, value);
    D_8009B074 = 0;
}


/* Play a secondary sequence, closing the primary sequence for entry 1. */
s32 func_80020DDC(s32 i) {
    if (D_8009E430 != -1) {
        SsSeqStop(D_8009E430);
        SsSeqClose(D_8009E430);
        D_8009E430 = -1;
    }
    if (i == 1 && D_800A2790 != -1) {
        SsSeqStop(D_800A2790);
        SsSeqClose(D_800A2790);
        D_800A2790 = -1;
    }
    D_800A3020 = D_1F8003A8[2];
    D_8009E430 = SsSeqOpen(D_8009C998[i], D_800A3020);
    SsSetMVol(100, 100);
    SsSeqSetVol(D_8009E430, 80, 80);
    SsSeqPlay(D_8009E430, 1, 1);
    return 0;
}

/* Queue a sound command unless the pending ring already contains it. */
s32 func_80020EEC(command, argument)
    s16 command;
    s32 argument;
{
    u8 unused[4]; /* Preserve the original stack frame. */
    s32 i;
    s16 count = D_8009C9F0;
    s16 cursor = D_800A32F8;
    s32 tail;
    u16 next_count;

    for (i = 0; i < count; i++) {
        if (D_800A3068[cursor].command == (u16)command) {
            return -1;
        }
        cursor = (cursor + 1) & 0x7F;
    }

    next_count = D_8009C9F0 + 1;
    tail = D_8009E638;
    D_800A3068[tail].command = command;
    D_800A3068[tail].argument = argument;
    D_8009E638 = (tail + 1) & 0x7F;
    D_8009C9F0 = next_count;
    return 0;
}

/* Stop active sequences, reset voice bookkeeping, and key off all SPU voices. */
void func_80020FAC(void) {
    s32 voice;
    s16 *ids;
    s16 *levels;
    s16 initialLevel;
    s16 unusedId;

    if (D_800A2790 != -1) {
        SsSeqStop(D_800A2790);
        SsSeqClose(D_800A2790);
        D_800A2790 = -1;
    }
    if (D_8009E430 != -1) {
        SsSeqStop(D_8009E430);
        SsSeqClose(D_8009E430);
        D_8009E430 = -1;
    }
    voice = 0;
    initialLevel = 15;
    unusedId = -1;
    ids = D_800A3030;
    levels = D_8009BC28;
    D_8009B07C = 0;
    D_8009B094 = 0;
    do {
        *levels = initialLevel;
        *ids = unusedId;
        ids++;
        voice++;
        levels++;
    } while (voice < 24);
    D_8009E638 = 0;
    D_800A32F8 = 0;
    D_8009C9F0 = 0;
    SpuSetKey(0, 0xFFFFFF);
}

typedef struct { s32 mask; s32 mode; s16 l, r; s32 pad[3]; } RevAttr;
/* Configure and enable SPU reverb (mode, depth). */
void func_800210A8(s32 mode, s16 depth)
{
    RevAttr r;
    r.mask = 7;
    r.mode = mode | 0x100;
    r.l = depth;
    r.r = depth;
    SpuReserveReverbWorkArea(1);
    SpuSetReverbModeParam(&r);
    SpuSetReverb(1);
    SpuSetReverbDepth(&r);
    SpuSetReverbVoice(1, 0xFFFF);
    SpuSetReverbVoice(0, 0xFF0000);
}

/* Mute the current sequence (volume 0). */
void func_80021110(void) { D_8009B074 = 1; SsSeqSetVol(D_800A2790, 0, 0); }

/* Restore the current sequence volume. */
void func_80021148(void) { D_8009B074 = 0; SsSeqSetVol(D_800A2790, D_8009B078, D_8009B078); }

/* Key off SPU voices 16 through 23. */
void func_80021180(s32 unused) { SpuSetKey(0, 0xFF0000); }

extern u8 D_800A15D8[];
extern s32 D_8009B048[], D_8009B060;
extern s16 D_8009B04C, D_8009B04E, D_8009B058, D_8009B05A;
extern void func_8006BA8C(void);
extern void func_80073AF0(s32);
extern void SsSetTableSize(void *, s16, s16);
extern void SsSetTickMode(s32);
extern void SsSetReservedVoice(s8);
extern void SpuSetCommonAttr(void *);
extern void SsStart(void);
void func_80021310(void);

/* Start the sound system and reset voice, bank and sequence state. */
void func_800211A4(void) {
    s32 i;
    s32 empty;

    if (D_80077FA8) {
        func_80021310();
    }
    func_8006BA8C();
    SsSetTableSize(D_800A15D8, 4, 1);
    SsSetTickMode(1);
    func_80073AF0(0);
    SpuSetKey(0, 0xFFFFFF);
    SsSetReservedVoice(16);
    D_8009B048[0] = 0x2C3;
    D_8009B04C = 0x3FFF;
    D_8009B04E = 0x3FFF;
    D_8009B058 = 0x7FFF;
    D_8009B05A = 0x7FFF;
    D_8009B060 = 1;
    SpuSetCommonAttr(D_8009B048);
    SsStart();
    D_8009E638 = 0;
    D_800A32F8 = 0;
    D_8009C9F0 = 0;
    D_8009B078 = 0;
    D_8009B07C = 0;
    D_8009B094 = 0;
    for (i = 0; i < 24; i++) {
        D_8009BC28[i] = 15;
        D_800A3030[i] = -1;
    }
    /* The bank reset loads its sentinel before the loop index. */
    empty = -1;
    for (i = 7; i >= 0; i--) {
        D_1F8003A8[i] = empty;
    }
    D_800A2790 = -1;
    D_8009E430 = -1;
    D_80077FA8 = 1;
}

/* Shut down the sound system. */
void func_80021310(void) { D_80077FA8 = 0; SsEnd(); func_8006E048(); }

extern s32 D_8009C658[], D_8009C758[];

typedef struct {
    s16 id;
    u8 slot;
    u8 tag;
    s32 dest;
    s32 size;
    s32 offset;
    s32 flags;
} Resource;

extern s32 D_8009C8B0;
extern IntPair *D_1F800288;
extern Resource *D_1F80028C;
extern void *D_1F800290;
extern u32 D_1F800294, D_80077D50[][2];
s32 CdSync(s32, void *);
s32 CdRead(s32, void *, s32);
s32 CdReadSync(s32, void *);
void SsVabClose(s16);
u32 SpuSetTransferStartAddr(u32);
u32 SpuWrite(void *, u32);
s32 SpuIsTransferCompleted(s32);
s16 SsVabFakeHead(void *, s16, u32);
s16 SsVabFakeBody(s16);

/* The loader keeps its primary state in the last halfword of STask.pad14. */
#define LOADER_STATE (*(u16 *)((u8 *)D_1F8001D4 + 0x48))

/* Read queued resources and dispatch decompression, image uploads and sound banks. */
void func_80021340(void) {
    TileRect rect;
    u8 mode;
    s32 status;
    s32 start, i, headers, bodies;
    /* Keep the resolved length in s2 across the SPU calls. */
    register s32 transferSize asm("s2");
    u32 *block, *bodyBase, *bodyCursor;
    u32 *headerCursor;
    /* Keep the header base in s3 so the count is read through the cursor. */
    register u32 *headerBase asm("s3");
    u32 offset;
    u32 addr;
    void *src;
    void *dest;

    D_1F8001CE = 0;
    D_8009C8B0 = 0;
    mode = 0x80;
    LOADER_STATE = 0;
    D_1F8001D4->unk4A = 0;
    while (!CdControl(14, &mode, 0)) {
    }
    for (;;) {
        switch (LOADER_STATE) {
        case 0:
            if (D_1F80029C != D_1F8002A0) {
                LOADER_STATE++;
            }
            break;
        case 1:
            D_1F800288 = &D_8009E748[D_1F8002A0];
            D_1F80028C = (Resource *)D_1F800288->a;
            CdControlF(2, D_800791A0[D_1F80028C->id]);
            LOADER_STATE++;
            break;
        case 2:
            status = CdSync(1, 0);
            if (status == 2) {
                LOADER_STATE++;
            } else if (status == 5) {
                s32 count = D_8009C8B0;
                LOADER_STATE = 1;
                D_8009C8B0 = count + 1;
            }
            break;
        case 3:
            D_1F800294 = (*(u32 *)&D_800791A0[D_1F80028C->id][4] + 2047) >> 11;
            switch (D_1F80028C->flags & 15) {
            case 0:
            case 3:
                if (D_1F80028C->flags & 16) {
                    D_1F800290 = D_800B3188;
                } else {
                    D_1F800290 = D_800A3348;
                }
                break;
            case 1:
            case 2:
            case 4:
                D_1F800290 = (void *)D_1F800288->b;
                break;
            }
            if (!CdRead(D_1F800294, D_1F800290, 0x80)) {
                D_8009C8B0++;
            } else {
                LOADER_STATE++;
            }
            break;
        case 4:
            status = CdReadSync(1, 0);
            if (!status) {
                LOADER_STATE++;
            } else if (status == -1) {
                s32 count = D_8009C8B0;
                LOADER_STATE = 1;
                D_8009C8B0 = count + 1;
            }
            break;
        case 5:
            switch (D_1F8001D4->unk4A) {
            case 0:
                switch (D_1F80028C->flags & 15) {
                case 0:
                    switch (D_1F80028C->tag & 0xF0) {
                    case 0x10: D_1F8001D4->unk4A = 2; break;
                    case 0x90: D_1F8001D4->unk4A = 5; break;
                    }
                    break;
                case 1:
                    D_1F8001D4->unk4A++;
                    break;
                case 2:
                case 4:
                    if ((D_1F80028C->tag & 0xF0) == 0x90) {
                        D_1F8001D4->unk4A = 5;
                    } else {
                        goto finish;
                    }
                    break;
                case 3:
                    D_1F8001D4->unk4A = 4;
                    break;
                }
                break;
            case 1:
                if (D_1F80028C->flags & 16) {
                    func_8003EF50((void *)D_1F800288->b, D_800B3188);
                } else {
                    func_8003EF50((void *)D_1F800288->b, D_800A3348);
                }
                D_1F8001D4->unk4A++;
                /* Fall through to upload the decompressed image. */
            case 2:
                /* Image descriptors pack the rectangle into the size and offset words. */
                rect.x = ((s16 *)D_1F80028C)[4];
                rect.y = ((s16 *)D_1F80028C)[5];
                rect.w = ((s16 *)D_1F80028C)[6];
                rect.h = ((s16 *)D_1F80028C)[7];
                if (D_1F80028C->flags & 16) {
                    LoadImage(&rect, D_800B3188);
                } else {
                    LoadImage(&rect, D_800A3348);
                }
                D_1F8001D4->unk4A++;
                break;
            case 3:
                DrawSync(0);
                goto finish;
            case 4:
                /* Fetch the destination before selecting the source buffer. */
                if (D_1F80028C->flags & 16) {
                    do {
                        dest = (void *)D_1F800288->b;
                    } while (0);
                    src = D_800B3188;
                } else {
                    do {
                        dest = (void *)D_1F800288->b;
                    } while (0);
                    src = D_800A3348;
                }
                func_8003EF50(src, dest);
                goto finish;
            case 5:
                start = D_1F80028C->tag & 15;
                if (start == 15) {
                    start = 0;
                }
                block = (u32 *)D_1F800288->b;
                offset = block[1];
                headerBase = (u32 *)((u8 *)block + offset);
                headerCursor = headerBase;
                offset = block[0];
                bodyBase = (u32 *)((u8 *)block + offset);
                bodyCursor = bodyBase;
                headers = *headerCursor / 4 - 1;
                bodies = *bodyCursor / 4 - 1;
                for (i = 0; i < headers; i++) {
                    if (D_1F8003A8[start + i] != -1) {
                        SsVabClose(D_1F8003A8[start + i]);
                    }
                }
                for (i = 0; i < headers; i++) {
                    /* Load the relative header offset into v0 before indexing the table. */
                    register u32 value asm("v0") = *headerCursor++;
                    D_8009C758[start + i] = (s32)headerBase + value;
                }
                for (i = 0; i < bodies; i++) {
                    D_8009C658[start + i] = (s32)bodyBase + *bodyCursor++;
                }
                addr = D_80077D50[((s16 *)D_1F80028C)[7]][0];
                for (i = 0; i < headers; i++) {
                    s32 length;

                    if (i == headers - 1) {
                        length = (s32)bodyBase + *bodyCursor - D_8009C658[start + i];
                    } else {
                        length = D_8009C658[start + i + 1] - D_8009C658[start + i];
                    }
                    transferSize = length;
                    SpuSetTransferStartAddr(addr);
                    SpuWrite((void *)D_8009C658[start + i], transferSize);
                    SpuIsTransferCompleted(1);
                    D_1F8003A8[start + i] = SsVabFakeHead((void *)D_8009C758[start + i], -1, addr);
                    SsVabFakeBody(D_1F8003A8[start + i]);
                    addr += transferSize;
                }
            finish:
                D_1F8001D4->unk4A = 0;
                LOADER_STATE++;
                break;
            }
            break;
        case 6:
            D_1F8002A0 = (D_1F8002A0 + 1) & 127;
            if (D_1F80029C == D_1F8002A0) {
                D_1F8001CE = 1;
                func_80017208();
            } else {
                LOADER_STATE = 1;
                D_1F8001D4->unk4A = 0;
            }
            break;
        }
        func_800171D4(1);
    }
}

#undef LOADER_STATE

/* Stub returning 0. */
s32 func_80021B7C(void) { return 0; }

/* Append (y,x) to the 128-entry ring buffer D_8009E748. */
void func_80021B84(s32 x, s32 y) { s32 i = D_1F80029C; D_8009E748[i].a = y; D_8009E748[i].b = x; D_1F80029C = (i + 1) & 0x7F; }

/* Load sound bank entry i. */
void func_80021BC4(s32 a, s32 i) { func_80021D70(D_8007912C[i]); }

/* Start the sound loader thread (slot 2, func_80021340). */
void func_80021BF4(void) { D_1F8001CE = 0; func_80017154(2, func_80021340); }

extern u8 D_1F8003D2;
extern s32 D_800782F8[];
extern u16 D_801FD8E0;
/* Load sound bank i (if not already loaded) and wait for the loader thread. */
void func_80021C24(s32 i)
{
    if (D_1F8003D2 != i + 1) {
        D_1F8003D2 = i + 1;
        func_80021D70(D_800782F8[i]);
        D_1F8001CE = 0;
        func_80017154(2, func_80021340);
        while (D_1F8001CE == 0) {
            if (D_801FD8E0 == 0) break;
            func_800171D4(1);
        }
    }
}

/* Sound bank table: per bank, [0] header entry, [1..] sub-bank entries. */
extern s32 *D_80079150[];
extern s32 D_1F8002A4[], D_1F8002B0;
/* Load sound bank a header (or key off all voices when c == 0) and its sub-bank b; remember load addresses. */
void func_80021CC8(s32 a, s32 b, s32 c)
{
    s32 *t;
    if (c == 0) {
        func_80021180(1);
    } else {
        t = D_80079150[a];
        func_80021D70(*t);
        D_1F8002A4[0] = D_1F800298;
    }
    t = D_80079150[a];
    func_80021D70(t[b + 1]);
    D_1F8002B0 = D_1F800298;
}

extern u8 D_800E7388[], D_80097FA8[];

/* Each scalar scratchpad symbol names the first slot in a table. */
typedef u8 *ResourcePointers[];
typedef s32 ResourceAddresses[];
typedef ScriptHeader *ScriptPointers[];

/* Queue individual and grouped resources and save the next aligned load address. */
s32 func_80021D70(s32 address) {
    Resource *desc = (Resource *)address;
    s32 dest, saved;
    s32 redirected = 0;
    s32 index;

    /* The first descriptor must supply a destination or restore a saved slot. */
    while (desc->id != -1) {
        if ((desc->tag & 0xD0) != 0xD0 && desc->tag != 0x55 && redirected == 1) {
            dest = saved;
            redirected = 0;
        }
        if (desc->dest) {
            dest = desc->dest;
        }
        if (desc->slot != 255) {
            if (desc->slot < 128) {
                D_1F8002A4[desc->slot] = dest;
            } else {
                dest = D_1F8002A4[desc->slot & 127];
            }
        }
        if (desc->tag == 0xF0) {
            saved = dest;
            dest = (s32)D_800E7388;
            redirected = 1;
        } else if (desc->tag == 0xF8) {
            redirected = 1;
            saved = dest;
            dest = (s32)D_80097FA8;
        }
        D_8009E748[D_1F80029C].a = (s32)desc;
        D_8009E748[D_1F80029C].b = dest;
        D_1F80029C = (D_1F80029C + 1) & 127;
        /* Separate ignored tags preserve the two switch layouts. */
        if ((desc->flags & 15) < 3) {
            index = desc->tag & 15;
            switch (desc->tag & 0xF0) {
            case 0: break;
            case 0x10: break;
            case 0x20: break;
            case 0x30: D_1F8002C8[index] = dest; break;
            case 0x40: (*(ResourcePointers *)&D_1F800310)[index] = (u8 *)dest; break;
            case 0x50: (*(ResourceAddresses *)&D_1F800330)[index] = dest; break;
            case 0x60: (*(ResourcePointers *)&D_1F800348)[index] = (u8 *)dest; break;
            case 0x70: D_1F800308[index] = (u8 *)dest; break;
            case 0x80: D_1F800358[index] = dest; break;
            case 0x90: break;
            case 0xA0: break;
            case 0xB0: D_8009C998[index] = (void *)dest; break;
            case 0xC0: (*(ScriptPointers *)&D_1F8002B8)[index] = (ScriptHeader *)dest; break;
            case 0xD0: D_1F800398[index] = dest; break;
            }
            if ((desc->tag & 0xF0) != 0x10) {
                dest += desc->size;
            }
            desc++;
        } else {
            do {
                index = desc->tag & 15;
                switch (desc->tag & 0xF0) {
                case 0: break;
                case 0x10: break;
                case 0x20: break;
                case 0x30: D_1F8002C8[index] = dest; break;
                case 0x40: (*(ResourcePointers *)&D_1F800310)[index] = (u8 *)dest; break;
                case 0x50: (*(ResourceAddresses *)&D_1F800330)[index] = dest; break;
                case 0x60: (*(ResourcePointers *)&D_1F800348)[index] = (u8 *)dest; break;
                case 0x70: D_1F800308[index] = (u8 *)dest; break;
                case 0x80: D_1F800358[index] = dest; break;
                case 0x90: D_8009C658[index] = dest; break;
                case 0xA0: D_8009C758[index] = dest; break;
                case 0xB0: D_8009C998[index] = (void *)dest; break;
                case 0xC0: (*(ScriptPointers *)&D_1F8002B8)[index] = (ScriptHeader *)dest; break;
                case 0xD0: D_1F800398[index] = dest; break;
                }
                if ((desc->tag & 0xF0) != 0x10) {
                    dest += desc->size;
                }
                desc++;
            } while (desc->flags == -1);
        }
        /* Fall through to round up to the next word. */
        switch (dest & 3) {
        case 1: dest++;
        case 2: dest++;
        case 3: dest++;
        }
    }
    if (redirected == 1) {
        D_1F800298 = saved;
    } else {
        D_1F800298 = dest;
    }
    return 0;
}

extern s32 D_800782F4;
extern s32 D_80099C44[];

/* Clear any cached group, queue an entry and optionally start the loader. */
void func_800222B8(s32 i, s32 start) {
    if (D_1F8003D2) {
        D_1F8003D2 = 0;
        func_80021D70(D_800782F4);
        D_1F8001CE = 0;
        func_80017154(2, func_80021340);
        while (!D_1F8001CE) {
            if (!D_801FD8E0) {
                break;
            }
            func_800171D4(1);
        }
    }
    func_80021D70(D_80099C44[i]);
    if (start) {
        D_1F8001CE = 0;
        func_80017154(2, func_80021340);
    }
}

/* Queue sound data entry i and save the resulting destination cursor. */
void func_800223A0(s32 i) { func_80021D70(D_80078EB0[i]); D_1F8002AC = D_1F800298; }

extern u16 D_1F8001FE;

/* Save the button masks and record new presses and releases. */
void func_800223E0(void) {
    volatile u16 *held = D_8009C9D8;
    s32 pressed;
    s32 current;

    D_8009C9DC = *held;
    D_8009C9DE = D_8009C9DA;
    *held = func_80028D70(0);
    pressed = ~D_8009C9DC & *held;
    /* Refer to the array directly to reload the mask before storing the presses. */
    current = D_8009C9D8[0];
    D_1F8001FC = pressed;
    D_1F8001FE = ~current & D_8009C9DC;
    func_80028B34();
}


/* Set actor unk2E according to the integer X threshold. */
void func_80022474(Obj *a)
{
    Obj *b = a;
    if (((s16 *)a->unk40)[1] > D_1F80016A) {
        a->unk2E = 1;
    } else {
        b->unk2E = 0;
    }
}



/* Return whether the actor’s integer X exceeds D_1F80016A. */
s32 func_800224B0(Obj *a) { return ((s16 *)a->unk40)[1] > D_1F80016A; }

/* Play sound x if p[1] is set. */
void func_800224CC(u8 *p, s32 x) { if (p[1]) func_8001FFE8(x); }

/* Spawn a type-3 effect actor with kind a and position (b,c,d). */
void func_800224FC(u8 a, s16 b, s16 c, s16 d)
{
    u8 *p = func_800183E4();
    if (p) {
        p[0] = 1;
        p[2] = 0xF;
        p[3] = a;
        *(s16 *)(p + 0x12) = b;
        *(s16 *)(p + 0x16) = c;
        *(s16 *)(p + 0x1A) = d;
    }
}

/* Linear congruential RNG (seed*0x41C64E6D+12345), returns 16-bit value. */
u16 func_80022570(void) { D_1F800200 = D_1F800200 * 0x41C64E6D + 0x3039; return (D_1F800200 / 65536) & 0xFFFF; }

/* Move actor X and Y by velocity table entry i. */
void func_800225B0(Obj *a, u16 i)
{
    Pair16 *p = (Pair16 *)a->unk28 + i;
    Fix32 *x = a->unk40;
    s32 v;
    v = p->unk0 << 8; x->w += v;
    v = p->unk2 << 8; a->y.w += v;
}

/* Move actor Y by velocity table entry i. */
void func_800225F0(Obj *a, u16 i) { Pair16 *p = (Pair16 *)a->unk28 + i; a->y.w += p->unk2 << 8; }

/* Move actor X by velocity table entry i. */
void func_80022618(Obj *a, u16 i) { Pair16 *p = (Pair16 *)a->unk28 + i; a->unk40->w += p->unk0 << 8; }

/* Move actor X and Y by velocity table entry unk2E. */
void func_80022644(Obj *a)
{
    Pair16 *p = (Pair16 *)a->unk28 + a->unk2E;
    Fix32 *x = a->unk40;
    s32 v;
    v = p->unk0 << 8; x->w += v;
    v = p->unk2 << 8; a->y.w += v;
}

/* Move actor X by velocity table entry unk2E. */
void func_80022684(Obj *a) { Pair16 *p = (Pair16 *)a->unk28 + a->unk2E; a->unk40->w += p->unk0 << 8; }

/* Move actor Y by velocity table entry unk2E. */
void func_800226B0(Obj *a) { Pair16 *p = (Pair16 *)a->unk28 + a->unk2E; a->y.w += p->unk2 << 8; }

/* Move actor X and Y by entry unk2E of velocity table p. */
void func_800226D8(Obj *a, Pair16 *p)
{
    Fix32 *x = a->unk40;
    s32 v;
    p += a->unk2E;
    v = p->unk0 << 8; x->w += v;
    v = p->unk2 << 8; a->y.w += v;
}

/* Move actor X by entry unk2E of table p. */
void func_80022714(Obj *a, Pair16 *p) { p += a->unk2E; a->unk40->w += p->unk0 << 8; }

/* Set actor velocity (0x80/0x82) from angle/speed (sin/cos tables). */
void func_8002273C(Obj *a, s16 x, s16 y)
{
    s16 u = func_800229CC(x, y);
    s16 v = func_8002299C(x, y);
    a->unk80 = u;
    a->unk82 = v;
}

/* Set actor velocity (0x80/0x82) from angle/speed. */
void func_800227A4(Obj *a, s32 x, s32 y)
{
    s16 u = func_8002296C(x, y);
    s16 v = func_8002293C(x, y);
    a->unk80 = u;
    a->unk82 = v;
}

/* Set actor velocity (0x7C/0x7E) from angle/speed. */
void func_8002280C(Obj *a, s16 x, s16 y)
{
    s16 u = func_8002296C(x, y);
    s16 v = func_8002293C(x, y);
    a->unk7C = u;
    a->unk7E = v;
}

/* Apply velocity (0x80, 0x82) to actor position. */
void func_80022874(Obj *a) { a->unk40->w += a->unk80 << 8; a->y.w += a->unk82 << 8; }

/* Apply X velocity 0x80. */
void func_800228A4(Obj *a) { a->unk40->w += a->unk80 << 8; }

/* Apply Y velocity 0x82. */
void func_800228C0(Obj *a) { a->y.w += a->unk82 << 8; }

/* Apply velocity (0x7C, 0x7E) to actor position. */
void func_800228D8(Obj *a) { a->unk40->w += a->unk7C << 8; a->y.w += a->unk7E << 8; }

/* Apply X velocity 0x7C. */
void func_80022908(Obj *a) { a->unk40->w += a->unk7C << 8; }

/* Apply Y velocity 0x7E. */
void func_80022924(Obj *a) { a->y.w += a->unk7E << 8; }

/* (sin-ish table[a] * b) >> 12. */
s16 func_8002293C(s16 a, s16 b) { return (D_8007D788[a] * b * 16) >> 16; }

/* (table D_8007DB88[a] * b) >> 12. */
s16 func_8002296C(s16 a, s16 b) { return (D_8007DB88[a] * b * 16) >> 16; }

/* (table D_8007D988[a] * b) >> 12. */
s16 func_8002299C(s16 a, s16 b) { return (D_8007D988[a] * b * 16) >> 16; }

/* (table D_8007DB88[a] * b) >> 12. */
s16 func_800229CC(s16 a, s16 b) { return (D_8007DB88[a] * b * 16) >> 16; }

/* Reload the animation countdown from the current frame. */
void func_800229FC(Obj *a) { a->unk2C = ((Frame8 *)a->unk24)->unk6 & 0x3FFF; }

/* Reload the animation countdown from unk20. */
void func_80022A18(Obj *a) { a->unk2C = a->unk20; }

/* Step the animation pointer by n entries and reload the countdown. */
void func_80022A24(Obj *a, s16 n) { a->unk2C = ((Frame8 *)a->unk24)[n].unk6 & 0x3FFF; a->unk24 = (Frame8 *)a->unk24 + n; }

/* Step the animation using the duration stored in each frame. */
s32 func_80022A50(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            break;
        case 0x8000:
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Step the animation using the object's fixed frame duration. */
s32 func_80022B34(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            obj->unk2C = obj->unk20;
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            obj->unk2C = obj->unk20;
            break;
        case 0x8000:
            obj->unk2C = obj->unk20;
            return 1;
        case 0xC000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            obj->unk2C = obj->unk20;
            return 1;
        }
    }
    return 0;
}
