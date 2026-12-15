#include "common.h"

s32 func_80050FE0(u8 *, u8 *);
s32 func_80052558(u8 *, u8 *);
s32 func_800508E4(u8 *, u8 *);

extern s16 func_80051090(void *, void *);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80115CE0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80115D0C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801160A0);

void func_80115CE0(Obj *obj);

/* Run the object update. */
void func_801167E0(Obj *obj) {
    func_80115CE0(obj);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80116800);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80116814);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80116C78);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80116F24);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80116FFC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011700C);

/* Reset vertical speed or apply upward acceleration up to the speed limit. */
void func_8011702C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk7E = 0;
        obj->unk5++;
        break;
    case 1:
        break;
    case 2:
        obj->y.w += obj->unk7E * 256;
        obj->unk7E -= 48;
        if (obj->unk7E < -1920) {
            obj->unk7E = -1920;
        }
        break;
    }
}

/* Position the object relative to its parent. */
void func_801170C0(Obj *obj) {
    Obj *parent = obj->unk90;

    obj->unk40->h.i = parent->unk40->h.i - 30;
    obj->y.h.i = parent->y.h.i - 10;
    obj->unk44->h.i = parent->unk44->h.i - 50;
}

/* Set the object's two pairs of bounds. */
void func_8011710C(Obj *obj) {
    obj->unk6C = 0x33;
    obj->unk6E = 0x66;
    obj->unk70 = 0x1A;
    obj->unk72 = 0x34;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117130);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801172E8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117390);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801173FC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011767C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117790);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801178B8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117A74);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117BBC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117C4C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117C60);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117CE8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117E10);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80117F6C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801180F8);

/* Spawn a type 0x1F object and start its lifetime timer. */
void func_80118534(s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *xPos = obj->unk40;
        Fix32 *zPos;

        obj->unk0 = 1;
        obj->unk2 = 0x1F;
        obj->unk3 = 0;
        xPos->w = (u32)x << 16;
        zPos = obj->unk44;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
        obj->unk20 = 0xC;
    }
}

extern u32 D_1F8002D4[];
extern void *D_8013D9FC[];

/* Initialize the scaled sprite and advance when its animation finishes. */
void func_801185B8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype;
        u32 model;

        obj->unk4 = state + 1;
        obj->unk1E = 8;
        obj->unkA = 1;
        obj->unk64 = 0x1400;
        obj->unkF = -20;
        obj->unkD = 0x80;
        subtype = obj->unk3;
        model = D_1F8002D4[0];
        obj->unk3C = model;
        obj->unk24 = D_8013D9FC[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        if (func_80022A50(obj)) {
            obj->unk4 = 3;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn a type 0x2D object with the supplied subtype and position. */
void func_801186AC(u8 subtype, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *xPos = obj->unk40;
        Fix32 *zPos;

        obj->unk3 = subtype;
        obj->unk0 = 1;
        obj->unk2 = 0x2D;
        xPos->w = (u32)x << 16;
        zPos = obj->unk44;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80118734);

extern void *D_8013DACC[];

/* Initialize the type 0x3D object and start its selected animation. */
void func_80118A30(Obj *obj) {
    s32 index;

    obj->unk0 = 1;
    obj->unk2 = 0x3D;
    obj->unkA = 2;
    obj->unkF = -0x1E;
    obj->unk1E = 0xB;
    index = *(s16 *)&obj->unkAC;
    obj->unkB = 0;
    obj->unkD = 0;
    obj->unk3C = D_1F8002D4[0];
    obj->unk24 = D_8013DACC[index];
    func_800229FC(obj);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80118AA0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80118BC4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80118E20);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80118F44);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011923C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80119404);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80119510);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80119798);

extern void (*D_8013B784[])(Obj *);
extern void (*D_8013B798[])(Obj *);

/* Update the primary object and its linked part, then draw the part if needed. */
void func_80119878(Obj *obj) {
    if (obj->unk3 == 0) {
        D_8013B784[obj->unk5](obj);
        D_8013B798[obj->unk5](obj->unk94);
        obj->unk94->unk6 = obj->unk6;
        if (obj->unk94->unk1 == 0) {
            obj->unk94->unk1 = 1;
            func_80018C8C(obj->unk94);
        }
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011992C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80119A7C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80119BAC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011A24C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011A4B4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011A650);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011A7C0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011A7E8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011A974);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011AA9C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011AAF4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011ACA8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011AE2C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011AFBC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011B0D4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011B1CC);

extern u16 D_8013B7BC, D_8013B7BE, D_8013B7C0, D_8013B7C2;

