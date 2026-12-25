#include "common.h"

typedef struct {
    u8 pad00[0xA0];
    u8 *source;
    u8 padA4[4];
    u8 *current;
    s16 index;
    u8 padAE[10];
    u8 *work;
    u8 *target;
    u8 padC0[12];
    s16 amount;
} X00Model;

/* The setup cases share the caller's locals. Separate file views preserve
   both model base reads. Adding the offset in a separate step lets GCC
   reuse the target pointer register. */
#define SETUP_MODEL_PAIR(obj, idx, rate, file, bank) { \
    ((X00Model *)obj)->index = (idx); \
    obj->unk7++; \
    *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)D_1F800334)[(idx) + 1] + (u8 *)D_1F8002F8[15]; \
    obj->unk80 = (rate); \
    obj->unk82 = 0; \
    obj->unkA = 18; \
    header = (file); \
    source = ((X00Model *)obj)->source; \
    target = (u8 *)D_1F8002F8[bank]; \
    offset = ((s32 *)header)[1]; \
    target += offset; \
    ((X00Model *)obj)->target = target; \
    ((X00Model *)obj)->work = D_800E3188; \
    ((X00Model *)obj)->current = D_800E3188; \
    func_80028638(source, ((X00Model *)obj)->work); \
}

/* Blend three model pairs, overshoot the last, then restore the first model. */
s32 func_8011F7E4(Obj *obj) {
    u8 *header;
    u8 *target;
    u8 *source;
    s32 offset;

    switch (obj->unk7) {
    case 0:
        SETUP_MODEL_PAIR(obj, 3, 96, D_1F800318, 8);
        break;
    case 2:
        SETUP_MODEL_PAIR(obj, 2, 256, D_1F800314, 7);
        break;
    case 4:
        SETUP_MODEL_PAIR(obj, 1, 512, D_1F800310, 6);
        break;
    case 5:
        obj->unk82 += obj->unk80;
        if (obj->unk82 > 4096) {
            obj->unk80 = -640;
            obj->unk7++;
        }
        goto blend;
    case 6:
        obj->unk82 += obj->unk80;
        if (obj->unk82 < 2048) {
            obj->unk80 = 640;
            obj->unk7++;
        }
        goto blend;
    case 1:
    case 3:
    case 7:
        obj->unk82 += obj->unk80;
        if (obj->unk82 > 4096) {
            obj->unk82 = 4096;
            obj->unk7++;
        }
    blend:
        ((X00Model *)obj)->amount = obj->unk82;
        func_80028638(((X00Model *)obj)->source, ((X00Model *)obj)->work);
        func_80027A30(((X00Model *)obj)->work, ((X00Model *)obj)->target, ((X00Model *)obj)->amount);
        break;
    case 8:
        obj->unk5 = 0;
        obj->unk7 = 0;
        obj->unkA = 17;
        *(s16 *)((u8 *)obj + 0xAC) = 0;
        *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)D_1F800334)[1] + (u8 *)D_1F8002F8[15];
        return 1;
    }
    return 0;
}

#undef SETUP_MODEL_PAIR

/* Run event 0x33 for variant one and advance its parent after the delay. */
void func_8011FA84(Obj *obj) {
    if (obj->unkC == 1) {
        switch (obj->unk6) {
        case 0:
            if (D_8009BCA8 && D_8009BCA9 == 0x33) {
                D_8009BCA7 = 1;
                D_8009BCAA = 1;
                D_8009BCA6 = 1;
                obj->unk7 = 0;
                obj->unk6++;
            }
            break;
        case 1:
            if (func_8011F7E4(obj)) {
                obj->unk20 = 120;
                obj->unk6++;
            }
            break;
        case 2:
            if (--obj->unk20 == -1) obj->unk6++;
            break;
        case 3:
            D_8009BCA8 = 0;
            obj->unk5++;
            obj->unk90->unk5++;
            break;
        }
    } else if (obj->unkC) {
        obj->unk5 = obj->unk90->unk5;
    }
}

