#include "common.h"
#include "agentS_obj.h"

extern void (*D_8007C59C[])(Obj *);
extern u8 D_8009BCA5;
extern u8 D_8009C356;

/* Update area zero: wait for the flag, start the area, then run the subtype handler and the area triggers. */
void func_801155C8(Obj *obj) {
    switch (obj->unk5) {
    case 0: {
        u8 *flag = &D_8009C10A;

        if (*flag) {
            if (func_8002AF44((u8 *)obj) & func_8002B664((u8 *)obj)) {
                *flag = 0;
            }
        } else {
            obj->unk3 = 0;
            obj->unk5++;
            D_8009BCA5 = 1;
            if (D_8009BCCA == 0 && D_8009BCEA == 5) {
                D_8009BCA2 = 1;
            }
        }
        break;
    }
    case 1:
        if (D_8009BCA2) {
            obj->unk5++;
        }
        func_8002A798((u8 *)obj);
        *((u8 *)obj + 0x3C) = 0;
        func_8002A31C((u8 *)obj);
        func_8002BB9C((u8 *)obj);
        break;
    case 2:
        D_8007C59C[obj->unk3](obj);
        if (D_8009C356 == 1 && D_800A543A == 2 && (u16)(D_1F80016A - 0xB44) < 0x60) {
            func_80029C80(0xB74);
            if (D_1F800172 > 0xBB8) {
                func_80029BD8((u8 *)obj, 1, 3);
                break;
            }
        }
        if (D_1F80016A < 0x4B0 && D_1F80016E >= -0x2CF) {
            func_80029BD8((u8 *)obj, 1, 0);
        } else if (D_1F800172 == 0xB40 && D_1F80016A >= 0x11D5 && D_1F80016E >= -0x1D5) {
            func_80029BD8((u8 *)obj, 1, 2);
        } else if ((u16)(D_1F80016A - 0x1050) < 0x20 && D_1F800172 < 0xAF0) {
            func_80029BD8((u8 *)obj, 1, 1);
        }
        if (D_1F800172 < 0xB36) {
            s16 *y = &D_1F8000F2;

            *y += 2;
            if (*(s16 *)((u8 *)obj + 0x32) < *y) {
                *y = *(s16 *)((u8 *)obj + 0x32);
            }
        }
        break;
    case 3:
        D_8007C59C[obj->unk3](obj);
        break;
    }
}

extern void (*D_8007C5B8[])(Obj *);
extern u8 D_8009C128;

