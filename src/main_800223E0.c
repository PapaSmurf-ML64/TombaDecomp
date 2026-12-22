#include "common.h"
#include "agentC_script.h"

extern s32 D_8007912C[];
extern u8 D_80077FA8;
s32 func_80020778(s16);
extern s32 func_80020EEC(s32, s32);
s32 func_80021D70(s32);
extern void func_80021340(void);
extern void func_8006E048(void);
extern void SsEnd(void);
extern void SpuSetKey(s32, s32);
extern void SsSeqSetVol(s16, s16, s16);
extern u8 D_8007775C[];
extern s16 D_80078F80[];
extern u8 D_800791A0[][8];
extern s32 SpuReserveReverbWorkArea(s32);
extern s32 SpuSetReverbDepth(void *);
extern u32 SpuSetReverbVoice(s32, u32);
extern s32 func_8001FF28(s32);
extern s16 D_800A3030[];
extern s16 D_800A2790, D_8009B074, D_8009B078;
extern u8 D_1F8001CF;
extern void func_8001758C(void);
extern u8 D_800778E4[], D_800778E5[];
extern Frame8 *D_80077AEC[];
typedef struct { s32 a, b; } IntPair;
extern IntPair D_8009E748[];
extern s32 D_1F800298, D_1F8002AC, D_1F800200;
extern s32 D_80078EB0[];
extern u16 D_800A2818, D_8009C9F8;
/* Keep the transition flag and mode stores ordered. */
extern volatile u8 D_800A3941;
extern volatile u16 D_800A3952, D_800A3956;
extern u16 D_800A3954;
extern u16 D_1F8003B8, D_1F8003BA;
extern u8 D_8009E438[];
extern s16 D_800A3050[], D_8009BC48[];
extern s16 D_8009BC28[];
extern u8 D_800B3188[], D_800C3188[], D_800D3188[], D_800D5188[];

extern u8 D_8009BCDC, D_8009BCCF;
void func_800223A0(s32);
void func_800222B8(s32, s32);
void func_80020FAC(void);
s32 func_800E9438(void);

extern u16 D_1F8001FE;
#ifdef VERSION_JP
extern u16 D_8009C958;
extern u16 D_8009EB52;
#endif

/* Save the button masks and record new presses and releases. */
void func_800223E0(void) {
#ifdef VERSION_JP
    D_8009C9DC = D_8009C9D8[0];
    D_8009C9DE = D_8009C9D8[1];
    D_8009C9D8[0] = *(volatile u16 *)D_8009EB58;
    D_8009C9D8[1] = ((volatile u16 *)D_8009EB58)[1];
    D_1F8001FC = ~D_8009C9DC & D_8009C9D8[0];
    D_8009C958 = ~(u16)D_8009C9DE & D_8009C9D8[1];
    D_1F8001FE = ~D_8009C9D8[0] & D_8009C9DC;
    D_8009EB52 = ~D_8009C9D8[1] & (u16)D_8009C9DE;
#else
    volatile u16 *held = D_8009C9D8;
    s32 pressed;
    s32 current;

    D_8009C9DC = *held;
    D_8009C9DE = D_8009C9DA;
    *held = func_80028D70(0);
    pressed = ~D_8009C9DC & *held;
    /* Refer to the array directly to reload the mask before storing the presses. */
    current = D_8009C9D8[0];
    D_1F8001FC = pressed;
    D_1F8001FE = ~current & D_8009C9DC;
    func_80028B34();
#endif
}

/* Set actor unk2E according to the integer X threshold. */
void func_80022474(Obj *a)
{
    Obj *b = a;
    if (((s16 *)a->unk40)[1] > D_1F80016A) {
        a->unk2E = 1;
    } else {
        b->unk2E = 0;
    }
}

/* Return whether the actor’s integer X exceeds D_1F80016A. */
s32 func_800224B0(Obj *a) { return ((s16 *)a->unk40)[1] > D_1F80016A; }

/* Play sound x if p[1] is set. */
void func_800224CC(u8 *p, s32 x) { if (p[1]) func_8001FFE8(x); }

/* Spawn a type-3 effect actor with kind a and position (b,c,d). */
void func_800224FC(u8 a, s16 b, s16 c, s16 d)
{
    u8 *p = func_800183E4();
    if (p) {
        p[0] = 1;
        p[2] = 0xF;
        p[3] = a;
        *(s16 *)(p + 0x12) = b;
        *(s16 *)(p + 0x16) = c;
        *(s16 *)(p + 0x1A) = d;
    }
}

/* Linear congruential RNG (seed*0x41C64E6D+12345), returns 16-bit value. */
u16 func_80022570(void) { D_1F800200 = D_1F800200 * 0x41C64E6D + 0x3039; return (D_1F800200 / 65536) & 0xFFFF; }

/* Move actor X and Y by velocity table entry i. */
void func_800225B0(Obj *a, u16 i)
{
    Pair16 *p = (Pair16 *)a->unk28 + i;
    Fix32 *x = a->unk40;
    s32 v;
    v = p->unk0 << 8; x->w += v;
    v = p->unk2 << 8; a->y.w += v;
}

