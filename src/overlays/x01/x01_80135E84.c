#include "common.h"

extern PlayerFrameOffset D_80011F64[];
extern void *D_8013D8E0[];

/* Follow the player frame, then hop away and reset when off camera. */
void func_80135E84(Obj *obj) {
    PlayerFrameOffset *offset;
    /* Mask once in v0 and copy the halfword to s0 for both projections. */
    register s16 angle asm("s0");
    register s32 wrapped asm("v0");
    s16 value;
    u8 flags;
    s16 *playerY;
    u8 visible;
    /* Keep the signed frame delta in v1 while loading the angle base. */
    register s32 delta asm("v1");
    s32 base;
    s16 dx, dy;
    s32 state;

    switch (obj->unk5) {
    case 0:
        obj->unk5 = 1;
        break;
    case 1:
        func_80022A50(obj);
        break;
    case 2:
        D_8009C213 = 2;
        obj->unk5 = 5;
        obj->unk6 = 0;
        break;
    case 3:
        visible = D_800A5399;
        D_8009C213 = 3;
        obj->unk0 = 2;
        /* A separate block keeps the facing read between the two flag writes. */
        do {
            flags = obj->unk1C;
            obj->unk1 = visible;
            delta = D_800A53C6;
            obj->unk1C = flags | 0x80;
            obj->unkF = -7;
            obj->unk2E = delta & 1;
        } while (0);
        offset = D_80011F64 + D_80012014[*(u16 *)D_800A53BC];
        obj->unk24 = D_8013D8E0[offset->frame];
        if (offset->frame == 6) {
            obj->unk2E ^= 1;
        }
        /* Load the angle byte before extending its sign for the projection. */
        if (obj->unk2E & 1) {
            delta = *(volatile u8 *)&offset->angle;
            base = D_800A5424;
            delta = (s8)delta;
            base += 128;
            value = base - delta;
        } else {
            base = *(volatile u8 *)&offset->angle;
            value = (s8)base + D_800A5424;
        }
        angle = wrapped = value & 255;
        dx = func_8002296C(angle, offset->distance);
        dy = func_8002293C(angle, offset->distance);
        /* Scalar accesses preserve the coordinate load order. */
        *(s16 *)((u8 *)obj->unk40 + 2) = D_800A53D8[1] + dx;
        playerY = &D_800A53AE;
        *(s16 *)((u8 *)obj + 0x16) = *playerY + dy;
        *(s16 *)((u8 *)obj->unk44 + 2) = D_800A53DC[1];
        *(s32 *)((u8 *)obj + 0x8C) = D_800A5424;
        obj->unkF = D_800A53A7 + offset->layer;
#ifndef VERSION_JP
        if (D_800A5398.unk64) {
            base = 1;
            state = 2;
            D_8009BCAA = base;
            D_8009BCA7 = base;
            D_8009BCA6 = base;
            obj->unk2E = 0;
            D_8009C213 = state;
            obj->unk20 = 60;
            goto released;
        }
#endif
        if (D_800A53D8[1] < 881) {
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            /* Keep facing and timer writes separate from the release stores. */
            *(volatile u16 *)&obj->unk2E = 0;
            D_8009C213 = 2;
            *(volatile u16 *)&obj->unk20 = 60;
            obj->unk4 = 2;
            obj->unk5 = 5;
            obj->unk6 = 0;
        }
        if ((u32)((u16)D_800A53D8[1] - 2927) < 80 && *playerY >= -280) {
            obj->unk2E = 1;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            D_8009C213 = 2;
            *(volatile u16 *)&obj->unk20 = 60;
            obj->unk4 = 2;
            obj->unk5 = 5;
            obj->unk6 = 0;
        }
        if (D_800A53DC[1] > 0) {
#ifdef VERSION_JP
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            D_8009C213 = 2;
            *(volatile u16 *)&obj->unk2E = 1;
            obj->unk4 = 2;
            obj->unk5 = 5;
            obj->unk6 = 0;
#else
            base = 1;
            state = 2;
            D_8009BCAA = base;
            D_8009BCA7 = base;
            D_8009BCA6 = base;
            D_8009C213 = state;
            *(volatile u16 *)&obj->unk2E = 1;
released:
            obj->unk4 = state;
            obj->unk5 = 5;
            obj->unk6 = 0;
#endif
        }
        break;
    case 5:
        switch (obj->unk6) {
        case 0:
            obj->unk0 = 2;
            D_8009C213 = 2;
            obj->unk24 = D_8013D8E0[0];
            func_800229FC(obj);
            obj->unk28 = D_8007725C;
            obj->unk7E = -0x400;
            func_80031124(17, 2);
            obj->unk6++;
            /* fall through */
        case 1:
            func_80022684(obj);
            func_80022A50(obj);
            obj->y.w += obj->unk7E << 8;
            obj->unk7E += 32;
            if (obj->unk7E > 0) {
                obj->unk6++;
            }
            break;
        case 2:
            func_80022684(obj);
            func_80022A50(obj);
            obj->y.w += obj->unk7E << 8;
            obj->unk7E += 32;
            if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 32)) {
                obj->unk24 = D_8013D8E0[0];
                func_800229FC(obj);
                obj->unk6++;
            }
            break;
        case 3:
            func_80022684(obj);
            func_80022A50(obj);
            obj->y.w += obj->unk7E << 8;
            obj->unk7E += 32;
            if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                obj->unk6++;
            }
            break;
        case 4:
            if (func_80022A50(obj)) {
                obj->unk6++;
            }
            break;
        case 5:
            obj->unk24 = D_8013D8E0[0];
            func_800229FC(obj);
            obj->unk28 = D_8007725C;
            obj->unk7E = -0x300;
            obj->unk2E = D_800A53D8[1] >= obj->unk40->h.i;
            func_80023020(obj);
            obj->unk6++;
            break;
        case 6:
            func_80022684(obj);
            func_80022A50(obj);
            obj->y.w += obj->unk7E << 8;
            obj->unk7E += 32;
            if (obj->unk7E > 0) {
                obj->unk6++;
            }
            break;
        case 7:
            func_80022684(obj);
            func_80022A50(obj);
            obj->y.w += obj->unk7E << 8;
            obj->unk7E += 32;
            if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                obj->unk24 = D_8013D8E0[0];
                func_800229FC(obj);
                obj->unk6 = 5;
            }
            break;
        }
        if (!obj->unk1) {
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk40->h.i = 2472;
            obj->y.h.i = -512;
            obj->unk44->h.i = 0;
            obj->unk0 = 1;
            obj->unk2E = 0;
            D_8009BCAA = 0;
            D_8009BCA7 = 0;
            D_8009BCA6 = 0;
        }
        break;
    }
}