extern void func_80022C08(Obj *, s32);

/* Initialize collision bounds and update the sprite while its progress flags permit. */
void func_8011B4A8(u8 *obj) {
    u8 state = obj[4];
    s16 left;
    s16 top;
    u16 height;

    switch (state) {
    case 0:
        left = -D_8013B7BC;
        *(s16 *)(obj + 0x6C) = left;
        *(s16 *)(obj + 0x6E) = left + D_8013B7BE;
        top = -D_8013B7C0;
        *(s16 *)(obj + 0x70) = top;
        height = D_8013B7C2;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        *(s16 *)(obj + 0x72) = top + height;
        if (D_8009C1B0 != 0) {
            goto close;
        }
        obj[4] = 1;
        break;
    case 1:
        if (D_8009C3E9 >= 4) {
        close:
            obj[4] = 3;
        } else {
            func_80022C08((Obj *)obj, 0x92);
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        func_800187D4((Obj *)obj);
        break;
    }
}

/* Set subtype bounds, update the object, or release it. */
void func_8011B5C4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 subtype = obj->unk3;

        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        if (subtype == 0) {
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 68;
            obj->unk72 = 96;
        } else {
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 0;
            obj->unk72 = 80;
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011B6A4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011B8C4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011B91C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011BA78);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011BD20);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011BFF8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011C218);

extern s16 D_800A37F2[][17];

/* Negate the selected table angle and wrap it to 12 bits. */
s32 func_8011C5B4(s32 index) {
    return -D_800A37F2[index][0] & 0xFFF;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011C5DC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011C678);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011C730);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011C820);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011C914);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011CA8C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011CB24);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011CC08);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011CCE8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011CDD8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011CE24);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011CEAC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011CF50);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011CF9C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011D098);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011D0E4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011D1A8);

/* Return immediately. */
void func_8011D41C(void) {
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011D424);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011D4F4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011D6A8);

extern s16 D_1F8000EE;
void func_8011D874(Obj *obj, s16 offset);

/* Clear the per-entry flags, then update the object with its camera offset. */
void func_8011D75C(Obj *obj) {
    u8 *flags;
    s16 count;

    switch (obj->unk4) {
    case 0:
        flags = &obj->unkA5;
        count = (*(u16 **)((u8 *)obj + 0xA0))[2];
        do {
            *flags++ = 0;
        } while (--count);
        obj->unk68 = 0;
        obj->unk6B = 0;
        obj->unk6A = 0;
        obj->unk82 = 0;
        obj->unk34 = 0;
        obj->unk5 = 0;
        obj->unk4++;
        break;
    case 1:
        if (D_1F8000EE < 1200) {
            obj->unk1 = 1;
            func_80018C8C(obj);
        }
        func_8011D874(obj, (s16)(D_1F80016A - obj->x.h.i) >> 4);
        obj->unk68 = 0;
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011D874);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011D9CC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011DA00);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011DE38);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011E210);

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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011E600);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011EA14);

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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011EE60);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011F0CC);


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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011F43C);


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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011F940);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011FAD0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8011FD7C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80120174);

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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012042C);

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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80120708);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80120AC8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80120D48);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80120E90);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80120ECC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801210A4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012137C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80121468);


/* Position the object at its rotated offset from the reference object. */
void func_8012154C(Obj *obj) {
    s32 angle = ((u32)D_8009E454->unk8C + 0x400) & 0xFFF;
    s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
    s32 sine = rsin(angle);
    s32 y = sine * (s16)obj->unkBA;
    Obj *reference = D_8009E454;

    obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
    obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801215FC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80121748);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80121C00);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80121CD4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80121D5C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80121F54);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80121FF4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80122258);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012228C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80122538);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80122B1C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80122E44);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80122E68);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80123038);

/* Spawn item 19 at the supplied integer coordinates with the requested X velocity. */
void func_80123188(Fix32 *position, u8 variant, s16 velocity) {
    Obj *child = (Obj *)func_80018504();

    if (child != NULL) {
        child->unk0 = 1;
        child->unk2 = 6;
        child->unk3 = 19;
        child->unkC = 0x80;
        child->unkF = D_8007E6E4[D_8007E61C[child->unk3]][3];
        child->unk2E = 0;
        child->unk6B = variant;
        child->unk40->w = position[0].h.i * 65536;
        child->y.w = position[1].h.i * 65536;
        child->unk44->w = position[2].h.i * 65536;
        child->unk80 = velocity;
    }
}

