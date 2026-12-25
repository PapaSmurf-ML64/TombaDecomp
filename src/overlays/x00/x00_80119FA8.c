#include "common.h"

extern u8 D_8009C116;

/* Count down the event and restore the player's movement state. */
void func_80119FA8(Obj *obj) {
    switch (obj->unk5) {
    case 0:
    case 2:
    case 3:
    case 4:
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            obj->unk20 = 240;
            obj->unk6++;
            /* fall through */
        case 1:
            obj->unk34++;
            if (--obj->unk20 == 0) {
                u8 *state;

                obj->unk5 = 2;
                obj->unk6 = 0;
                state = &D_800A539C;
                if (*state != 1) {
                    D_800A53C6 = 0;
                    *state = 1;
                    D_800A539D = 0;
                    D_800A539E = 0;
                    D_8009BCA7 = 0;
                }
            }
            break;
        }
        break;
    case 5:
        if (D_8009C116 == 255 && D_800A53AE >= -199 && D_800A5398.unk69 && D_800A539C != 1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 6:
        obj->unk34 = 84;
        break;
    }
}

extern void *D_8013A5EC[];

/* Position the sprite relative to the camera and cycle the palettes for types 1 and 3. */
void func_8011A0E8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkD = 0x80;
        obj->unk2E = 1;
        obj->unk1E = 11;
        obj->unkA = 7;
        obj->z.h.i = 200;
        obj->unkF = 0;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 0:
            obj->unk24 = D_8013A5EC[0];
            break;
        case 1:
            obj->unkD = 1;
            obj->unk24 = D_8013A5EC[1];
            obj->unk20 = 10;
            obj->unk22 = 0;
            break;
        case 2:
            obj->unk24 = D_8013A5EC[2 + obj->unkC];
            break;
        case 3:
            obj->unkD = 0x81;
            obj->unk24 = D_8013A5EC[5];
            obj->unk20 = 10;
            obj->unk22 = 0;
            break;
        case 4:
            obj->unk24 = D_8013A5EC[6];
            obj->unk1E = 9;
            obj->unkD = 0;
            obj->unk20 = 10;
            obj->unk22 = 0;
            obj->unk2E = 1;
            obj->unk6 = 0;
            break;
        case 5:
            obj->unk24 = D_8013A5EC[7];
            obj->z.h.i = 0;
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk2E = 1;
            obj->unk1E = 7;
            obj->unkF = 10;
            break;
        case 6:
            obj->z.h.i = 0;
            obj->unk24 = D_8013A5EC[8];
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk2E = 1;
            obj->unk1E = 7;
            obj->unkF = 10;
            break;
        case 7:
            obj->unk24 = D_8013A5EC[9];
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk2E = 1;
            obj->unk1E = 7;
            break;
        }
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        obj->unk1 = 1;
        /* Finish the X update before loading the Y offset. */
        do {
            obj->x.h.i = obj->unk30 - D_1F800176;
        } while (0);
        obj->y.h.i = obj->unk34 - D_1F800186;
        func_80018C40(obj);
        switch (obj->unk3) {
        case 1:
            if (--obj->unk20 == 0) {
                obj->unk20 = 10;
                obj->unk22 ^= 1;
                obj->unk8 = GetClut(208, 493 + obj->unk22);
            }
            break;
        case 3:
            if (--obj->unk20 == 0) {
                obj->unk20 = 10;
                obj->unk22 ^= 1;
                obj->unk8 = GetClut(224, 493 + obj->unk22);
            }
            break;
        case 4:
            func_80119FA8(obj);
            break;
        }
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013A464;