/* Move actor Y by velocity table entry i. */
void func_800225F0(Obj *a, u16 i) { Pair16 *p = (Pair16 *)a->unk28 + i; a->y.w += p->unk2 << 8; }

/* Move actor X by velocity table entry i. */
void func_80022618(Obj *a, u16 i) { Pair16 *p = (Pair16 *)a->unk28 + i; a->unk40->w += p->unk0 << 8; }

/* Move actor X and Y by velocity table entry unk2E. */
void func_80022644(Obj *a)
{
    Pair16 *p = (Pair16 *)a->unk28 + a->unk2E;
    Fix32 *x = a->unk40;
    s32 v;
    v = p->unk0 << 8; x->w += v;
    v = p->unk2 << 8; a->y.w += v;
}

/* Move actor X by velocity table entry unk2E. */
void func_80022684(Obj *a) { Pair16 *p = (Pair16 *)a->unk28 + a->unk2E; a->unk40->w += p->unk0 << 8; }

/* Move actor Y by velocity table entry unk2E. */
void func_800226B0(Obj *a) { Pair16 *p = (Pair16 *)a->unk28 + a->unk2E; a->y.w += p->unk2 << 8; }

/* Move actor X and Y by entry unk2E of velocity table p. */
void func_800226D8(Obj *a, Pair16 *p)
{
    Fix32 *x = a->unk40;
    s32 v;
    p += a->unk2E;
    v = p->unk0 << 8; x->w += v;
    v = p->unk2 << 8; a->y.w += v;
}

/* Move actor X by entry unk2E of table p. */
void func_80022714(Obj *a, Pair16 *p) { p += a->unk2E; a->unk40->w += p->unk0 << 8; }

/* Set actor velocity (0x80/0x82) from angle/speed (sin/cos tables). */
void func_8002273C(Obj *a, s16 x, s16 y)
{
    s16 u = func_800229CC(x, y);
    s16 v = func_8002299C(x, y);
    a->unk80 = u;
    a->unk82 = v;
}

/* Set actor velocity (0x80/0x82) from angle/speed. */
void func_800227A4(Obj *a, s32 x, s32 y)
{
    s16 u = func_8002296C(x, y);
    s16 v = func_8002293C(x, y);
    a->unk80 = u;
    a->unk82 = v;
}

/* Set actor velocity (0x7C/0x7E) from angle/speed. */
void func_8002280C(Obj *a, s16 x, s16 y)
{
    s16 u = func_8002296C(x, y);
    s16 v = func_8002293C(x, y);
    a->unk7C = u;
    a->unk7E = v;
}

/* Apply velocity (0x80, 0x82) to actor position. */
void func_80022874(Obj *a) { a->unk40->w += a->unk80 << 8; a->y.w += a->unk82 << 8; }

/* Apply X velocity 0x80. */
void func_800228A4(Obj *a) { a->unk40->w += a->unk80 << 8; }

/* Apply Y velocity 0x82. */
void func_800228C0(Obj *a) { a->y.w += a->unk82 << 8; }

/* Apply velocity (0x7C, 0x7E) to actor position. */
void func_800228D8(Obj *a) { a->unk40->w += a->unk7C << 8; a->y.w += a->unk7E << 8; }

/* Apply X velocity 0x7C. */
void func_80022908(Obj *a) { a->unk40->w += a->unk7C << 8; }

/* Apply Y velocity 0x7E. */
void func_80022924(Obj *a) { a->y.w += a->unk7E << 8; }

/* (sin-ish table[a] * b) >> 12. */
s16 func_8002293C(s16 a, s16 b) { return (D_8007D788[a] * b * 16) >> 16; }

/* (table D_8007DB88[a] * b) >> 12. */
s16 func_8002296C(s16 a, s16 b) { return (D_8007DB88[a] * b * 16) >> 16; }

/* (table D_8007D988[a] * b) >> 12. */
s16 func_8002299C(s16 a, s16 b) { return (D_8007D988[a] * b * 16) >> 16; }

/* (table D_8007DB88[a] * b) >> 12. */
s16 func_800229CC(s16 a, s16 b) { return (D_8007DB88[a] * b * 16) >> 16; }

/* Reload the animation countdown from the current frame. */
void func_800229FC(Obj *a) { a->unk2C = ((Frame8 *)a->unk24)->unk6 & 0x3FFF; }

/* Reload the animation countdown from unk20. */
void func_80022A18(Obj *a) { a->unk2C = a->unk20; }

/* Step the animation pointer by n entries and reload the countdown. */
void func_80022A24(Obj *a, s16 n) { a->unk2C = ((Frame8 *)a->unk24)[n].unk6 & 0x3FFF; a->unk24 = (Frame8 *)a->unk24 + n; }

/* Step the animation using the duration stored in each frame. */
s32 func_80022A50(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            break;
        case 0x8000:
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Step the animation using the object's fixed frame duration. */
s32 func_80022B34(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            obj->unk2C = obj->unk20;
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            obj->unk2C = obj->unk20;
            break;
        case 0x8000:
            obj->unk2C = obj->unk20;
            return 1;
        case 0xC000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            obj->unk2C = obj->unk20;
            return 1;
        }
    }
    return 0;
}