/* NONMATCHING: 7/77 differ in model table and bounds register allocation. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012325C);

/* Set the first object's state and the second object's flag when the pair check succeeds. */
void func_80123390(u8 *a, u8 *b) {
    b[0x69] = 0;
    if ((s16)func_80050FE0(a, b)) {
        a[0xA0] = 0x35;
        b[0x69] = 1;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801233E0);

/* Set the second object's hit state and facing after the collision check. */
void func_801235F8(Obj *obj, Obj *other) {
    if (other->unk3 != 0) {
        s32 hit = (s16)func_80051604(obj, other);

        if (hit != -1 && hit < 3) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk6A = 0;
            other->unk5 = 3;
            other->unk6 = 0;
            other->unk2E = obj->unk2E & 1;
        }
    }
}

/* Set the hit state and start the subtype-zero message when applicable. */
void func_80123680(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit != -1 && hit < 3) {
        u8 subtype = other->unk3;

        other->unk0 = 2;
        other->unk4 = 2;
        other->unk6A = 0;
        other->unk5 = 3;
        other->unk6 = 0;
        if (subtype == 0) {
            func_80031124(0x12, 2);
        }
        other->unk2E = obj->unk2E & 1;
    }
}

/* Store whether the object-pair check succeeded in byte 0x6A. */
void func_8012370C(u8 *a, u8 *b) {
    b[0x6A] = 0;
    if ((s16)func_80050FE0(a, b)) {
        b[0x6A] = 1;
    }
}

/* Start the marked hit reaction when the first object is ready. */
void func_80123748(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit != -1 && hit < 3 && obj->unkAC == 1) {
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        other->unk69 = 0;
        *(Obj **)((u8 *)obj + 0xE4) = other;
        obj->unkAC = 2;
        func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801237D8);

void func_801237D8(Obj *, Obj *, s32, s32);

/* Use the original angle and add a perpendicular check for nonzero subtypes. */
void func_80123EE0(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        func_801237D8(first, second, 0, second->unk8C);
    } else {
        func_801237D8(first, second, subtype, second->unk8C);
        func_801237D8(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80123F58);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012416C);

extern s32 func_80051A18(Obj *obj, Obj *other);

/* Run the object-pair handler when the second object has subtype zero. */
void func_8012437C(Obj *obj, Obj *other) {
    if (other->unk3 == 0) {
        func_80051A18(obj, other);
    }
}

/* Run the object-pair handler when the second object has subtype zero. */
void func_801243AC(Obj *obj, Obj *other) {
    if (other->unk3 == 0) {
        func_80051090(obj, other);
    }
}

extern u8 D_1F8001A4;
s32 func_80123F58(Obj *obj, Obj *other);

