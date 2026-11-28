#include "common.h"

typedef struct { s16 unk0; s16 unk2; } Pair16;
typedef struct { u16 unk0; u16 unk2; u16 unk4; u16 unk6; } Frame8;
typedef struct { s32 unk0; } PosX;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x12];
    s32 unk14;
    u8 pad18[0x8];
    u16 unk20;
    u16 pad22;
    Frame8 *unk24;
    Pair16 *unk28;
    u16 unk2C;
    u16 unk2E;
    u8 pad30[0x10];
    PosX *unk40;
    u8 pad44[0x38];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 unk82;
} Actor;

extern u8 D_8009C10C[];
extern s16 D_8007D788[], D_8007DB88[], D_8007D988[];
extern s32 D_8007912C[];
extern u8 D_80077FA8;
extern u8 D_1F8001CE;
extern s16 D_1F80016A;
extern void func_80020778(s32);
extern s32 func_80020EEC(s32, s32);
extern void func_80021D70(s32);
extern void func_80021340(void);
extern void func_80017154(s32, void *);
extern s32 func_8001FFE8(s32);
extern void func_8006E048(void);
extern void SsEnd(void);
extern void SpuSetKey(s32, s32);
extern void SsSeqSetVol(s16, s16, s16);
extern s32 CdControl(s32, void *, void *);
extern s32 CdControlF(s32, void *);
extern u8 D_8007775C[];
extern s16 D_80078F80[];
extern u8 D_800791A0[][8];
extern void SpuReserveReverbWorkArea(s32);
extern void SpuSetReverbModeParam(void *);
extern void SpuSetReverb(s32);
extern void SpuSetReverbDepth(void *);
extern void SpuSetReverbVoice(s32, s32);
extern s32 func_8002299C(s16, s16), func_8002293C(s16, s16), func_8002296C(s16, s16), func_800229CC(s16, s16);
extern s32 func_8001FF28(s32);
extern s16 D_800A3030[];
extern u8 *func_800183E4(void);
extern s16 SsUtKeyOffV(s16);
extern s16 D_800A2790, D_8009B074, D_8009B078;
typedef struct { u8 pad0[0x4A]; u16 unk4A; u16 unk4C; u16 unk4E; } Ctx1D4;
extern Ctx1D4 *D_1F8001D4;
extern u8 D_1F8001CF;
extern void func_8001758C(void);
extern s32 func_80020058(s32, s32);
extern u8 D_800778E4[], D_800778E5[];
extern Frame8 *D_80077AEC[];
typedef struct { s32 a, b; } IntPair;
extern IntPair D_8009E748[];
extern s32 D_1F80029C, D_1F800298, D_1F8002AC, D_1F800200;
extern s32 D_80078EB0[];
extern u16 D_800A2818, D_8009C9F8;
extern u16 D_8009BCC8, D_8009BCCA, D_8009EBA0;
extern u8 *D_80077084[];
extern u8 D_8009D6DD, D_8009D6DE, D_8009D6DF, D_8009E3ED, D_8009E3EE, D_8009E3EF;
extern u8 D_800A3940, D_800A3941;
extern u16 D_800A3952, D_800A3954, D_800A3956;
extern u16 D_1F8003B8, D_1F8003BA;
extern u8 D_8009E438[];
extern s16 D_8009BC28[];
extern u8 D_800B3188[], D_800C3188[], D_800D3188[], D_800D5188[];

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001A774);

extern void func_8001A9F0(void), func_8001AC00(void), func_8001D2F0(void), func_8001D480(void);
void func_8001A954(void)
{
    switch (D_1F8001D4->unk4A) {
    case 0: func_8001A9F0(); break;
    case 1: func_8001AC00(); break;
    case 2: func_8001D2F0(); break;
    case 3: func_8001D480(); break;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001A9F0);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001AC00);

void func_8001AD1C(void) { D_1F8001D4->unk4E++; func_8001758C(); D_1F8001CF = 0; }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001AD58);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001B0A4);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001B2B4);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001B5A8);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001B780);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001B944);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001BB1C);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001BF90);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001C104);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001C2E8);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001C434);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001C618);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001C75C);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001C940);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001CA84);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001CB54);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001CE80);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001CF7C);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001CFCC);

void func_8001D29C(void)
{
    D_1F8001CF = 1;
    D_8009D6DD = 0; D_8009D6DE = 0; D_8009D6DF = 0;
    D_8009E3ED = 0; D_8009E3EE = 0; D_8009E3EF = 0;
    D_1F8001D4->unk4A = 3;
    D_1F8001D4->unk4C = 0;
}

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001D2F0);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001D480);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001D610);

