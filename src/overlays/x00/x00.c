#include "common.h"

/* Adjust the offset by position in area one or by a flag in area five. */
void func_80115AA8(u8 *obj) {
    s16 delta;

    if (D_8009BCCA == 1) {
        delta = (*(Fix32 **)(obj + 0x34))->h.i - 2376;
        if ((u16)delta > 104) {
            if (delta >= 0) *(s16 *)(obj + 0x32) = -340;
        } else if (delta) {
            *(s16 *)(obj + 0x32) += delta * -190 / 104;
        }
    } else if (D_8009BCCA == 5 && D_8009C1A5 == 255) {
        *(s16 *)(obj + 0x32) = -84;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80115B68);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116064);

void func_80116064(Obj *obj);

/* Choose the area-three path by position or run the default update. */
void func_801168F4(Obj *obj) {
    if (D_8009BCCA == 3) {
        switch (obj->unk5) {
        case 0:
            if (D_8009BCA2) obj->unk5++;
            func_8002CEF8((u8 *)obj);
            break;
        case 1:
            if (D_1F80016E < -219 && D_1F80016A >= 299) {
                func_80029BD8((u8 *)obj, 2, 1);
            } else if (D_1F80016A >= 343 && D_1F80016E >= -56) {
                func_80029BD8((u8 *)obj, 2, 0);
            }
            func_8002CEF8((u8 *)obj);
            break;
        case 2:
            func_8002CFF4(obj);
            break;
        }
    } else {
        func_80116064(obj);
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116A28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116FFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117390);

typedef struct {
    s16 x, y, z, pad;
} X00Vertex;

#define VERTICES(obj) ((X00Vertex *)&(obj)->unkB4)

extern s16 D_1F80017E;
extern void *D_8013A584[];
extern Pair16 D_80137988[][4];

void func_80117988(Obj *obj);
void func_80117CEC(Obj *obj);

/* Load the four sprite vertices and dispatch the subtype motion. */
void func_80117788(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 9;
        obj->unkD = 129;
        obj->unk8 = GetClut(192, 496 + obj->unk3);
        obj->unkA = 17;
        obj->unk24 = D_8013A584[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        VERTICES(obj)[0].x = D_80137988[obj->unk3][0].unk0;
        VERTICES(obj)[0].y = D_80137988[obj->unk3][0].unk2;
        VERTICES(obj)[0].z = 0;
        VERTICES(obj)[1].x = D_80137988[obj->unk3][1].unk0;
        VERTICES(obj)[1].y = D_80137988[obj->unk3][1].unk2;
        VERTICES(obj)[1].z = 0;
        VERTICES(obj)[2].x = D_80137988[obj->unk3][2].unk0;
        VERTICES(obj)[2].y = D_80137988[obj->unk3][2].unk2;
        VERTICES(obj)[2].z = 0;
        VERTICES(obj)[3].x = D_80137988[obj->unk3][3].unk0;
        VERTICES(obj)[3].y = D_80137988[obj->unk3][3].unk2;
        VERTICES(obj)[3].z = 0;
        break;
    case 1:
        switch (obj->unk3) {
        case 0:
            func_80117988(obj);
            break;
        case 1:
            obj->unk44->h.i = D_1F80017E;
            func_80117CEC(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Multiplication preserves the signed load when reversing the step. */
static inline void x00_Drift(Obj *obj) {
    obj->unk40->w += obj->unk80 << 8;
    obj->unk80 += obj->unk7C;
    if (obj->unk80 < -128 || obj->unk80 > 128) obj->unk7C = obj->unk7C * -1;
}

/* Alternate the vertex offsets and reverse horizontal acceleration at the speed limits. */
void func_80117988(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk5 = func_80022570() & 1;
        obj->unk20 = 160;
        obj->unk80 = 128;
        obj->unkE = 0;
        obj->unk22 = 0;
        obj->unk7C = -2;
        break;
    case 1:
        if (func_80022E44(obj)) {
            if (--obj->unk20 == -1) {
                obj->unk20 = 320;
                obj->unk5++;
            } else {
                if (obj->unk20 & 1) {
                    VERTICES(obj)[0].x--;
                    VERTICES(obj)[1].x--;
                    VERTICES(obj)[2].x++;
                    VERTICES(obj)[3].x++;
                }
                x00_Drift(obj);
            }
        }
        break;
    case 2:
        if (func_80022E44(obj)) {
            if (--obj->unk20 == -1) {
                obj->unk20 = 320;
                obj->unk5--;
            } else {
                if (obj->unk20 & 1) {
                    VERTICES(obj)[0].x++;
                    VERTICES(obj)[1].x++;
                    VERTICES(obj)[2].x--;
                    VERTICES(obj)[3].x--;
                }
                x00_Drift(obj);
            }
        }
        break;
    }
}

/* Offset the four vertices vertically, then move their X coordinates in pairs. */
void func_80117B5C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk82 = 128;
        obj->unk7E = -8;
        obj->unk22 = 0;
        VERTICES(obj)[0].y += obj->unkC * 72;
        VERTICES(obj)[1].y += obj->unkC * 72;
        VERTICES(obj)[2].y += obj->unkC * 72;
        VERTICES(obj)[3].y += obj->unkC * 72;
        obj->unk6 = (obj->unkC & 1) + 1;
        break;
    case 1:
        VERTICES(obj)[0].x--;
        VERTICES(obj)[1].x--;
        VERTICES(obj)[2].x++;
        VERTICES(obj)[3].x++;
        if (++obj->unk22 >= 80) obj->unk6++;
        break;
    case 2:
        VERTICES(obj)[0].x++;
        VERTICES(obj)[1].x++;
        VERTICES(obj)[2].x--;
        VERTICES(obj)[3].x--;
        if (--obj->unk22 <= -80) obj->unk6--;
        break;
    }
}

/* Slide the sprite left during the event and return to its saved position. */
void func_80117CEC(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009BCCE == 3 || D_8009C10E == 255) {
            obj->unk4 = 3;
            break;
        }
        obj->unkE = 1;
        obj->unkB = 1;
        obj->unkF = 100;
        obj->unk30 = obj->unk40->w;
        obj->unk34 = obj->y.w;
        obj->unk5++;
        /* fall through */
    case 1:
        switch (D_8009BCCE) {
        case 0:
            break;
        case 1:
            obj->unk5 = 2;
            break;
        case 2:
            obj->unk5 = 3;
            break;
        case 3:
            obj->unk4 = 3;
            break;
        }
        break;
    case 2:
        if (obj->unk40->h.i >= 1241) obj->unk40->w -= 0x18000;
        func_80117B5C(obj);
        obj->unk1 = 1;
        func_80018C40(obj);
        switch (D_8009BCCE) {
        case 0:
        case 1:
            break;
        case 2:
            obj->unk5 = 3;
            break;
        case 3:
            obj->unk4 = 3;
            break;
        }
        break;
    case 3:
        if (obj->unk40->w >= obj->unk30) {
            obj->unk40->w = obj->unk30;
            obj->y.w = obj->unk34;
            obj->unk5 = 0;
            break;
        }
        switch (D_8009BCCE) {
        case 0:
            break;
        case 1:
            obj->unk5 = 2;
            break;
        case 3:
            obj->unk4 = 3;
            break;
        }
        obj->unk40->w += 0x18000;
        func_80117B5C(obj);
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    }
}

