#include "common.h"

void func_8011D874(Obj *obj, s16 offset);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011D874);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011E210);

extern void *D_8013D960[];

/* Set the subtype animation and collision bounds, then update or release the sprite. */
void func_8011E4F8(u8 *obj) {
    u8 state = obj[4];
    s32 index;
    s32 mode;

    switch (state) {
    case 0:
        obj[4] = state + 1;
        index = ((volatile u8 *)obj)[3];
        mode = obj[3];
        *(s16 *)(obj + 0x1E) = 8;
        obj[0xD] = 0;
        *(void **)(obj + 0x24) = D_8013D960[index];
        *(u32 *)(obj + 0x3C) = *(u32 *)0x1F8002D4;
        switch (mode) {
        case 0:
        case 1:
            *(s16 *)(obj + 0x6E) = 16;
            *(s16 *)(obj + 0x70) = 2;
            *(s16 *)(obj + 0x6C) = 8;
            *(s16 *)(obj + 0x72) = 114;
            break;
        case 2:
            obj[0] = 2;
            break;
        }
        func_800229FC((Obj *)obj);
        break;
    case 1:
        func_80022C08((Obj *)obj, 96);
        break;
    case 2:
        break;
    case 3:
        func_800187D4((Obj *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011E600);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011EA14);

void func_8011E600(Obj *);
void func_8011EA14(Obj *);

/* Dispatch substates 1 and 2 while the object flag is set. */
void func_8011EDF8(Obj *obj) {
    if (obj->unk1) {
        switch (obj->unk5) {
        case 0:
            break;
        case 1:
            func_8011E600(obj);
            break;
        case 2:
            func_8011EA14(obj);
            break;
        }
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011EE60);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011F0CC);


/* Initialize the interaction and update it when progress permits. */
void func_8011F30C(u8 *obj) {
    u8 state = obj[4];
    u8 substate;
    u8 *progress;

    switch (state) {
    case 0:
        if (!(D_8009C62B & 1)) {
            obj[4] = 3;
            break;
        }
        obj[4] = state + 1;
        obj[0] = 2;
        if (D_8009C1B0 != 0) {
            obj[5] = 1;
        } else {
            obj[5] = 0;
        }
        break;
    case 1:
        substate = obj[5];
        if (substate == 0) {
            substate = obj[6];
            if (substate == 0) {
                goto wait;
            }
        }
        if (substate == 1) {
            goto update;
        }
        break;
    wait:
        progress = &D_8009C3E9;
        if (*progress >= 4) {
            *progress = 5;
            obj[6]++;
        }
        break;
    update:
        func_80022D3C((Obj *)obj, 0x90);
        break;
    case 2:
        break;
    case 3:
        func_800187D4((Obj *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011F43C);


/* Check player overlap while the event is active and the player can interact. */
s32 func_8011F82C(Obj *obj) {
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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011F940);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011FAD0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011FD7C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_80120174);

extern void *D_8013D90C[];
void func_80120174(Obj *obj);

/* Set up the scrolling object and pause its update past the threshold. */
void func_8012029C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->unk24 = D_8013D90C[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 0;
        if (obj->unk3 == 0) {
            obj->unk5C = obj->unk30 = obj->x.w;
        } else {
            obj->unk30 = obj->x.h.i;
        }
        obj->unk34 = obj->y.h.i;
        obj->unk2E = obj->z.h.i;
        obj->z.h.i = 0;
        obj->unk4++;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            if (D_1F800176 > 0x42C) {
                obj->unk5++;
            }
            func_80120174(obj);
            break;
        case 1:
            if (D_1F800176 < 0x42C) {
                if (!obj->unk3) {
                    obj->unk30 = obj->unk5C + (320 << 16);
                }
                obj->unk5--;
            }
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

extern void *D_8013DA28[];

/* Draw at the stored position or scroll relative to the camera with wrapping. */
void func_8012042C(Obj *obj) {
    s16 offset;

    switch (obj->unk4) {
    case 0:
        obj->unk1E = 11;
        obj->unkD = 0;
        obj->unk24 = D_8013DA28[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 0;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk38 = 0x840;
        obj->z.h.i = 0;
        obj->unk4++;
        break;
    case 1:
        switch (obj->unk3) {
        case 0:
            obj->unk1 = 1;
            func_80018D40(obj);
            break;
        case 1:
            offset = obj->unk30 - D_1F800176;
            if (offset < -256) {
                offset = (offset & 0xFFF) >> 3;
            } else {
                offset >>= 3;
            }
            if (offset < 352) {
                obj->x.h.i = offset;
                offset = obj->unk34 - D_1F80017A[6];
                if (offset < obj->unk38) {
                    offset = obj->unk38;
                }
                offset = (offset & 0xFFF) >> 4;
                obj->y.h.i = offset;
                obj->unk1 = 1;
                func_80018D40(obj);
            }
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

extern Obj *D_8009E454;
extern u8 D_8009C11A, D_8009C213, D_8009C426;
void func_801367F8(u8 subtype, s32 x, s32 y, s32 z);
void func_80135C0C(s32 x, s32 y, s32 z);

/* Spawn the area objects and update progress flags. */
void func_801205D8(Obj *obj) {
    D_8009E454 = NULL;
    if (D_8009C213 == 3) {
        func_801367F8(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
    if (D_8009C11A != 0xFF) {
        if (D_8009BCEC & 0x100) {
            if (D_8009BCCA == 3 || D_8009BCCA == 1) {
                func_80135C0C(obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    } else if (D_8009BCEC & 0x100) {
        D_8009BCEC &= ~0x100;
    }
    if (!(D_8009BCEC & 0x100)) {
        D_8009C25F = 0;
    }
    if (D_8009C120 == 0xFF && D_8009C426) {
        func_80029944(0x1A, 1);
    }
}