extern void *D_8013D8E8, *D_8013DA78;
extern u8 D_8009C215;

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
#ifndef VERSION_JP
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
#endif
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
        /* A scalar view keeps the first frame load before the scratchpad read. */
        obj->unk24 = *(void **)&D_8013D8E0;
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

#ifndef VERSION_JP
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
#endif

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
#ifndef VERSION_JP
        edge = parent->unk40->h.i - parent->unk6C;
        if (obj->unk40->h.i < edge) {
            obj->unk40->h.i = edge;
        } else {
            edge = parent->unk40->h.i + parent->unk6C;
            if (obj->unk40->h.i > edge) {
                obj->unk40->h.i = edge;
            }
        }
#endif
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

extern s16 D_8013BD14[][2];

/* Alternate between waving, waiting and sliding within the parent bounds. */
void func_801370C4(Obj *obj) {
    u8 unused[8]; /* Preserve the original frame size. */
    s16 (*waves)[2];
    Obj *parent = obj->unk90;
    s32 x = parent->unk40->w;
    s32 y = parent->y.w;

    switch (obj->unk6) {
    case 0:
        switch (func_80022570() & 3) {
        case 0:
            obj->unk6 = 1;
            break;
        case 1:
            obj->unk6 = 1;
            break;
        case 2:
            obj->unk6 = 5;
            break;
        case 3:
            obj->unk6 = 7;
            break;
        }
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        break;
    case 1:
        obj->unk2E = func_80022570() & 1;
        obj->unk74 = func_80022570() & 3;
        obj->unk7C = D_8013BD14[obj->unk74][0];
        waves = D_8013BD14;
        if (obj->unk2E & 1) {
            obj->unk7C = -obj->unk7C;
        }
        /* Subtracting a negative product indexes waves[unk74][1] while
         * keeping the table base first in GCC's address calculation. */
        obj->unk7E = (*(waves - (obj->unk74 * -1)))[1];
        obj->unk20 = 200;
        obj->unk84 = 0;
        obj->unk8C = 0;
        obj->unk6++;
        /* fall through */
    case 2:
        func_80022A50(obj);
        if ((u16)(obj->unk40->h.i - (parent->unk40->h.i - parent->unk6C)) > parent->unk6E) {
            obj->unk2E ^= 1;
            obj->unk7C = -obj->unk7C;
        }
        obj->unk30 += obj->unk7C * 256;
        obj->unk40->w = obj->unk30 + x;
        obj->unk84 = (obj->unk84 + 2) & 255;
        obj->y.w = obj->unk34 + y + (func_8002293C(obj->unk84, obj->unk7E) * 256);
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (--obj->unk20 <= 0) {
            obj->unk6 = 0;
        }
        break;
    case 3:
        obj->unk2E = func_80022570() & 1;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk20 = 60;
        obj->unk6++;
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        break;
    case 4:
        func_80022A50(obj);
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        if (--obj->unk20 <= 0) {
            obj->unk6 = 0;
        }
        break;
    case 5:
        obj->unk2E = func_80022570() & 1;
        obj->unk7C = 0;
        obj->unk7E = 0x300;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk20 = 40;
        obj->unk6++;
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
            obj->unk6 = 0;
        }
        break;
    case 6:
        func_80022A50(obj);
        obj->unk34 += obj->unk7E * 256;
        obj->unk7E -= 32;
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        if (obj->unk7E < 0) {
            obj->unk7E = 0;
        }
        if (obj->y.h.i > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (--obj->unk20 <= 0) {
            obj->unk6 = 0;
        }
        break;
    case 7:
        obj->unk2E = func_80022570() & 1;
        obj->unk7C = 0;
        obj->unk7E = -0x300;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk20 = 40;
        obj->unk6++;
        if (obj->y.h.i > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
            obj->unk6 = 0;
        }
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        break;
    case 8:
        func_80022A50(obj);
        obj->unk34 += obj->unk7E * 256;
        obj->unk7E += 32;
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        if (obj->unk7E > 0) {
            obj->unk7E = 0;
        }
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (--obj->unk20 <= 0) {
            obj->unk6 = 0;
        }
        break;
    }
}

extern u8 D_8009C272, D_8009C330;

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
#ifdef VERSION_JP
            if (!obj->unk6) {
                obj->unkF = -7;
                obj->unk24 = D_8013DA54;
                func_800229FC(obj);
                obj->unk8C = 0;
                obj->unk6++;
                obj->unk1C |= 0x80;
            }
#else
            func_80136CA0(obj);
#endif
            break;
        case 1:
        case 2:
            if (!obj->unk6) {
                obj->unk24 = D_8013DA54;
                func_800229FC(obj);
#ifdef VERSION_JP
                if (D_8009C217 == 1 && !D_8009C41C) {
                    func_8001E220(178, 0, 0);
                }
#endif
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
