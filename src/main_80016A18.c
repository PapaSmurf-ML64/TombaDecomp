#include "common.h"

extern unsigned short D_8009EB5A, D_8009EB7C;
extern short D_8009C9DA, D_8009C9DE;
extern short D_8009C940, D_8009EB52, D_8009C864, D_8009C866;

extern unsigned char D_1F8001C4, D_1F8001C5, D_1F8001CC, D_1F8001CE, D_1F8001CF, D_1F8001D0, D_1F8001D1, D_1F8001D3, D_1F8003CC, D_1F8003D2, D_1F8003D3;
extern short D_1F8001C6, D_1F8001EE, D_1F8001F0, D_1F8001F2, D_1F8001F6, D_1F8001F8;

typedef struct { short unk0; short unk2; } Unk1D4;
extern Unk1D4 *D_1F8001D4;
extern void ChangeTh(int);

typedef struct {
    unsigned short active;
    short pad2;
    int thread;
    char pad8[0x68];
} ThreadSlot; /* size 0x70 */

#define THREAD_SLOTS ((ThreadSlot *)0x801FD800)
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern int CloseTh(int);

extern char D_800A5970[];
extern char *D_1F80021C, *D_1F800260;
extern short D_1F800250, D_1F800246;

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

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80016FD8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017024);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800170F8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017154);

void func_800171D4(short arg0)
{
    Unk1D4 *p = D_1F8001D4;
    p->unk2 = arg0;
    p->unk0 = 1;
    ChangeTh(0xFF000000);
}

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017208);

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

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800172C4);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001731C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017348);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017374);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800173B0);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017418);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001745C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017498);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001758C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017614);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017734);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800177D8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017AE0);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017CA0);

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

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017F1C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017F88);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80017FB8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018094);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800180C4);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800180F0);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001811C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800181F0);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001821C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018248);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800182C8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018354);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800183E4);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018474);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018504);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018594);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018614);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018694);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800186E0);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001872C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018780);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800187D4);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018828);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001887C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_800188D0);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_8001891C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018954);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018BC8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018C04);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018C40);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018C8C);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018CC8);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018D04);

INCLUDE_ASM("asm/nonmatchings/main_80016A18", func_80018D40);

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