/* On contact, face the other object and start the hit response. */
void func_801243DC(Obj *obj, Obj *other) {
    s16 contact;

    if (obj->unk5 != 0x22) {
        if (other->unk3 == 7) {
            contact = func_80051A18(obj, other);
        } else {
            contact = func_80123F58(obj, other);
        }
        if (contact == 1 && !D_1F8001A4 && !(obj->unk0 & 2) && !(other->unk0 & 2)) {
            obj->unk0 = 2;
            if (other->unk40->h.i > obj->unk40->h.i) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
            D_1F80019E = 0;
        }
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801244E8);

void func_8012416C(Obj *obj, Obj *other);

/* Run the object-pair handler after clearing the second object flag. */
void func_801246C4(Obj *obj, Obj *other) {
    other->unk69 = 0;
    func_8012416C(obj, other);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801246E4);

s32 func_801246E4(Obj *, Obj *, s32, s32);

/* Retry a failed check at a perpendicular angle for nonzero subtypes. */
void func_80124BA0(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        func_801246E4(first, second, 0, second->unk8C);
    } else if (!func_801246E4(first, second, subtype, second->unk8C)) {
        func_801246E4(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
    }
}

static inline void react_to_subtype_zero(u8 *a, u8 *b) {
    if (b[3] == 0 && (s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

/* Run the hit reaction on a successful check when the second subtype is zero. */
void func_80124C1C(u8 *a, u8 *b) {
    react_to_subtype_zero(a, b);
}

/* Run the hit reaction on a successful check when the second subtype is zero. */
void func_80124C74(u8 *a, u8 *b) {
    react_to_subtype_zero(a, b);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80124CCC);

s32 func_8005242C(u8 *, u8 *);

/* Record the reaction strength and choose the affected object's facing. */
void func_80124E1C(Obj *obj, Obj *other) {
    if (other->unk3 == 0) {
        s32 contact = func_8005242C((u8 *)obj, (u8 *)other);
        s16 direction = contact;

        if (direction >= 0) {
            u16 facing;

            other->unk9A = (s16)func_800508E4((u8 *)obj, (u8 *)other) >> 1;
            if (direction == 2) {
                facing = (u32)contact << 1;
            } else {
                facing = (obj->unk2E & 1) << 1;
            }
            other->unk2E = facing;
            D_1F80019E = 0;
        }
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80124EC0);

s32 func_80052624(u8 *, u8 *);
s32 func_80050D80(Obj *, Obj *);

/* Reset script control on contact and advance the affected object on a hit. */
void func_8012523C(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        if (other->unk6A == 2) {
            D_800A5398.unk0 = 1;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
        }
        other->unk6A = 0;
        other->unk7A = obj->unk2E & 1;
        if (func_80050D80(obj, other)) {
            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        }
        D_1F80019E = 0;
    }
}

/* Run the hit reaction when the object-pair check succeeds. */
void func_801252F4(u8 *a, u8 *b) {
    if ((s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012533C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80125484);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80125630);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012589C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80125BB4);

extern u8 D_8009C234[];

/* Handle contact, trigger event 0xB1 once and start the hit response. */
void func_80125DA8(Obj *obj, Obj *other) {
    if (obj->unkAC != 2 && (s16)func_80050FE0((u8 *)obj, (u8 *)other) &&
        !D_1F8001A4 && !(obj->unk0 & 2)) {
        obj->unk0 = 2;
        if (obj->unkAC == 1) {
            obj->unkAC = 0;
        }
        if (obj->unk98 != 1 && !D_8009C234[0]) {
            func_8001E220(0xB1, 0, 1);
            D_8009C234[0] = 1;
        }
        if (other->unk40->h.i > obj->unk40->h.i) {
            obj->unk2E = 1;
        } else {
            obj->unk2E = 0;
        }
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unkD1 = 1;
        func_800505B0((u8 *)obj, 1);
        D_1F80019E = 0;
    }
}

/* Run the object-pair handler. */
void func_80125ED4(Obj *obj, Obj *other) {
    func_80051090(obj, other);
}

extern u8 D_8009C218;
s16 func_80051284(void *, void *);

/* Set the contact reaction or copy the script mode to the affected object. */
void func_80125EF4(Obj *obj, Obj *other) {
    other->unk6A = 0;
    if (func_80051284(obj, other) && D_8009C218 == 0) {
        if (other->unk98 != 0) {
            if (D_1F8001A4 == 0 && !(obj->unk0 & 2)) {
                s32 otherX, x;

                obj->unk0 = 2;
                otherX = other->unk40->h.i;
                x = obj->unk40->h.i;
                if (x < otherX) {
                    obj->unk2E = 1;
                } else {
                    obj->unk2E = 0;
                }
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
                D_1F80019E = 0;
            }
        } else if (((u8 *)obj)[0xC3] != 0) {
            other->unk6A = obj->unkA6;
        }
    }
}


/* Copy the contact byte on collision result 2 when the first object's flag is set. */
void func_80125FFC(u8 *a, u8 *b) {
    b[0x6A] = 0;
    if ((s16)func_80051284(a, b) == 2 && a[0xC3] != 0) {
        b[0x6A] = a[0xA6];
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80126064);

/* Record the contact and relative offsets for a subtype-six object. */
void func_801261C4(Obj *obj, Obj *other) {
    s32 otherY;
    u16 positionY;

    if (other->unk3 != 6) {
        return;
    }
    if ((u16)((u32)obj->unk44->h.i - (u32)other->unk38 + 45) >= 91) {
        return;
    }
    if ((u16)((u32)*(u16 *)((u8 *)obj + 0xE8) - (u32)other->unk30 + other->unk6C) > other->unk6E) {
        return;
    }
    if ((u16)((u32)*(u16 *)((u8 *)obj + 0xEA) - (u32)other->unk34 + other->unk70) > other->unk72) {
        return;
    }
    obj->unk9E = 3;
    obj->unkB8 = (s16)((u32)other->unk30 - (u32)other->unk40->h.i);
    otherY = other->unk34;
    positionY = other->y.h.i;
    obj->unk7E = 0;
    obj->unkBA = (u16)((u32)otherY - positionY);
    other->unk69 = 1;
    D_1F80019E = 0;
    D_1F8003C0 = other;
}


/* Record the collision offset and mark the nonzero-subtype object on contact. */
void func_8012629C(Obj *obj, Obj *other) {
    if (other->unk3 != 0 && (s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        obj->unk9E = 4;
        offset = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->unk68 = 1;
        D_1F8003C0 = other;
    }
}

/* Record contact with a subtype-zero object and copy the facing as bit 1. */
void func_8012631C(Obj *obj, Obj *other) {
    if (other->unk3 == 0 && (s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        u16 facing;

        obj->unk9E = 4;
        offset = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->unk6A = 1;
        facing = obj->unk2E;
        D_1F8003C0 = other;
        other->unk2E = (facing & 1) * 2;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801263AC);

s32 func_801263AC(Obj *, Obj *, s32, s32);

/* Return the pair check result, retrying at a right angle for nonzero subtypes. */
s32 func_801269B4(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        return func_801263AC(first, second, 0, second->unk8C);
    }
    if (func_801263AC(first, second, subtype, second->unk8C)) {
        return 1;
    }
    return func_801263AC(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80126A38);

extern s32 func_80055ED4(Obj *obj, Obj *other);

/* Clear the scratch counter on a successful object-pair check. */
void func_80126BC4(Obj *obj, Obj *other) {
    if ((s16)func_80055ED4(obj, other)) {
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80126BF8);

void func_80126BF8(Obj *, Obj *, s32, s32);

/* Use the original angle and add a perpendicular check for nonzero subtypes. */
void func_80127314(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        func_80126BF8(first, second, 0, second->unk8C);
    } else {
        func_80126BF8(first, second, subtype, second->unk8C);
        func_80126BF8(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
    }
}

/* Advance both objects and play a sound on the eligible overlap. */
void func_8012738C(Obj *obj, Obj *other) {
    if (obj->unk2 == 0 && obj->unkC == 1 && (s16)func_80056284(obj, other)) {
        obj->unk0 = 2;
        obj->unk4 = 2;
        obj->unk5 = 2;
        obj->unk6 = 0;
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        func_8001FFE8(7);
    }
}

s32 func_80126A38(Obj *obj, Obj *other);

/* Clear the scratch counter on a successful object-pair check. */
void func_80127414(Obj *obj, Obj *other) {
    if ((s16)func_80126A38(obj, other)) {
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80127448);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80127608);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012791C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80127D64);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801288C0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80128E64);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801290E4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801295C8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80129904);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80129ACC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80129E9C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012A4BC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012A60C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012AE50);

/* Check the facing flag, then probe at the rotated 16-unit offset. */
s32 func_8012AFBC(Obj *obj) {
    s16 *work = (s16 *)&obj->unkB4;
    s16 dx, dy;

    if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
        return 1;
    }
    if (obj->unk2E) {
        work[2] = -16;
    } else {
        work[2] = 16;
    }
    work[1] = (u8)work[1];
    if (work[1]) {
        dy = (work[2] * D_8007D788[work[1]]) >> 12;
        dx = (work[2] * D_8007DB88[work[1]]) >> 12;
    } else {
        dy = 0;
        dx = work[2];
    }
    return func_80044694(obj, obj->unk40->h.i + dx, obj->y.h.i + dy) != 0;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012B0A4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012B424);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012BC24);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012BD40);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012BEB0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012C75C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012C7E4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012D2D0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012D3D8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012DE20);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012E0A4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012E2FC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012E780);