/* Update the area NPC: run its callback, then drive camera locks, scrolls and dialogue by area and step. */
void func_801158F0(Obj *obj) {
    Obj *player = &D_800A5398;
    s16 *limit;
    s16 *scroll;
    s16 *offset;

    switch (obj->unk5) {
    case 0:
        if (D_8009BCA2) {
            obj->unk5++;
            obj->unk6 = 0;
            obj->unk3 = 0;
        }
        func_8002CEF8((u8 *)obj);
        break;
    case 1:
        D_8007C5B8[obj->unk3](obj);
        switch (D_8009BCCA) {
        case 1:
            switch (D_8009BCEA) {
            case 0:
                if (D_1F80016A >= 0x4B1 && D_1F80016E >= -0x59) {
                    obj->unk6 = 0;
                    func_80029BD8((u8 *)obj, 1, 0);
                    break;
                }
                switch (obj->unk6) {
                case 0:
                    if (D_1F80016A < 0x348) {
                        obj->unk6++;
                        D_8009BCA0.unk4 = 0;
                        D_8009BCA0.unk3D = 3;
                    }
                    if (((s16 *)obj->unk34)[1] < 0x3BC) {
                        ((s16 *)obj->unk34)[1] = 0x3BC;
                    }
                    break;
                case 1:
                    limit = (s16 *)obj->unk34;
                    if (limit[1] < 0x3BC) {
                        limit[1] = 0x3BC;
                    }
                    if (D_8009BCA0.unk3D == 1) {
                        obj->unk6++;
                    }
                    break;
                case 2:
                    if (D_1F80016A < 0x276) {
                        obj->unk6++;
                        D_8009BCA0.unk4 = 0;
                        D_8009BCA0.unk3D = 4;
                    }
                    goto clamp;
                case 3:
                    if (D_1F80016A < 200) {
                        if (D_8009C128 == 0) {
                            player->unk4 = 5;
                            player->unk5 = 0;
                            player->unk6 = 0;
                            obj->unk6++;
                        } else {
                            obj->unk6 = 0;
                            D_8009BCEA = 1;
                        }
                    }
                    goto clamp;
                case 4:
                    scroll = &D_1F8000EE;
                    if (--*scroll < D_800A38E4) {
                        *scroll = D_800A38E4;
                        *(s16 *)&obj->pad48[2] = 30;
                        obj->unk6++;
                    }
                    D_1F8000E6 -= 2;
                    if (D_1F8000F2 + D_1F8000E6 < -0x156) {
                        D_1F8000E6 = -0x156 - D_1F8000F2;
                        *(s16 *)&obj->pad48[2] = 30;
                        obj->unk6++;
                    }
                    break;
                case 5:
                    if (*(s16 *)&obj->pad48[2] != 0) {
                        (*(s16 *)&obj->pad48[2])--;
                        break;
                    }
                    offset = &D_1F8000E6;
                    *offset += 2;
                    if (*offset > 0) {
                        *offset = 0;
                        obj->unk6 = 0;
                        *(s16 *)&obj->pad48[2] = 0;
                        func_8001E220(0x1C, 0, 1);
                        D_8009BCEA = 1;
                    }
                    break;
                }
                break;
            case 1:
            case 2:
                if (D_800A543A == 2) {
                    if (D_1F80016A >= 0x71) {
                        func_80029C80(0x90);
                        D_8009BCEA = 1;
                    } else {
                        func_80029C80(0x48);
                        D_8009BCEA = 2;
                    }
                    if (D_1F800172 >= 0x3D) {
                        func_80029BD8((u8 *)obj, 1, (u8)D_8009BCEA);
                    }
                }
            clamp:
                if (((s16 *)obj->unk34)[1] > 0x1E0) {
                    ((s16 *)obj->unk34)[1] = 0x1E0;
                }
                break;
            }
            break;
        case 2:
            if (D_1F80016A >= 0x1C9 && D_1F80016E >= -0x39) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
            break;
        case 3:
            if (D_1F80016A < 20 && D_1F80016E >= -0x47) {
                func_80029BD8((u8 *)obj, 1, 0);
            } else if (D_1F80016A >= 0x129 && D_1F80016E >= -0x47) {
                obj->unk3 = 1;
                func_80029BD8((u8 *)obj, 1, 1);
            }
            break;
        case 4:
            if (D_1F80016A < 20 && D_1F80016E >= -0xDB) {
                func_80029BD8((u8 *)obj, 1, 0);
            } else if (D_1F80016A >= 0x12A && D_1F80016E >= -0x21) {
                func_80029BD8((u8 *)obj, 1, 1);
            }
            break;
        case 5:
            if (D_1F80016A < 20 && D_1F80016E >= -0x31) {
                func_80029BD8((u8 *)obj, 1, 0);
            } else if (D_1F80016A >= 0x12D && D_1F80016E >= -0xD3) {
                func_80029BD8((u8 *)obj, 1, 1);
            }
            break;
        }
        break;
    case 2:
        D_8007C59C[obj->unk3](obj);
        break;
    }
}

/* Set the camera offsets once, then rotate the view and set the camera translation from its position. */
void func_80115F20(u8 *o) {
    s32 *camera;

    if (o[5] == 0) {
        o[5]++;
        D_1F8000C0.h[3] = -0x42;
        *(s32 *)(o + 0x78) = 0x400;
        *(s32 *)(o + 0x7C) = -0x5A00;
        D_1F8000C0.h[5] = -0x164;
    }
    camera = (s32 *)&D_1F8000C0.h[8];
    *(s32 *)(o + 8) = **(s32 **)(o + 0x34) - (160 << 16);
    *(s32 *)(o + 12) = *camera + (120 << 16);
    *(s32 *)(o + 16) = **(s32 **)(o + 0x38);
    func_80024AEC(&D_1F8000C0.mat);
    RotMatrixY(*(s32 *)(o + 0x24) + (*(s32 *)(o + 0x7C) << 4) / 360, &D_1F8000C0.mat);
    RotMatrixX(*(s32 *)(o + 0x20) + (*(s32 *)(o + 0x78) << 4) / 360, &D_1F8000C0.mat);
    D_1F8000C0.mat.t[0] = -D_1F8000C0.h[1];
    D_1F8000C0.mat.t[1] = -D_1F8000C0.h[3];
    D_1F8000C0.mat.t[2] = -D_1F8000C0.h[5];
    D_1F800060.x = -D_1F8000C0.h[7];
    D_1F800060.y = -D_1F8000C0.h[9];
    D_1F800060.z = -D_1F8000C0.h[11];
    ApplyMatrixSV(&D_1F8000C0.mat, &D_1F800060, &D_1F800068);
    D_1F8000C0.mat.t[0] += D_1F800068.x;
    D_1F8000C0.mat.t[1] += D_1F800068.y;
    D_1F8000C0.mat.t[2] += D_1F800068.z;
}

