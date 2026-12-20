#include "common.h"
#include "agentC_script.h"
#include "agentS_obj.h"

extern unsigned short D_8009EB7C;
extern short D_8009C940, D_8009EB52;

extern unsigned char D_1F8001C4, D_1F8001C5, D_1F8001CF, D_1F8003CC, D_1F8003D2, D_1F8003D3;
extern short D_1F8001F2;
extern volatile s16 D_1F8001F6;

/* Thread slots are STask (include/globals.h): +0 state, +4 thread id, +8 sp, +C entry, +10 gp (probably). */
extern void ChangeTh(int);


#define THREAD_SLOTS ((STask *)0x801FD800) /* fixed thread-slot table, no symbol in the original */
extern int CloseTh(int);
extern int OpenTh(void *, int, int);
extern int GetGp(void);
extern void func_80017418(int *, int);
typedef struct { short x, y, w, h; } RECT16;

extern void **D_1F80021C;
extern short D_1F800246;
extern void *D_800B0470[], *D_800B04F0[];
extern void **D_1F800224, **D_1F800228, **D_1F80026C;
extern void **D_1F800204, **D_1F800208, **D_1F80020C, **D_1F800210, **D_1F800214, **D_1F800218;
extern void **D_1F800220, **D_1F80022C, **D_1F800230;
extern short D_1F800236, D_1F800238, D_1F80023A, D_1F80023C, D_1F80023E, D_1F800240, D_1F800242, D_1F800244, D_1F80024A;
extern void **D_1F800264;
extern short D_1F800252;
extern void func_80018D7C(void);
extern void func_80017CA0(void), func_80017D70(void), func_80017E44(void), func_80017EEC(void), func_80017F1C(void), func_80017F88(void), func_80017FB8(void), func_80018094(void), func_800180F0(void), func_8001811C(void), func_800180C4(void), func_80017CCC(void), func_800181F0(void);
extern u8 D_800A55C8[][0x3C];
extern void *D_800B0518[];
extern short D_1F80024C, D_1F800256, D_1F800248;

/* Set startup defaults in scratchpad and game-state globals. */
void func_80016A18(void)
{
    D_8009EB5A = 0xFFFF;
    D_8009EB7C = 0xFFFF;
    D_1F8003D3 = 0xFF;
    D_1F8003D2 = 0xFF;
    D_1F8001F0 = 0;
    D_1F8001F2 = 0;
    D_1F8001EE = 0;
    D_1F8001F6 = 0;
    D_1F8001F8 = 0;
    D_1F8001CC = 0;
    D_1F8001D0 = 0;
    D_1F8001D1 = 0;
    D_1F8001CE = 0;
    D_1F8001CF = 0;
    D_1F8001D3 = 0;
    D_1F8001C6 = 0;
    D_1F8001C4 = 0;
    D_1F8001C5 = 0;
    D_1F8003CC = 0;
    D_8009C9DA = 0;
    D_8009C9DE = 0;
    D_8009C940 = 0;
    D_8009EB52 = 0;
    D_8009C864 = 0;
    D_8009C866 = 8;
}

extern short D_1F8000EA, D_1F8000E2, D_1F8000E6, D_1F8000F6;
void SetGeomOffset(s32, s32);
void func_80016C4C(u8, u8, u8);

/* Initialize projection, camera and lighting, then clear VRAM and both ordering tables. */
void func_80016AF4(void) {
    GteMatrix *m = (GteMatrix *)&D_1F8000F8;
    TileRect rect;

    SetGeomOffset(160, 112);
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
    func_80024AEC(&D_1F8000C0.mat);
    D_1F8000E2 = 0;
    D_1F8000E6 = 0;
    D_1F8000EA = -544;
    D_1F8000EE = 0;
    D_1F8000F2 = 0;
    D_1F8000F6 = 0;
    func_80024B3C((u8 *)&D_1F800118);
    func_80016C4C(96, 151, 255);

    rect.x = 0;
    rect.y = 0;
    rect.w = 1024;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    ClearOTagR(D_8009CA10[0].ot, 0x328);
    ClearOTagR(D_8009CA10[1].ot, 0x328);
    D_1F8001F4 = 0;
    D_1F8001E0 = (u8 *)D_8009CA10;
}

extern u8 D_8009D6C4[];
extern u8 D_8009D6DA, D_8009D6DB, D_8009D6DC;
extern u8 D_8009E3EA, D_8009E3EB, D_8009E3EC;
void *SetDefDrawEnv(void *env, s32 x, s32 y, s32 w, s32 h);

/* Configure alternating 320 by 224 draw and display regions. */
void func_80016C4C(u8 r, u8 g, u8 b) {
    u8 *draw = D_8009D6C4;
    u8 *disp;

    SetDefDrawEnv(draw, 384, 256, 320, 224);
    disp = draw - 0x14;
    SetDefDispEnv(disp, 704, 256, 320, 224);
    SetDefDrawEnv(draw + 0xD10, 704, 256, 320, 224);
    SetDefDispEnv(draw + 0xCFC, 384, 256, 320, 224);
    {
        /* Finish the width stores before fetching the display offsets. */
        register s16 width __asm__("$3") = 256;
        D_8009D6BC = width;
        D_8009E3CC = width;
    }
    D_8009D6BE = 224;
    D_8009E3CE = 224;
    D_8009D6DC = D_8009E3EC = 1;
    D_8009D6DA = D_8009E3EA = 1;
    D_8009D6DB = D_8009E3EB = 0;
    D_8009D6DD = r;
    D_8009D6DE = g;
    D_8009D6DF = b;
    D_8009E3ED = r;
    D_8009E3EE = g;
    D_8009E3EF = b;
    D_8009D6B8 = D_8009C864;
    D_8009D6BA = D_8009C866;
    D_8009E3C8 = D_8009C864;
    D_8009E3CA = D_8009C866;
    PutDispEnv(disp);
    PutDrawEnv(draw);
}