extern u8 D_800771FC[];
extern Pair16 D_801379A8[];
extern void *D_8013A51C[];

/* Set the subtype motion and animation, then fall until ground contact. */
void func_80117F10(Obj *obj) {
    Pair16 *config;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk82 = -1024;
        obj->unk28 = (obj->unk3 & 1) ? (void *)D_800771FC : (void *)D_80077214;
        config = &D_801379A8[obj->unk3];
        obj->unk2E = config->unk0;
        obj->unkC = config->unk2;
        obj->unk24 = D_8013A51C[obj->unkC];
        func_800229FC(obj);
        break;
    case 1:
        if (!func_80022E44(obj)) {
            obj->unk4 = 3;
            break;
        }
        switch (obj->unk5) {
        case 0:
            obj->unk82 += 64;
            obj->y.w += obj->unk82 << 8;
            if (obj->unk82 > 0) obj->unk5++;
            break;
        case 1:
            obj->unk82 += 64;
            obj->y.w += obj->unk82 << 8;
            if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) obj->unk4 = 3;
            break;
        }
        func_80022684(obj);
        func_80022A50(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn six type-2 sprites, staggering every other sprite vertically. */
void func_801180DC(Obj *parent, s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 6; i++) {
        Obj *obj = func_800183E4();

        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 2;
            obj->x.w = (x - i * 2) << 16;
            obj->y.w = (y - (i % 2) * 8) << 16;
            obj->z.w = z << 16;
            obj->unk1E = parent->unk1E;
            obj->unkD = 0;
            obj->unkA = 0;
            obj->unk3 = i;
            obj->unkF = -2;
            obj->unk3C = parent->unk3C;
        }
    }
}