/* Animate the enlarged sprite until its timer expires or it leaves view. */
void func_8011A424(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkA = 1;
        obj->unk64 = 0x1400;
        obj->unk2E = 1;
        obj->unkD = 0;
        obj->unk1E = 12;
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 0;
        obj->unk24 = D_8013A464;
        func_800229FC(obj);
        obj->unk20 = 60;
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_80022A50(obj);
            if (--obj->unk20 == -1) obj->unk4 = 3;
        } else {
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

extern void *D_8013A478;

/* Initialize the sprite in two steps, then update or release it. */
void func_8011A530(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 substate = obj->unk5;

        switch (substate) {
        case 0: {
            u32 model = D_1F8002E8;
            void *animation = D_8013A478;
            u8 next = ((volatile Obj *)obj)->unk5;

            obj->unk1E = 1;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unk68 = 0;
            obj->unkF = 5;
            obj->unk2E = 0;
            obj->unk3C = model;
            obj->unk24 = animation;
            obj->unk5 = next + 1;
            break;
        }
        case 1:
            obj->unk4 = state + 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            break;
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern s16 D_801379D4[], D_801379DC[], D_801379E4[];
extern void **D_801379C4[];

/* Decode the subtype palette, scale and angle, then update its display. */
void func_8011A638(Obj *obj) {
    u8 scale, angle;
    s32 offset;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 7;
        obj->unkD = 0;
        if (D_801379DC[obj->unk3]) {
            obj->unkD = 1;
            obj->unk8 = GetClut(D_801379D4[obj->unk3], D_801379DC[obj->unk3] + obj->unkC);
        }
        obj->unk3C = D_1F8002D4[4];
        obj->unk24 = *D_801379C4[obj->unk3];
        /* Volatile stores keep the scale adjustment in each branch. */
        scale = *(u8 *)&obj->unk6C >> 4;
        if (scale < 12) {
            obj->unk64 = 4096 + (scale << 10);
            *(volatile s16 *)&obj->unk74 = (u8)scale;
        } else {
            obj->unk64 = 4096 - ((scale - 11) << 9);
            *(volatile s16 *)&obj->unk74 = -((scale - 11) >> 1);
        }
        angle = *(u8 *)&obj->unk6C & 15;
        if (angle < 8) obj->unk8C = angle << 2;
        else obj->unk8C = (-((angle - 7) << 5) / 8) & 255;
        break;
    case 1:
#ifdef VERSION_JP
        func_80022C08(obj, (s16)(obj->unk74 * 24 + 64));
#else
        offset = obj->unk74 << 5;
        func_80022C08(obj, (s16)(D_801379E4[obj->unk3] + offset));
#endif
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

#ifndef VERSION_JP
/* Open the event message, wait for it to finish and release the task. */
void func_8011A800(Obj *obj) {
    Obj **message = (Obj **)&obj->unk1C;

    switch (obj->unk5) {
    case 0:
        if (obj->unk1) obj->unk5++;
        else obj->unk5 = 2;
        break;
    case 1:
        if (!D_8009BC98[3]) {
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009C618 = 0;
            obj->unk5++;
        }
        break;
    case 2:
        obj->unk5++;
        *message = func_80030734(10, 0, 100, 236);
        break;
    case 3:
        if ((*message)->unk4 == 2) {
            (*message)->unk4 = 3;
            D_8009BCA7 = 0;
            D_8009BCA6 = 0;
            D_8009BCAA = 0;
            func_8001891C((s32 *)obj);
        }
        break;
    }
}
#endif

extern s16 D_801379EC[];

/* Display the indexed message on the side away from the player. */
void func_8011A92C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        if (D_1F80016A > D_1F800176 + 160) obj->x.h.i = 80;
        else obj->x.h.i = 240;
        if (D_1F80016E > D_1F80017A[0] - 120) obj->y.h.i = 120;
        else obj->y.h.i = 216;
        obj->unk90 = func_80030734(9, D_801379EC[D_8009E744], obj->x.h.i, obj->y.h.i);
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_8009BCA7 = 0;
            D_8009BCA6 = 0;
            func_80018780(obj);
        }
        break;
    }
}

/* Use message zero for the first event stage, otherwise use the indexed message. */
void func_8011AA30(Obj *obj) {
    if (D_8009C36D == 1) {
        switch (obj->unk5) {
        case 0:
            obj->unk5++;
            if (D_1F80016A > D_1F800176 + 160) obj->x.h.i = 80;
            else obj->x.h.i = 240;
            if (D_1F80016E > D_1F80017A[0] - 120) obj->y.h.i = 120;
            else obj->y.h.i = 216;
            obj->unk90 = func_80030734(9, 0, obj->x.h.i, obj->y.h.i);
            break;
        case 1:
            if (obj->unk90->unk4 == 2) {
                obj->unk90->unk4 = 3;
                D_8009BCA7 = 0;
                D_8009BCA6 = 0;
                func_80018780(obj);
            }
            break;
        }
    } else {
        func_8011A92C(obj);
    }
}

extern void *D_8013A4B0[];

/* Initialize the sprite when its event flag permits, update it, or release it. */
void func_8011AB40(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C114 != 0xFF) {
            obj->unk4 = 3;
        } else {
            u32 model;
            u8 variant;

            obj->unk4 = state + 1;
            obj->unk1E = 8;
            model = D_1F8002D4[0];
            variant = obj->unkC;
            obj->unkD = 0;
            obj->unk3C = model;
            obj->unk24 = D_8013A4B0[variant];
        }
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern s8 D_801379F8[], D_80137A64[], D_80137B68[];
extern s8 D_80137A5C[][12], D_80137A8C[][12], D_80137B28[][12];
extern u8 *D_80137B18[];
extern Pair16 D_80137B58[], D_80137B5A[];

typedef struct {
    u16 action, pad, frame, padA;
    u16 timer, index;
    s32 padC, dx, dy, dz;
} X00Swing;

#define SWING(part) ((X00Swing *)&(part)->unkB4)

/* Swing linked objects through a table of angles, restarting the motion on contact. */
void func_8011AC10(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    GteMatrix matrix;
    Obj *part, *child;
    u8 *bounds;
    s32 x, y, z, index;
    s32 update;
    /* Keep the update test and link traversal in v0 instead of using saved registers. */
    register Obj *next asm("v0");
    register s32 start asm("v0");
    s8 offset;

    switch (obj->unk4) {
    case 0:
        if (!obj->unk90) {
            part = obj;
            index = 0;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            SWING(obj)->timer = 0;
            SWING(obj)->index = 0;
            SWING(obj)->dx = 0;
            SWING(obj)->dy = 0;
            SWING(obj)->dz = 0;
            bounds = D_80137B18[obj->unk3];
            for (;;) {
                part->unk2C = index++;
                part->unk28 = obj;
                part->unk68 = 0;
                part->unk69 = 0;
                SWING(part)->action = 0;
                SWING(part)->frame = 105;
                part->unk6C = *bounds++;
                part->unk6E = *bounds++;
                part->unk70 = *bounds++;
                part->unk72 = *bounds++;
                part->unk84 = 4096;
                part->unk88 = 4096;
                part->unk8C = 4096;
                if (!part->unk94 && (obj->unk3 < 2 || obj->unk3 == 3)) {
                    child = func_80018354();
                    if (child) {
                        child->unk0 = 1;
                        child->unk1D = obj->unk1D;
                        child->unk2 = 2;
                        if (obj->unk3 == 3) child->unk3 = 7;
                        else child->unk3 = 2;
                        child->unk2E = 1;
                        child->unkC = 0;
                        child->x.w = D_80137B58[obj->unk3].unk0 * 65536;
                        child->y.w = D_80137B5A[obj->unk3].unk0 * 65536;
                        child->z.w = obj->unk44->w;
                        child->unk94 = part;
                    }
                }
                part = part->unk94;
                if (!part) break;
                SWING(part)->dx = part->x.w - x;
                SWING(part)->dy = part->y.w - y;
                SWING(part)->dz = part->z.w - z;
                x = part->x.w;
                y = part->y.w;
                z = part->z.w;
            }
        }
        obj->unk4++;
        break;
    case 1:
        if (!obj->unk90) {
            if (SWING(obj)->timer && --SWING(obj)->timer == 0) {
                SWING(obj)->timer = D_80137B68[SWING(obj)->index++];
                func_8001FFE8(45);
            }
            update = 0;
            if (obj->unk69 == 1) {
                update = 1;
                SWING(obj)->action = 1;
                SWING(obj)->timer = 1;
                SWING(obj)->index = 0;
            }
            if (obj->unk68 == 1) {
                update = 1;
                SWING(obj)->action = D_80137B28[obj->unk3][obj->unk6B];
                SWING(obj)->timer = 1;
                SWING(obj)->index = 0;
            }
            part = obj;
            index = 0;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            obj->unk69 = 0;
            obj->unk68 = 0;
            matrix.t[0] = 0;
            matrix.t[1] = 0;
            matrix.t[2] = 0;
            for (;;) {
                start = update;
                if (start) {
                    SWING(part)->action = SWING(obj)->action;
                    SWING(part)->frame = D_80137A5C[SWING(part)->action][index + D_80137A64[obj->unk3]];
                }
                rotation[0] = 0;
                rotation[1] = 0;
                if (obj->unk2E == 0) {
                    rotation[2] = 4096 - D_8007D988[D_801379F8[SWING(part)->frame]] /
                                  D_80137A8C[SWING(part)->action][index + D_80137A64[obj->unk3]];
                } else {
                    rotation[2] = D_8007D988[D_801379F8[SWING(part)->frame]] /
                                  D_80137A8C[SWING(part)->action][index + D_80137A64[obj->unk3]];
                }
                RotMatrix(rotation, &matrix);
                if (!part->unk94) {
                    part->unk84 = rotation[0];
                    part->unk88 = rotation[1];
                    part->unk8C = rotation[2] * 2 - 4096;
                }
                in[0] = SWING(part)->dx;
                in[1] = SWING(part)->dy;
                in[2] = SWING(part)->dz;
                ApplyMatrixLV(&matrix, in, out);
                x += out[0];
                y += out[1];
                z += out[2];
                part->x.w = x;
                part->z.w = z;
                if (!part->unk94) {
                    offset = D_801379F8[SWING(part)->frame];
                    if (offset < 0) part->y.w = y + (s8)(offset / 10) * 65536;
                    else part->y.w = y - (s8)(offset / 10) * 65536;
                } else {
                    part->y.w = y;
                }
                next = part->unk94;
                if (!next) break;
                part = next;
                if (D_801379F8[++SWING(part)->frame] == 127) {
                    SWING(part)->frame--;
                    SWING(part)->action = 0;
                }
                index++;
            }
        }
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

#undef SWING

/* Use the x00 motion declaration. Other overlays use Pair16 for the same symbol. */
extern u8 D_800771FC[];
/* This address has a different function in x09. */
extern void func_80118500(s16 mode, s16 x, s16 y, s16 z);

extern s8 D_80137B70[], D_80137B74[], D_80137B7C[], D_80137B84[];

typedef struct {
    s8 *pitchDiv, *rollDiv;
    u16 pitchAmp, rollAmp, pitch, roll, contact;
} X00Sway;

#define SWAY(part) ((X00Sway *)((u8 *)(part) + 0xC0))

/* Start a two-axis swing from tip contact and damp it while rotating the links. */
void func_8011B2B8(Obj *obj) {
    GteMatrix matrix;
    s32 in[4], out[4];
    s16 rotation[4];
    Obj *part, *prev;
    s32 x, y, z, update, index;
    s8 *pitchDiv, *rollDiv;
    X00Sway *sway;

    switch (obj->unk4) {
    case 0:
        if (!obj->unk90) {
            part = obj;
            prev = obj;
            index = 0;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            obj->unk20 = 0;
            obj->unk30 = 0;
            obj->unk34 = 0;
            obj->unk38 = 0;
            SWAY(obj)->contact = 0;
            for (;;) {
                part->unk2C = index++;
                part->unk28 = D_800771FC;
                part->unk68 = 0;
                part->unk69 = 0;
                part->unkB4 = 0;
                part->unkB6 = 0;
                part->unkB8 = 0;
                part->unkBA = 0;
                *(u16 *)part->padBC = 128;
                *(u16 *)&part->unkBE = 128;
                SWAY(part)->pitchDiv = D_80137B74 + D_80137B70[obj->unk3];
                SWAY(part)->rollDiv = D_80137B74 + D_80137B70[obj->unk3];
                SWAY(part)->pitchAmp = 0;
                SWAY(part)->rollAmp = 0;
                SWAY(part)->pitch = 0;
                SWAY(part)->roll = 0;
                part->unk84 = 4096;
                part->unk88 = 4096;
                part->unk8C = 4096;
#ifndef VERSION_JP
                part->unkA4 = 0;
#endif
                if (!part->unk94) {
                    part->unk6C = 16;
                    part->unk6E = 32;
                    part->unk70 = 16;
                    part->unk72 = 30;
#ifdef VERSION_JP
                    part->unkA4 = 0;
#endif
                } else {
                    part->unk0 = 2;
                }
                part = part->unk94;
                if (!part) break;
                prev->unk30 = part->x.w - x;
                prev->unk34 = part->y.w - y;
                prev->unk38 = part->z.w - z;
                x = part->x.w;
                y = part->y.w;
                z = part->z.w;
                prev = part;
            }
        }
        obj->unk4++;
        break;
    case 1:
        if (!obj->unk90) {
            part = obj;
            for (;;) {
                if (!part->unk94) {
                    obj->unk2E = part->unk2E;
                    update = 0;
                    switch (part->unk69) {
                    case 1:
                        if (!obj->unkB6) {
                            update = 1;
                            switch (obj->unk2E) {
                            case 0: obj->unkB4 = 1; break;
                            case 1: obj->unkB4 = 5; break;
                            case 2: obj->unkB4 = 2; break;
                            case 3: obj->unkB4 = 6; break;
                            }
                            obj->unkB6 = 4;
                        }
                        part->unk69 = 0;
                        break;
                    case 4:
                        if (!obj->unkB6) {
                            update = 1;
                            if (obj->unk2E == 4) obj->unkB4 = 3;
                            else obj->unkB4 = 4;
                            obj->unkB6 = 4;
                        }
                        part->unk69 = 0;
                        break;
                    default:
                        if (obj->unkB6) obj->unkB6--;
                        break;
                    }
                    switch (part->unk68) {
                    case 1:
                        obj->unkB4 = 2;
                        obj->unk2E = part->unk68;
                        update = 1;
                        part->unk68 = 0;
                        break;
                    case 2:
                        if (SWAY(obj)->contact != 4 && D_800A5436 == 4) {
                            update = 2;
                            switch (obj->unk2E) {
                            case 0: obj->unkB4 = 1; break;
                            case 1: obj->unkB4 = 5; break;
                            case 2: obj->unkB4 = 2; break;
                            case 3: obj->unkB4 = 6; break;
                            }
                        }
                        part->unk68 = 0;
                        break;
                    }
                    SWAY(obj)->contact = part->unk69;
                    break;
                }
                part = part->unk94;
            }
            part = obj;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            /* The current pass uses the divisor tables selected on the previous pass. */
            pitchDiv = SWAY(obj)->pitchDiv;
            rollDiv = SWAY(obj)->rollDiv;
            sway = SWAY(obj);
            if (update) {
                part->unkB4 = obj->unkB4;
                switch (obj->unkB4) {
                case 5:
                    SWAY(obj)->roll = (128 - SWAY(obj)->roll) & 255;
                    /* fall through */
                case 1:
                    sway->pitchDiv = D_80137B7C + D_80137B70[obj->unk3];
                    sway->rollDiv = D_80137B84 + D_80137B70[obj->unk3];
                    obj->unkB8 = 9;
                    obj->unkBA = 9;
                    *(u16 *)obj->padBC = 128;
                    *(u16 *)&obj->unkBE = 128;
                    break;
                case 6:
                    SWAY(obj)->roll = (128 - SWAY(obj)->roll) & 255;
                    /* fall through */
                case 2:
                    sway->pitchDiv = D_80137B7C + D_80137B70[obj->unk3];
                    sway->rollDiv = D_80137B84 + D_80137B70[obj->unk3];
                    obj->unkB8 = 17;
                    obj->unkBA = 9;
                    *(u16 *)obj->padBC = 128;
                    *(u16 *)&obj->unkBE = 64;
                    SWAY(obj)->pitch = (128 - SWAY(obj)->pitch) & 255;
                    break;
                case 3:
                    SWAY(obj)->roll = (128 - SWAY(obj)->roll) & 255;
                    /* fall through */
                case 4:
                    sway->pitchDiv = D_80137B7C + D_80137B70[obj->unk3];
                    sway->rollDiv = D_80137B84 + D_80137B70[obj->unk3];
                    obj->unkB8 = 9;
                    obj->unkBA = 9;
                    *(u16 *)obj->padBC = 32;
                    *(u16 *)&obj->unkBE = 32;
                    break;
                }
            }
            for (;;) {
                if (update == 2 && !part->unk94 && !obj->unk20) {
                    func_80118500(obj->unk3, part->x.h.i + 16, part->y.h.i + 32, part->z.h.i);
                    func_8001FFE8(50);
                    obj->unk20 = 120;
                }
                rotation[0] = func_8002299C(SWAY(obj)->pitch, 15) * (SWAY(obj)->pitchAmp >> 2) / *pitchDiv;
                rotation[1] = 0;
                rotation[2] = func_8002299C(SWAY(obj)->roll, 15) * (SWAY(obj)->rollAmp >> 2) / *rollDiv;
                RotMatrix(rotation, &matrix);
                part->unk84 = rotation[0];
                part->unk88 = rotation[1];
                part->unk8C = rotation[2];
                pitchDiv++;
                rollDiv++;
                in[0] = part->unk30;
                in[1] = part->unk34;
                in[2] = part->unk38;
                ApplyMatrixLV(&matrix, in, out);
                x += out[0];
                y += out[1];
                z += out[2];
                if (!part->unk94) break;
                part = part->unk94;
                part->x.w = x;
                part->y.w = y;
                part->z.w = z;
            }
            SWAY(obj)->pitchAmp += obj->unkB8;
            SWAY(obj)->rollAmp += obj->unkBA;
            if (SWAY(obj)->pitchAmp > *(u16 *)obj->padBC) obj->unkB8 = 0;
            if (SWAY(obj)->rollAmp > *(u16 *)&obj->unkBE) obj->unkBA = 0;
            /* Retain the unsigned test followed by the signed test on each axis. */
            if (SWAY(obj)->pitchAmp > 0) SWAY(obj)->pitchAmp--;
            else if ((s16)SWAY(obj)->pitchAmp < 0) SWAY(obj)->pitchAmp++;
            if (SWAY(obj)->rollAmp > 0) SWAY(obj)->rollAmp--;
            else if ((s16)SWAY(obj)->rollAmp < 0) SWAY(obj)->rollAmp++;
            SWAY(obj)->pitch = (SWAY(obj)->pitch - 4) & 255;
            if (obj->unkB4 == 3) SWAY(obj)->roll += 2;
            else SWAY(obj)->roll -= 2;
            SWAY(obj)->roll &= 255;
            if (!SWAY(obj)->pitchAmp && !obj->unkD2 && !SWAY(obj)->rollAmp) {
                SWAY(obj)->pitch = 0;
                SWAY(obj)->roll = 0;
            }
        }
        if (obj->unk20) obj->unk20--;
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

#undef SWAY

typedef struct {
    s16 *pitch, *yaw, *roll;
    s16 *pitchDiv, *yawDiv, *rollDiv;
    s16 *tilt;
} X00Angles;

#define ANGLES(part) ((X00Angles *)&(part)->unkB8)

extern s16 D_80137B8C[], D_80137B90[], D_80137BB0[], D_80137CFC[];
extern s16 D_80137C0C[][4], D_80137C4C[][4], D_80137C8C[][4];
extern s16 D_80137CCC[][3], D_80137CCE[][3], D_80137CD0[][3];
extern s16 D_80137D00[], D_80137D20[], D_80137D54[], D_80137D74[], D_80137DA8[], D_80137DC8[];

/* Start a rotation sequence from contact at the tip and transform each link. */
void func_8011BB54(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    GteMatrix matrix;
    Obj *part, *prev, *child;
    X00Angles *angles;
    s16 *pitchDiv, *yawDiv, *rollDiv;
    s32 x, y, z, update;

    switch (obj->unk4) {
    case 0:
        obj->unk6B = 0;
#ifndef VERSION_JP
        obj->unkA4 = 0;
#endif
        if (!obj->unk90) {
            part = obj;
            prev = obj;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            for (;;) {
                part->unkB4 = 0;
                part->unkB6 = 0;
                ANGLES(part)->pitch = D_80137CFC;
                ANGLES(part)->yaw = D_80137CFC;
                ANGLES(part)->roll = D_80137CFC;
                ANGLES(part)->pitchDiv = D_80137C0C[obj->unk3];
                ANGLES(part)->yawDiv = D_80137C4C[obj->unk3];
                ANGLES(part)->rollDiv = D_80137C8C[obj->unk3];
                if (!part->unk94) {
                    part->unk6C = 20;
                    part->unk6E = 40;
                    part->unk70 = 15;
                    part->unk72 = 30;
                    ANGLES(part)->tilt = D_80137B8C;
                    if (obj->unk3 == 4) {
                        child = func_80018354();
                        if (child) {
                            child->unk0 = 1;
                            child->unk1D = obj->unk1D;
                            child->unk2 = 2;
                            child->unk2E = 1;
                            child->unk3 = 4;
                            child->unkC = 0;
                            child->x.w = 1944 * 65536;
                            child->y.w = -306 * 65536;
                            child->z.w = 0;
                            child->unk94 = part;
                        }
                    }
                } else {
                    part->unk0 = 2;
                    ANGLES(part)->tilt = D_80137B8C;
                }
                part = part->unk94;
                if (!part) break;
                prev->unk30 = part->x.w - x;
                prev->unk34 = part->y.w - y;
                prev->unk38 = part->z.w - z;
                x = part->x.w;
                y = part->y.w;
                z = part->z.w;
                prev = part;
            }
        }
        obj->unk4++;
        break;
    case 1:
#ifndef VERSION_JP
        if (D_800A53B2 > 45 && !obj->unk3) break;
#endif
        if (!obj->unkC) func_80022E44(obj);
        else func_80022D3C(obj, 64);
        if (!obj->unk1 || obj->unk90) break;
        part = obj;
        for (;;) {
            if (!part->unk94) {
                update = 0;
                switch (part->unk69) {
                case 1:
                case 3:
                case 4:
                    if (!obj->unkB6) {
                        update = 1;
                        obj->unkB4 = part->unk69;
                        obj->unkB6 = 4;
                    }
                    break;
                default:
                    if (obj->unkB6) obj->unkB6--;
                    break;
                }
                switch (part->unk68) {
                case 1:
                    obj->unkB4 = 2;
                    update = 1;
                    break;
                case 2:
                    if (!obj->unkB6) {
                        update = 1;
                        obj->unkB4 = 4;
                        obj->unkB6 = 4;
                    }
                    break;
                }
                part->unk69 = 0;
                part->unk68 = 0;
                obj->unk2E = part->unk2E;
                break;
            }
            part = part->unk94;
        }
        part = obj;
        x = obj->x.w;
        y = obj->y.w;
        z = obj->z.w;
        pitchDiv = ANGLES(obj)->pitchDiv;
        yawDiv = ANGLES(obj)->yawDiv;
        rollDiv = ANGLES(obj)->rollDiv;
        for (;;) {
            angles = ANGLES(part);
            if (update) {
                part->unkB4 = obj->unkB4;
                switch (obj->unkB4) {
                case 1:
                    angles->pitch = D_80137D00;
                    angles->tilt = D_80137B90;
                    break;
                case 2:
                    angles->yaw = D_80137D54;
                    angles->roll = D_80137DA8;
                    angles->tilt = D_80137B90;
                    break;
                case 3:
                    angles->pitch = D_80137D20;
                    angles->tilt = D_80137BB0;
                    break;
                case 4:
                    angles->yaw = D_80137D74;
                    angles->roll = D_80137DC8;
                    angles->tilt = D_80137BB0;
                    break;
                }
            }
            rotation[0] = *angles->pitch / *pitchDiv;
            if (!obj->unk2E) {
                rotation[1] = 4096 - *angles->yaw / *yawDiv;
                rotation[2] = 4096 - *angles->roll / *rollDiv;
            } else {
                rotation[1] = *angles->yaw / *yawDiv;
                rotation[2] = *angles->roll / *rollDiv;
            }
            if (!part->unk3) rotation[2] += 3796;
            RotMatrix(rotation, &matrix);
            if (!part->unk94) {
                part->unk84 = D_80137CCC[part->unk3][0] + rotation[0];
                part->unk88 = D_80137CCE[part->unk3][0] + rotation[1];
                part->unk8C = D_80137CD0[part->unk3][0] + rotation[2] + *angles->tilt;
                if (!part->unk3) part->unk8C += 300;
            } else {
                part->unk84 = rotation[0];
                part->unk88 = rotation[1];
                part->unk8C = rotation[2];
            }
            if ((u16)*++angles->pitch == 0x8000) angles->pitch--;
            if ((u16)*++angles->yaw == 0x8000) angles->yaw--;
            if ((u16)*++angles->roll == 0x8000) angles->roll--;
            if ((u16)*++angles->tilt == 0x8000) angles->tilt--;
            pitchDiv++;
            yawDiv++;
            rollDiv++;
            in[0] = part->unk30;
            in[1] = part->unk34;
            in[2] = part->unk38;
            ApplyMatrixLV(&matrix, in, out);
            x += out[0];
            y += out[1];
            z += out[2];
            if (!part->unk94) break;
            part = part->unk94;
            part->x.w = x;
            part->y.w = y;
            part->z.w = z;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

#undef ANGLES

extern u16 (*D_80137EB4[])[8];
extern void (*D_80137EC0[])(Obj *), (*D_80137ECC[])(Obj *), (*D_80137EDC[])(Obj *);

/* Initialize the configured object and dispatch its update by subtype and variant. */
void func_8011C360(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile u16 *config = D_80137EB4[obj->unk3][obj->unkC];
        u8 next;
        u16 velocity;

        obj->unk6C = *config++;
        obj->unk6E = *config++;
        obj->unk70 = *config++;
        obj->unk7C = *config;
        obj->unk72 = *config++;
        obj->unkA5 = *config++;
        obj->unkA6 = *config++;
        obj->unk2C = *config;
        /* Keep the state read ahead of the last configuration halfword. */
        next = *(volatile u8 *)&obj->unk4;
        velocity = config[1];
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk2E = 128;
        obj->unk20 = 0;
        obj->unk69 = 0;
        obj->unk4 = next + 1;
        obj->unk7E = velocity;
        break;
    }
    case 1: {
        s32 subtype;
        void (*update)(Obj *);

        if (!func_80022E44(obj)) {
            break;
        }
        subtype = obj->unk3;
        if (subtype == state) {
            goto subtypeOne;
        }
        if (subtype >= 2) {
            goto upperSubtype;
        }
        if (subtype == 0) {
            goto subtypeZero;
        }
        break;
    upperSubtype:
        if (subtype == 2) {
            goto subtypeTwo;
        }
        break;
    subtypeZero:
        update = D_80137EC0[obj->unkC];
        goto dispatch;
    subtypeOne:
        update = D_80137ECC[obj->unkC];
        goto dispatch;
    subtypeTwo:
        update = D_80137EDC[obj->unkC];
    dispatch:
        update(obj);
        break;
    }
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Move the flags value one step toward 0x80. */
void func_8011C554(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x80) {
        if (value <= 0x80) {
            obj->unk2E = value + 1;
        } else {
            obj->unk2E = value - 1;
        }
    }
}

/* Increase the flags value unless it is already 0x8F. */
void func_8011C580(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x8F) {
        obj->unk2E = value + 1;
    }
}

/* Move the flags value one step toward 0x87. */
void func_8011C5A0(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x87) {
        if (value < 0x87) {
            obj->unk2E = value + 1;
        } else {
            obj->unk2E = value - 1;
        }
    }
}

/* Move the flags value one step toward 0x83. */
void func_8011C5CC(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x83) {
        if (value < 0x83) {
            obj->unk2E = value + 1;
        } else {
            obj->unk2E = value - 1;
        }
    }
}

/* Increase the flags value by two, capped at 0x8F. */
void func_8011C5F8(Obj *obj) {
    if ((obj->unk2E += 2) > 0x8F) {
        obj->unk2E = 0x8F;
    }
}

/* Increase the flags value by two, capped at 0x87. */
void func_8011C624(Obj *obj) {
    if ((obj->unk2E += 2) > 0x87) {
        obj->unk2E = 0x87;
    }
}

/* Adjust three angles starting at the second child according to contact and time. */
void func_8011C650(Obj *obj) {
    /* Direct angle stores keep GCC from merging separate contact cases. */
    Obj *first, *child, *tip;
    u8 contacts;
    u16 value;

    switch (obj->unk5) {
    case 0:
        obj->unk20 = 0;
        obj->unk6B = 0;
        obj->unk5++;
        /* fall through */
    case 1:
        first = obj->unk94->unk94;
        child = first->unk94;
        tip = child->unk94;
        contacts = first->unk69 | ((tip->unk69 << 2) | (child->unk69 << 1));
        switch (contacts) {
        case 0:
            obj->unk20 = 0;
            value = first->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) first->unk2E = value + 1;
                else first->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 1:
            obj->unk20 = 0;
            value = first->unk2E;
            if (value != 0x87) {
                if (value < 0x87) first->unk2E = value + 1;
                else first->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 2:
            obj->unk20++;
            value = first->unk2E;
            if (value != 0x87) {
                if (value < 0x87) first->unk2E = value + 1;
                else first->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 3:
            obj->unk20++;
            value = first->unk2E;
            if (value != 0x87) {
                if (value < 0x87) first->unk2E = value + 1;
                else first->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (obj->unk20++ < 10) {
                if ((first->unk2E += 2) > 0x8F) {
                    first->unk2E = 0x8F;
                }
                if ((child->unk2E += 2) > 0x8F) {
                    child->unk2E = 0x8F;
                }
                if ((tip->unk2E += 2) > 0x8F) {
                    tip->unk2E = 0x8F;
                }
            } else {
                value = first->unk2E;
                if (value != 0x87) {
                    if (value < 0x87) first->unk2E = value + 1;
                    else first->unk2E = value - 1;
                }
                value = child->unk2E;
                if (value != 0x87) {
                    if (value < 0x87) child->unk2E = value + 1;
                    else child->unk2E = value - 1;
                }
                value = tip->unk2E;
                if (value != 0x87) {
                    if (value < 0x87) tip->unk2E = value + 1;
                    else tip->unk2E = value - 1;
                }
            }
            break;
        }
        break;
    }
}

/* Adjust three child angles according to their contacts and the elapsed timer. */
void func_8011C9C0(Obj *obj) {
    Obj *first, *child, *tip;
    u8 contacts;
    u16 value;

    switch (obj->unk5) {
    case 0:
        obj->unk20 = 0;
        obj->unk6B = 0;
        obj->unk5++;
        /* fall through */
    case 1:
        first = obj->unk94;
        child = first->unk94;
        tip = child->unk94;
        contacts = first->unk69 | ((tip->unk69 << 2) | (child->unk69 << 1));
        switch (contacts) {
        case 0:
            obj->unk20 = 0;
            value = first->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) first->unk2E = value + 1;
                else first->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 1:
            obj->unk20 = 0;
            value = first->unk2E;
            if (value != 0x83) {
                if (value < 0x83) first->unk2E = value + 1;
                else first->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 2:
        case 6:
            obj->unk20++;
            value = first->unk2E;
            if (value != 0x83) {
                if (value < 0x83) first->unk2E = value + 1;
                else first->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x83) {
                if (value < 0x83) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 3:
            obj->unk20++;
            value = first->unk2E;
            if (value != 0x83) {
                if (value < 0x83) first->unk2E = value + 1;
                else first->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x83) {
                if (value < 0x83) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 4:
        case 5:
        case 7:
            if (obj->unk20++ < 10) {
                if ((first->unk2E += 2) > 0x87) {
                    first->unk2E = 0x87;
                }
                if ((child->unk2E += 2) > 0x87) {
                    child->unk2E = 0x87;
                }
                if ((tip->unk2E += 2) > 0x87) {
                    tip->unk2E = 0x87;
                }
            } else {
                value = first->unk2E;
                if (value != 0x83) {
                    if (value < 0x83) first->unk2E = value + 1;
                    else first->unk2E = value - 1;
                }
                value = child->unk2E;
                if (value != 0x83) {
                    if (value < 0x83) child->unk2E = value + 1;
                    else child->unk2E = value - 1;
                }
                value = tip->unk2E;
                if (value != 0x83) {
                    if (value < 0x83) tip->unk2E = value + 1;
                    else tip->unk2E = value - 1;
                }
            }
            break;
        }
        break;
    }
}

/* Adjust the three linked angles according to contact and the elapsed timer. */
void func_8011CD28(Obj *obj) {
    Obj *child, *tip;
    u8 contacts;
    u16 value;

    switch (obj->unk5) {
    case 0:
        obj->unk20 = 0;
        obj->unk6B = 0;
        obj->unk5++;
        /* fall through */
    case 1:
        child = obj->unk94;
        tip = child->unk94;
        contacts = obj->unk69 | ((tip->unk69 << 2) | (child->unk69 << 1));
        switch (contacts) {
        case 0:
            obj->unk20 = 0;
            value = obj->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) obj->unk2E = value + 1;
                else obj->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 1:
            obj->unk20 = 0;
            value = obj->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) obj->unk2E = value + 1;
                else obj->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 2:
            obj->unk20++;
            value = obj->unk2E;
            if (value != 0x87) {
                if (value < 0x87) obj->unk2E = value + 1;
                else obj->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x87) {
                if (value < 0x87) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 3:
            obj->unk20++;
            value = obj->unk2E;
            if (value != 0x87) {
                if (value < 0x87) obj->unk2E = value + 1;
                else obj->unk2E = value - 1;
            }
            value = child->unk2E;
            if (value != 0x87) {
                if (value < 0x87) child->unk2E = value + 1;
                else child->unk2E = value - 1;
            }
            value = tip->unk2E;
            if (value != 0x80) {
                if (value <= 0x80) tip->unk2E = value + 1;
                else tip->unk2E = value - 1;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (obj->unk20++ < 10) {
                if ((obj->unk2E += 2) > 0x8F) {
                    obj->unk2E = 0x8F;
                }
                if ((child->unk2E += 2) > 0x8F) {
                    child->unk2E = 0x8F;
                }
                if ((tip->unk2E += 2) > 0x8F) {
                    tip->unk2E = 0x8F;
                }
            } else {
                value = obj->unk2E;
                if (value != 0x87) {
                    if (value < 0x87) obj->unk2E = value + 1;
                    else obj->unk2E = value - 1;
                }
                value = child->unk2E;
                if (value != 0x87) {
                    if (value < 0x87) child->unk2E = value + 1;
                    else child->unk2E = value - 1;
                }
                value = tip->unk2E;
                if (value != 0x87) {
                    if (value < 0x87) tip->unk2E = value + 1;
                    else tip->unk2E = value - 1;
                }
            }
            break;
        }
        break;
    }
}


/* Position the child before dispatching the subtype update. */
void func_8011D080(Obj *obj) {
    Obj *child;
    s32 x, y;
    s8 distance;

    obj->unk8C = (128 - obj->unk2E) << 4;
    distance = obj->unkA5;
    y = (distance * D_8007D788[obj->unk2E]) << 4;
    x = (distance * D_8007DB88[obj->unk2E]) << 4;
    child = obj->unk94;
    child->y.w = obj->y.w + y + (obj->unk7E << 16);
    obj->unk34 = child->y.h.i;
    child->x.w = obj->x.w + x;
    obj->unk30 = child->x.h.i;
    /* Separate signed shifts and the repeated store preserve the extents. */
    obj->unk6E = x < 0 ? -x >> 16 : x >> 16;
    obj->unk6C = obj->unk6E = obj->unk6E;
    obj->unk72 = obj->unk7C + (y < 0 ? -y >> 16 : y >> 16);
    switch (obj->unk3) {
    case 0:
        func_8011CD28(obj);
        break;
    case 1:
        func_8011C9C0(obj);
        break;
    case 2:
        func_8011C650(obj);
        break;
    }
}

/* Position the child and update the bounds. */
void func_8011D1D4(Obj *obj) {
    Obj *child;
    s32 x, y;
    s8 distance;

    obj->unk8C = (128 - obj->unk2E) << 4;
    distance = obj->unkA5;
    y = (distance * D_8007D788[obj->unk2E]) << 4;
    x = (distance * D_8007DB88[obj->unk2E]) << 4;
    child = obj->unk94;
    child->y.w = obj->y.w + y + (obj->unk7E << 16);
    obj->unk34 = child->y.h.i;
    child->x.w = obj->x.w + x;
    obj->unk30 = child->x.h.i;
    obj->unk6E = x < 0 ? -x >> 16 : x >> 16;
    obj->unk6C = obj->unk6E = obj->unk6E;
    obj->unk72 = obj->unk7C + (y < 0 ? -y >> 16 : y >> 16);
}

/* Apply the horizontal offset and vertical oscillation to the child. */
void func_8011D2B0(Obj *obj) {
    Obj *child;
    s32 x, y;
    s8 distance;

    obj->unk8C = (128 - obj->unk2E) << 4;
    distance = obj->unkA5;
    y = (distance * D_8007D788[obj->unk2E + 12]) << 4;
    x = distance << 16;
    child = obj->unk94;
    child->y.w = obj->y.w + y + (obj->unk7E << 16);
    obj->unk34 = child->y.h.i;
    child->x.w = obj->x.w + x;
    obj->unk30 = child->x.h.i;
    obj->unk6E = x < 0 ? -x >> 16 : x >> 16;
    obj->unk6C = obj->unk6E = obj->unk6E;
    obj->unk72 = obj->unk7C + (y < 0 ? -y >> 16 : y >> 16);
}

/* Project the signed distance two steps ahead of the rotation and update the bounds. */
void func_8011D378(Obj *obj) {
    s32 x, y;
    s8 distance;

    obj->unk8C = (128 - obj->unk2E) << 4;
    distance = obj->unkA5;
    y = (distance * D_8007D788[obj->unk2E + 2]) << 4;
    x = (distance * D_8007DB88[obj->unk2E + 2]) << 4;
    obj->unk34 = (obj->y.w + y) >> 16;
    obj->unk30 = (obj->x.w + x) >> 16;
    obj->unk6E = x < 0 ? -x >> 16 : x >> 16;
    obj->unk6C = obj->unk6E = obj->unk6E;
    obj->unk72 = obj->unk7C + (y < 0 ? -y >> 16 : y >> 16);
}

/* Project the signed distance along the rotation and update the bounds. */
void func_8011D43C(Obj *obj) {
    s32 x, y;
    s8 distance;

    obj->unk8C = (128 - obj->unk2E) << 4;
    distance = obj->unkA5;
    y = (distance * D_8007D788[obj->unk2E]) << 4;
    x = (distance * D_8007DB88[obj->unk2E]) << 4;
    obj->unk34 = (obj->y.w + y) >> 16;
    obj->unk30 = (obj->x.w + x) >> 16;
    obj->unk6E = x < 0 ? -x >> 16 : x >> 16;
    obj->unk6C = obj->unk6E = obj->unk6E;
    obj->unk72 = obj->unk7C + (y < 0 ? -y >> 16 : y >> 16);
}

/* Turn within the trigger region and reset once the event flag is set. */
void func_8011D500(Obj *obj) {
    switch (obj->unk6) {
    case 0:
#ifdef VERSION_JP
        if ((u16)(obj->unk40->h.i - D_1F80016A + 32) < 65 &&
            (u16)(obj->y.h.i - D_1F80016E + 48) <= 96 &&
            D_800A543A != 1) {
#else
        if ((u32)((u16)D_1F80016A - 1024) < 24 &&
            (u16)(obj->y.h.i - D_1F80016E + 48) <= 96 &&
            D_800A543A != 1) {
#endif
            if (D_800A543A == 2) {
                obj->unk88 = 0;
                obj->unk6++;
            } else if (!D_8009BCA2 && D_8009C618 < 3 && D_1F800172 > 0) {
                obj->unk6 = 3;
                obj->unk88 = 0xA00;
            }
        }
        break;
    case 1:
        obj->unk88 = (obj->unk88 - 32) & 0xFFF;
        if (obj->unk88 <= 0xA00) obj->unk6++;
        break;
    case 2:
        break;
    case 3:
        obj->unk88 = (obj->unk88 + 32) & 0xFFF;
        if (!obj->unk88) obj->unk6++;
        break;
    case 4:
        if (D_8009BCA2) obj->unk6 = 0;
        break;
    }
}

/* Rotate each subtype through its trigger sequence while visible. */
void func_8011D65C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
#ifndef VERSION_JP
        obj->unkA4 = 0;
#endif
        break;
    case 1:
        if (!func_80022E44(obj)) {
            break;
        }
        switch (obj->unk3) {
        case 0:
            switch (obj->unk6) {
            case 0:
                if (D_1F80016E >= -120 && (u16)(obj->unk40->h.i - D_1F80016A + 64) < 128) {
                    obj->unk6++;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 16) & 0xFFF;
                if (obj->unk88 <= 0xC00) obj->unk6++;
                break;
            case 2:
                break;
            }
            break;
        case 1:
            if (D_8009C173) {
                func_8011D500(obj);
            }
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                if (obj->unk6 == 3) obj->unk88 = 0x600;
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 32) & 0xFFF;
                if (obj->unk88 >= 0x600) obj->unk6++;
                break;
            case 2:
                break;
            case 3:
                obj->unk88 = (obj->unk88 - 32) & 0xFFF;
                if (!obj->unk88) obj->unk6 = 0;
                break;
            }
            break;
        case 3:
            if (D_8009C355 == 1) {
                switch (obj->unk6) {
                case 0:
                    if ((u16)(obj->unk40->h.i - D_1F80016A + 32) <= 64 &&
                        (u16)(obj->y.h.i - D_1F80016E + 48) <= 96) {
                        obj->unk6++;
                    }
                    break;
                case 1:
                    obj->unk88 = (obj->unk88 + 16) & 0xFFF;
                    if (obj->unk88 >= 0x400) obj->unk6++;
                    break;
                case 2:
                    if (!obj->unk1) {
                        obj->unk88 = 0;
                        obj->unk6 = 0;
                    }
                    break;
                }
            }
            break;
        case 4:
            switch (obj->unk6) {
            case 0:
                if (*(u16 *)&D_800A539C == 0x300) obj->unk6++;
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 32) & 0xFFF;
                if (obj->unk88 >= 0x600) obj->unk6++;
                break;
            case 2:
                obj->unk6++;
                D_800A539C = 5;
                D_800A539D = 2;
                D_800A539E = 0;
                D_800A539F = 0;
                break;
            }
            break;
        case 5:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 32) & 0xFFF;
                if (obj->unk88 <= 0xA00) obj->unk6++;
                break;
            case 2:
                break;
            }
            break;
        case 6:
            if (D_8009C4A7) {
                switch (obj->unk6) {
                case 0:
                    if ((u16)(obj->unk40->h.i - D_1F80016A + 32) <= 64) {
                        /* Finish both stores before the event flag check. */
                        do {
                            obj->unk88 = 0;
                            obj->unk6 = 1;
                        } while (0);
                        if (!D_8009BCA2) {
                            obj->unk6 = 3;
                            obj->unk88 = 0xA00;
                        }
                    }
                    break;
                case 1:
                    obj->unk88 = (obj->unk88 - 32) & 0xFFF;
                    if (obj->unk88 <= 0xA00) obj->unk6++;
                    break;
                case 2:
                    break;
                case 3:
                    obj->unk88 = (obj->unk88 + 32) & 0xFFF;
                    if (!obj->unk88) obj->unk6 = 0;
                    break;
                }
            }
            break;
        case 7:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                if (obj->unk6 == 3) obj->unk88 = 0x600;
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 32) & 0xFFF;
                if (obj->unk88 >= 0x600) obj->unk6++;
                break;
            case 2:
                break;
            case 3:
                obj->unk88 = (obj->unk88 - 32) & 0xFFF;
                if (!obj->unk88) obj->unk6 = 0;
                break;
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

#ifdef VERSION_JP
/* Initialize and display a static model with a 360-unit visibility range. */
void func_jp_x00_8011D824(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk0 = 2;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        break;
    case 1:
        func_80022C08(obj, 360);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
#endif

typedef struct {
    u16 bend, target;
    s16 initialX;
    u16 initialY;
    s32 dx, dy, dz;
} X00Link;

/* Link data occupies the object fields from 0xBC through 0xCF. */
#define LINK_DATA(part) ((X00Link *)(part)->padBC)

extern s16 D_80137EF0[];
extern u16 D_80137F0C[];

/* Store link offsets and rotate the chain from the parent in response to contact. */
void func_8011DB88(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    GteMatrix matrix, *transform;
    Obj *part, *prev;
    s32 x, y, z, delta;
    /* Otherwise GCC gives s2 to Y and shifts both coordinate registers. */
    register s32 angle __asm__("s2");
    s32 divisor;
    s32 step;
    s32 index;

    switch (obj->unk4) {
    case 0:
        if (obj->unkC == 0) {
            part = obj;
            prev = obj->unk90;
            divisor = 0;
            x = prev->x.w - 23 * 65536;
            y = prev->y.w + 16 * 65536;
            z = prev->z.w;
            prev->unk94 = NULL;
            prev = part;
            for (;;) {
                part->unkB4 = 0;
                part->unkB6 = 0;
                part->unkB8 = D_80137EF0[divisor++];
                LINK_DATA(part)->bend = 4096;
                LINK_DATA(part)->target = 4096;
                LINK_DATA(part)->initialX = part->x.h.i;
                LINK_DATA(part)->initialY = part->y.h.i;
                if (part->unk94) {
                    part = part->unk94;
                    LINK_DATA(prev)->dx = part->x.w - x;
                    LINK_DATA(prev)->dy = part->y.w - y;
                    LINK_DATA(prev)->dz = part->z.w - z;
                    prev->unk6C = part->x.h.i;
                    prev->unk70 = part->y.h.i;
                    x = part->x.w;
                    y = part->y.w;
                    z = part->z.w;
                    prev = part;
                } else {
                    part->x.h.i -= 30;
                    LINK_DATA(part)->dx = part->x.w - x;
                    LINK_DATA(part)->dy = part->y.w - y;
                    LINK_DATA(part)->dz = part->z.w - z;
                    part->unk6C = part->x.h.i;
                    part->unk70 = part->y.h.i;
                    break;
                }
            }
        }
        obj->unk4++;
        break;
    case 1:
        if (obj->unkC == 0) {
            /* Separate initialization so GCC keeps the first link in the scan loop. */
            do {
                part = obj;
                obj->unkB4 = 0;
            } while (0);
            index = 0;
            while (1) {
                if (part->unk69) {
                    obj->unkB4 = index;
                    part->unk69 = 0;
                    break;
                }
                if (part->unk68) {
                    obj->unkB4 = index;
                    part->unk68 = 0;
                    break;
                }
                part = part->unk94;
                index++;
                if (part == NULL) {
                    break;
                }
            }
            step = obj->y.h.i - LINK_DATA(obj)->initialY;
            if (obj->unkB4 != obj->unkB6) {
                obj->unkB6 = obj->unkB4;
                LINK_DATA(obj)->target = D_80137F0C[obj->unkB4];
            }
            if (LINK_DATA(obj)->bend != LINK_DATA(obj)->target) {
                delta = LINK_DATA(obj)->target - LINK_DATA(obj)->bend;
                if ((u32)(delta + 1) < 3) {
                    LINK_DATA(obj)->bend = LINK_DATA(obj)->target;
                } else {
                    LINK_DATA(obj)->bend += delta / 4;
                }
            }
            part = obj;
            transform = &matrix;
            angle = 0;
            prev = obj->unk90;
            x = prev->x.w - 23 * 65536;
            y = prev->y.w + 16 * 65536;
            z = prev->z.w;
            part->x.w = x;
            part->y.w = y;
            part->z.w = z;
            for (;;) {
                /* Round toward zero like division by four, testing the original angle. */
                s32 rounded = angle;

                rotation[0] = 0;
                rotation[1] = 0;
                if (angle < 0) {
                    rounded = angle + 3;
                }
                rotation[2] = (rounded >> 2) + ((s16)LINK_DATA(obj)->bend - 4096) / part->unkB8;
                RotMatrix(rotation, transform);
                part->unk84 = rotation[0];
                part->unk88 = rotation[1];
                part->unk8C = rotation[2];
                in[0] = LINK_DATA(part)->dx;
                in[1] = LINK_DATA(part)->dy;
                in[2] = LINK_DATA(part)->dz;
                ApplyMatrixLV(transform, in, out);
                x += out[0];
                y += out[1];
                z += out[2];
                if (!part->unk94) {
                    break;
                }
                prev = part;
                part = part->unk94;
                part->x.w = x;
                part->y.w = y;
                part->z.w = z;
                prev->unk6C = part->x.h.i;
                prev->unk70 = part->y.h.i;
                angle += step;
            }
            part->unk6C = x >> 16;
            part->unk70 = y >> 16;
        }
        if (obj->unkC < 9) {
            func_80022E44(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

#undef LINK_DATA

typedef struct {
    u16 *pitch, *roll;
    u16 timer, pad;
    s32 dx, dy, dz;
} X00Chain;

#define CHAIN(part) ((X00Chain *)&(part)->unkB8)

extern u16 D_80138050[];
extern u16 *D_80138098[], *D_801380A4[];

/* Rotate successive links from two angle streams and set the event flag after contact. */
void func_8011DFB8(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    GteMatrix matrix;
    /* Preserve the gap between the matrix and saved registers. */
    u8 pad[16];
    u32 flags;
    /* Keep the delay in v0 instead of caching it outside the contact loop. */
    register s32 delay asm("v0");
    Obj *part, *prev;
    X00Chain *link;
    s32 x, y, z, update;

    switch (obj->unk4) {
    case 0:
        if (!obj->unk90) {
            part = obj;
            prev = obj;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            for (;;) {
                part->unkB4 = 0;
                part->unkB6 = 0;
                CHAIN(part)->pitch = D_801380A4[part->unkC];
                CHAIN(part)->roll = D_801380A4[part->unkC];
                switch (part->unkC) {
                case 1:
                    /* Publish the bounds before testing the event flag. */
                    do {
                        part->unk6C = 16;
                        part->unk6E = 32;
                        part->unk70 = 30;
                        part->unk72 = 100;
                        CHAIN(part)->timer = 0;
                        part->unkF = 0;
                    } while (0);
#ifndef VERSION_JP
                    if (!(D_8009BCEC & 1)) {
                        func_80119498(part->x.h.i, part->y.h.i, part->z.h.i, 0);
                    }
#endif
                    break;
                case 0:
                    part->unk0 = 2;
                    part->unkF = 0;
                    break;
                case 2:
                    part->unk0 = 2;
                    part->unkF = -1;
                    break;
                }
                part = part->unk94;
                if (!part) break;
                CHAIN(prev)->dx = part->x.w - x;
                CHAIN(prev)->dy = part->y.w - y;
                CHAIN(prev)->dz = part->z.w - z;
                x = part->x.w;
                y = part->y.w;
                z = part->z.w;
                prev = part;
            }
        }
        obj->unk4++;
        break;
    case 1:
        if (!obj->unk90) {
            part = obj;
            for (;;) {
                if (part->unkC == 1) {
                    /* The volatile accesses share one flag address across the loop.
                       Group the contact stores before each separate flag check. */
                    update = 0;
                    if (!(*(volatile u32 *)&D_8009BCEC & 1) && !(func_80022570() & 63)) {
                        obj->unkB4 = 2;
                        if (!(*(volatile u32 *)&D_8009BCEC & 1)) update = 1;
                    }
                    if (part->unk69 == 1 && !obj->unkB6) {
                        do {
                            obj->unkB4 = 1;
                            obj->unkB6 = 4;
                        } while (0);
                        if (!(D_8009BCEC & 1)) update = 1;
                        delay = 40;
                        CHAIN(part)->timer = delay;
                    }
                    if (part->unk68 == 1 && !obj->unkB6) {
                        do {
                            obj->unkB4 = 1;
                            obj->unkB6 = 4;
                        } while (0);
                        if (!(D_8009BCEC & 1)) update = 1;
                        delay = 40;
                        CHAIN(part)->timer = delay;
                    }
                    part->unk69 = 0;
                    part->unk68 = 0;
                    obj->unk2E = part->unk2E;
                    if (!D_8009BCA0.unk0 && CHAIN(part)->timer &&
                        --CHAIN(part)->timer == 0 && !((flags = *(volatile u32 *)&D_8009BCEC) & 1)) {
                        *(volatile u32 *)&D_8009BCEC = flags | 1;
#ifdef VERSION_JP
                        part = part->unk94;
                        func_80119498(part->x.h.i, part->y.h.i, part->z.h.i, 0);
#endif
                        func_8001E220(2, 0, 0);
                        func_8001FFE8(0x35);
                    }
                    break;
                }
                part = part->unk94;
            }
            part = obj;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            for (;;) {
                link = CHAIN(part);
                if (update) {
                    part->unkB4 = obj->unkB4;
                    switch (obj->unkB4) {
                    case 1:
                        link->pitch = D_80138098[part->unkC];
                        break;
                    case 2:
                        link->roll = D_80138050;
                        break;
                    }
                }
                rotation[0] = *link->pitch;
                rotation[1] = 0;
                rotation[2] = *link->roll;
                RotMatrix(rotation, &matrix);
                part->unk84 = rotation[0];
                part->unk88 = rotation[1];
                part->unk8C = rotation[2];
                if (*++link->pitch == 0x8000) {
                    part->unkB4 = 0;
                    link->pitch = D_801380A4[part->unkC];
                }
                if (*++link->roll == 0x8000) {
                    link->roll = D_801380A4[part->unkC];
                }
                in[0] = CHAIN(part)->dx;
                in[1] = CHAIN(part)->dy;
                in[2] = CHAIN(part)->dz;
                ApplyMatrixLV(&matrix, in, out);
                x += out[0];
                y += out[1];
                z += out[2];
                if (!part->unk94) break;
                part = part->unk94;
                part->x.w = x;
                part->y.w = y;
                part->z.w = z;
            }
        }
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

#undef CHAIN

/* Select the twelfth model when the event flag is set, then update or release it. */
void func_8011E520(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk0 = 2;
        if (D_8009C114 == 0xFF) {
            /* Preserve both scratchpad reads. Without v1, GCC swaps the
               table pointer and offset registers. */
            register u8 *volatile *source asm("v1") = &D_1F800334;
            s32 *offsets;
            u8 *base;

            offsets = (s32 *)*source;
            base = *source;
            base += offsets[12];
            *(u8 **)((u8 *)obj + 0xA0) = base;
        }
        break;
    case 1:
        obj->unk1 = 1;
        func_80018C8C(obj);
        break;
    case 2:
    case 3:
        func_800187D4(obj);
        break;
    }
}


/* Lower the sprite over 240 updates and restore the player's movement state. */
void func_8011E5D8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unkA = 0;
        obj->unkF = D_800A53A7 + 1;
        obj->unk24 = D_8013A5EC[6];
        obj->unk3C = D_1F8002D4[0];
        obj->unk1E = 9;
        obj->unkD = 0;
        obj->unk20 = 10;
        obj->unk22 = 0;
        obj->x.w = 240 * 65536;
        obj->y.w = -388 * 65536;
        obj->z.w = 0;
        obj->unk2E = 1;
        obj->unk69 = 0;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 88;
        obj->unk72 = 136;
        func_800229FC(obj);
        obj->unk4++;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
        case 2:
        case 3:
        case 4:
            break;
        case 1:
            switch (obj->unk6) {
            case 0:
                obj->unk20 = 240;
                obj->unk6++;
                /* fall through */
            case 1:
                obj->y.h.i++;
                if (--obj->unk20 == 0) {
                    u8 *state;

                    obj->unk5 = 2;
                    obj->unk6 = 0;
                    state = &D_800A539C;
                    if (*state != 1) {
                        D_800A53C6 = 0;
                        *state = 1;
                        D_800A539D = 0;
                        D_800A539E = 0;
                    }
                }
                break;
            }
            break;
        case 5:
            if (D_8009C116 == 255 && D_800A53AE >= -199 && D_800A5401 && D_800A539C != 1) {
                obj->unk5 = 1;
                obj->unk6 = 0;
            }
            break;
        case 6:
            obj->y.w = -148 * 65536;
            break;
        }
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}


/* Set subtype-zero bounds and align the sprite with the player. */
void func_8011E850(Obj *obj) {
    u8 layer;

    if (obj->unk3 != 0) return;
    /* Scalar bounds and volatile clears preserve the player layer load order. */
    *(s16 *)((u8 *)obj + 0x6C) = 88;
    *(s16 *)((u8 *)obj + 0x6E) = 96;
    *(s16 *)((u8 *)obj + 0x70) = 4;
    *(s16 *)((u8 *)obj + 0x72) = 8;
    *(u8 *)((u8 *)obj + 0xA) = 17;
    layer = D_800A53A7;
    *(volatile s32 *)&obj->unk84 = 0;
    *(volatile s32 *)&obj->unk88 = 0;
    *(volatile s32 *)&obj->unk8C = 0;
    *(s8 *)((u8 *)obj + 0xF) = layer + 1;
    obj->unk44->h.i = D_800A53DC[1];
    obj->unk4++;
}

/* Start a 128-tick rotation and descent when the player enters substate 5. */
void func_8011E8D0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_800A5398.unk5 == 5) {
            obj->unk20 = 128;
            obj->unk5++;
        }
        break;
    case 1:
        obj->unk8C += 32;
        obj->y.h.i += 2;
        if (--obj->unk20 == 0) {
            obj->unk4 = 2;
            obj->unk5 = 0;
        }
        break;
    }
}

/* Initialize the sprite, then rotate and lower it before release. */
void func_8011E958(Obj *obj) {
    u8 layer;

    switch (obj->unk4) {
    case 0:
        if (obj->unk3 != 0) break;
        /* Scalar bounds and volatile clears preserve the player layer load order. */
        *(s16 *)((u8 *)obj + 0x6C) = 88;
        *(s16 *)((u8 *)obj + 0x6E) = 96;
        *(s16 *)((u8 *)obj + 0x70) = 4;
        *(s16 *)((u8 *)obj + 0x72) = 8;
        *(u8 *)((u8 *)obj + 0xA) = 17;
        layer = D_800A53A7;
        *(volatile s32 *)&obj->unk84 = 0;
        *(volatile s32 *)&obj->unk88 = 0;
        *(volatile s32 *)&obj->unk8C = 0;
        *(s8 *)((u8 *)obj + 0xF) = layer + 1;
        obj->unk44->h.i = D_800A53DC[1];
        obj->unk4++;
        break;
    case 1:
        func_80022C08(obj, 90);
        switch (obj->unk5) {
        case 0:
            if (D_800A5398.unk5 == 5) {
                obj->unk20 = 128;
                obj->unk5++;
            }
            break;
        case 1:
            obj->unk8C += 32;
            obj->y.h.i += 2;
            if (--obj->unk20 == 0) {
                obj->unk4 = 2;
                obj->unk5 = 0;
            }
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern void *D_8013A494, *D_8013A498;
extern u8 D_800A5401;

/* Animate the paired objects and advance the event once the player is ready. */
void func_8011EAEC(Obj *obj) {
    s16 offset;

    switch (obj->unk6) {
    case 0: {
        Obj *child;
        s16 start;
        s16 end;
        Fix32 *position;

        obj->unk69 = 0;
        obj->unk24 = D_8013A494;
        func_800229FC(obj);
        child = *(Obj *volatile *)&obj->unk90;
        start = *(volatile s16 *)&obj->y.h.i;
        end = *(volatile s16 *)&obj->y.h.i;
        position = *(Fix32 *volatile *)&obj->unk40;
        obj->unk88 = 256;
        obj->unk7C = start;
        obj->unk7E = end;
        child->unk40->h.i = position->h.i - 6;
        obj->unk6++;
        /* Fall through. */
    }
    case 1:
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        func_80022A50(obj->unk90);
        func_80022A50(obj);
        if (*(u16 *)&D_800A5398.unk4 == 5 && D_800A5401 && D_800A5403) {
            obj->unk6 = 2;
            obj->unk20 = 40;
        }
        break;
    case 2:
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        func_80022A50(obj);
        func_80022A50(obj->unk90);
        if (obj->unk69) {
            /* Retain the child pointer until the animation call. */
            register Obj *child __asm__("$6") = obj->unk90;

            child->unk24 = D_8013A498;
            func_800229FC(child);
            D_800A5403 = 0;
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 3: {
        /* Keep the position sum in v0 for the store before the bounds check. */
        register s16 y __asm__("$2");
        s16 next;
        s16 limit;

        func_80022A50(obj);
        if ((obj->unk88 += 4) > 512) {
            obj->unk88 = 512;
        }
        offset = func_8002293C((u8)obj->unk88, 4);
        if (offset < 0) {
            offset = -offset;
        }
        y = *(volatile s16 *)&obj->unk7C + offset;
        next = *(volatile s16 *)&obj->unk7C + 1;
        obj->unk7C = next;
        *(volatile s16 *)&obj->y.h.i = y;
        limit = obj->unk7E;
        if (next < limit) {
            y = *(volatile s16 *)&obj->y.h.i;
            obj->unk7C = limit;
            obj->unk6 = 2;
            obj->unk7E = y + 16;
        }
        break;
    }
    }
}
