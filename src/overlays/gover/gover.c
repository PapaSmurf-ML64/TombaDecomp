#include "common.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
    s16 h[12]; /* 0x20: 16.16 position/angle halves */
} GoverCam;
extern GoverCam D_1F8000C0;
typedef struct { s16 x, y, z, pad; } GoverSVec;
extern GoverSVec D_1F800060, D_1F800068;
extern void func_80024AEC(void *);
extern void ApplyMatrixSV(void *, void *, void *);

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
    func_80024AEC(&D_1F8000C0);
    D_1F8000C0.t[0] = -*p;
    D_1F8000C0.t[1] = -D_1F8000C0.h[3];
    D_1F8000C0.t[2] = -D_1F8000C0.h[5];
    D_1F800060.x = -D_1F8000C0.h[7];
    D_1F800060.y = -D_1F8000C0.h[9];
    D_1F800060.z = -D_1F8000C0.h[11];
    ApplyMatrixSV(&D_1F8000C0, &D_1F800060, &D_1F800068);
    D_1F8000C0.t[0] += D_1F800068.x;
    D_1F8000C0.t[1] += D_1F800068.y;
    D_1F8000C0.t[2] += D_1F800068.z;
}


typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} GoverMatrix;
typedef struct {
    GoverMatrix light;  /* 0x1F800118 */
    GoverMatrix color;  /* 0x1F800138 */
    u8 back[4];         /* 0x1F800158 */
    s16 ang[3];         /* 0x1F80015C */
} GoverLight;
typedef struct { s32 x, y, z, pad; } GoverVec;
extern GoverLight D_1F800118;
extern void SetFarColor(s32, s32, s32);
extern void SetBackColor(s32, s32, s32);
extern void SetColorMatrix(void *);
extern void RotMatrixX(s32, void *);
extern void RotMatrixY(s32, void *);
extern void ApplyMatrix(void *, void *, void *);

/* Sets up GTE lighting for the game-over scene: white light colour matrix,
   grey back colour, and a single light direction from angles (0x638, 0x800). */
