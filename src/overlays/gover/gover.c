#include "common.h"


/* Probably sets up the game-over camera: reset base matrix, set offsets and
   translation = -(position) + R * -(offset). */
void func_800E73A4(void)
{
    s16 *p = &D_1F8000C0.h[1];
    *p = 0;
    D_1F8000C0.h[5] = -0x220;
    D_1F8000C0.h[7] = 0xA0;
    D_1F8000C0.h[3] = 0;
    D_1F8000C0.h[9] = -0x78;
    D_1F8000C0.h[11] = 0;
    func_80024AEC(&D_1F8000C0.mat);
    D_1F8000C0.mat.t[0] = -*p;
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


typedef struct { s32 x, y, z, pad; } GoverVec;
extern void SetFarColor(s32, s32, s32);
extern void SetBackColor(s32, s32, s32);
extern void SetColorMatrix(void *);
extern void ApplyMatrix(void *, void *, void *);

/* Sets up GTE lighting for the game-over scene: white light colour matrix,
   grey back colour, and a single light direction from angles (0x638, 0x800). */
void func_800E74F4(void)
{
    GteSVec v;
    GoverVec out;
    GteMatrix *m = &D_1F800118.light;

    func_80024AEC(&D_1F800118.color);
    D_1F800118.color.m[0][0] = 0x1000;
    D_1F800118.color.m[1][0] = 0x1000;
    D_1F800118.color.m[2][0] = 0x1000;
    D_1F800118.back[0] = 0x80;
    D_1F800118.back[1] = 0x80;
    D_1F800118.back[2] = 0x80;
    SetFarColor(0, 0, 0);
    SetBackColor(D_1F800118.back[0], D_1F800118.back[1], D_1F800118.back[2]);
    SetColorMatrix(&D_1F800118.color);
    D_1F800118.ang[0] = 0x638;
    D_1F800118.ang[1] = 0x800;
    D_1F800118.ang[2] = 0;
    func_80024AEC(m);
    RotMatrixX(D_1F800118.ang[0], m);
    RotMatrixY(D_1F800118.ang[1], m);
    v.x = 0;
    v.y = 0x1000;
    v.z = 0;
    ApplyMatrix(m, &v, &out);
    m->m[1][0] = 0;
    m->m[1][1] = 0;
    m->m[1][2] = 0;
    m->m[2][0] = 0;
    m->m[2][1] = 0;
    m->m[2][2] = 0;
    m->m[0][0] = out.x;
    m->m[0][1] = out.y;
    m->m[0][2] = out.z;
}



extern s16 D_800E7FF4[];
extern s16 D_800E8004[];

/* Probably moves a letter object toward its target slot: state 0 computes a
   velocity covering the distance in 24 frames and starts a hop, state 1
   integrates position with gravity. */
void func_800E7658(Obj *o)
{
    switch (o->substate2) {
    case 0:
        o->unk30 = ((D_800E7FF4[o->type] - o->x.h.i) << 16) / 24;
        o->unk34 = ((D_800E8004[o->type] - o->y.h.i) << 16) / 24;
        o->velY2 = 0x200;
        o->velY = -0x1600;
        o->substate2++;
        break;
    case 1:
        o->x.w += o->unk30;
        o->y.w += o->unk34;
        o->y.w += o->velY << 8;
        o->velY += o->velY2;
        break;
    case 2:
        break;
    }
}


extern s16 D_800E8014[], D_800E8024[];

/* Move one game-over letter through its hop, pause and fall or lighting fade. */
void func_800E7764(Obj *o, s32 mode) {
    u8 *red;

    switch (o->state) {
    case 0:
        o->state++;
        o->x.h.i = D_800E8014[o->type];
        o->y.h.i = D_800E8024[o->type];
        o->z.h.i = 0;
        o->unk84 = 0;
        o->unk88 = 0;
        o->rot = 0;
        o->timer = 24;
        o->subtype = o->type % 3;
        break;
    case 1:
        switch (o->substate) {
        case 0:
            if (--o->timer == -1) {
                o->timer = 8;
                o->substate++;
            } else {
                func_800E7658(o);
                o->z.h.i += 40;
            }
            break;
        case 1:
            if (--o->timer == -1) {
                o->timer = 12;
                o->substate++;
            }
            break;
        case 2:
            if (--o->timer == -1) {
                o->timer = 120;
                o->substate++;
            } else {
                o->z.h.i -= 80;
            }
            break;
        case 3:
            if (!mode) {
                if (--o->timer == -1) {
                    o->substate++;
                }
            } else if (*(s16 *)((u8 *)D_1F8001D4 + 0x5C) < 61) {
                o->substate += 2;
            }
            break;
        case 4:
            switch (o->subtype) {
            case 0:
                o->y.w += 0x50000;
                o->unk84 += 40;
                o->unk88 -= 56;
                break;
            case 1:
                o->y.w += 0x20000;
                o->unk84 += 64;
                o->unk88 += 32;
                break;
            case 2:
                o->y.w += 0x38000;
                o->unk84 += 56;
                o->unk88 += 40;
                break;
            }
            break;
        case 5:
            if (o->type == 0) {
                red = &D_1F800118.back[0];
                if (*red) {
                    *red -= 2;
                    D_1F800118.back[1] -= 2;
                    D_1F800118.back[2] -= 2;
                    SetBackColor(*red, D_1F800118.back[1], D_1F800118.back[2]);
                }
                if (D_1F800118.color.m[0][0] > 0) {
                    D_1F800118.color.m[0][0] -= 72;
                    D_1F800118.color.m[1][0] -= 72;
                    D_1F800118.color.m[2][0] -= 72;
                } else {
                    D_1F800118.color.m[0][0] = 0;
                    D_1F800118.color.m[1][0] = 0;
                    D_1F800118.color.m[2][0] = 0;
                }
                SetColorMatrix(&D_1F800118.color);
            }
            break;
        }
        break;
    case 2:
        break;
    }
}

extern void RotMatrix(void *, void *);
extern void SetTransMatrix(void *);
extern u8 *func_8002564C(void *, void *, void *);
extern u8 *func_80025810(void *, void *, void *);
extern u8 *func_80025A38(void *, void *, void *);

/* Draws the 8 game-over letter actors: builds each one's rotation/translation
   relative to the camera and renders its model through the four primitive
   passes. */
void func_800E7B00(void)
{
    s16 i;
    Obj *a;
    u8 *ot;
    u8 *p;

    for (i = 0; i < 8; i++) {
        a = (Obj *)D_800A5970[i];
        func_80024AEC(&D_1F800020);
        D_1F800060.x = a->unk84;
        D_1F800060.y = a->unk88;
        D_1F800060.z = a->rot;
        RotMatrix(&D_1F800060, &D_1F800020);
        D_1F800068.x = a->x.h.i;
        D_1F800068.y = a->y.h.i;
        D_1F800068.z = a->z.h.i;
        MulMatrix0(&D_1F8000C0.mat, &D_1F800020, &D_1F800000);
        ApplyRotMatrix(&D_1F800068, D_1F800000.t);
        D_1F800000.t[0] += D_1F8000C0.mat.t[0];
        D_1F800000.t[1] += D_1F8000C0.mat.t[1];
        D_1F800000.t[2] += D_1F8000C0.mat.t[2];
        SetRotMatrix(&D_1F800000);
        SetTransMatrix(&D_1F800000);
        ot = D_1F8001E0 + 0x10;
        p = func_8002564C(*(u8 **)((u8 *)a + 0xA0) + 0x10, *(u8 **)((u8 *)a + 0xA0) + 0x14, ot); /* 0xA0: model data (word over Obj's unkA2/unkA3 bytes) */
        p = func_80025810(p, p + 4, ot);
        p = func_80025A38(p, p + 4, ot);
        func_80025C14(p, p + 4, ot);
    }
}


extern u8 D_800B3188[][0xC000];

/* Set up the letter actors, then animate and draw them in mode 0. */
void func_800E7CDC(void) {
    s16 i;
    s32 *offsets;
    Obj *obj;

    switch (D_1F8001D4->step) {
    case 0: {
        s16 letter;

        func_800E73A4();
        func_800E74F4();
        offsets = (s32 *)D_1F800334;
        offsets++; /* Skip the count separately to keep the table in one register. */
        for (letter = 0; letter < 8; letter++) {
            obj = (Obj *)D_800A5970[letter];
            obj->type = letter;
            *(s32 *)((u8 *)obj + 4) = 0;
            *(u8 **)((u8 *)obj + 0xA0) = D_1F800334 + offsets[letter];
        }
        D_1F8001D4->step++;
        break;
    }
    case 1:
        for (i = 0; i < 8; i++) {
            func_800E7764((Obj *)D_800A5970[i], 0);
        }
        D_1F800164 = (u8 *)((u32)D_800B3188[D_1F8001F4] & 0xFFFFFF);
        func_800E7B00();
        break;
    }
}

/* Set up the letter actors, then animate and draw them in mode 1. */
void func_800E7E68(void) {
    s16 i;
    s32 *offsets;
    Obj *obj;

    switch (D_1F8001D4->step) {
    case 0: {
        s16 letter;

        func_800E73A4();
        func_800E74F4();
        offsets = (s32 *)D_1F800334;
        offsets++; /* Skip the count separately to keep the table in one register. */
        for (letter = 0; letter < 8; letter++) {
            obj = (Obj *)D_800A5970[letter];
            obj->type = letter;
            *(s32 *)((u8 *)obj + 4) = 0;
            *(u8 **)((u8 *)obj + 0xA0) = D_1F800334 + offsets[letter];
        }
        D_1F8001D4->step++;
        break;
    }
    case 1:
        for (i = 0; i < 8; i++) {
            func_800E7764((Obj *)D_800A5970[i], 1);
        }
        D_1F800164 = (u8 *)((u32)D_800B3188[D_1F8001F4] & 0xFFFFFF);
        func_800E7B00();
        break;
    }
}