void func_801155C8(Obj *obj);
void func_801158F0(Obj *obj);
void func_80115F20(u8 *obj);

/* Select the object update for the current area. */
void func_80116120(Obj *obj) {
    switch (D_8009BCCA) {
    case 0:
        func_801155C8(obj);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        func_801158F0(obj);
        break;
    case 6:
        func_80115F20((u8 *)obj);
        break;
    }
}

/* NONMATCHING notes: three camera-ranged part loops; best C (separate first/last locals per range, plain loops for the fixed and last ranges, an inline range helper for the other two) is 35/390 words off: in the middle two ranges the original keeps the start and loop index in separate registers and the no-offset camera branch swaps dividend and constant registers. */
INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011619C);

void RotMatrix(void *, void *);

/* Initialize the object matrix and set its rotation. */
void func_801167B4(Obj *obj) {
    GteSVec rotation;
    void *matrix = (u8 *)obj + 0x48;

    func_80024AEC(matrix);
    rotation.x = obj->unk84;
    rotation.y = obj->unk88;
    rotation.z = obj->unk8C;
    RotMatrix(&rotation, matrix);
}

/* Rotate the local offset by the parent's matrix and record the X and Y movement. */
void func_80116814(Obj *obj) {
    GteMatrix unused; /* Preserve the stack slot before the local vector. */
    GteSVec offset;
    Obj *parent = obj->unk90;
    GteMatrix *matrix = (GteMatrix *)obj->pad48;

    obj->x.h.i = matrix->t[0];
    obj->y.h.i = matrix->t[1];
    obj->z.h.i = matrix->t[2];
    func_80024AEC(matrix);
    offset.x = obj->unk30 >> 16;
    offset.y = obj->unk34 >> 16;
    offset.z = obj->unk38 >> 16;
    SetRotMatrix(parent->pad48);
    ApplyRotMatrix(&offset, matrix->t);
    matrix->t[0] += parent->x.h.i;
    matrix->t[1] += parent->y.h.i;
    matrix->t[2] += parent->z.h.i;
    obj->unk7C = matrix->t[0] - obj->x.h.i;
    obj->unk7E = matrix->t[1] - obj->y.h.i;
}

extern u32 D_8009BCB0;
extern u8 D_8009C3E6;
void func_80116B48(Obj *obj);
void func_80116C00(Obj *obj);
void func_80117098(Obj *obj);