void func_8012ECC0(Obj *obj);

/* Run the object update. */
void func_8012ECA0(Obj *obj) {
    func_8012ECC0(obj);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012ECC0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012F284);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012F400);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012F44C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012F5D0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012F758);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8012F908);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801300FC);


/* Advance the fall and enter the landing state on contact. */
void func_80130284(Obj *obj) {
    s32 hit;

    switch (obj->unk6) {
    case 0:
        obj->unkB6 = 0;
        obj->unk82 = 0;
        obj->unk6++;
        break;
    case 1:
        obj->unk8C += 8;
        if (obj->unk8C > 256) {
            obj->unk8C = 0;
            obj->unk6++;
        }
        /* Fall through. */
    case 2:
        func_80022A50(obj);
        obj->unk82 += 48;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            hit = 1;
            obj->unk84 = (-*(s16 *)0x1F80027E * 4) & 255;
        } else {
            hit = 0;
        }
        if (hit) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk2E = 1;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801303D4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80130630);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80130914);

extern void *D_8013DA08;

/* Set the bounds, model and animation, then update or release the object. */
void func_80130C3C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unkD = 0;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 0;
        obj->unk72 = 12;
        obj->unk1E = 8;
        obj->unk24 = D_8013DA08;
        obj->unk3C = D_1F8002D4[0];
        obj->unk4++;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80130D00);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80130FDC);

extern s16 D_8013BCDC[];