/* Move the player toward the object, then lift and settle them into place. */
void func_8011FBE0(Obj *obj) {
    Obj *player;
    s16 dx;

    if (!obj->unkC) {
        player = &D_800A5398;
        switch (obj->unk6) {
        case 0:
#ifdef VERSION_JP
            {
                s16 *px = &D_1F80016A;

                if (obj->unk40->h.i < *px) {
                    func_800EDDDC(player, 1, 0);
                    player->unk0 = 6;
                    player->unk4 = 5;
                    player->unk5 = 101;
                    player->unk6 = 0;
                    player->unk2E = 1;
                    obj->unk20 = 32;
                    {
                        s32 tx = *px + 32;

                        obj->unk80 = ((obj->unk40->h.i - tx) << 8) / 32;
                    }
                    obj->unk6++;
                } else {
                    obj->unk6 = 2;
                }
            }
#else
            dx = obj->unk40->h.i - (s16)(D_1F80016A + 32);
            if (!dx) {
                obj->unk6 = 2;
                break;
            }
            if (dx < 0) player->unk2E = 1;
            else player->unk2E = 0;
            func_800EDDDC(player, 1, 0);
            player->unk0 = 6;
            player->unk4 = 5;
            player->unk5 = 101;
            player->unk6 = 0;
            obj->unk20 = 32;
            obj->unk80 = (dx << 8) / 32;
            obj->unk6++;
#endif
            break;
        case 1:
            player->unk40->w += obj->unk80 << 8;
#ifndef VERSION_JP
            func_80022A50(player);
#endif
            if (--obj->unk20 == -1) obj->unk6++;
            break;
        case 2:
            obj->unk6++;
            func_800EDDDC(player, 4, 0);
            player->unk0 = 6;
            player->unk4 = 5;
            player->unk5 = 101;
            player->unk6 = 0;
#ifdef VERSION_JP
            player->unkF = -16;
            player->unk2E = 0;
            obj->unk20 = 48;
            obj->unk82 = 640;
            obj->unk80 = ((obj->unk40->h.i - D_1F80016A) << 8) / 64;
#else
            player->unkF = -16;
            player->unk2E = 0;
            obj->unk20 = 48;
            obj->unk82 = 640;
            obj->unk80 = 170;
#endif
            obj->unk7C = 0;
            obj->unk7E = 0;
            obj->unk88 = 0;
            break;
        case 3:
            player->unk8C--;
            player->unk40->w += obj->unk80 << 8;
            player->y.w -= D_8007DB88[(u8)obj->unk88] * obj->unk82 >> 4;
            obj->unk88 += 2;
            if (--obj->unk20 == -1) obj->unk6++;
            break;
        case 4:
            obj->unk6++;
            func_800EDDDC(player, 13, 0);
            player->unk40->h.i = obj->unk40->h.i;
            player->y.h.i = obj->y.h.i - 8;
            player->unk44->h.i = obj->unk44->h.i;
            player->unk8C = 0;
            obj->unk20 = 32;
            break;
        case 5:
            if (--obj->unk20 == -1) {
                obj->unk5++;
                obj->unk6 = 0;
                obj->unk7 = 0;
                D_8009BCA7 = 0;
                D_8009BCAA = 0;
                D_8009BCA6 = 0;
            }
            break;
        }
    } else {
        obj->unk5 = obj->unk90->unk5;
        obj->unk6 = obj->unk90->unk6;
        obj->unk7 = obj->unk90->unk7;
    }
}