void func_8001D668(u16 a, u16 b, u16 c)
{
    D_800A3952 = a; D_800A3954 = b; D_800A3956 = c;
    D_800A3940 = 0;
    D_1F8001D4->unk4C = 3; D_1F8001D4->unk4E = 0;
    func_80020058(10, 10);
}

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001D6C0);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001DE24);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001DFD4);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001E118);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001E220);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001E31C);

u8 func_8001E3D8(s32 i) { return D_8009C10C[i]; }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001E3EC);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001EA40);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001ECD8);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001EFE8);

void func_8001F158(s16 i)
{
    if (CdControl(2, D_800791A0[D_80078F80[D_8007775C[i]]], 0))
        CdControlF(0x15, 0);
}

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001F1C0);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001F4D4);

typedef struct {
    u8 *unk0; u8 *unk4; s32 unk8; u8 *unkC; u8 *unk10; s32 unk14;
    s16 unk18, unk1A; u8 pad1C[4]; s16 unk20, unk22; u8 pad24[0xC]; s16 unk30, unk32; s32 unk34;
} SndBuf;
void func_8001F5D0(SndBuf *b, s16 x, s16 y, s16 z, s32 w)
{
    b->unk0 = D_800B3188;
    b->unk4 = D_800C3188;
    b->unkC = D_800D3188;
    b->unk10 = D_800D5188;
    b->unk8 = 0;
    b->unk14 = 0;
    b->unk18 = x;
    b->unk1A = y;
    b->unk20 = z;
    b->unk34 = 0;
    b->unk30 = 0x10;
    b->unk32 = 0xE0;
    b->unk22 = w;
}

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001F634);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001F6D4);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001FAE4);

Frame8 *func_8001FCE4(u16 i) { return D_80077AEC[D_800778E4[i * 2]] + D_800778E5[i * 2]; }

s32 func_8001FD20(u16 v)
{
    if (D_8009E438[v] != 0) {
        D_8009BC28[v] = 15;
        return SsUtKeyOffV(v);
    }
    return -1;
}

s32 func_8001FD80(s32 x)
{
    switch (x & 0xF00) {
    case 0: D_800A2818 = x & 0xFF; break;
    case 0x100: D_8009C9F8 = x & 0xFF; break;
    }
    return 0;
}

extern s16 D_8009B084, D_8009B080, D_8009B088, D_8009B090;
s32 func_8001FDC4(s32 x)
{
    switch (x & 0xF00) {
    case 0:
        D_8009B084 = x & 0xFF;
        D_8009B080 = 1;
        break;
    case 0x100:
        x &= 0xFF;
        D_8009B088 = x;
        if (x >= 0x80) D_8009B088 = x | 0xFF00;
        break;
    case 0x200:
        D_8009B090 = x & 0xFF;
        break;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001FE60);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001FF28);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_8001FFE8);

s32 func_80020058(s32 id, s32 arg)
{
    s32 ch = func_8001FF28(id);
    if (ch == -1 || func_80020EEC((arg & 0xFF) | 0x8000, ch) == -1)
        return -1;
    if (func_80020EEC((id & 0x3FF) | 0x400, ch) != -1)
        D_800A3030[ch] = id;
    return ch;
}

s32 func_800200EC(s32 id, s32 arg)
{
    s32 ch = func_8001FF28(id);
    if (ch == -1 || func_80020EEC((arg & 0xFF) | 0x8100, ch) == -1)
        return -1;
    if (func_80020EEC((id & 0x3FF) | 0x800, ch) != -1)
        D_800A3030[ch] = id;
    return ch;
}

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020180);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020264);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020434);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_800204E0);

void func_8002059C(s32 x) { func_80020EEC((x & 0xFF) | 0x1000, x); }

extern s16 D_800A3050[], D_8009BC48[];
void func_800205C4(void)
{
    s32 i;
    for (i = 0x10; i < 0x18; i++) {
        if (D_8009E438[i]) {
            D_8009BC48[i - 0x10] = 15;
            D_800A3050[i - 0x10] = -1;
            SsUtKeyOffV(i);
        }
    }
}

void func_8002065C(void) { func_80020778(-1); }

void func_8002067C(s16 x) { func_80020778(x); }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_800206A0);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020778);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020AF0);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020C00);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020CB0);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020DDC);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020EEC);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80020FAC);

typedef struct { s32 mask; s32 mode; s16 l, r; s32 pad[3]; } RevAttr;
void func_800210A8(s32 mode, s16 depth)
{
    RevAttr r;
    r.mask = 7;
    r.mode = mode | 0x100;
    r.l = depth;
    r.r = depth;
    SpuReserveReverbWorkArea(1);
    SpuSetReverbModeParam(&r);
    SpuSetReverb(1);
    SpuSetReverbDepth(&r);
    SpuSetReverbVoice(1, 0xFFFF);
    SpuSetReverbVoice(0, 0xFF0000);
}

