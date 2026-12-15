#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011B018);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011B3A0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011B728);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011BB4C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011BDC0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011BFDC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011C174);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011C3CC);

/* Check player overlap while the event is active and the player can interact. */
s32 func_8011C648(Obj *obj) {
    if (!D_8009BCA2) {
        return 0;
    }
    if ((D_8009BCA7 | D_8009BCA8) != 0 || D_800A5398.unk0 == 2) {
        return 0;
    }
    if ((u16)(D_800A53DC[1] - obj->unk44->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((D_800A53D8[1] - obj->unk40->h.i) + (obj->unk6C + D_800A5404)) <= obj->unk6E + D_800A5406) {
        return (u16)((D_800A53AE - obj->y.h.i) + (D_800A5408 + obj->unk70)) <= D_800A540A + obj->unk72;
    }
    return 0;
}

extern u8 D_8009BCA6, D_8009C276;

/* Run the timed transition and activate two linked objects at full scale. */
void func_8011C75C(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->unk40)->w;
        y = *(volatile s32 *)&obj->y.w;
        D_1F800190 = y;
        D_1F80018C = x;
        obj->unk20 = 60;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk74 += 128;
        if (obj->unk74 > 4096) {
            child = obj->unk94;
            obj->unk74 = 4096;
            obj->unk20 = 30;
            obj->unk0 = 1;
            obj->unk6++;
            child->unk6A = 1;
            child = child->unk94;
            child->unk6A = 1;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk5++;
            obj->unk6 = 0;
            D_800A38BB = 6;
            D_8009C276 = 1;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011C8EC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011B018", func_8011CB9C);

/* Return immediately. */
void func_8011CF94(void) {
}

extern Obj *D_8009E454;
extern u8 D_8009C12B, D_8009C62A;

/* Select the object's starting state from the current area and progress. */
void func_8011CF9C(Obj *obj) {
    s32 area = D_8009BCA0.unk2A;
    u8 *trigger;

    D_8009E454 = NULL;
    if ((area == 1 || area == 5) && D_8009BCEA == 1) {
        obj->unk4 = 5;
        obj->unk5 = 9;
    }
    area = D_8009BCA0.unk2A;
    if ((area == 0 || area == 4) && D_8009C12B != 0xFF && D_8009BCEA == 4) {
        D_8009BCA2 = 1;
        D_8009C618 = 0;
        obj->unk0 = 1;
        obj->unk4 = 1;
        obj->unk5 = 2;
        obj->unk6 = 3;
        obj->unk7 = 0;
    }
    trigger = &D_8009C62A;
    if (*trigger == 1) {
        obj->unk0 = 5;
        obj->unk4 = 5;
        obj->unk5 = 0x40;
        obj->unk1 = 0;
        D_8009BCA2 = 1;
        *trigger = 2;
    }
}