/* Link the child chain to this object, then update its motion and rotation while active. */
void func_801168EC(Obj *obj) {
    u8 state = obj->unk4;
    Obj *child;
    GteSVec rotation;
    void *matrix;

    switch (state) {
    case 0:
        child = obj->unk94;
        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk6A = 0;
        obj->unk6B = 0;
        obj->unkA4 = 0;
        obj->unk5C = obj->x.h.i;
        *(s32 *)((u8 *)obj + 0x60) = obj->y.h.i;
        obj->unk64 = obj->z.h.i;
        while (child != NULL) {
            *(Obj **)((u8 *)child + 0xA8) = obj;
            if ((child->unk1C == 4 && child->unk90 != obj) || child->unk1C == 3) {
                child->unk90 = obj;
                child->unk30 = child->x.w - obj->x.w;
                child->unk34 = child->y.w - obj->y.w;
                child->unk38 = child->z.w - obj->z.w;
            }
            child = child->unk94;
        }
        obj->unk30 = obj->unk40->w;
        obj->unk34 = obj->y.w;
        obj->unk38 = obj->unk44->w;
        if (obj->unk2E == 2) {
            /* A plain pointer store keeps the second load after it. */
            *(Obj **)(D_8009BCB0 + 0x94) = obj;
            D_8009BCB4->unk94 = obj;
        } else {
            func_80117098(obj);
        }
        break;
    case 1:
        if (D_8009BCA0.unk2C == 32 || D_8009BCA2 != 1) {
            func_80022D3C(obj, 0xA0);
            func_80116B48(obj);
            func_80116C00(obj);
            matrix = (u8 *)obj + 0x48;
            func_80024AEC(matrix);
            rotation.x = obj->unk84;
            rotation.y = obj->unk88;
            rotation.z = obj->unk8C;
            RotMatrix(&rotation, matrix);
            if (obj->unk3 == 0 && D_8009BCA8 && D_8009BCA9 == 0x8A) {
                D_8009C3E6 = 1;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_80018828((PoolObj *)obj);
        break;
    }
}

/* Oscillate the rotation by reversing acceleration at the two velocity limits. */
void func_80116B48(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk80 = 128;
        obj->unk74 = -2;
        obj->unk7A = obj->unk80;
        ((s32 *)&obj->unkB4)[2] = 0;
        obj->unk7++;
        break;
    case 1: {
        s32 *work = (s32 *)&obj->unkB4;

        work[2] += obj->unk80;
        obj->unk80 += obj->unk74;
        if (obj->unk80 == obj->unk7A || obj->unk80 == -obj->unk7A) {
            /* Widen before negation to keep the signed load. */
            s32 acceleration = obj->unk74;
            obj->unk74 = -acceleration;
        }
        obj->unk8C = work[2] >> 8;
        break;
    }
    }
}

void func_80116C7C(Obj *obj);
void func_80116DEC(Obj *obj);
void func_80116F40(Obj *obj);

/* Dispatch the movement update by substate. */
void func_80116C00(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80116C7C(obj);
        break;
    case 1:
        func_80116DEC(obj);
        break;
    case 2:
        func_80116F40(obj);
        break;
    }
}


/* Play the requested sound pair and move vertically until the timer expires. */
void func_80116C7C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009C619) {
            if (obj->unk6A == 1) {
                obj->unk6 = 1;
                obj->unk20 = 32;
                obj->unk82 = 0x100;
                func_80020264(0x93, 1, 8, 120);
                func_8001FFE8(0x91);
            } else if (obj->unk6A == 2) {
                obj->unk6 = 2;
                obj->unk20 = 32;
                obj->unk82 = 0x100;
                func_80020264(0x94, 1, -8, 120);
                func_8001FFE8(0x92);
            }
        }
        break;
    case 1:
        obj->y.w -= obj->unk82 << 8;
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 2:
        obj->y.w += obj->unk82 << 8;
        if (--obj->unk20 == -1) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Move down for a timed interval, selecting the next step from the initial flags. */
void func_80116DEC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009C619 == 0) {
            obj->unk6 = 1;
            obj->unk6A = 3;
            obj->unk20 = 32;
            obj->unk82 = 256;
        } else {
            switch (obj->unk6A) {
            case 1:
                break;
            case 2:
                obj->unk6 = 2;
                obj->unk20 = 64;
                obj->unk82 = 256;
                func_80020264(0x94, 1, -8, 120);
                func_8001FFE8(0x92);
                break;
            }
        }
        break;
    case 1:
        obj->y.w += obj->unk82 * 256;
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    case 2:
        obj->y.w += obj->unk82 * 256;
        if (--obj->unk20 == -1) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Move up for a timed interval, selecting the next step from the initial flags. */
void func_80116F40(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009C619 == 0) {
            obj->unk6 = 1;
            obj->unk6A = 3;
            obj->unk20 = 32;
            obj->unk82 = 256;
        } else if (obj->unk6A == 2) {
            break;
        } else if (obj->unk6A == 1) {
            obj->unk6 = 2;
            obj->unk20 = 64;
            obj->unk82 = 256;
            func_80020264(0x93, 1, 8, 120);
            func_8001FFE8(0x91);
        }
        break;
    case 1:
        obj->y.w -= obj->unk82 * 256;
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    case 2:
        obj->y.w -= obj->unk82 * 256;
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    }
}

Obj *func_80117210(Obj *parent, s32 index);