void func_80021110(void) { D_8009B074 = 1; SsSeqSetVol(D_800A2790, 0, 0); }

void func_80021148(void) { D_8009B074 = 0; SsSeqSetVol(D_800A2790, D_8009B078, D_8009B078); }

void func_80021180(void) { SpuSetKey(0, 0xFF0000); }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_800211A4);

void func_80021310(void) { D_80077FA8 = 0; SsEnd(); func_8006E048(); }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80021340);

s32 func_80021B7C(void) { return 0; }

void func_80021B84(s32 x, s32 y) { s32 i = D_1F80029C; D_8009E748[i].a = y; D_8009E748[i].b = x; D_1F80029C = (i + 1) & 0x7F; }

void func_80021BC4(s32 a, s32 i) { func_80021D70(D_8007912C[i]); }

void func_80021BF4(void) { D_1F8001CE = 0; func_80017154(2, func_80021340); }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80021C24);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80021CC8);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80021D70);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_800222B8);

void func_800223A0(s32 i) { func_80021D70(D_80078EB0[i]); D_1F8002AC = D_1F800298; }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_800223E0);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80022474);

s32 func_800224B0(Actor *a) { return ((s16 *)a->unk40)[1] > D_1F80016A; }

void func_800224CC(u8 *p, s32 x) { if (p[1]) func_8001FFE8(x); }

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

u32 func_80022570(void) { D_1F800200 = D_1F800200 * 0x41C64E6D + 0x3039; return (D_1F800200 / 65536) & 0xFFFF; }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_800225B0);

void func_800225F0(Actor *a, u16 i) { Pair16 *p = a->unk28 + i; a->unk14 += p->unk2 << 8; }

void func_80022618(Actor *a, u16 i) { Pair16 *p = a->unk28 + i; a->unk40->unk0 += p->unk0 << 8; }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80022644);

void func_80022684(Actor *a) { Pair16 *p = a->unk28 + a->unk2E; a->unk40->unk0 += p->unk0 << 8; }

void func_800226B0(Actor *a) { Pair16 *p = a->unk28 + a->unk2E; a->unk14 += p->unk2 << 8; }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_800226D8);

void func_80022714(Actor *a, Pair16 *p) { p += a->unk2E; a->unk40->unk0 += p->unk0 << 8; }

void func_8002273C(Actor *a, s16 x, s16 y)
{
    s16 u = func_800229CC(x, y);
    s16 v = func_8002299C(x, y);
    a->unk80 = u;
    a->unk82 = v;
}

void func_800227A4(Actor *a, s16 x, s16 y)
{
    s16 u = func_8002296C(x, y);
    s16 v = func_8002293C(x, y);
    a->unk80 = u;
    a->unk82 = v;
}

void func_8002280C(Actor *a, s16 x, s16 y)
{
    s16 u = func_8002296C(x, y);
    s16 v = func_8002293C(x, y);
    a->unk7C = u;
    a->unk7E = v;
}

void func_80022874(Actor *a) { a->unk40->unk0 += a->unk80 << 8; a->unk14 += a->unk82 << 8; }

void func_800228A4(Actor *a) { a->unk40->unk0 += a->unk80 << 8; }

void func_800228C0(Actor *a) { a->unk14 += a->unk82 << 8; }

void func_800228D8(Actor *a) { a->unk40->unk0 += a->unk7C << 8; a->unk14 += a->unk7E << 8; }

void func_80022908(Actor *a) { a->unk40->unk0 += a->unk7C << 8; }

void func_80022924(Actor *a) { a->unk14 += a->unk7E << 8; }

s32 func_8002293C(s16 a, s16 b) { return (D_8007D788[a] * b * 16) >> 16; }

s32 func_8002296C(s16 a, s16 b) { return (D_8007DB88[a] * b * 16) >> 16; }

s32 func_8002299C(s16 a, s16 b) { return (D_8007D988[a] * b * 16) >> 16; }

s32 func_800229CC(s16 a, s16 b) { return (D_8007DB88[a] * b * 16) >> 16; }

void func_800229FC(Actor *a) { a->unk2C = a->unk24->unk6 & 0x3FFF; }

void func_80022A18(Actor *a) { a->unk2C = a->unk20; }

void func_80022A24(Actor *a, s16 n) { a->unk2C = a->unk24[n].unk6 & 0x3FFF; a->unk24 += n; }

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80022A50);

INCLUDE_ASM("asm/nonmatchings/main_8001A774", func_80022B34);