/* Spawn the seven indexed objects, advancing the offset table on each successful allocation. */
void func_801319D0(x, y, z)
    s16 x;
    s16 y;
    s16 z;
{
    s16 *offsets = D_8013BCDC;
    s32 i = 0;

    for (; i < 7; i++) {
        Obj *obj = func_800183E4();
        if (obj != NULL) {
            s32 offset;

            obj->unk0 = 2;
            obj->unk2 = 0x21;
            obj->unk3 = i;
            offset = *offsets++;
            obj->unk40->w = (x + offset) * 65536;
            offset = *offsets++;
            obj->y.w = (y + offset) * 65536;
            obj->unk44->w = z * 65536;
        }
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80131A98);

/* Adjust the angle if byte 0x69 is set, otherwise run the collision probes. */
s32 func_80131C9C(Obj *obj) {
    u8 facing = (u32)obj->unk88 - 64 < 128;

    if (obj->unk69) {
        obj->unk88 = facing ? obj->unk88 - 16 : obj->unk88 + 16;
        obj->unk88 = (u8)obj->unk88;
        return 1;
    }
    if (obj->unk88 <= 128) {
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, facing)) {
            return 2;
        }
    } else {
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, facing)) {
            return 2;
        }
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80131D74);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80131E9C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80132814);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80132D5C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80132EDC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801333A8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80133834);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801339AC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80133C7C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80133F38);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80134000);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80134220);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013449C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801349F8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80134B88);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80134D4C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80134E80);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80134FC8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013549C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801357D4);

extern u16 D_8009C628;
extern void *D_8013D180, *D_8013D0C8;

/* Spawn a numbered type 0x16 object if its progress bit is clear. */
Obj *func_80135A94(s16 flags, s16 value, s16 number, s16 x, s16 y, s16 z) {
    Obj *obj;

    if (number && !((D_8009C628 >> (number - 1)) & 1)) {
        obj = func_80018354();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x16;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->unk2E = flags & 1;
            obj->unk3 = (flags >> 1) + 1;
            obj->unk38 = value;
            /* Keep these scalar stores ahead of the stage check. */
            *(u16 *)((u8 *)obj + 0x1E) = 1;
            obj->unkC = number;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            obj->unkD = 0;
            obj->unkA = 2;
            if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
                obj->unk3C = *(s32 *)0x1F8002D0;
                obj->unk24 = D_8013D180;
            } else {
                obj->unk3C = *(s32 *)0x1F8002E4;
                obj->unk24 = D_8013D0C8;
            }
            func_800229FC(obj);
            return obj;
        }
    }
    return NULL;
}

extern void *D_8013D1B4, *D_8013D15C;

/* Spawn a type 0x16 object and select its model and animation by area. */
void func_80135C0C(s32 x, s32 y, s32 z) {
    Obj *obj = func_80018354();

    if (obj) {
        obj->unk0 = 1;
        obj->unk2 = 0x16;
        /* Scalar stores preserve the order of the stage and animation reads. */
        *(s32 *)((u8 *)obj + 0x10) = (u32)x << 16;
        *(s32 *)((u8 *)obj + 0x14) = (u32)y << 16;
        *(s32 *)((u8 *)obj + 0x18) = (u32)z << 16;
        obj->unk3 = 0;
        *(s16 *)((u8 *)obj + 0x1E) = 1;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            *(s32 *)((u8 *)obj + 0x3C) = *(s32 *)0x1F8002D0;
            obj->unk24 = D_8013D1B4;
        } else {
            *(s32 *)((u8 *)obj + 0x3C) = *(s32 *)0x1F8002E4;
            obj->unk24 = D_8013D15C;
        }
        obj->unkD = 0;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unk6 = 0;
        obj->unk1C |= 0x80;
    }
}

extern void *D_8013D8E8;

/* Initialize the sprite only in progress modes 1 and 2. */
void func_80135D30(Obj *obj) {
    u32 mode = D_8009C213;

    if (mode && mode < 3) {
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 24;
        obj->unk72 = 32;
        obj->unk8C = 0;
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->unk1C |= 0x80;
        /* Store the model before loading the animation. */
        *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
        obj->unk24 = D_8013D8E8;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unkF = -10;
        obj->unk4 = 1;
    } else {
        obj->unk4 = 3;
    }
}

/* Occasionally play the area sound, with volume based on player height. */
void func_80135DE4(void) {
    if ((u32)((u16)D_800A53D8[1] - 0x8AE) < 0x200 && !(func_80022570() & 0x3F)) {
        s32 y = D_800A53AE;
        s32 volume;

        if (y < -400) {
            volume = 0x7F;
        } else {
            volume = 0x60;
            if (y < -200) {
                volume = 0x70;
            }
        }
        func_800200EC(0x41, volume);
    }
}