/* Spawn the child group for this subtype, retaining two children of subtype 5. */
void func_80117098(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        func_80117210(obj, 0);
        break;
    case 1:
        func_80117210(obj, 1);
        func_80117210(obj, 2);
        func_80117210(obj, 3);
        break;
    case 2:
        func_80117210(obj, 4);
        func_80117210(obj, 5);
        func_80117210(obj, 6);
        func_80117210(obj, 7);
        break;
    case 4:
        func_80117210(obj, 8);
        func_80117210(obj, 9);
        break;
    case 5:
        D_8009BCB0 = (u32)func_80117210(obj, 10);
        D_8009BCB4 = func_80117210(obj, 11);
        func_80117210(obj, 12);
        break;
    case 8:
        func_80117210(obj, 13);
        func_80117210(obj, 14);
        func_80117210(obj, 15);
        func_80117210(obj, 16);
        func_80117210(obj, 17);
        func_80117210(obj, 18);
        break;
    case 9:
        func_80117210(obj, 19);
        break;
    case 10:
        func_80117210(obj, 20);
        break;
    case 11:
        func_80117210(obj, 21);
        func_80117210(obj, 22);
        break;
    }
}

extern u8 D_80129BC0[];
extern u8 D_80129BC1[];
extern u8 D_80129BC2[];
extern s16 D_80129BC4[];
extern s16 D_80129BC6[];

/* Spawn a type 0x1C object and record its parent-relative position for flag 1. */
Obj *func_80117210(Obj *parent, s32 index) {
    Obj *obj = func_80018354();

    if (!obj) {
        return 0;
    }
    obj->unk0 = 1;
    obj->unk1D = 0;
    obj->unk2 = 0x1C;
    obj->unk3 = D_80129BC0[index * 8];
    obj->unkC = D_80129BC1[index * 8];
    obj->unkA = 0;
    obj->unk2E = D_80129BC2[index * 8];
    obj->unkF = 0;
    obj->x.w = (u32)D_80129BC4[index * 4] << 16;
    obj->y.w = (u32)D_80129BC6[index * 4] << 16;
    obj->z.w = 2880 << 16;
    if (obj->unk2E == 1) {
        obj->unk30 = obj->x.w - parent->x.w;
        obj->unk34 = obj->y.w - parent->y.w;
        obj->unk38 = obj->z.w - parent->z.w;
    }
    obj->unk90 = parent;
    obj->unk94 = 0;
    return obj;
}

extern u8 D_80129C80[][6];
extern s16 D_80129C78[];
extern s16 D_80129C7A[];

/* Spawn an object at its preset position and save the offset from its parent. */
Obj *func_80117334(Obj *parent, s32 index) {
    Obj *obj = func_80023928(D_80129C80[index]);

    obj->unk2E = 0;
    obj->x.w = (u32)D_80129C78[index * 2] << 16;
    obj->y.w = (u32)D_80129C7A[index * 2] << 16;
    obj->z.w = 2880 << 16;
    obj->unk30 = obj->x.w - parent->x.w;
    obj->unk34 = obj->y.w - parent->y.w;
    obj->unk38 = obj->z.w - parent->z.w;
    obj->unk90 = parent;
    obj->unk94 = 0;
    return obj;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801173FC);

