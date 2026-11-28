#include "common.h"
extern void func_80032374(u8 *);
extern void func_800330EC(u8 *);
extern void func_80018780(u8 *);
extern u8 *func_800183E4(void);
typedef struct { u8 pad0[0x10]; s32 x, y, z; } PlayerPosA;
extern PlayerPosA D_800A5398; /* player object */

extern u16 D_8009BCC8;
extern void func_8011BB54(void);
extern void func_80119894(void);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_80032934);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_80032DB4);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_8003301C);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_800330EC);

/* Object state machine on +4: 0 init (func_80032374), 1 run func_800330EC unless player class is 5, 2 advance, 3 free (func_80018780). */
void func_800332CC(u8 *o) {
    switch (o[4]) {
    case 0:
        func_80032374(o);
        break;
    case 1:
        if (*(u8 *)&D_800A5398 != 5) {
            func_800330EC(o);
        }
        break;
    case 2:
        o[4]++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

/* Like func_80033404 but with the mode byte (+5) given by the caller. */
void func_80033374(s32 id, s32 param, s32 mode) {
    u8 *o = func_800183E4();
    if (o != NULL) {
        o[0] = 1;
        o[2] = 0x4E;
        o[3] = id;
        o[0xC] = param;
        *(s32 *)(o + 0x10) = D_800A5398.x;
        *(s32 *)(o + 0x14) = D_800A5398.y;
        *(s32 *)(o + 0x18) = D_800A5398.z;
        o[5] = mode;
    }
}

/* Spawns an object of type 0x4E with id a0 and param a1 at the player's position (D_800A53A8..B0). */
void func_80033404(s32 id, s32 param) {
    u8 *o = func_800183E4();
    if (o != NULL) {
        o[0] = 1;
        o[2] = 0x4E;
        o[3] = id;
        o[0xC] = param;
        *(s32 *)(o + 0x10) = D_800A5398.x;
        *(s32 *)(o + 0x14) = D_800A5398.y;
        *(s32 *)(o + 0x18) = D_800A5398.z;
        o[5] = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_80033488);

/* Empty stub. */
void func_80033858(void) {
}

/* Dispatch on D_8009BCC8 (probably stage): 0 -> func_8011BB54, 3 -> func_80119894. */
void func_80033860(void) {
    if (D_8009BCC8 == 0) {
        func_8011BB54();
    } else if (D_8009BCC8 == 3) {
        func_80119894();
    }
}