void func_800E74F4(void)
{
    GoverSVec v;
    GoverVec out;
    GoverMatrix *m = &D_1F800118.light;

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


typedef struct {
    u8 unk0[2];
    u8 idx;    /* 0x02: letter index 0-7 */
    u8 unk3;   /* 0x03 */
    union {
        s32 w;
        struct { u8 state, step, sub, unk7; } b;
    } st;      /* 0x04 */
    u8 unk8[8];
    union { s32 w; struct { u16 lo; s16 hi; } h; } x; /* 0x10 */
    union { s32 w; struct { u16 lo; s16 hi; } h; } y; /* 0x14 */
    u8 unk18[2];
    s16 z;     /* 0x1A */
    u8 unk1C[4];
    s16 timer; /* 0x20 */
    u8 unk22[0xE];
    s32 vx;    /* 0x30 */
    s32 vy;    /* 0x34 */
    u8 unk38[0x46];
    s16 accel; /* 0x7E */
    u8 unk80[2];
    s16 vy2;   /* 0x82 */
    s32 rx;    /* 0x84 */
    s32 ry;    /* 0x88 */
    s32 rz;    /* 0x8C */
    u8 unk90[0x10];
    u8 *model; /* 0xA0 */
    u8 unkA4[0x30];
} GoverObj;

extern s16 D_800E7FF4[];
extern s16 D_800E8004[];

/* Probably moves a letter object toward its target slot: state 0 computes a
   velocity covering the distance in 24 frames and starts a hop, state 1
   integrates position with gravity. */
void func_800E7658(GoverObj *o)
{
    switch (o->st.b.sub) {
    case 0:
        o->vx = ((D_800E7FF4[o->idx] - o->x.h.hi) << 16) / 24;
        o->vy = ((D_800E8004[o->idx] - o->y.h.hi) << 16) / 24;
        o->accel = 0x200;
        o->vy2 = -0x1600;
        o->st.b.sub++;
        break;
    case 1:
        o->x.w += o->vx;
        o->y.w += o->vy;
        o->y.w += o->vy2 << 8;
        o->vy2 += o->accel;
        break;
    case 2:
        break;
    }
}


/* NONMATCHING notes: letter state machine; uses a jump table (jtbl_800E738C) and splat split its cases into fake functions func_800E783C..func_800E7A10. */
INCLUDE_ASM("asm/overlays/gover/nonmatchings/gover", func_800E7764);

INCLUDE_ASM("asm/overlays/gover/nonmatchings/gover", func_800E783C);

INCLUDE_ASM("asm/overlays/gover/nonmatchings/gover", func_800E7884);

INCLUDE_ASM("asm/overlays/gover/nonmatchings/gover", func_800E78B0);

INCLUDE_ASM("asm/overlays/gover/nonmatchings/gover", func_800E78F0);

INCLUDE_ASM("asm/overlays/gover/nonmatchings/gover", func_800E7960);

INCLUDE_ASM("asm/overlays/gover/nonmatchings/gover", func_800E7A10);

extern GoverObj D_800A5970[];
extern GoverMatrix D_1F800000, D_1F800020;
extern u8 *D_1F8001E0;
extern void RotMatrix(void *, void *);
extern void MulMatrix0(void *, void *, void *);
extern void ApplyRotMatrix(void *, void *);
extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern u8 *func_8002564C(void *, void *, void *);
extern u8 *func_80025810(void *, void *, void *);
extern u8 *func_80025A38(void *, void *, void *);
extern void func_80025C14(void *, void *, void *);

/* Draws the 8 game-over letter actors: builds each one's rotation/translation
   relative to the camera and renders its model through the four primitive
   passes. */
void func_800E7B00(void)
{
    s16 i;
    GoverObj *a;
    u8 *ot;
    u8 *p;

    for (i = 0; i < 8; i++) {
        a = &D_800A5970[i];
        func_80024AEC(&D_1F800020);
        D_1F800060.x = a->rx;
        D_1F800060.y = a->ry;
        D_1F800060.z = a->rz;
        RotMatrix(&D_1F800060, &D_1F800020);
        D_1F800068.x = a->x.h.hi;
        D_1F800068.y = a->y.h.hi;
        D_1F800068.z = a->z;
        MulMatrix0(&D_1F8000C0, &D_1F800020, &D_1F800000);
        ApplyRotMatrix(&D_1F800068, D_1F800000.t);
        D_1F800000.t[0] += D_1F8000C0.t[0];
        D_1F800000.t[1] += D_1F8000C0.t[1];
        D_1F800000.t[2] += D_1F8000C0.t[2];
        SetRotMatrix(&D_1F800000);
        SetTransMatrix(&D_1F800000);
        ot = D_1F8001E0 + 0x10;
        p = func_8002564C(a->model + 0x10, a->model + 0x14, ot);
        p = func_80025810(p, p + 4, ot);
        p = func_80025A38(p, p + 4, ot);
        func_80025C14(p, p + 4, ot);
    }
}


typedef struct {
    u8 unk0[0x4E];
    u16 state; /* 0x4E */
} GoverTask;
extern GoverTask *D_1F8001D4;
extern s32 *D_1F800334; /* loaded model file: count, then offsets */
extern s16 D_1F8001F4;
extern u8 *D_1F800164;
extern u8 D_800B3188[][0xC000];
extern void func_800E7764(GoverObj *, s32);

/* NONMATCHING notes: game-over entry 0 (setup camera/light/8 letter actors from model file D_1F800334, then update+draw); 8 words off: hoisted D_1F800334+4 lands in v0->a3 instead of a3 directly, and the in-loop reload is scheduled before the sw 0x4. */
INCLUDE_ASM("asm/overlays/gover/nonmatchings/gover", func_800E7CDC);

/* NONMATCHING notes: identical to func_800E7CDC but passes mode 1 to func_800E7764; same register issue. */
INCLUDE_ASM("asm/overlays/gover/nonmatchings/gover", func_800E7E68);