/* Set up the visible digits in a free display slot. Probably: a score popup. */
void func_80117790(s32 value, s16 x, s16 y, s16 z, s16 mode) {
    ScoreDisplay *o;
    ScoreDigit *digit;
    s32 i, count;
    s16 pos, top;

    func_80029548(value);
    for (i = 7; i >= 0; i--) {
        if (D_800A3348[i].unk0 == -1) {
            break;
        }
    }
    if (i < 0) {
        return;
    }
    o = func_800183E4();
    if (!o) {
        return;
    }
    o->obj.unk2 = 0;
    o->obj.unk0 = 1;
    o->obj.unkA = 4;
    o->obj.unk3C = D_1F8002D8;
    o->obj.unk1E = 21;
    o->obj.unkF = 5;
    o->obj.x.w = (u32)x << 16;
    o->obj.y.w = (u32)y << 16;
    o->obj.z.w = (u32)z << 16;
    /* Keep these stores after the three coordinates. */
    *(volatile u16 *)&o->obj.unk2C = 0;
    *(volatile u16 *)&o->obj.unk20 = mode;
    *(volatile u16 *)&o->display.slot = i;
    o->display.digits[0] = value / 100000 % 10;
    o->display.digits[1] = value / 10000 % 10;
    o->display.digits[2] = value / 1000 % 10;
    o->display.digits[3] = value / 100 % 10;
    o->display.digits[4] = value / 10 % 10;
    o->display.digits[5] = value % 10;
    if (mode == 1) {
        o->display.mode = 0;
    } else {
        o->display.mode = 1;
    }
    if (value < 1000) {
        o->obj.unk3 = 0;
    } else if (value < 10000) {
        o->obj.unk3 = 1;
    } else if (value < 20000) {
        o->obj.unk3 = 2;
    } else if (value < 50000) {
        o->obj.unk3 = 3;
    } else {
        o->obj.unk3 = 4;
    }
    o->display.clut = GetClut(528, 481);
    o->display.color = GetClut(528, 481 + o->obj.unk3);
    count = 0;
    pos = 0;
    top = 0;
    for (i = 0; i < 6; i++) {
        s32 offset = o->display.slot * sizeof(Unk3348);
        ScoreDigit *column = (ScoreDigit *)D_800A3348 + i;
        digit = (ScoreDigit *)(offset + (u32)column);
        digit->active = 0;
        if (o->display.digits[i] || count) {
            digit->delay = count * 4 + 1;
            digit->active = 1;
            digit->x = pos * 100;
            digit->y = top * 100;
            digit->endX = (pos + 8) * 100;
            digit->endY = (top + 8) * 100;
            digit->speedY = 0;
            digit->accelY = 0;
            digit->endSpeedY = 0;
            digit->endAccelY = 0;
            pos += 8;
            count++;
        }
    }
    digit = (ScoreDigit *)&D_800A3348[o->display.slot] + 6;
    D_800A37D0[0] = D_80012260;
    D_800AFF10 = D_800123F8;
    digit->active = 1;
    digit->delay = (count << 2) | 1;
    digit->x = count * 400;
    digit->y = -3200;
    digit->endX = count * 400;
    digit->endY = -3200;
}

extern void *D_8012D3CC;

/* Initialize the sprite, then release it after its animation finishes. */
void func_80117B88(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk5 = 0;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unk2E = 0;
        obj->unk1E = 9;
        obj->unk3C = D_1F8002C8[3];
        obj->unk24 = D_8012D3CC;
        func_800229FC(obj);
        break;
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

/* Spawn a type 0x26 object at its fixed starting position. */
void func_80117C60(void) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *x = obj->unk40;
        Fix32 *z;

        obj->unk0 = 1;
        obj->unk2 = 0x26;
        x->w = 0x7430000;
        z = obj->unk44;
        obj->y.w = (s32)0xFCC00000;
        z->w = 0xB540000;
        obj->unk3 = 0;
        obj->unkC = 0;
    }
}

extern s16 D_80129E08[][8];

/* Copy four coordinate pairs for the current frame and clear the third components. */
void func_80117CC0(Obj *obj) {
    s16 *coords = (s16 *)&obj->unkB4;

    coords[0] = D_80129E08[*(u16 *)obj->unk24][0];
    coords[1] = D_80129E08[*(u16 *)obj->unk24][1];
    coords[2] = 0;
    coords[4] = D_80129E08[*(u16 *)obj->unk24][2];
    coords[5] = D_80129E08[*(u16 *)obj->unk24][3];
    coords[6] = 0;
    coords[8] = D_80129E08[*(u16 *)obj->unk24][4];
    coords[9] = D_80129E08[*(u16 *)obj->unk24][5];
    coords[10] = 0;
    coords[12] = D_80129E08[*(u16 *)obj->unk24][6];
    coords[13] = D_80129E08[*(u16 *)obj->unk24][7];
    coords[14] = 0;
}

extern void *D_8012DD68[];

/* Copy the parent's position, link the child and reset its transform. */
static inline void attachChild(Obj *obj, Obj *child, s16 flags) {
    child->unk0 = 1;
    child->unk1D = obj->unk1D;
    child->unk1C = obj->unk1C;
    child->unk2 = obj->unk2;
    child->unk3 = obj->unk3;
    child->unk30 = 0;
    child->unk34 = 0;
    child->unk38 = 0;
    child->unk90 = obj;
    *child->unk40 = *obj->unk40;
    child->y = obj->y;
    *child->unk44 = *obj->unk44;
    child->unkA = obj->unkA;
    child->unk2E = flags;
    child->unkF = 0;
    child->unk84 = 0;
    child->unk88 = 0;
    child->unk8C = 0;
    child->unk5C = child->x.h.i;
    *(s32 *)child->pad60 = child->y.h.i;
    child->unk64 = child->z.h.i;
    child->unk4++;
}

