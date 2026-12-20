#include "common.h"

/* NONMATCHING notes: GCC masks the wrapped angle again when copying it across the projection calls, 1/436 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_80135E84);

extern void *D_8013D8E8, *D_8013DA78;
extern u8 D_8009C215;
void func_80135E84(Obj *);

/* Set up the two subtypes and choose a sound level from the player height. */
void func_80136554(Obj *obj) {
    s32 volume;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 0:
            if (!D_8009C213 || D_8009C213 >= 3) {
                obj->unk4 = 3;
                break;
            }
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 24;
            obj->unk72 = 32;
            obj->unk8C = 0;
            obj->unk1E = 10;
            obj->unkD = 0;
            obj->unk1C |= 0x80;
            /* Store the model before fetching the animation. */
            *(volatile u32 *)&obj->unk3C = D_1F8002D4[0];
            obj->unk24 = D_8013D8E8;
            obj->unkA = 2;
            func_800229FC(obj);
            obj->unkF = -10;
            obj->unk4 = 1;
            break;
        case 1:
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 24;
            obj->unk72 = 32;
            obj->unk8C = 0;
            obj->unk1E = 10;
            obj->unkD = 0;
            obj->unk1C |= 0x80;
            obj->unk3C = D_1F8002D4[0];
            obj->unk24 = D_8013DA78;
            obj->unkA = 2;
            func_800229FC(obj);
            obj->unk4 = 1;
            if (D_8009C215) {
                obj->unk4 = 3;
            }
            break;
        }
        break;
    case 1:
        if ((u32)(u16)D_800A53D8[1] - 2222 < 512 && !(func_80022570() & 63)) {
            if (D_800A53AE < -400) {
                volume = 127;
            } else if (D_800A53AE < -200) {
                volume = 112;
            } else {
                volume = 96;
            }
            func_800200EC(65, volume);
        }
        if (func_80022E44(obj) && !obj->unk3) {
            func_80022A50(obj);
        }
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk3) {
        case 0:
            func_80135E84(obj);
            break;
        case 1:
            func_80029788(10, 1, 1);
            D_8009C215 = 1;
            obj->unk4 = 3;
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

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

extern void *D_8013DA50;
extern u8 D_8009C217;

/* Start the sprite and record its parent offset for attached subtypes. */
void func_801368D4(Obj *obj) {
    Obj *parent;

    obj->unk6C = 10;
    obj->unk6E = 20;
    obj->unk70 = 10;
    obj->unk72 = 20;
    obj->unkD = 0;
    obj->unkA = 0;
    obj->unkF = -10;
    obj->unk2E = func_80022570() & 1;
    obj->unk1E = 8;
    obj->unk84 = 0;
    obj->unk3C = D_1F8002D4[0];
    obj->unk24 = D_8013DA50;
    func_800229FC(obj);
    switch (obj->unk3) {
    case 0:
        obj->unk0 = 1;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        obj->unk1C |= 0x80;
        /* Keep the counter update before the parent read. */
        *(volatile u8 *)&D_8009C217 = *(volatile u8 *)&D_8009C217 + 1;
        parent = obj->unk90;
        obj->unk0 = 2;
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unkF = -4;
        obj->unk6 = 0;
        obj->unk30 = obj->unk40->w - parent->unk40->w;
        obj->unk34 = obj->y.w - parent->y.w;
        break;
    case 2:
        parent = obj->unk90;
        obj->unk0 = 2;
        obj->unk4 = 2;
        obj->unk5 = 4;
        obj->unk6 = 0;
        obj->unk1C |= 0x80;
        obj->unk30 = obj->unk40->w - parent->unk40->w;
        obj->unk34 = obj->y.w - parent->y.w;
        break;
    }
}

extern u8 D_8009BCC1; /* D_8009BCA0.unk21 accessed directly. */

/* Drift in a wave, pause, reverse and retire off camera. */
void func_80136A4C(Obj *obj) {
    s32 visible;

    switch (obj->unk6) {
    case 0:
        obj->unk20 = 4;
        if (obj->unk2E) {
            obj->unk80 = -256;
        } else {
            obj->unk80 = 256;
        }
        obj->unk7E = 0;
        obj->unk7C = 0;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk80 << 8;
        obj->y.w = obj->y.w + ((D_8007D988[obj->unk84] * obj->unk80) >> 4) - 0x8000;
        obj->unk84 = (obj->unk84 + 2) & 255;
        func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8);
        if (!obj->unk84 && --obj->unk20 == -1) {
            obj->unk20 = 8;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = 0;
            obj->unk80 = -obj->unk80;
            obj->unk2E = 1 - obj->unk2E;
        }
        break;
    }
    if (!obj->unk1) {
        if ((u16)(obj->y.h.i - D_1F80016E + 176) > 352) {
            visible = 0;
        } else {
            visible = (u16)(obj->unk40->h.i - D_1F80016A + 300) <= 600;
        }
        if (!visible) {
            obj->unk0 = 2;
            obj->unk4 = 3;
            /* Reuse the counter address across the read and write. */
            *(volatile u8 *)&D_8009BCC1 = *(volatile u8 *)&D_8009BCC1 - 1;
        }
    }
}