/* NONMATCHING notes: Type scan with a signed scratch counter and explicit back edge swaps list and count registers (7/72 words differ). */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801181C0);

extern void *D_8013A450[];
void func_801181C0(Obj *obj);

/* Initialize the type-3 sprite, adjust its counters and check variant-one contact. */
void func_801182E0(Obj *obj) {
    s16 step;

    switch (obj->unk4) {
    case 0:
        obj->unkB4 = 1;
        obj->unkB6 = 128;
        obj->unkB8 = 0;
        obj->unkBA = 0;
        obj->unk1E = (GetGraphType() == 1 || GetGraphType() == 2) ? 138 : 42;
        obj->unk8 = GetClut(224, 480);
        obj->unkD = 128;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A450[obj->unk3];
        func_800229FC(obj);
        obj->unk20 = 56;
        obj->unk22 = 0;
        obj->unk4++;
        break;
    case 1:
        if (!func_80022E44(obj)) {
            obj->unk4 = 3;
            break;
        }
        if (--obj->unk20 == 0) {
            obj->unk20++;
            if (obj->unkB6) obj->unkB6--;
            obj->unk22 += 2;
            step = obj->unk22 / 10;
            if (step > 0) {
                obj->unk22 %= 10;
                obj->unkB8++;
                obj->unkBA++;
            }
        }
        if (obj->unk3 == 1 && obj->unkC == 1) func_801181C0(obj);
        if (func_80022A50(obj)) obj->unk4++;
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn the two type 3 variants at the same position. */
void func_80118500(s16 mode, s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Obj *obj = func_800183E4();

        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 3;
            obj->unk3 = i;
            obj->unkA = 5;
            obj->unk2C = 0;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            if (mode == 0) {
                obj->unkC = 1;
            } else {
                obj->unkC = 0;
            }
        }
    }
}

extern void *D_8013A538;

/* Initialize the sprite and play its sound, then update or release it. */
void func_801185BC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk1E = 8;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unk3 = 0;
        obj->unkF = -8;
        obj->unk2E = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A538;
        func_800229FC(obj);
        func_8001FFE8(0x30);
        break;
    case 1:
        if (func_80022E44(obj) == 0 || func_80022A50(obj) != 0) {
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

extern s16 D_801379C0[];
extern void *D_8013A53C[];

/* Set the sprite palette and animation, then update or release it. */
void func_801186AC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype;

        obj->unk4 = state + 1;
        obj->unk1E = 9;
        obj->unk8 = GetClut(0xC0, D_801379C0[obj->unkC]);
        obj->unkD = 1;
        obj->unkF = -20;
        subtype = obj->unk3;
        obj->unkA = 0;
        obj->unk2E = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A53C[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern u8 D_8013AB58[];

/* Initialize the sprite, advance its animation and release it when done. */
void func_801187B8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 10;
        obj->unk8 = GetClut(224, 484);
        obj->unkD = 1;
        obj->unkA = 0;
        obj->unk3 = 0;
        obj->unkF = -13;
        obj->unk2E = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013AB58;
        func_800229FC(obj);
        break;
    case 1:
        if (!func_80022E44(obj)) {
            func_80023020(obj);
        }
        if (func_80022A50(obj)) {
            obj->unk4++;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn a type 8 object at the supplied integer coordinates. */
void func_801188D4(s32 unused, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != 0) {
        obj->unk0 = 1;
        obj->unk2 = 8;
        obj->x.w = (u32)x << 16;
        obj->y.w = (u32)y << 16;
        obj->z.w = (u32)z << 16;
    }
}