/* Set up the animated object and allocate a child with the other frame. */
void func_80117DD0(Obj *obj) {
    Obj *child;
    u32 *model = &D_1F8002E8;

    obj->unk1E = 1;
    obj->unkD = 0;
    obj->unkE = 0;
    obj->unk3C = *model;
    obj->unk3 = 1;
    obj->unkC = 1;
    obj->unk24 = D_8012DD68[1];
    func_800229FC(obj);
    func_80117CC0(obj);
    obj->unk20 = 0;

    child = func_800183E4();
    if (child != NULL) {
        attachChild(obj, child, 1);
        child->unk1E = 1;
        child->unkD = 0;
        child->unkE = 0;
        child->unk3C = *model;
        child->unk3 = 0;
        child->unkC = 0;
        child->unk24 = D_8012DD68[0];
        func_80117CC0(child);
    }
}

extern void *D_8012DD90[];

/* Set the four sprite corners at a common depth. */
static inline void setCorners(Obj *obj, s16 left, s16 top, s16 right, s16 bottom) {
    s16 *coords = (s16 *)&obj->unkB4;

    coords[0] = left;
    coords[1] = top;
    coords[2] = 0;
    coords[4] = right;
    coords[5] = top;
    coords[6] = 0;
    coords[8] = left;
    coords[9] = bottom;
    coords[10] = 0;
    coords[12] = right;
    coords[13] = bottom;
    coords[14] = 0;
}

/* Set up two sprites with separate palettes and fixed corner coordinates. */
void func_80117F48(Obj *obj) {
    Obj *child;
    u32 *model = &D_1F8002E8;

    setCorners(obj, -32, -36, 16, 12);
    obj->unk1E = 11;
    obj->unkD = 1;
    obj->unk8 = GetClut(288, 481);
    obj->unkE = 0;
    obj->unk3C = *model;
    obj->unk3 = 1;
    obj->unk24 = D_8012DD90[2];
    obj->unk20 = 0;
    child = func_800183E4();
    if (child != NULL) {
        u32 childModel;
        void *frame;

        attachChild(obj, child, 0x81);
        child->unk1E = 11;
        child->unkD = 1;
        child->unk8 = GetClut(288, 494);
        child->unkE = 0;
        childModel = *model;
        child->unk3 = 0;
        frame = D_8012DD90[0];
        setCorners(child, -43, -76, 30, 12);
        child->unk3C = childModel;
        child->unk24 = frame;
    }
}

