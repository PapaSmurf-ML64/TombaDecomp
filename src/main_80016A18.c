#include "common.h"

extern unsigned short D_8009EB5A, D_8009EB7C;
extern short D_8009C9DA, D_8009C9DE;
extern short D_8009C940, D_8009EB52, D_8009C864, D_8009C866;

extern unsigned char D_1F8001C4, D_1F8001C5, D_1F8001CC, D_1F8001CE, D_1F8001CF, D_1F8001D0, D_1F8001D1, D_1F8001D3, D_1F8003CC, D_1F8003D2, D_1F8003D3;
extern short D_1F8001C6, D_1F8001EE, D_1F8001F0, D_1F8001F2, D_1F8001F6, D_1F8001F8;

typedef struct { short unk0; short unk2; int unk4; int unk8; int unkC; } Unk1D4;
extern Unk1D4 *D_1F8001D4;
extern void ChangeTh(int);

typedef struct {
    unsigned short active;
    short unk2;
    int thread;
    int unk8;
    int unkC;
    char pad10[0x60];
} ThreadSlot; /* size 0x70 */

#define THREAD_SLOTS ((ThreadSlot *)0x801FD800)
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern int CloseTh(int);
extern void DrawSync(int);
extern int GetGp(void);
extern void LoadImage(void *, void *);
extern void func_80017418();
extern void func_80017154(int, int);
typedef struct { short x, y, w, h; } RECT16;

extern void *D_800A5970[];
extern void **D_1F80021C, **D_1F800260;
extern short D_1F800250, D_1F800246;
extern char D_800A5398[], D_800A38B8[], D_800B00F8[], D_800B0770[], D_800A3940[];
extern void *D_800B0470[], *D_800B04F0[];
extern void **D_1F800224, **D_1F800268, **D_1F800228, **D_1F80026C;
extern void **D_1F800204, **D_1F800208, **D_1F80020C, **D_1F800210, **D_1F800214, **D_1F800218;
extern void **D_1F800220, **D_1F80022C, **D_1F800230;
extern short D_1F800236, D_1F800238, D_1F80023A, D_1F80023C, D_1F80023E, D_1F800240, D_1F800242, D_1F800244, D_1F80024A;
extern unsigned short D_1F8001E8;
extern void **D_1F800264;
extern short D_1F800252;
extern void *D_800B0680[];
typedef struct { short unk0; char pad[0x8A]; } Unk3348;
extern Unk3348 D_800A3348[];
extern void func_80018D7C(void);
typedef struct { s32 unk0, unk4, unk8, unkC; u8 pad10[0xC]; u8 unk1C; u8 pad1D[0x7F]; u8 unk9C, unk9D, unk9E, unk9F; } PoolObj;
extern short D_1F800254, D_1F80024C, D_1F800256, D_1F800248;
extern void *memset(void *, int, int);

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

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80016AF4);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80016C4C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80016DDC);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80016F5C);

void func_80016FD8(void)
{
    char *tcb = *(char **)0x110;
    ThreadSlot *slot = THREAD_SLOTS;
    int i;
    for (i = 0; i < 3; i++) {
        tcb += 0xC0;
        slot->active = 0;
        slot->unk8 = 0x801FE400 + i * 0x800;
        *(int *)(tcb + 0x94) = 0x40000404;
        slot++;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017024);

void func_800170F8(int idx)
{
    func_80017418(&THREAD_SLOTS[idx].unkC);
    func_80017154(idx, THREAD_SLOTS[idx].unkC);
}

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017154);

void func_800171D4(short arg0)
{
    Unk1D4 *p = D_1F8001D4;
    p->unk2 = arg0;
    p->unk0 = 1;
    ChangeTh(0xFF000000);
}

void func_80017208(void)
{
    D_1F8001D4->unk0 = 0;
    EnterCriticalSection();
    CloseTh(D_1F8001D4->unk4);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

void func_80017258(int idx)
{
    ThreadSlot *slot = &THREAD_SLOTS[idx];

    if (slot->active != 0) {
        slot->active = 0;
        EnterCriticalSection();
        CloseTh(THREAD_SLOTS[idx].thread);
        ExitCriticalSection();
    }
}

void func_800172C4(int arg)
{
    D_1F8001D4->unk0 = 3;
    D_1F8001D4->unkC = arg;
    EnterCriticalSection();
    CloseTh(D_1F8001D4->unk4);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

void func_8001731C(int idx) { THREAD_SLOTS[idx].active |= 0x10; }

void func_80017348(int idx) { THREAD_SLOTS[idx].active &= ~0x10; }

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017374);

void func_800173B0(void)
{
    ThreadSlot *s;
    for (s = THREAD_SLOTS; s < THREAD_SLOTS + 3; s++) {
        if (s->active == 1 && --s->unk2 == 0)
            s->active = 2;
    }
}

void func_80017418(int *p, int v)
{
    DrawSync(0);
    p[0] = v;
    p[1] = GetGp();
}

void func_8001745C(void *p, short x, short y, short w, short h)
{
    RECT16 r;
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, p);
}

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017498);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001758C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017614);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017734);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800177D8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017AE0);

void func_80017CA0(void) { memset(D_800A5398, 0, 0x178); }

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017CCC);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017D70);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017E44);

void func_80017EEC(void)
{
    D_1F80021C = D_800A5970;
    D_1F800260 = D_800A5970;
    D_1F800250 = 0;
    D_1F800246 = 0;
}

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

void func_80017F88(void)
{
    D_1F800224 = D_800B0470;
    D_1F800268 = D_800B0470;
    D_1F800254 = 0;
    D_1F80024C = 0;
}

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017FB8);

void func_80018094(void)
{
    D_1F800228 = D_800B04F0;
    D_1F80026C = D_800B04F0;
    D_1F800256 = 0;
    D_1F800248 = 0;
}

void func_800180C4(void) { memset(D_800A38B8, 0, 0x84); }

void func_800180F0(void) { memset(D_800B00F8, 0, 0x16C); }

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001811C);

void func_800181F0(void) { memset(D_800B0770, 0, 0x68); }

void func_8001821C(void) { memset(D_800A3940, 0, 0x70); }

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018248);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800182C8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018354);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800183E4);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018474);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018504);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018594);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018614);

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

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001872C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018780);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800187D4);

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

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001887C);

void func_800188D0(PoolObj *p)
{
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk1C &= 0x7F;
    D_1F80023C++;
    *--D_1F800214 = p;
}

void func_8001891C(s32 *p)
{
    p[0] = 0;
    p[1] = 0;
    D_1F80023E++;
    *--D_1F800210 = p;
}

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018954);

void func_80018BC8(void *p)
{
    *--D_1F800218 = p;
    D_1F800244++;
}

void func_80018C04(void *p)
{
    *--D_1F80021C = p;
    D_1F800246++;
}

void func_80018C40(void *p)
{
    if (D_1F80024A < 0x56) {
        *--D_1F800220 = p;
        D_1F80024A++;
    }
}

void func_80018C8C(void *p)
{
    *--D_1F800224 = p;
    D_1F80024C++;
}

void func_80018CC8(void *p)
{
    *--D_1F800230 = p;
    D_1F800242++;
}

void func_80018D04(void *p)
{
    *--D_1F800228 = p;
    D_1F800248++;
}

void func_80018D40(void *p)
{
    *--D_1F80022C = p;
    D_1F800240++;
}

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018D7C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018E58);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018F04);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80019020);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800191E0);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001964C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80019844);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800199B8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80019CA4);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80019D78);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80019E68);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001A328);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001A51C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001A670);