/* Move along the ground and transfer the position and angle to the player. */
void func_8011FF1C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unkB6 = 384;
        obj->unkB4 = 0;
        obj->unk80 = 0;
        break;
    case 1:
        obj->unk7C = (s16)obj->unkB6 >> 1;
        obj->unk40->w += (s16)obj->unkB6 << 8;
        obj->y.h.i += 2;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16);
        obj->unk84 = (-D_1F80027E << 6) & 0xFFF;
        D_800A53D8[1] = obj->unk40->h.i;
        D_800A53AE = obj->y.h.i - 8;
        /* A scalar pointer load keeps this read after the player Y store. */
        D_800A53DC[1] = (*(Fix32 **)((u8 *)obj + 0x44))->h.i;
#ifndef VERSION_JP
        D_800A5424 = obj->unk84 >> 4;
#endif
        break;
    case 2:
        break;
    }
    obj->unk80 -= obj->unk7C;
}

/* Initialize or update a linked model and its child transforms. */
void func_80120054(Obj *obj) {
    Obj *child;
    GteSVec angles;
    GteMatrix *matrix;
    /* Each subtype keeps its own parent local so the task stays in s1.
       Keep the scratch matrix in the second argument register so GCC
       reloads it for each call instead of saving it across calls. */
    register GteMatrix *rotation asm("a1");
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        /* Scalar stores keep the resets ahead of the area check. */
        *(s32 *)((u8 *)obj + 0x84) = 0;
        *(s32 *)((u8 *)obj + 0x88) = 0;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
#ifdef VERSION_JP
        if (obj->unkC == 0) {
            *(s32 *)((u8 *)obj + 0xA0) = 0;
        } else if (obj->unkC == 1) {
            obj->unkA4 = 0;
        }
#endif
        if (!D_8009BCCA) break;
        obj->unk0 = 2;
        ((GteMatrix *)obj->pad48)->t[0] = obj->x.h.i;
        ((GteMatrix *)obj->pad48)->t[1] = obj->y.h.i;
        ((GteMatrix *)obj->pad48)->t[2] = obj->z.h.i;
        switch (obj->unkC) {
        case 0:
            for (child = obj->unk94; child; child = child->unk94) {
                child->unk90 = obj;
                child->unk30 = child->x.w - obj->x.w;
                child->unk34 = child->y.w - obj->y.w;
                child->unk38 = child->z.w - obj->z.w;
            }
            obj->unkA = 21;
            *(s32 *)((u8 *)obj + 0xA0) = 0;
            matrix = (GteMatrix *)obj->pad48;
            func_80024AEC(matrix);
            angles.x = obj->unk84;
            angles.y = obj->unk88;
            angles.z = obj->unk8C;
            RotMatrix(&angles, matrix);
            break;
        case 1: {
            Obj *parent = obj->unk90;

            obj->unkA = 21;
            obj->unkA4 = 0;
            rotation = &D_1F800000;
            func_80024AEC(rotation);
            angles.x = obj->unk30 >> 16;
            angles.y = obj->unk34 >> 16;
            angles.z = obj->unk38 >> 16;
            matrix = (GteMatrix *)obj->pad48;
            rotation = &D_1F800000;
            MulMatrix0(parent->pad48, rotation, matrix);
            ApplyRotMatrix(&angles, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            break;
        }
        case 2:
        case 3: {
            Obj *parent = obj->unk90;

            obj->unkA = 21;
            rotation = &D_1F800000;
            func_80024AEC(rotation);
            rotation = &D_1F800000;
            RotMatrixX(parent->unk80, rotation);
            rotation = &D_1F800000;
            RotMatrixY(parent->unkB4, rotation);
            angles.x = obj->unk30 >> 16;
            angles.y = obj->unk34 >> 16;
            angles.z = obj->unk38 >> 16;
            matrix = (GteMatrix *)obj->pad48;
            rotation = &D_1F800000;
            MulMatrix0(parent->pad48, rotation, matrix);
            ApplyRotMatrix(&angles, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            break;
        }
        case 4:
        case 5: {
            Obj *parent = obj->unk90;

            obj->unkA = 21;
            rotation = &D_1F800000;
            func_80024AEC(rotation);
            rotation = &D_1F800000;
            RotMatrixX(parent->unk80, rotation);
            angles.x = obj->unk30 >> 16;
            angles.y = obj->unk34 >> 16;
            angles.z = obj->unk38 >> 16;
            matrix = (GteMatrix *)obj->pad48;
            rotation = &D_1F800000;
            MulMatrix0(parent->pad48, rotation, matrix);
            ApplyRotMatrix(&angles, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            break;
        }
        }
        break;
    case 1:
        func_80022E44(obj);
        if (!D_8009BCCA) break;
        switch (obj->unk5) {
        case 0:
            func_8011FA84(obj);
            break;
        case 1:
            func_8011FBE0(obj);
            break;
        case 2:
            obj->unkA = 21;
            switch (obj->unkC) {
            case 0:
                func_8011FF1C(obj);
                matrix = (GteMatrix *)obj->pad48;
                func_80024AEC(matrix);
                angles.x = obj->unk84;
                angles.y = obj->unk88;
                angles.z = obj->unk8C;
                RotMatrix(&angles, matrix);
                break;
            case 1: {
                Obj *parent = obj->unk90;

                rotation = &D_1F800000;
                func_80024AEC(rotation);
                angles.x = obj->unk30 >> 16;
                angles.y = obj->unk34 >> 16;
                angles.z = obj->unk38 >> 16;
                matrix = (GteMatrix *)obj->pad48;
                rotation = &D_1F800000;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
                break;
            }
            case 2:
            case 3: {
                Obj *parent = obj->unk90;

                rotation = &D_1F800000;
                func_80024AEC(rotation);
                rotation = &D_1F800000;
                RotMatrixX(parent->unk80, rotation);
                rotation = &D_1F800000;
                RotMatrixY(parent->unkB4, rotation);
                angles.x = obj->unk30 >> 16;
                angles.y = obj->unk34 >> 16;
                angles.z = obj->unk38 >> 16;
                matrix = (GteMatrix *)obj->pad48;
                rotation = &D_1F800000;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
                break;
            }
            case 4:
            case 5: {
                Obj *parent = obj->unk90;

                rotation = &D_1F800000;
                func_80024AEC(rotation);
                rotation = &D_1F800000;
                RotMatrixX(parent->unk80, rotation);
                angles.x = obj->unk30 >> 16;
                angles.y = obj->unk34 >> 16;
                angles.z = obj->unk38 >> 16;
                matrix = (GteMatrix *)obj->pad48;
                rotation = &D_1F800000;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
                break;
            }
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

typedef struct {
    u8 pad[0xB4];
    Obj *parts[6];
} X00PartController;

Obj *func_80120DAC(u8 variant, s32 x, s32 y, s32 z);
void func_80120E30(X00PartController *controller);

/* Spawn five parts, trigger them together and wait before restarting. */
void func_80120474(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unk69 == 1) {
            X00PartController *controller = (X00PartController *)obj;

            controller->parts[0] = func_80120DAC(5, 2680, -1240, 370);
            controller->parts[1] = func_80120DAC(0, 2696, -1240, 370);
            controller->parts[2] = func_80120DAC(0, 2712, -1240, 370);
            controller->parts[3] = func_80120DAC(0, 2728, -1240, 370);
            controller->parts[4] = func_80120DAC(0, 2744, -1240, 370);
            controller->parts[5] = controller->parts[4];
            obj->unk22 = 120;
            obj->unk6++;
        }
        break;
    case 1:
        if (--obj->unk22 == -1) {
            func_80120E30((X00PartController *)obj);
            obj->unk22 = 30;
            obj->unk6++;
        }
        break;
    case 2:
        if (--obj->unk22 == -1) obj->unk6 = 0;
        break;
    }
}

extern u8 D_801380B8[][8][12];

/* Initialize or cycle the four vertex colors of each model primitive. */
void func_801205CC(Obj *obj) {
    s16 group;
    s16 index;
    u8 *data = ((X00Model *)obj)->source;
    s16 count;

    data += 0x1C;
    count = *(s16 *)data;

    data += 4;
#ifdef VERSION_JP
    switch (obj->unk6) {
    case 0: {
        u8 *prim;
        u8 *p2;

        obj->unk6++;
        obj->unkA4 = 0;
        obj->unk20 = 0;
        prim = data;
        p2 = data;
        do {
            group = (32 - count) >> 3;
            index = (32 - count) & 7;
            p2[80] = 0;
            p2[81] = 0;
            p2[82] = 0;
            prim[0] = D_801380B8[group][index][0];
            prim[1] = D_801380B8[group][index][1];
            prim[2] = D_801380B8[group][index][2];
            prim[4] = D_801380B8[group][index][3];
            prim[5] = D_801380B8[group][index][4];
            prim[6] = D_801380B8[group][index][5];
            prim[8] = D_801380B8[group][index][6];
            prim[9] = D_801380B8[group][index][7];
            prim[10] = D_801380B8[group][index][8];
            prim[12] = D_801380B8[group][index][9];
            prim[13] = D_801380B8[group][index][10];
            prim[14] = D_801380B8[group][index][11];
            *(s16 *)(p2 + 0x16) = index;
            p2 += 0x54;
            prim += 0x54;
        } while (--count);
        break;
    }
    case 1: {
        u8 *prim = data;
        u8 *p2 = data;

        do {
            group = (32 - count) >> 3;
            *(s16 *)(p2 + 0x16) = (*(s16 *)(p2 + 0x16) + 1) & 7;
            prim[0] = D_801380B8[group][*(s16 *)(p2 + 0x16)][0];
            prim[1] = D_801380B8[group][*(s16 *)(p2 + 0x16)][1];
            prim[2] = D_801380B8[group][*(s16 *)(p2 + 0x16)][2];
            prim[4] = D_801380B8[group][*(s16 *)(p2 + 0x16)][3];
            prim[5] = D_801380B8[group][*(s16 *)(p2 + 0x16)][4];
            prim[6] = D_801380B8[group][*(s16 *)(p2 + 0x16)][5];
            prim[8] = D_801380B8[group][*(s16 *)(p2 + 0x16)][6];
            prim[9] = D_801380B8[group][*(s16 *)(p2 + 0x16)][7];
            prim[10] = D_801380B8[group][*(s16 *)(p2 + 0x16)][8];
            prim[12] = D_801380B8[group][*(s16 *)(p2 + 0x16)][9];
            prim[13] = D_801380B8[group][*(s16 *)(p2 + 0x16)][10];
            prim[14] = D_801380B8[group][*(s16 *)(p2 + 0x16)][11];
            p2 += 0x54;
            prim += 0x54;
        } while (--count);
        break;
    }
    }
#else
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unkA4 = 0;
        obj->unk20 = 0;
        do {
            group = (32 - count) >> 3;
            index = (32 - count) & 7;
            data[80] = 0;
            data[81] = 0;
            data[82] = 0;
            data[0] = D_801380B8[group][index][0];
            data[1] = D_801380B8[group][index][1];
            data[2] = D_801380B8[group][index][2];
            data[4] = D_801380B8[group][index][3];
            data[5] = D_801380B8[group][index][4];
            data[6] = D_801380B8[group][index][5];
            data[8] = D_801380B8[group][index][6];
            data[9] = D_801380B8[group][index][7];
            data[10] = D_801380B8[group][index][8];
            data[12] = D_801380B8[group][index][9];
            data[13] = D_801380B8[group][index][10];
            data[14] = D_801380B8[group][index][11];
            *(s16 *)(data + 0x36) = index;
            data += 0x54;
        } while (--count);
        break;
    case 1:
        do {
            group = (32 - count) >> 3;
            *(s16 *)(data + 0x36) = (*(s16 *)(data + 0x36) + 1) & 7;
            data[0] = D_801380B8[group][*(s16 *)(data + 0x36)][0];
            data[1] = D_801380B8[group][*(s16 *)(data + 0x36)][1];
            data[2] = D_801380B8[group][*(s16 *)(data + 0x36)][2];
            data[4] = D_801380B8[group][*(s16 *)(data + 0x36)][3];
            data[5] = D_801380B8[group][*(s16 *)(data + 0x36)][4];
            data[6] = D_801380B8[group][*(s16 *)(data + 0x36)][5];
            data[8] = D_801380B8[group][*(s16 *)(data + 0x36)][6];
            data[9] = D_801380B8[group][*(s16 *)(data + 0x36)][7];
            data[10] = D_801380B8[group][*(s16 *)(data + 0x36)][8];
            data[12] = D_801380B8[group][*(s16 *)(data + 0x36)][9];
            data[13] = D_801380B8[group][*(s16 *)(data + 0x36)][10];
            data[14] = D_801380B8[group][*(s16 *)(data + 0x36)][11];
            data += 0x54;
        } while (--count);
        break;
    }
#endif
}

extern s8 D_80138238[], D_80138239[];

/* Advance the rotation and spawn an offset sprite every eight updates. */
void func_8012095C(Obj *obj) {
    Obj *child;
    s32 index;

    if (!(++obj->unk20 & 7)) func_801205CC(obj);
    obj->unk88 = (obj->unk88 + 24) & 0xFFF;
    if (!(++obj->unk22 & 7)) {
        child = func_800183E4();
        if (child) {
            child->unk0 = 1;
            child->unk2 = 0x31;
            child->unk3 = 1;
            child->unkC = (D_1F800198 + *(u8 *)&D_1F8001F8) & 3;
            index = ((u32)obj->unk88 >> 8) & 0x1FE;
            child->unk40->w = obj->unk40->w + (D_80138238[index] << 16);
            child->y.w = obj->y.w + (D_80138239[index] << 16);
            child->unk44->w = obj->unk44->w - (16 << 16);
        }
    }
}

extern u8 D_801380B0[];

/* Delay the pair of offset effects, then blink before release. */
void func_80120A6C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unkB4 = 60;
        obj->unk5++;
        break;
    case 1:
        if (--obj->unkB4 == 0xFFFF) obj->unk5++;
        break;
    case 2:
        obj->unkB4 = 120;
        obj->unk5++;
        break;
    case 3:
        if (!obj->unkC) {
            if (obj->unkB4 == 120) {
                func_80042104(D_801380B0, (s16 *)&obj->x, 32, -1024, (u8 *)obj);
            } else if (obj->unkB4 == 90) {
                func_80042104(D_801380B0, (s16 *)&obj->x, -32, -1024, (u8 *)obj);
            }
        }
        if (--obj->unkB4 == 0xFFFF) {
            obj->unkB4 = 90;
            obj->unk5++;
        }
        break;
    case 4:
        if (!((obj->unkB4 >> 1) & 1)) obj->unk1 = 0;
        if (--obj->unkB4 == 0xFFFF) obj->unk4 = 3;
        break;
    }
}

/* Control the part sequence and keep the rotating child in the parent's state. */
void func_80120BC0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkA = 19;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk20 = 0;
        obj->unk22 = 0;
        obj->unk74 = 0xA00;
        obj->unk76 = 0xA00;
        obj->unk78 = 0xA00;
        obj->unk69 = 0;
        if (obj->unkC == 0) {
            obj->unk6C = 12;
            obj->unk6E = 24;
            obj->unk70 = 12;
            obj->unk72 = 24;
        } else {
            obj->unk0 = 2;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 0) {
            func_80120474(obj);
            switch (obj->unk5) {
            case 0:
                if (obj->unk69 == 1) obj->unk5++;
                break;
            case 1:
                if ((u32)D_8009BCD4 < 50000) {
                    func_8001E220(16, 0, 0);
                    obj->unk5--;
                } else {
                    func_8001E31C(16, 0);
                    obj->unk4 = 2;
                    obj->unk5 = 0;
                    if (!obj->unkC) func_80120E30((X00PartController *)obj);
                }
                break;
            }
            obj->unk69 = 0;
        } else {
            func_8012095C(obj);
            obj->unk4 = obj->unk90->unk4;
        }
        break;
    case 2:
        func_80022E44(obj);
        if (obj->unkC) func_8012095C(obj);
        func_80120A6C(obj);
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Spawn a type 0x44 object at the supplied integer coordinates. */
Obj *func_80120DAC(u8 variant, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        obj->unk0 = 1;
        obj->unkC = variant;
        obj->unk2 = 0x44;
        obj->x.w = (u32)x << 16;
        obj->y.w = (u32)y << 16;
        obj->z.w = (u32)z << 16;
    }
    return obj;
}