/* Count down from 60, then spawn two type-0x2C objects on opposite sides. */
void func_80118150(Obj *obj) {
    Obj *child;
    u8 step = obj->unk6;

    switch (step) {
    case 0:
        obj->unk6 = step + 1;
        obj->unk20 = 60;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        child = func_80018354();
        if (child != NULL) {
            child->unk0 = 1;
            child->unk2 = 0x2C;
            child->unk40->w = obj->unk40->w - (22 << 16);
            child->y = obj->y;
            child->unk44->w = obj->unk44->w - (26 << 16);
            child->unk3 = 1;
            child->unk8C = 0xC0;
        }
        child = func_80018354();
        if (child != NULL) {
            child->unk0 = 1;
            child->unk2 = 0x2C;
            child->unk40->w = obj->unk40->w + (14 << 16);
            child->y = obj->y;
            child->unk44->w = obj->unk44->w - (22 << 16);
            child->unk3 = 0;
            child->unk8C = 0x40;
        }
        obj->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801182CC);

void func_801182CC(Obj *obj);
void func_8011869C(Obj *obj);

/* Initialize and update the sprite pair, resuming from state 2 in mode 32. */
void func_80118500(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 step = obj->unk5;

        switch (step) {
        case 0:
            obj->unk5 = step + 1;
            break;
        case 1:
            obj->unk4 = state + 1;
            obj->unk5 = 0;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk5C = obj->x.h.i;
            *(s32 *)obj->pad60 = obj->y.h.i;
            obj->unk64 = obj->z.h.i;
            if (obj->unk2E & 0x80) {
                func_80117F48(obj);
            } else {
                func_80117DD0(obj);
            }
            break;
        }
        break;
    }
    case 1:
        if (D_8009BCA0.unk2C != 32 && D_8009BCA2 == 1) {
            obj->unk4 = state + 1;
            break;
        }
        func_80116814(obj);
        if (obj->unk2E & 0x80) {
            func_801182CC(obj);
        } else {
            func_80022E44(obj);
            if (obj->unk3 != 0) {
                func_8011869C(obj);
            }
        }
        break;
    case 2:
        if (D_8009BCA0.unk2C == 32) {
            obj->unk4 = state - 1;
        }
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Switch between three poses as the linked object's mode changes, playing a cue every 240 ticks. */
void func_8011869C(Obj *obj) {
    u8 mode;

    switch (obj->unk5) {
    case 0:
        switch (obj->unk6) {
        case 0:
            mode = (*(Obj **)((u8 *)obj + 0xA8))->unk6A;
            if (mode == 1) {
                obj->unk6 = 1;
                obj->unkC = 4;
                obj->unk24 = D_8012DD68[4];
                func_800229FC(obj);
                func_80117CC0(obj);
            } else if (mode == 2) {
                obj->unk6 = 2;
                obj->unkC = 9;
                obj->unk24 = D_8012DD68[9];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 1:
            if (func_80022A50(obj)) {
                obj->unk5 = 1;
                obj->unk6 = 0;
                obj->unkC = 2;
                obj->unk24 = D_8012DD68[2];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 2:
            if (func_80022A50(obj)) {
                obj->unk5 = 2;
                obj->unk6 = 0;
                obj->unkC = 3;
                obj->unk24 = D_8012DD68[3];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        }
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            mode = (*(Obj **)((u8 *)obj + 0xA8))->unk6A;
            if (mode == 1) {
                if (obj->unk1) {
                    func_80022A50(obj);
                    if (++obj->unk20 % 240 == 0) {
                        func_8001FFE8(0x91);
                    }
                }
            } else if (mode == 3) {
                obj->unk6 = 1;
                obj->unkC = 5;
                obj->unk24 = D_8012DD68[5];
                func_800229FC(obj);
                func_80117CC0(obj);
            } else if (mode == 2) {
                obj->unk6 = 2;
                obj->unkC = 6;
                obj->unk24 = D_8012DD68[6];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 1:
            if (func_80022A50(obj)) {
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unkC = 1;
                obj->unk24 = D_8012DD68[1];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 2:
            if (func_80022A50(obj)) {
                obj->unk5 = 2;
                obj->unk6 = 0;
                obj->unkC = 3;
                obj->unk24 = D_8012DD68[3];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        }
        break;
    case 2:
        switch (obj->unk6) {
        case 0:
            if ((*(Obj **)((u8 *)obj + 0xA8))->unk6A == 2 && obj->unk1) {
                func_80022A50(obj);
                if (++obj->unk20 % 240 == 0) {
                    func_8001FFE8(0x92);
                }
            }
            mode = (*(Obj **)((u8 *)obj + 0xA8))->unk6A;
            if (mode == 3) {
                obj->unk6 = 1;
                obj->unkC = 8;
                obj->unk24 = D_8012DD68[8];
                func_800229FC(obj);
                func_80117CC0(obj);
            } else if (mode == 1) {
                obj->unk6 = 2;
                obj->unkC = 7;
                obj->unk24 = D_8012DD68[7];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 1:
            if (func_80022A50(obj)) {
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unkC = 1;
                obj->unk24 = D_8012DD68[1];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 2:
            if (func_80022A50(obj)) {
                obj->unk5 = 1;
                obj->unk6 = 0;
                obj->unkC = 2;
                obj->unk24 = D_8012DD68[2];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        }
        break;
    }
}

extern void **D_80129EE8[];
extern u16 D_80129EF4[], D_80129EFC[];

/* Decode scale and rotation from the two nibbles of the sprite parameter. */
void func_80118ABC(Obj *obj) {
    u8 state = obj->unk4;
    u32 scale, rotation;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk1E = 10;
        obj->unkD = 1;
        obj->unk8 = ((D_80129EFC[obj->unk3] + obj->unkC) << 6) |
                    ((D_80129EF4[obj->unk3] >> 4) & 0x3F);
        obj->unk3C = D_1F8002C8[3];
        obj->unk24 = D_80129EE8[obj->unk3][0];
        scale = *(u8 *)&obj->unk6C >> 4;
        if (scale < 12) {
            obj->unk64 = 0x1000 + scale * 1024;
        } else {
            obj->unk64 = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->unk6C & 15;
        if (rotation < 8) {
            obj->unk8C = rotation * 4;
        } else {
            obj->unk8C = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        break;
    case 1:
        func_80022D3C(obj, 200);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}