/* Advance the object animation. */
void func_80135E64(Obj *obj) {
    func_80022A50(obj);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80135E84);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80136554);

extern void *D_8013D8E0;

/* Spawn a type 0x17 object in state 2 with the player facing bit. */
void func_801367F8(u8 subtype, s32 x, s32 y, s32 z) {
    Obj *obj = func_80018354();

    if (obj) {
        obj->unk0 = 1;
        obj->unk2 = 0x17;
        obj->unk2E = D_800A53C6 & 1;
        /* Scalar position stores keep the facing load ahead of all three writes. */
        *(s32 *)((u8 *)obj + 0x10) = (u32)x << 16;
        *(s32 *)((u8 *)obj + 0x14) = (u32)y << 16;
        *(s32 *)((u8 *)obj + 0x18) = (u32)z << 16;
        obj->unk3 = subtype;
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013D8E0;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unk6 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801368D4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80136A4C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80136CA0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80136E34);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801370C4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801376D4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80137888);

extern void *D_8013DAA4;

/* Initialize the sprite and advance its state when the animation ends. */
void func_80137F84(u8 *obj) {
    u8 state = obj[4];

    switch (state) {
    case 0:
        obj[0] = 2;
        *(s16 *)(obj + 0x1E) = 7;
        ((s8 *)obj)[0xF] = -9;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        obj[0xD] = 128;
        *(s32 *)(obj + 0x3C) = *(u32 *)0x1F8002D4;
        *(void **)(obj + 0x24) = D_8013DAA4;
        func_800229FC((Obj *)obj);
        goto advance;
    case 1:
        func_80022E44(obj);
        if (func_80022A50(obj)) {
        advance:
            obj[4]++;
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        func_8001872C((Obj *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80138084);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801381B4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801384AC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801387A4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80138AA8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80138C4C);

typedef struct {
    u8 pad[4];
    u8 state;
    u8 pad5[0x17];
    Obj *target;
    Obj *partner;
    u16 armed;
} X01Trigger;

extern u8 D_800A5401;

/* Spawn the target of the area trigger while progress permits. */
inline void func_80138DB8(X01Trigger *trigger) {
    Obj *obj;

    if (D_8009C11A < 2 && !(D_8009BCEC & 0x100)) {
        obj = func_80018354();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x16;
            obj->unkA = 2;
            obj->x.h.i = 4187;
            obj->y.h.i = -1286;
            obj->unk2E = 0;
            obj->unk3 = 0;
            obj->unkC = 0;
            obj->z.h.i = 1146;
            trigger->target = obj;
        }
        trigger->state = 1;
    } else {
        trigger->state = 3;
    }
}

/* Arm the area event when the player is near its target and presses the required input. */
s32 func_80138E64(X01Trigger *trigger) {
    u32 mode = D_8009C11A;
    Obj *target = trigger->target;
    s32 success = 0;
    u8 phase;
    u16 pressed;

    if (mode >= 2) {
        return 0;
    }
    if (D_8009BCEC & 0x100) {
        goto done;
    }
    phase = D_800A539C;
    if (phase != 1 || D_800A5401 == 0) {
        goto done;
    }
    if ((u16)(D_800A53AE + 1290) >= 16) {
        goto done;
    }
    if ((u16)(D_800A53D8[1] - target->unk40->h.i + 48) >= 96) {
        goto done;
    }
    if (trigger->armed) {
        success = 1;
    } else {
        if (D_8009C618 != phase) {
            goto done;
        }
        pressed = *(u16 *)0x1F8001FC;
        if (pressed & *(u16 *)0x1F8003C4) {
            success = 1;
            trigger->armed = 1;
            D_8009BCAA = 1;
            D_800A5458 = 1;
        }
    }
done:
    return success;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80138F88);

/* Set the object state to 3. */
void func_80139404(Obj *obj) {
    obj->unk4 = 3;
}

extern u8 D_8009C362, D_8009C41A;

/* Spawn the trigger target and link a second object to it in modes 1 and 2. */
void func_80139410(X01Trigger *trigger) {
    Obj *target;
    Obj *partner;

    if (!D_8009C362 && !D_8009C41A && D_8009C213 && D_8009C213 != 0xFF && D_8009C213 < 3) {
        target = func_80018354();
        if (target) {
            target->unk0 = 1;
            target->unk2 = 0x16;
            target->unkA = 2;
            target->x.h.i = 2765;
            target->unk2E = 0;
            target->unk3 = 0;
            target->unkC = 0;
            target->y.h.i = -266;
            target->z.h.i = 0;
            trigger->target = target;
        }
        partner = func_80018354();
        if (partner) {
            partner->unk0 = 1;
            partner->unk2 = 0x17;
            partner->unkA = 2;
            partner->x.h.i = 2472;
            partner->unk2E = 0;
            partner->unk3 = 0;
            partner->unkC = 0;
            partner->y.h.i = -512;
            partner->z.h.i = 0;
            trigger->partner = partner;
            partner->unk90 = target;
        }
        trigger->state = 1;
    } else {
        trigger->state = 3;
    }
}

/* Enable the area event when the player is in range and presses the required input. */
inline s32 func_8013952C(Obj *obj) {
    u32 mode = D_8009C213;
    s32 success = 0;
    u16 pressed;

    if (mode == 0) {
        goto done;
    }
    if (mode >= 4) {
        goto done;
    }
    if (D_800A5401 == 0 || (u32)((u16)D_800A53D8[1] - 2733) >= 64 || D_800A53AE < -271) {
        goto done;
    }
    if (obj->unk2C != 0) {
        success = 1;
        goto done;
    }
    if (D_8009C618 == 1) {
        pressed = *(u16 *)0x1F8001FC;
        if (pressed & *(u16 *)0x1F8003C4) {
            success = 1;
            D_8009BCAA = 1;
            D_800A5458 = 1;
            obj->unk2C = 1;
        }
    }
done:
    return success;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80139610);

/* Set the object state to 3. */
inline void func_801397DC(Obj *obj) {
    obj->unk4 = 3;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_801397E8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013999C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80139C04);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80139DF0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013A248);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013A42C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013A4EC);