/* Configure both buffers to use the same 640 by 480 region. */
void func_80016DDC(u8 r, u8 g, u8 b) {
    u8 *draw = D_8009D6C4;
    u8 *disp;

    SetDefDrawEnv(draw, 384, 0, 640, 480);
    disp = draw - 0x14;
    SetDefDispEnv(disp, 384, 0, 640, 480);
    SetDefDrawEnv(draw + 0xD10, 384, 0, 640, 480);
    SetDefDispEnv(draw + 0xCFC, 384, 0, 640, 480);
    D_8009D6B8 = 0;
    D_8009D6BA = 0;
    D_8009D6BC = 256;
    D_8009D6BE = 240;
    D_8009E3C8 = 0;
    D_8009E3CA = 0;
    D_8009E3CC = 256;
    D_8009E3CE = 240;
    D_8009D6DC = D_8009E3EC = 1;
    D_8009D6DA = D_8009E3EA = 1;
    D_8009D6DB = D_8009E3EB = 1;
    D_8009D6DD = r;
    D_8009D6DE = g;
    D_8009D6DF = b;
    D_8009E3ED = r;
    D_8009E3EE = g;
    D_8009E3EF = b;
    PutDispEnv(disp);
    PutDrawEnv(draw);
}

/* Skip consecutive ordering-table links to the preceding word. */
void func_80016F5C(void *ot) {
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
void func_80016FD8(void)
{
    char *tcb = *(char **)0x110;
    STask *slot = THREAD_SLOTS;
    int i;
    for (i = 0; i < 3; i++) {
        tcb += 0xC0;
        slot->unk0 = 0;
        slot->unk8 = 0x801FE400 + i * 0x800;
        *(int *)(tcb + 0x94) = 0x40000404;
        slot++;
    }
}

/* Run the thread slots: start (OpenTh) slots in state 3, then switch to every slot in state 2/3 (state becomes 4 = running). */
void func_80017024(void)
{
    for (D_1F8001D4 = (STask *)THREAD_SLOTS; (u32)D_1F8001D4 < (u32)&THREAD_SLOTS[3]; D_1F8001D4++) {
        switch ((u16)D_1F8001D4->unk0) {
        case 3:
            EnterCriticalSection();
            D_1F8001D4->unk4 = OpenTh((void *)D_1F8001D4->unkC, D_1F8001D4->unk8, D_1F8001D4->unk10);
            ExitCriticalSection();
        case 2:
            D_1F8001D4->unk0 = 4;
            ChangeTh(D_1F8001D4->unk4);
            break;
        }
    }
}

/* Save the entry point and GP for the thread slot, then open the thread. */
void func_800170F8(int idx, void (*entry)(void))
{
    func_80017418(&THREAD_SLOTS[idx].unkC, (s32)entry);
    func_80017154(idx, (void *)THREAD_SLOTS[idx].unkC);
}

/* Open a BIOS thread for slot idx running func, with the slot stack (unk8) and gp (unk10); marks slot as state 2. */
void func_80017154(int idx, void *func)
{
    THREAD_SLOTS[idx].unk0 = 2;
    EnterCriticalSection();
    THREAD_SLOTS[idx].unk4 = OpenTh(func, THREAD_SLOTS[idx].unk8, THREAD_SLOTS[idx].unk10);
    ExitCriticalSection();
}

/* Store the current thread slot’s argument, set state 1 and switch to the main thread. */
void func_800171D4(short arg0)
{
    STask *p = D_1F8001D4;
    p->unk2 = arg0;
    p->unk0 = 1;
    ChangeTh(0xFF000000);
}

/* Kill the current thread: mark slot free, CloseTh it and switch back to the main thread (0xFF000000). */
void func_80017208(void)
{
    D_1F8001D4->unk0 = 0;
    EnterCriticalSection();
    CloseTh(D_1F8001D4->unk4);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

/* Close the selected thread and clear its slot if active. */
void func_80017258(int idx)
{
    STask *slot = &THREAD_SLOTS[idx];

    if (slot->unk0 != 0) {
        slot->unk0 = 0;
        EnterCriticalSection();
        CloseTh(THREAD_SLOTS[idx].unk4);
        ExitCriticalSection();
    }
}

/* Like func_80017208 but stores a result value in slot+0xC and marks state 3 before closing. */
void func_800172C4(int arg)
{
    D_1F8001D4->unk0 = 3;
    D_1F8001D4->unkC = arg;
    EnterCriticalSection();
    CloseTh(D_1F8001D4->unk4);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

/* Set flag 0x10 (probably "paused") on thread slot idx. */
void func_8001731C(int idx) { THREAD_SLOTS[idx].unk0 |= 0x10; }

/* Clear flag 0x10 on thread slot idx. */
void func_80017348(int idx) { THREAD_SLOTS[idx].unk0 &= ~0x10; }

/* Advance both scratchpad tick counters. */
void func_80017374(void) {
    u16 tick;

    D_1F8001E8 = D_1F8001E8 + 1;
    tick = D_1F8001F6;
    /* Keep the original discarded scratchpad read. */
    (void)D_1F8001E8;
    D_1F8001F6 = tick + 1;
}

/* Tick sleeping threads: state 1 slots count down unk2 and become state 2 (runnable) at 0. */
void func_800173B0(void)
{
    STask *s;
    for (s = THREAD_SLOTS; s < THREAD_SLOTS + 3; s++) {
        if (s->unk0 == 1 && --s->unk2 == 0)
            s->unk0 = 2;
    }
}

/* Save the thread entry point and current GP after DrawSync. */
void func_80017418(int *slot, int entry)
{
    DrawSync(0);
    slot[0] = entry;
    slot[1] = GetGp();
}

/* LoadImage wrapper taking the RECT as four shorts. */
void func_8001745C(void *p, short x, short y, short w, short h)
{
    RECT16 r;
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, p);
}

/* Keep each rectangle pointer reload present in the original TIM setup. */
typedef struct {
    u32 mode;
    RECT16 *volatile clutRect;
    void *clutData;
    RECT16 *volatile pixelRect;
    void *pixelData;
} TimImage;

s32 OpenTIM(void *data);
s32 ReadTIM(TimImage *image);

/* Load a TIM's palette and pixels at the requested VRAM coordinates. */
void func_80017498(data, pixelX, pixelY, clutX, clutY)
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
void func_8001758C(void)
{
    func_80017CA0();
    func_80017D70();
    func_80017E44();
    func_80017EEC();
    func_80017F1C();
    func_80017F88();
    func_80017FB8();
    func_80018094();
    func_800180F0();
    func_8001811C();
    func_800180C4();
    func_80017CCC();
    func_800181F0();
    func_8001821C();
}

extern u8 D_800B0528[], D_800B3184[];
extern void *D_800A5858[];
extern void **D_1F80025C, **D_1F800274, **D_1F800270;
extern s16 D_1F80024E, D_1F800258, D_1F80025A;

/* Initialize the pools and clear the counters for both display buffers. */
void func_80017614(void)
{
    void **pool = D_800A5858;

    D_1F800218 = (void **)D_800B0528;
    D_1F80025C = (void **)D_800B0528;
    D_1F80021C = (void **)D_800A5970;
    D_1F800260 = (void **)D_800A5970;
    D_1F800220 = D_800B0680;
    D_1F800264 = D_800B0680;
    D_1F800224 = D_800B0470;
    D_1F800268 = D_800B0470;
    D_1F800230 = (void **)D_800B3184;
    D_1F800274 = (void **)D_800B3184;
    D_1F800228 = D_800B04F0;
    D_1F80026C = D_800B04F0;
    D_1F80024E = 0;
    D_1F800244 = 0;
    D_1F800250 = 0;
    D_1F800246 = 0;
    D_1F800252 = 0;
    D_1F80024A = 0;
    D_1F800254 = 0;
    D_1F80024C = 0;
    D_1F800258 = 0;
    D_1F800242 = 0;
    D_1F800256 = 0;
    D_1F800248 = 0;
    D_1F80022C = pool;
    D_1F800270 = pool;
    D_1F80025A = 0;
    D_1F800240 = 0;
}

extern int D_1F800200;
extern unsigned char D_1F8003CE;
/* Reset camera/scratchpad state (camera offsets, RNG seed 0x45, misc flags). */
void func_80017734(void)
{
    func_80024AEC(&D_1F8000C0.mat);
    D_1F8000EA = -0x220;
    D_1F8000EE = 0xA0;
    D_1F8000F2 = -0x78;
    D_1F800200 = 0x45;
    D_1F8000E2 = 0;
    D_1F8000E6 = 0;
    D_1F8000F6 = 0;
    D_1F8003CE = 0;
    D_1F8001C8 = 0;
    D_1F8003D1 = 0;
    D_1F8003D2 = 0xFF;
    D_1F8003D3 = 0xFF;
    D_8009EBA0 = 0;
}

extern u8 D_1F8001AB, D_1F8001B3;
extern u8 D_8009C3F8, D_8009C411, D_8009C420, D_8009C421, D_8009C422, D_8009C423;
extern u8 D_8009C427, D_8009C42C, D_8009C42D, D_8009C42E;

/* Initialize the camera, stage defaults and starting item list. */
void func_800177D8(void) {
    u16 *stage = &D_8009BCC8;
    /* Reuse the seed and sentinel registers for the two defaults loaded next.
       The separate blocks keep the scratchpad reads after the camera stores. */
    register s32 value __asm__("v0");
    register u32 state __asm__("v1");
    u32 skipList;
    s32 enabled;

    memset(stage, 0, 0x988);
    memset(D_8009BC98, 0, 0x2C);
    func_80024AEC(&D_1F8000C0.mat);
    D_1F8000C0.h[5] = -544;
    D_1F8000C0.h[7] = 160;
    D_1F8000C0.h[9] = -120;

    do {
        value = 0x45;
        state = 0xFF;
        D_1F800200 = value;
        value = 3;
        D_1F8000C0.h[1] = 0;
        D_1F8000C0.h[3] = 0;
        D_1F8000C0.h[11] = 0;
        D_1F8003D2 = state;
        D_1F8003D3 = state;
        D_8009BCD4 = 0;
        *stage = 0;
        D_8009BCDF = state;
        D_8009C3F8 = state;
    } while (0);
    do {
        state = (u16)D_8009E744;
        skipList = D_1F8001B3;
        enabled = 1;
    } while (0);

    D_8009BCE8 = value;
    D_8009BCDA = 9;
    D_8009BCD9 = 4;
    D_8009BCD8 = 4;
    D_1F8003CE = 0;
    D_1F8001C8 = 0;
    D_1F8003D1 = 0;
    D_8009EBA0 = 0;
    D_8009BCCA = 0;
    D_8009C10B[0] = 0;
    D_8009BCDB = enabled;
    D_8009C217 = enabled;
    D_8009C10C[0] = enabled;
    D_8009C338 = 0x5DA;
    D_8009C33A = 0x639;
    D_8009C33C = 0x691;
    D_8009C284 = state;

    if (!skipList) {
        if (D_1F8001AB) {
            D_8009C50C[0] = 27;
            D_8009C50C[1] = 33;
            D_8009C50C[2] = 34;
            D_8009C50C[3] = 21;
            D_8009C50C[4] = 22;
            D_8009C50C[5] = 23;
            D_8009C50C[6] = 32;
            D_8009C50C[7] = 29;
            D_8009C50C[8] = 24;
            D_8009C50C[9] = 28;
            D_8009C50C[10] = 5;
            D_8009C50C[11] = 6;
            D_8009C50C[12] = 36;
            D_8009C50C[13] = 20;
            D_8009C60C = 14;
            D_8009C427 = enabled;
            D_8009C42D = enabled;
            D_8009C42E = enabled;
            D_8009C421 = enabled;
            D_8009C422 = enabled;
            D_8009C423 = enabled;
            D_8009C424 = enabled;
            D_8009C42C = enabled;
            D_8009C429 = enabled;
            D_8009C428 = enabled;
            D_8009C411 = enabled;
            D_8009C412 = enabled;
            D_8009C430 = enabled;
            D_8009C420 = enabled;
            D_8009C60E = 0x8000;
        } else {
            D_8009C50C[0] = 27;
            D_8009C50C[1] = 32;
            D_8009C60C = 2;
            D_8009C427 = enabled;
            D_8009C42C = enabled;
            D_8009C60E = 0x8000;
        }
    }
}

extern u8 D_8009BC98[], D_1F8003D0, D_800B07AC[];
void func_80018F04(void);

/* Reset work state and unpack the low eight decimal digits, most significant first. */
void func_80017AE0(void) {
    u8 *digits;
    u32 value;

    memset(D_8009BC98, 0, 0x2C);
    D_1F8001C6 = 0;
    D_8009BCA0.unk3D = 1;
    D_1F8003D0 = 0;
    D_8009C377 = 0;
    func_80018F04();
    func_80020CB0();

    value = D_8009BCA0.unk34;
    digits = D_800B07AC;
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

/* Clear work area D_800A5398 (0x178 bytes). */
void func_80017CA0(void) { memset(&D_800A5398, 0, 0x178); }

/* Init pool 0x1F800210: 10 objects of 0x3C bytes at D_800A55C8. */
void func_80017CCC(void)
{
    int i;
    u8 *p;
    for (i = 0; i < 10; i++)
        memset(D_800A55C8[i], 0, 0x3C);
    p = D_800A55C8[9];
    D_1F800210 = D_800B0518;
    for (i = 0; i < 10; i++) {
        *--D_1F800210 = p;
        p -= 0x3C;
    }
    D_1F80023E = 10;
}

/* Init pool 0x1F800204: 4 objects of 0xEC bytes at D_800B07D8 (type byte 1); reset the 0x1F800218 list. */
void func_80017D70(void)
{
    int i;
    u8 *p;
    for (i = 0; i < 4; i++)
        memset(D_800B07D8[i], 0, 0xEC);
    p = D_800B07D8[3];
    D_1F800204 = (void **)D_800A38B8;
    for (i = 0; i < 4; i++) {
        p[0x1C] = 1;
        *--D_1F800204 = p;
        p -= 0xEC;
    }
    D_1F800236 = 4;
    D_1F800218 = (void **)D_800B0528;
    D_1F80025C = (void **)D_800B0528;
    D_1F80024E = 0;
    D_1F800244 = 0;
}

/* Init pool 0x1F800208: 200 objects of 0xD4 bytes at D_800A5970 (main actor pool). */
void func_80017E44(void)
{
    int i;
    u8 *p;
    for (i = 0; i < 200; i++)
        memset(D_800A5970[i], 0, 0xD4);
    p = D_800A5970[199];
    D_1F800208 = (void **)D_800A3D08;
    for (i = 0; i < 200; i++) {
        p[0x1C] = 0;
        *--D_1F800208 = p;
        p -= 0xD4;
    }
    D_1F800238 = 200;
}

/* Reset the object list heads D_1F80021C and D_1F800260 to D_800A5970 and clear the counters D_1F800250 and D_1F800246. */
void func_80017EEC(void)
{
    D_1F80021C = (void **)D_800A5970;
    D_1F800260 = (void **)D_800A5970;
    D_1F800250 = 0;
    D_1F800246 = 0;
}

/* Init pool 0x1F800220 and mark the 8 D_800A3348 entries (0x8C bytes each) unused. */
void func_80017F1C(void)
{
    int i;
    D_1F800220 = D_800B0680;
    D_1F800264 = D_800B0680;
    D_1F800252 = 0;
    D_1F80024A = 0;
    for (i = 7; i >= 0; i--)
        D_800A3348[i].unk0 = -1;
    func_80018D7C();
}

/* Init free-list stack 0x1F800224 (D_800B0470). */
void func_80017F88(void)
{
    D_1F800224 = D_800B0470;
    D_1F800268 = D_800B0470;
    D_1F800254 = 0;
    D_1F80024C = 0;
}

extern u8 D_800B0B88[45][0xD4];
extern u8 D_800A55C4[];
extern void func_80018E58(void);
/* Init pool 0x1F80020C: 45 objects of 0xD4 bytes at D_800B0B88 (type byte 8); reset the 0x1F800230 list. */
void func_80017FB8(void)
{
    int i;
    u8 *p;
    for (i = 0; i < 45; i++)
        memset(D_800B0B88[i], 0, 0xD4);
    p = D_800B0B88[44];
    D_1F80020C = (void **)D_800A55C4;
    for (i = 0; i < 45; i++) {
        p[0x1C] = 8;
        *--D_1F80020C = p;
        p -= 0xD4;
    }
    D_1F80023A = 45;
    D_1F800230 = (void **)D_800B3184;
    D_1F800274 = (void **)D_800B3184;
    D_1F800258 = 0;
    D_1F800242 = 0;
    func_80018E58();
}

/* Init free-list stack 0x1F800228 (D_800B04F0). */
void func_80018094(void)
{
    D_1F800228 = D_800B04F0;
    D_1F80026C = D_800B04F0;
    D_1F800256 = 0;
    D_1F800248 = 0;
}

/* Clear D_800A38B8 (0x84 bytes). */
void func_800180C4(void) { memset(D_800A38B8, 0, 0x84); }

/* Clear D_800B00F8 (0x16C bytes). */
void func_800180F0(void) { memset(D_800B00F8, 0, 0x16C); }

extern u8 D_800A40D4[];

/* Clear the 10-entry object pool and initialize both free lists. */
void func_8001811C(void) {
    s32 i = 0;
    u8 *obj = D_800A3D08;
    for (; i < 10; i++, obj += 0x6C) {
        memset(obj, 0, 0x6C);
    }

    {
        u8 *tail = D_800A40D4;
        D_1F800214 = D_800A37D0;
        for (i = 0; i < 10; i++) {
            tail[0x1C] = 7;
            *--D_1F800214 = tail;
            tail -= 0x6C;
        }
    }

    D_1F80023C = 10;
    D_1F80022C = D_800A5858;
    D_1F800270 = D_800A5858;
    D_1F80025A = 0;
    D_1F800240 = 0;
}

/* Clear D_800B0770 (0x68 bytes). */
void func_800181F0(void) { memset(D_800B0770, 0, 0x68); }

/* Clear D_800A3940 (0x70 bytes). */
void func_8001821C(void) { memset(D_800A3940, 0, 0x70); }

/* Allocate from pool 0x1F800204; sets up the double-buffered pointer pair at +0x40/+0x44. */
void *func_80018248(void)
{
    short n = D_1F800236;
    void **sp;
    u8 *o;
    if (n > 0) {
        sp = D_1F800204;
        D_1F800236 = n - 1;
        D_1F800204 = sp + 1;
        o = *sp;

        if (!(D_1F8001C8 & 1)) {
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
        short n = D_1F800238;                               \
        void **sp;                                          \
        u8 *o;                                              \
        if (n > 0) {                                        \
            sp = D_1F800208;                                \
            D_1F800238 = n - 1;                             \
            D_1F800208 = sp + 1;                            \
            o = *sp;                                        \
            o[0x1C] = type;                                 \
            if (!(D_1F8001C8 & 1)) {                        \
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
u8 *func_800182C8(u8 type) POOL208_ALLOC(type)

/* Allocate actor of type 2. */
void *func_80018354(void)
{
    u8 type = 2;
    POOL208_ALLOC(type)
}

/* Allocate actor of type 3. */
void *func_800183E4(void)
{
    u8 type = 3;
    POOL208_ALLOC(type)
}

/* Allocate actor of type 4. */
void *func_80018474(void)
{
    u8 type = 4;
    POOL208_ALLOC(type)
}

/* Allocate actor of type 5. */
u8 *func_80018504(void)
{
    u8 type = 5;
    POOL208_ALLOC(type)
}

/* Allocate from pool 0x1F80020C (double-buffered pointers like func_80018248). */
u8 *func_80018594(void)
{
    short n = D_1F80023A;
    void **sp;
    u8 *o;
    if (n > 0) {
        sp = D_1F80020C;
        D_1F80023A = n - 1;
        D_1F80020C = sp + 1;
        o = *sp;

        if (!(D_1F8001C8 & 1)) {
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

/* Allocate from pool 0x1F800214 (double-buffered pointers like func_80018248). */
u8 *func_80018614(void)
{
    short n = D_1F80023C;
    void **sp;
    u8 *o;
    if (n > 0) {
        sp = D_1F800214;
        D_1F80023C = n - 1;
        D_1F800214 = sp + 1;
        o = *sp;

        if (!(D_1F8001C8 & 1)) {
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
void *func_80018694(void)
{
    short n = D_1F80023E;
    void **sp;
    if (n > 0) {
        sp = D_1F800210;
        D_1F80023E = n - 1;
        D_1F800210 = sp + 1;
        return *sp;
    }
    return 0;
}

/* Free object back to pool 0x1F800204. */
void func_800186E0(PoolObj *p)
{
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk1C &= 0x7F;
    D_1F800236++;
    *--D_1F800204 = p;
}

/* Clear the actor and return it to the free stack. */
void func_8001872C(Obj *obj) {
    /* Volatile stores preserve the order of the clears and pool reads. */
    volatile PoolObj *p = (PoolObj *)obj;
    s16 count;
    void **stack;

    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk1C = 0;
    p->unk9C = 0;
    p->unk9D = 0;
    p->unk9E = 0;
    p->unk9F = 0;
    count = D_1F800238;
    stack = D_1F800208;
    D_1F800238 = count + 1;
    D_1F800208 = stack - 1;
    stack[-1] = obj;
}

/* Clear the actor and return it to the free stack. */
void func_80018780(void *obj) {
    /* Volatile stores preserve the order of the clears and pool reads. */
    volatile PoolObj *p = (PoolObj *)obj;
    s16 count;
    void **stack;

    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk1C = 0;
    p->unk9C = 0;
    p->unk9D = 0;
    p->unk9E = 0;
    p->unk9F = 0;
    count = D_1F800238;
    stack = D_1F800208;
    D_1F800238 = count + 1;
    D_1F800208 = stack - 1;
    stack[-1] = obj;
}

/* Clear the actor and return it to the free stack. */
void func_800187D4(Obj *obj) {
    /* Volatile stores preserve the order of the clears and pool reads. */
    volatile PoolObj *p = (PoolObj *)obj;
    s16 count;
    void **stack;

    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk1C = 0;
    p->unk9C = 0;
    p->unk9D = 0;
    p->unk9E = 0;
    p->unk9F = 0;
    count = D_1F800238;
    stack = D_1F800208;
    D_1F800238 = count + 1;
    D_1F800208 = stack - 1;
    stack[-1] = obj;
}

/* Free object back to pool 0x1F80020C. */
void func_80018828(PoolObj *p)
{
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk9C = 0;
    p->unk9D = 0;
    p->unk1C &= 0x7F;
    D_1F80023A++;
    *--D_1F80020C = p;
}

/* Clear the actor and return it to the free stack. */
void func_8001887C(void *obj) {
    /* Volatile stores preserve the order of the clears and pool reads. */
    volatile PoolObj *p = (PoolObj *)obj;
    s16 count;
    void **stack;

    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk1C = 0;
    p->unk9C = 0;
    p->unk9D = 0;
    p->unk9E = 0;
    p->unk9F = 0;
    count = D_1F800238;
    stack = D_1F800208;
    D_1F800238 = count + 1;
    D_1F800208 = stack - 1;
    stack[-1] = obj;
}

/* Free object back to pool 0x1F800214. */
void func_800188D0(void *obj)
{
    PoolObj *p = obj;
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk1C &= 0x7F;
    D_1F80023C++;
    *--D_1F800214 = p;
}

/* Free object back to pool 0x1F800210. */
void func_8001891C(s32 *p)
{
    p[0] = 0;
    p[1] = 0;
    D_1F80023E++;
    *--D_1F800210 = p;
}

/* Return an object to the free stack selected by its pool type. */
void func_80018954(PoolObj *obj) {
    switch (obj->unk1C & 0x7F) {
    case 1:
        obj->unk0 = 0;
        obj->unk4 = 0;
        obj->unk8 = 0;
        obj->unkC = 0;
        obj->unk1C &= 0x7F;
        D_1F800236++;
        *--D_1F800204 = obj;
        break;
    case 2:
        {
            /* Clear the slot before publishing it on the free stack. */
            volatile PoolObj *p = (PoolObj *)obj;
            s16 count;
            void **stack;

            p->unk0 = 0;
            p->unk4 = 0;
            p->unk8 = 0;
            p->unkC = 0;
            p->unk1C = 0;
            p->unk9C = 0;
            p->unk9D = 0;
            p->unk9E = 0;
            p->unk9F = 0;
            count = D_1F800238;
            stack = D_1F800208;
            D_1F800238 = count + 1;
            D_1F800208 = stack - 1;
            stack[-1] = obj;
        }
        break;
    case 3:
        {
            /* Clear the slot before publishing it on the free stack. */
            volatile PoolObj *p = (PoolObj *)obj;
            s16 count;
            void **stack;

            p->unk0 = 0;
            p->unk4 = 0;
            p->unk8 = 0;
            p->unkC = 0;
            p->unk1C = 0;
            p->unk9C = 0;
            p->unk9D = 0;
            p->unk9E = 0;
            p->unk9F = 0;
            count = D_1F800238;
            stack = D_1F800208;
            D_1F800238 = count + 1;
            D_1F800208 = stack - 1;
            stack[-1] = obj;
        }
        break;
    case 4:
        {
            /* Clear the slot before publishing it on the free stack. */
            volatile PoolObj *p = (PoolObj *)obj;
            s16 count;
            void **stack;

            p->unk0 = 0;
            p->unk4 = 0;
            p->unk8 = 0;
            p->unkC = 0;
            p->unk1C = 0;
            p->unk9C = 0;
            p->unk9D = 0;
            p->unk9E = 0;
            p->unk9F = 0;
            count = D_1F800238;
            stack = D_1F800208;
            D_1F800238 = count + 1;
            D_1F800208 = stack - 1;
            stack[-1] = obj;
        }
        break;
    case 5:
        {
            /* Clear the slot before publishing it on the free stack. */
            volatile PoolObj *p = (PoolObj *)obj;
            s16 count;
            void **stack;

            p->unk0 = 0;
            p->unk4 = 0;
            p->unk8 = 0;
            p->unkC = 0;
            p->unk1C = 0;
            p->unk9C = 0;
            p->unk9D = 0;
            p->unk9E = 0;
            p->unk9F = 0;
            count = D_1F800238;
            stack = D_1F800208;
            D_1F800238 = count + 1;
            D_1F800208 = stack - 1;
            stack[-1] = obj;
        }
        break;
    case 7:
        obj->unk0 = 0;
        obj->unk4 = 0;
        obj->unk8 = 0;
        obj->unkC = 0;
        obj->unk1C &= 0x7F;
        D_1F80023C++;
        *--D_1F800214 = obj;
        break;
    case 8:
        obj->unk0 = 0;
        obj->unk4 = 0;
        obj->unk8 = 0;
        obj->unkC = 0;
        obj->unk9C = 0;
        obj->unk9D = 0;
        obj->unk1C &= 0x7F;
        D_1F80023A++;
        *--D_1F80020C = obj;
        break;
    }
}

/* Push p onto free stack 0x1F800218. */
void func_80018BC8(void *p)
{
    *--D_1F800218 = p;
    D_1F800244++;
}

/* Push p onto free stack 0x1F80021C. */
void func_80018C04(void *p)
{
    *--D_1F80021C = p;
    D_1F800246++;
}

/* Push p onto free stack 0x1F800220 (capacity 0x56). */
void func_80018C40(void *p)
{
    if (D_1F80024A < 0x56) {
        *--D_1F800220 = p;
        D_1F80024A++;
    }
}

/* Push p onto free stack 0x1F800224. */
void func_80018C8C(void *p)
{
    *--D_1F800224 = p;
    D_1F80024C++;
}

/* Push p onto free stack 0x1F800230. */
void func_80018CC8(void *p)
{
    *--D_1F800230 = p;
    D_1F800242++;
}

/* Push p onto free stack 0x1F800228. */
void func_80018D04(void *p)
{
    *--D_1F800228 = p;
    D_1F800248++;
}

/* Push p onto free stack 0x1F80022C. */
void func_80018D40(void *p)
{
    *--D_1F80022C = p;
    D_1F800240++;
}

/* Initialize 60 slots and clear the four group entries. */
void func_80018D7C(void) {
    s32 x = 0;
    s32 y = 0x6A;
    s32 i;

    for (i = 0; i < 60; i++) {
        D_800A5140[i].x = x;
        x += 4;
        D_800A5140[i].id = -1;
        D_800A5140[i].mask = 0;
        D_800A5140[i].y = y;
        D_800A5140[i].advance = 4;
        D_800A5140[i].height = 16;
        D_800A5140[i].unk8 = 0;
        D_800A5140[i].unk9 = 0;
        if (x > 60) {
            x = 0;
            y += 16;
        }
    }
    for (i = 0; i < 4; i++) {
        D_800A39B0[i].count = -1;
        D_800A39B0[i].state = -1;
    }
}

/* Build a 48-cell sprite UV table (15 cells of 4x24 per row starting at v=0x9E). */
void func_80018E58(void)
{
    int u = 0;
    int v = 0x9E;
    int i;
    for (i = 0; i < 48; i++) {
        D_800AFF18[i].u = u;
        u += 4;
        D_800AFF18[i].unk0 = -1;
        D_800AFF18[i].unk2 = 0;
        D_800AFF18[i].v = v;
        D_800AFF18[i].w = 4;
        D_800AFF18[i].h = 0x18;
        D_800AFF18[i].unk8 = 0;
        D_800AFF18[i].unk9 = 0;
        if (u >= 0x3C) {
            u = 0;
            v += 0x18;
        }
    }
}

extern ScriptHeader *D_1F8002B8, *D_1F8002BC;

/* Reset the active stage-entry context and reload supported area scripts. */
void func_80018F04(void) {
    if (D_8009CA04) {
        func_8003B478(&D_8009EBA8);
        switch (D_8009BCC8) {
        case 0:
            switch (D_8009BCCA) {
            case 0:
            case 1:
            case 2:
                func_8003B2C8(D_1F8002B8, &D_8009EBA8);
                func_8003B410(&D_8009EBA8, 0);
                break;
            }
            break;
        case 1:
            switch (D_8009BCCA) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                func_8003B2C8(D_1F8002B8, &D_8009EBA8);
                func_8003B410(&D_8009EBA8, 0);
                break;
            }
            break;
        case 2:
            switch (D_8009BCCA) {
            case 0:
                func_8003B2C8(D_1F8002BC, &D_8009EBA8);
                func_8003B410(&D_8009EBA8, 0);
                break;
            case 1:
            case 2:
                func_8003B2C8(D_1F8002B8, &D_8009EBA8);
                func_8003B410(&D_8009EBA8, 0);
                break;
            }
            break;
        }
    }
}

extern void InitCARD(s32 mode);
extern void StartCARD(void);
extern void _bu_init(void);

extern s32 D_8009E474;
extern s32 D_8009E478;
extern s32 D_8009E47C;
extern s32 D_8009E480;
extern s32 D_8009E45C;
extern s32 D_8009E460;
extern s32 D_8009E464;
extern s32 D_8009E468;

/* Initialize the memory card driver and enable its BIOS events. */
void func_80019020(void) {
    EnterCriticalSection();
    D_8009E474 = OpenEvent(0xF4000001, 0x4, 0x2000, NULL);
    D_8009E478 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_8009E47C = OpenEvent(0xF4000001, 0x100, 0x2000, NULL);
    D_8009E480 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    D_8009E45C = OpenEvent(0xF0000011, 0x4, 0x2000, NULL);
    D_8009E460 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_8009E464 = OpenEvent(0xF0000011, 0x100, 0x2000, NULL);
    D_8009E468 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    InitCARD(0);
    ExitCriticalSection();
    StartCARD();
    _bu_init();

    EnableEvent(D_8009E474);
    EnableEvent(D_8009E478);
    EnableEvent(D_8009E47C);
    EnableEvent(D_8009E480);
    EnableEvent(D_8009E45C);
    EnableEvent(D_8009E460);
    EnableEvent(D_8009E464);
    EnableEvent(D_8009E468);
}

extern u8 D_800B3188[];
extern u8 D_80010000[], D_80010008[], D_1F8001A0[];
void func_800223A0(s32);
void func_800222B8(s32, s32);
void func_8001964C(u8 color, s32 flag);

/* Startup uses task halfword 0x48 and three title-menu bytes at 0x69-0x6B. */
#define STARTUP_STATE(task) (*(u16 *)((u8 *)(task) + 0x48))
#define STARTUP_TIMER(task) (((s16 *)(task)->pad50)[4])
#define STARTUP_BRIGHTNESS(task) (((s16 *)(task)->pad50)[5])
#define TITLE_SELECTION (D_1F8001D4->pad50[0x19])
#define TITLE_POSITION (D_1F8001D4->pad50[0x1A])
#define TITLE_TARGET (D_1F8001D4->pad50[0x1B])

/* Fade the startup sprites in and out, then hand off to the movie and menu task. */
void func_800191E0(void) {
    STask *task;

    D_8009D6DD = 0;
    D_8009D6DE = 0;
    D_8009D6DF = 0;
    D_8009E3ED = 0;
    D_8009E3EE = 0;
    D_8009E3EF = 0;
    D_1F8001D1 = 0;
    D_1F8001D0 = 0;
    D_8009E744 = 0;
    D_8009C9E4 = 1;
    D_8009E450 = 0;
    func_80023A3C();
    STARTUP_STATE(D_1F8001D4) = 9;
    D_1F8001D4->unk4A = 0;
    D_1F8001D4->unk4C = 0;
    SetDispMask(0);
    for (;;) {
        switch (STARTUP_STATE(D_1F8001D4)) {
        case 0:
            D_1F8001CE = 0;
            func_800223A0(0);
            func_800223A0(1);
            func_800222B8(0, 1);
            D_1F8001C4 = 0;
            D_1F8001C5 = 0;
            memset(D_1F8001A0, 0, 36);
            STARTUP_STATE(D_1F8001D4)++;
            break;
        case 1:
            if (D_1F8001CE) {
                func_8001F158(21);
                STARTUP_STATE(D_1F8001D4) = 4;
            }
            break;
        case 2:
            SetDispMask(1);
            STARTUP_TIMER(D_1F8001D4) = 120;
            STARTUP_STATE(D_1F8001D4)++;
            break;
        case 3:
            task = D_1F8001D4;
            D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
            if (--STARTUP_TIMER(task) == -1) {
                STARTUP_STATE(task)++;
            }
            func_80023AA4(80, 96, 0, D_80010000);
            func_80023AA4(80, 112, 0, D_80010008);
            break;
        case 4:
            STARTUP_STATE(D_1F8001D4) = 0;
            D_1F8001D4->unk4A = 1;
            D_1F8001D4->unk4C = 0;
            func_800172C4((int)func_80019844);
            break;
        case 9:
            SetDispMask(0);
            D_1F8001CE = 0;
            func_800222B8(94, 1);
            STARTUP_STATE(D_1F8001D4) = 10;
            break;
        case 10:
            if (D_1F8001CE) {
                SetDispMask(0);
                func_80016DDC(0, 0, 0);
                SetDispMask(1);
                STARTUP_TIMER(D_1F8001D4) = 240;
                STARTUP_STATE(D_1F8001D4) = 11;
                D_1F8001D4->unk4A = 0;
            }
            break;
        case 11:
            task = D_1F8001D4;
            D_1F800164 = (u8 *)((u32)(D_800B3188 + D_1F8001F4 * 0xC000) & 0xFFFFFF);
            switch (task->unk4A) {
            case 0:
                STARTUP_BRIGHTNESS(task) = 1;
                task->unk4A++;
                break;
            case 1:
                if (++STARTUP_BRIGHTNESS(task) >= 128) {
                    STARTUP_TIMER(task) = 180;
                    task->unk4A++;
                }
                break;
            case 2:
                if (--STARTUP_TIMER(task) == -1) {
                    task->unk4A++;
                }
                break;
            case 3:
                if (--STARTUP_BRIGHTNESS(task) == 0) {
                    SetDispMask(0);
                    func_80016C4C(0, 0, 0);
                    D_1F8001D1 = 0;
                    D_1F8001F6 = 0;
                    STARTUP_STATE(D_1F8001D4) = 0;
                    D_1F8001D4->unk4A = 0;
                }
                break;
            }
            if (STARTUP_STATE(D_1F8001D4) == 11) {
                func_8001964C(D_1F8001D4->pad50[10], 1);
            }
            break;
        }
        func_800171D4(1);
    }
}

extern OptPosition D_80076E40[];

/* Submit startup sprites and draw-mode packets to ordering-table entry 1. */
void func_8001964C(u8 color, s32 flag) {
    OptSprite *prim;
    OptTag *mode;
    OptPosition *p = D_80076E40;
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
        prim = (OptSprite *)D_1F800164;
        *prim = *sprite;
        D_1F800164 += sizeof(*prim);
        prim->tag.addr = ((OptTag *)D_1F8001E0)[1].addr;
        ((OptTag *)D_1F8001E0)[1].addr = (u32)prim;

        mode = (OptTag *)D_1F800164;
        SetDrawMode(mode, flag, 0, p->page, NULL);
        mode->addr = ((OptTag *)D_1F8001E0)[1].addr;
        ((OptTag *)D_1F8001E0)[1].addr = (u32)mode;
        D_1F800164 += 12;
        p++;
    }
}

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
        if (STARTUP_STATE(D_1F8001D4) >= 3 && (D_1F8001FC & 0x4008) &&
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

/* Run the introductory movie, show the timed screen and prepare the next movie. */
void func_800199B8(s32 *unused) {
    switch (D_1F8001D4->unk4A) {
    case 0:
        switch (D_1F8001D4->unk4C) {
        case 0:
            SetDispMask(0);
            D_1F8001CE = 0;
            func_800223A0(1);
            func_800222B8(1, 1);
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
        D_1F8001CC = 1;
        D_1F8001CD = 21;
        D_1F8001D4->unk4A++;
        func_80017154(1, func_8001F1C0);
        break;
    case 3:
        if (!D_1F8001CC) {
            D_1F8001D4->unk4A++;
        }
        break;
    case 4:
        SetDispMask(0);
        func_80016DDC(240, 240, 240);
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
            func_800223A0(2);
            func_800222B8(2, 1);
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
        func_800223A0(2);
        func_800222B8(2, 1);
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
    switch (D_1F8001D4->unk4A) {
    case 0:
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
    }
}

extern u16 D_80076E80[];
void func_8001A51C(void);
void func_800E7DA4(void);
void func_800E7DDC(s32 *paused);
void func_800E889C(s16 x, s16 y, s32 idx);
void func_800E8E78(s32 start, s32 mode);

/* Update the title menu, animating the selection and timing out to the movie. */
void func_80019E68(s32 *paused) {
    STask *task;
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
        func_800E889C(48, 192, 1);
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
        func_800E889C(48, 192, 1);
        if (D_1F8001F8 & 32) {
            func_800E889C(56, 144, 0);
        }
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
        func_800223A0(3);
        func_800222B8(8, 1);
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
        case 3:
            func_800E7A48();
            break;
        }
        break;
    case 3:
        func_80020C00(0);
        SetDispMask(0);
        D_1F8001CE = 0;
        func_800223A0(2);
        func_800222B8(2, 1);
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

void func_8001A670(void);

/* Reset the display and task state, then update input and run one state per frame. */
void func_8001A51C(void) {
    STask *task = D_1F8001D4;

    D_1F8001D1 = 0;
    D_1F8001D0 = 1;
    *(u16 *)((u8 *)task + 0x48) = 0;
    task->unk4A = 0;
    task->unk4C = 0;
    task->unk4E = 0;
    *((u8 *)task + 0x6A) = 0;
    D_8009D6DD = 0;
    D_8009D6DE = 0;
    D_8009D6DF = 0;
    D_8009E3ED = 0;
    D_8009E3EE = 0;
    D_8009E3EF = 0;
    D_1F8001DC = -1;
    D_1F8001DE = 0;
    D_8009EB4C = 0;
    D_1F8001CE = 0;
    D_8009EBA0 = 0;
    func_80024B3C((u8 *)&D_1F800118);
    D_1F8001FC = 0;
    for (;;) {
        func_800223E0();
        switch (*(u16 *)((u8 *)D_1F8001D4 + 0x48)) {
        case 0:
            func_8001A670();
            break;
        case 1:
            func_8001A954();
            break;
        case 2:
            func_8001A774();
            break;
        }
        func_800171D4(1);
    }
}


/* Clear a VRAM strip, wait one update, then select the next task mode. */
void func_8001A670(void) {
    TileRect rect;
    STask *task = D_1F8001D4;
    s16 *delay = (s16 *)((u8 *)task + 0x5A);

    switch (task->unk4A) {
    case 0:
        *delay = 1;
        task->unk4A++;
        rect.x = 0;
        rect.y = 0;
        rect.w = 64;
        rect.h = 256;
        ClearImage(&rect, 0, 0, 0);
        func_800177D8();
        D_1F8001CF = 0;
        break;
    case 1:
        if (--*delay <= 0) {
            task->unk4A++;
        }
        break;
    case 2:
        task->unk4C = 0;
        task->unk4E = 0;
        if (*((u8 *)task + 0x68)) {
            *(u16 *)((u8 *)task + 0x48) = 2;
        } else {
            *(u16 *)((u8 *)task + 0x48) = 1;
        }
        task->unk4A = 0;
        break;
    }
}