extern void *D_8013DA54;
extern u8 D_8009C41C;

/* Align the player with the object and hold the control flags for 250 ticks. */
void func_80136CA0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkF = -7;
        obj->unk24 = D_8013DA54;
        func_800229FC(obj);
        obj->unk8C = 0;
        obj->unk6++;
        obj->unk1C |= 0x80;
        /* fall through */
    case 1:
        if (D_8009C217 == 1 && !D_8009C41C && !D_8009C1BE) {
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA0.unk6 = 1;
            obj->unk2E = D_800A5398.unk2E & 1;
            func_800EDDDC(&D_800A5398, 13, 0);
            D_800A5398.unk8C = 0;
            D_800A5398.unk40->h.i = obj->unk40->h.i;
            obj->y.h.i = D_800A5398.y.h.i + 8;
            func_8001E220(178, 0, 0);
            obj->unk20 = 250;
            obj->unk6++;
        }
        break;
    case 2:
        if (--obj->unk20 <= 0) {
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA0.unk6 = 0;
            obj->unk6 = 1;
        }
        break;
    }
}

/* Accelerate between the parent bounds until reaching its upper edge. */
void func_80136E34(Obj *obj) {
    Obj *parent = obj->unk90;
    s16 edge;
    Fix32 *x;

    switch (obj->unk6) {
    case 0:
        obj->unk2E = D_800A53C6 & 1;
        edge = parent->unk40->h.i - parent->unk6C;
        if (obj->unk40->h.i < edge) {
            obj->unk40->h.i = edge;
            obj->unk2E = 0;
        }
        edge = parent->unk40->h.i + parent->unk6C;
        if (obj->unk40->h.i > edge) {
            obj->unk40->h.i = edge;
            obj->unk2E = 1;
        }
        obj->unk80 = func_80022570() & 15;
        if (obj->unk2E & 1) {
            obj->unk80 = -obj->unk80;
        }
        obj->unk7C = 0;
        obj->unk7E = 0;
        func_80029944(16, 1);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        edge = obj->unk40->h.i - (parent->unk40->h.i - parent->unk6C);
        if ((u16)edge > parent->unk6E) {
            obj->unk80 = -obj->unk80;
        }
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7C += obj->unk80;
        obj->unk7E -= 16;
        edge = parent->unk40->h.i - parent->unk6C;
        if (obj->unk40->h.i < edge) {
            obj->unk40->h.i = edge;
        } else {
            edge = parent->unk40->h.i + parent->unk6C;
            if (obj->unk40->h.i > edge) {
                obj->unk40->h.i = edge;
            }
        }
        obj->unk84 = (obj->unk84 + 2) & 255;
        edge = parent->y.h.i - parent->unk70;
        if (obj->y.h.i < edge) {
            /* Keep both writes to the control flag ahead of the offset updates. */
            do {
                D_8009C618 = 0;
                *(volatile u8 *)&D_8009BCAA = 0;
                D_8009BCA7 = 0;
                *(volatile u8 *)&D_8009BCAA = 0;
            } while (0);
            do {
                x = obj->unk40;
                obj->y.h.i = edge;
            } while (0);
            obj->unk30 = x->w - parent->unk40->w;
            obj->unk34 = obj->y.w - parent->y.w;
            obj->unk5 = 4;
            obj->unk6 = 0;
        }
        break;
    }
}

/* NONMATCHING notes: amplitude table pointer addition operands reversed, 1/388 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_801370C4);

extern u8 D_8009C272, D_8009C330;
void func_801370C4(Obj *);

/* Dispatch sprite movement and count completed interactions by stage. */
void func_801376D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801368D4(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (!obj->unk5) {
            func_80136A4C(obj);
        }
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            func_80136CA0(obj);
            break;
        case 1:
        case 2:
            if (!obj->unk6) {
                obj->unk24 = D_8013DA54;
                func_800229FC(obj);
                D_8009BCC1--;
                func_80029788(16, 1, 1);
                if (D_8009BCC8 == 1) {
                    D_8009C272++;
                } else {
                    D_8009C330++;
                }
                obj->unk4 = 3;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
            break;
        case 3:
            func_80136E34(obj);
            break;
        case 4:
            func_801370C4(obj);
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