extern u8 D_8009C1C1, D_8009C246;
void func_80139C04(Obj *obj);
void func_80139DF0(Obj *obj);
void func_8013A248(Obj *obj);
void func_8013A42C(Obj *obj);

/* Select the event handler from the two progress bytes. */
inline void func_8013A58C(Obj *obj) {
    switch (D_8009C1C1) {
    case 1:
        switch (D_8009C246) {
        case 0:
            func_80139C04(obj);
            break;
        case 1:
            func_80139DF0(obj);
            break;
        }
        break;
    case 2:
        if (D_8009C246 == 0) {
            func_8013A248(obj);
        }
        break;
    case 3:
        if (D_8009C246 == 0) {
            func_8013A42C(obj);
        }
        break;
    case 0xFF:
        func_80139DF0(obj);
        break;
    }
}

/* Set the object state to 3. */
inline void func_8013A670(Obj *obj) {
    obj->unk4 = 3;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013A67C);

extern u8 D_8009C1BE;

/* Test whether the progress flag is below 0xFF. */
inline s32 func_8013A83C(void) {
    return D_8009C1BE != 0xFF;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013A854);

/* Set the object state to 3. */
inline void func_8013ACB0(Obj *obj) {
    obj->unk4 = 3;
}

void func_80138F88(X01Trigger *trigger);

/* Initialize the first input trigger, run its armed event or release the task. */
void func_8013ACBC(X01Trigger *trigger) {
    switch (trigger->state) {
    case 0:
        func_80138DB8(trigger);
        break;
    case 1:
        if ((s16)func_80138E64(trigger)) {
            func_80138F88(trigger);
        }
        break;
    case 2:
        trigger->state = 3;
        break;
    case 3:
        func_8001891C((s32 *)trigger);
        break;
    }
}

void func_80139610(Obj *obj);

/* Initialize the second input trigger, run its armed event or release the task. */
void func_8013ADE8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80139410((X01Trigger *)obj);
        break;
    case 1:
        if ((s16)func_8013952C(obj)) {
            func_80139610(obj);
        }
        break;
    case 2:
        func_801397DC(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

void func_801397E8(Obj *obj);
s16 func_8013999C(Obj *obj);

/* Initialize, dispatch the selected event when ready, or release the task. */
void func_8013AF5C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801397E8(obj);
        break;
    case 1:
        if (func_8013999C(obj)) {
            func_8013A58C(obj);
        }
        break;
    case 2:
        func_8013A670(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

void func_8013A67C(Obj *obj);
void func_8013A854(Obj *obj);

/* Initialize the task, update while progress is incomplete, or finish and release it. */
void func_8013B0D8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8013A67C(obj);
        break;
    case 1:
        if (func_8013A83C()) {
            func_8013A854(obj);
        }
        break;
    case 2:
        func_8013ACB0(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013B180);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_8013B360);