/* Enter state 2 on the six objects referenced by the controller. */
void func_80120E30(X00PartController *controller) {
    controller->parts[0]->unk4 = 2;
    controller->parts[1]->unk4 = 2;
    controller->parts[2]->unk4 = 2;
    controller->parts[3]->unk4 = 2;
    controller->parts[4]->unk4 = 2;
    controller->parts[5]->unk4 = 2;
}

/* Spawn six parts along Z and trigger them when the contact changes. */
void func_80120E78(Obj *obj) {
    Obj *part;
    /* Keep the common byte value live across all six allocations. */
    u8 active;
    X00PartController *controller = (X00PartController *)obj;

    switch (obj->unk6) {
    case 0:
        if (obj->unk69 == 1 && D_800A543A == 1) {
            part = func_800183E4();
            active = 1;
            if (part != NULL) {
                part->unk0 = active;
                part->unkC = active;
                part->unk2 = 0x44;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 158 << 16;
            }
            controller->parts[0] = part;
            part = func_800183E4();
            if (part != NULL) {
                part->unk0 = active;
                part->unkC = 0;
                part->unk2 = 0x44;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 174 << 16;
            }
            controller->parts[1] = part;
            part = func_800183E4();
            if (part != NULL) {
                part->unk0 = active;
                part->unkC = 0;
                part->unk2 = 0x44;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 190 << 16;
            }
            controller->parts[2] = part;
            part = func_800183E4();
            if (part != NULL) {
                part->unk0 = active;
                part->unkC = 0;
                part->unk2 = 0x44;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 206 << 16;
            }
            controller->parts[3] = part;
            part = func_800183E4();
            if (part != NULL) {
                part->unk0 = active;
                part->unkC = 0;
                part->unk2 = 0x44;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 222 << 16;
            }
            controller->parts[4] = part;
            part = func_800183E4();
            if (part != NULL) {
                part->unk0 = active;
                part->unkC = 0;
                part->unk2 = 0x44;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 238 << 16;
            }
            controller->parts[5] = part;
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk69 == 1) {
            if (D_800A543A == 1) break;
            controller->parts[0]->unk4 = 2;
            controller->parts[1]->unk4 = 2;
            controller->parts[2]->unk4 = 2;
            controller->parts[3]->unk4 = 2;
            controller->parts[4]->unk4 = 2;
            controller->parts[5]->unk4 = 2;
            obj->unk22 = 30;
            obj->unk6++;
        }
        controller->parts[0]->unk4 = 2;
        controller->parts[1]->unk4 = 2;
        controller->parts[2]->unk4 = 2;
        controller->parts[3]->unk4 = 2;
        controller->parts[4]->unk4 = 2;
        controller->parts[5]->unk4 = 2;
        obj->unk22 = 30;
        obj->unk6++;
        break;
    case 2:
        if (--obj->unk22 == -1) obj->unk6++;
        /* fall through */
    case 3:
        if (obj->unk69 != 1 || D_800A543A != 1) obj->unk6 = 0;
        break;
    }
}
