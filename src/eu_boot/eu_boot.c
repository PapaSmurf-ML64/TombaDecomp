typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define NULL ((void *)0)

typedef struct {
    u8 b[7];
} Str7;

typedef struct {
    char *exe;
    u32 unk4;
} LangEntry;

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 unk0[8];
    s16 screen_x;
    s16 screen_y;
    s16 screen_w;
    s16 screen_h;
    u8 unk10[4];
} DispEnv; /* 0x14 */

typedef struct {
    u8 unk0[0x16];
    u8 dfe;
    u8 dtd;
    u8 isbg;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 unk1C[0x40];
} DrawEnv; /* 0x5C */

typedef struct {
    u32 ot[8];
    DispEnv disp;
    DrawEnv draw;
} Db; /* 0x90 */

typedef struct {
    s16 x, y;
    s16 u, v;
    s16 w, h;
    s16 tpage;
    s16 padE;
    s16 clut_x, clut_y;
} SpriteDesc; /* 0x14 */

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt; /* 0x14 */

typedef struct {
    u32 tag;
    u32 code[2];
} DrTPage; /* 0x0C */

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4; /* 0x28 */

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} PolyGT4; /* 0x34 */

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} PTag;

typedef struct {
    s16 phase;
    s16 pad;
} FlagWave;

#define setlen(p, _len) (((PTag *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((PTag *)(p))->code = (u8)(_code))
#define setSprt(p) setlen(p, 4), setcode(p, 0x64)
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2C)
#define setPolyGT4(p) setlen(p, 12), setcode(p, 0x3C)
#define setSemiTrans(p, abe) ((abe) ? (setcode(p, ((u8 *)(p))[7] | 2)) : (setcode(p, ((u8 *)(p))[7] & ~2)))
#define addPrim(ot, p) (((PTag *)(p))->addr = ((PTag *)(ot))->addr, ((PTag *)(ot))->addr = (u32)(p))

extern Str7 D_8001006C;
extern u8 D_800AE9D8[];
extern LangEntry D_8009597C[];
extern volatile u16 D_800B14F4;
extern Db D_800B11F0[2];
extern s16 D_800AF0A0;
extern Db *D_800B1514;
extern Db *D_800B151C;
extern u8 *D_800AF060;
extern s32 D_800B2FE4;
extern s32 D_800AF064;
extern s32 D_800B11EC;
extern s16 D_800959A0, D_800959A2, D_800959A4, D_800959A6, D_800959A8;
extern SpriteDesc D_800959AC[];
extern SpriteDesc D_800959E8, D_800959FC, D_80095A10, D_80095A24, D_80095A38;
extern SpriteDesc D_80095A4C, D_80095A60, D_80095A74, D_80095A88, D_80095A9C, D_80095AB0;
extern s16 D_80095AC4[];
extern s16 D_80095CC4[];
extern FlagWave D_800AEA60[];
extern u8 D_800AF0D0[];
extern u8 D_800296BC[];
extern u8 D_800796D0[];
extern u8 D_8008D8F0[];

extern void func_800123E0(void *, void *);
extern void func_8001306C(s32);
extern void func_8001B674(void);
extern void func_80026AA4(s32);
extern void func_80028DCC(s32);
extern void func_8001E548(void);
extern void func_80020C20(void);
extern void func_8001AB50(void);
extern void func_800123D0(void);
extern void func_800123C0(void *, u32, s32);
extern void func_800136C0(void *, s32, s32, s32);
extern void func_80013A34(void *, s32);
extern void func_80012674(void *, s32, s32, s32, s32);
extern void func_80012744(void *, s32, s32, s32, s32);
extern void func_80013DF8(void *);
extern void func_80013BA0(void *);
extern void func_80013B2C(void *);
extern void func_80013490(s32);
extern void func_8001A858(s32);
extern u16 func_80012850(s32, s32);
extern void func_80014438(void *, s32, s32, s32, s32);
extern void func_8001E29C(void);
extern void func_8001B60C(s32);
extern void func_8001AA5C(void);
extern void func_80013304(s32);
extern void func_80018150(void);
extern void func_800182A8(void);

extern void euBoot_SetupDisplayEnvs(u8, u8, u8);
extern void euBoot_DrawMenu(void);
extern void euBoot_SubmitSprite(SpriteDesc *, u8, s16);
extern void euBoot_DrawFlagBanner(SpriteDesc *, s32, s32, u8, s16);
extern void euBoot_ShowSplashScreen(void);
extern void euBoot_PadInit(void);
extern void euBoot_PadUpdate(void);
extern void euBoot_LoadTim(void *);
extern void euBoot_PlaySfx(s32);
extern void euBoot_SoundInit(void);

typedef struct {
    u32 mode;
    void *crect;
    void *caddr;
    void *prect;
    void *paddr;
} TimImage;

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} SfxParam;

typedef struct {
    u32 mask;
    s16 mvol_l;
    s16 mvol_r;
    u8 pad8[8];
    s16 cd_vol_l;
    s16 cd_vol_r;
    u8 pad14[4];
    s32 cd_mix;
} SpuAttr;

typedef struct {
    u32 mask;
    s32 mode;
    s16 depth_l;
    s16 depth_r;
    s32 delay;
    s32 feedback;
} SpuRevAttr;

extern u8 D_800B14D0[];
extern volatile u8 D_800B14D1;
extern volatile u16 D_800B14D2;
extern volatile u8 D_800B14D6;
extern volatile u8 D_800B14D7;
extern u16 D_800B11C0;
extern s16 D_800B11C2;
extern u8 D_800B11C4, D_800B11C5, D_800B11C6, D_800B11C7;
extern u8 D_800B11C8, D_800B11C9, D_800B11CA, D_800B11CB;
extern u16 D_800B10D0;
extern u16 D_800B11D0;
extern u16 D_800B11D4[];
extern SfxParam D_800AC2E4[];
extern s16 D_800B3874;
extern s16 D_800B2FE8;
extern s16 D_800AF068;
extern u8 D_800B2D30[];
extern SpuAttr D_800AF0A8;
extern u8 D_80096CD4[];
extern u8 D_800A5464[];
extern u8 D_800A6884[];
extern u8 D_800AB4C4[];
extern u8 D_80095EC4[];

extern void func_8001D624(void *, void *);
extern void func_8001B654(void);
extern void func_8001B7A0(s32, s32, s32);
extern void func_8001697C(void *);
extern void func_8001698C(void *);
extern void func_8001352C(s32);
extern void func_800137F0(void *, void *);
extern void func_80028F78(s32, u32);
extern void func_80022D24(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_8002238C(s32);
extern void func_8001E500(s32);
extern void func_8001E6F4(void);
extern void func_800223E0(void *, s32, s32);
extern void func_800225C0(s32);
extern void func_80026588(s32);
extern void func_80026598(s32);
extern void func_80029328(void *);
extern void func_80020FF8(void);
extern void func_800291D4(s32);
extern void func_80029174(void *, s32);
extern void func_8002922C(s32);
extern s16 func_80026698(void *, s32, s32);
extern void func_800265C8(s32);
extern void func_80028CE0(s32);
extern void func_80028318(void *);
extern void func_8002813C(s32);
extern void func_80028D30(void *);
extern void func_80028DA8(s32, u32);
extern s16 func_8001E724(void *, s32);
extern void func_80020D40(s32, s32);
extern void func_80022764(s32, s32, s32);
extern void func_80020BB0(s32, s32, s32);

/* Copy the selected language executable path, shut down subsystems, and chain-boot it. */
inline void euBoot_ExecLanguageMain(s32 lang) {
    u8 unused[0x40];

    *(Str7 *)D_800AE9D8 = D_8001006C;
    *(u16 *)0x1F8003DA = D_800B11C0;
    func_800123E0(D_800AE9D8, D_8009597C[lang].exe);
    func_8001306C(3);
    func_8001B674();
    func_80026AA4(1);
    func_8002813C(0);
    func_80028CE0(0);
    func_80028DCC(1);
    func_8001E548();
    func_80020C20();
    func_8001AB50();
    func_800123D0();
    func_800123C0(D_800AE9D8, 0x80200000, 0);
}

/* Reset pad buffers, configure display/draw environments, clear VRAM, and reset ordering tables. */
inline void euBoot_InitGfxAndPad(void) {
    Rect rect;

    D_800B14D2 = 0xFFFF;
    D_800B14F4 = 0xFFFF;
    euBoot_SetupDisplayEnvs(0, 0, 0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0xC0;
    rect.h = 0x100;
    func_800136C0(&rect, 0, 0, 0);
    func_80013A34(&D_800B11F0[0], 8);
    func_80013A34(&D_800B11F0[1], 8);
    D_800AF0A0 = 0;
    D_800B1514 = &D_800B11F0[0];
}

/* Configure double-buffered draw/display environments with the given background color. */
void euBoot_SetupDisplayEnvs(u8 r, u8 g, u8 b) {
    func_80012674(&D_800B11F0[0].draw, 0x180, 0x100, 0x140, 0x100);
    func_80012744(&D_800B11F0[0].disp, 0x2C0, 0x100, 0x140, 0x100);
    func_80012674(&D_800B11F0[1].draw, 0x2C0, 0x100, 0x140, 0x100);
    func_80012744(&D_800B11F0[1].disp, 0x180, 0x100, 0x140, 0x100);
    D_800B11F0[0].disp.screen_x = 4;
    D_800B11F0[0].disp.screen_y = 0x10;
    D_800B11F0[0].disp.screen_w = 0x100;
    D_800B11F0[0].disp.screen_h = 0x100;
    D_800B11F0[1].disp.screen_x = 4;
    D_800B11F0[1].disp.screen_y = 0x10;
    D_800B11F0[1].disp.screen_w = 0x100;
    D_800B11F0[1].disp.screen_h = 0x100;
    D_800B11F0[1].draw.isbg = 1;
    D_800B11F0[0].draw.isbg = 1;
    D_800B11F0[1].draw.dfe = 1;
    D_800B11F0[0].draw.dfe = 1;
    D_800B11F0[1].draw.dtd = 0;
    D_800B11F0[0].draw.dtd = 0;
    D_800B11F0[0].draw.r0 = r;
    D_800B11F0[0].draw.g0 = g;
    D_800B11F0[0].draw.b0 = b;
    D_800B11F0[1].draw.r0 = r;
    D_800B11F0[1].draw.g0 = g;
    D_800B11F0[1].draw.b0 = b;
    func_80013DF8(&D_800B11F0[0].disp);
    func_80013BA0(&D_800B11F0[0].draw);
}

/* Main EU language-selector boot launcher entry point and menu loop. */
void euBoot_Main(void) {
    s32 input_delay;
    s32 moved;

    func_8001E29C();
    func_80013490(0);
    func_8001B60C(1);
    func_8001AA5C();
    func_8001306C(0);
    func_80013304(0);
    func_80018150();
    func_800182A8();
    euBoot_PadInit();
    euBoot_InitGfxAndPad();
    euBoot_LoadTim(D_800296BC);
    euBoot_LoadTim(D_800796D0);
    euBoot_LoadTim(D_8008D8F0);
    euBoot_ShowSplashScreen();
    euBoot_SoundInit();
    func_80013490(1);
#ifdef VERSION_EU_31
    *(s16 *)0x1F8003D8 = 1;
#endif
    D_800B2FE4 = 0;
    D_800B11EC = 0;
#ifndef VERSION_EU_31
    *(s16 *)0x1F8003D8 = 0;
#endif
    D_800AF064 = 0x3E8;
    input_delay = 0x10;
    while (1) {
        func_80013A34(D_800B1514, 8);
        if (input_delay == 0) {
            euBoot_PadUpdate();
        } else {
            input_delay--;
            D_800B10D0 = 0;
            D_800B11D0 = 0;
            D_800B11D4[0] = 0;
        }
        moved = 0;
        if (D_800B10D0 & 0x80) {
            D_800AF064 = 0x3E8;
            switch (D_800B2FE4) {
            case 1:
                D_800B2FE4 = 0;
                moved = 1;
                break;
            case 2:
                D_800B2FE4 = 1;
                moved = 1;
                break;
            case 4:
                D_800B2FE4 = 3;
                moved = 1;
                break;
            }
        } else if (D_800B10D0 & 0x20) {
            D_800AF064 = 0x3E8;
            switch (D_800B2FE4) {
            case 0:
                D_800B2FE4 = 1;
                moved = 1;
                break;
            case 1:
                D_800B2FE4 = 2;
                moved = 1;
                break;
            case 3:
                D_800B2FE4 = 4;
                moved = 1;
                break;
            }
        }
        if (D_800B10D0 & 0x10) {
            D_800AF064 = 0x3E8;
            switch (D_800B2FE4) {
            case 3:
                D_800B2FE4 = 0;
                moved = 1;
                break;
            case 4:
                D_800B2FE4 = 1;
                moved = 1;
                break;
            }
        } else if (D_800B10D0 & 0x40) {
            D_800AF064 = 0x3E8;
            switch (D_800B2FE4) {
            case 0:
                D_800B2FE4 = 3;
                moved = 1;
                break;
            case 1:
                D_800B2FE4 = 4;
                moved = 1;
                break;
            case 2:
                D_800B2FE4 = 4;
                moved = 1;
                break;
            }
        } else if (D_800B10D0 & 0x4000) {
            euBoot_PlaySfx(1);
            euBoot_ExecLanguageMain(D_800B2FE4);
        }
        if (moved != 0) {
            euBoot_PlaySfx(0);
            D_800B11EC = 0;
        }
        if (--D_800AF064 == -1) {
            euBoot_PlaySfx(1);
            euBoot_ExecLanguageMain(D_800B2FE4);
        }
        D_800AF060 = (u8 *)((u32)(D_800AF0D0 + (D_800AF0A0 << 12)) & 0x00FFFFFF);
        euBoot_DrawMenu();
        func_8001A858(0);
        D_800AF0A0 ^= 1;
        D_800B151C = D_800B1514;
        D_800B1514 = &D_800B11F0[D_800AF0A0];
        func_80013DF8(&D_800B1514->disp);
        func_80013BA0(&D_800B1514->draw);
        func_80013B2C(&D_800B151C->ot[7]);
    }
}

/* Draw the background sprites, five language flags, and foreground prompt sprites. */
void euBoot_DrawMenu(void) {
    SpriteDesc *p = D_800959AC;

    while (p->x != -1) {
        euBoot_SubmitSprite(p++, 1, 0);
    }
    euBoot_DrawFlagBanner(&D_800959E8, 4, 0x38, D_800B2FE4 == 0, D_800959A0);
    euBoot_DrawFlagBanner(&D_800959FC, 0x68, 0x38, D_800B2FE4 == 1, D_800959A2);
    euBoot_DrawFlagBanner(&D_80095A10, 0xD0, 0x38, D_800B2FE4 == 2, D_800959A4);
    euBoot_DrawFlagBanner(&D_80095A24, 0x30, 0x98, D_800B2FE4 == 3, D_800959A6);
    euBoot_DrawFlagBanner(&D_80095A38, 0xA0, 0x98, D_800B2FE4 == 4, D_800959A8);
#ifdef VERSION_EU_31
    euBoot_SubmitSprite(&D_80095A4C, 0, 4);
    euBoot_SubmitSprite(&D_80095A60, 0, 4);
    euBoot_SubmitSprite(&D_80095A74, 0, 4);
    euBoot_SubmitSprite(&D_80095A88, 0, 4);
    euBoot_SubmitSprite(&D_80095A9C, 0, 4);
    euBoot_SubmitSprite(&D_80095AB0, 0, 4);
#else
    euBoot_SubmitSprite(&D_80095A4C, 0, 2);
    euBoot_SubmitSprite(&D_80095A60, 0, 2);
    euBoot_SubmitSprite(&D_80095A74, 0, 2);
    euBoot_SubmitSprite(&D_80095A88, 0, 2);
    euBoot_SubmitSprite(&D_80095A9C, 0, 2);
    euBoot_SubmitSprite(&D_80095AB0, 0, 2);
#endif
}

/* Build and submit a SPRT and accompanying DR_TPAGE primitive to the current ordering table. */
void euBoot_SubmitSprite(SpriteDesc *desc, u8 ot_idx, s16 clut_dy) {
    Sprt *sp = (Sprt *)D_800AF060;
    DrTPage *tp;

    setSprt(sp);
    sp->r0 = 0x80;
    sp->g0 = 0x80;
    sp->b0 = 0x80;
    setSemiTrans(sp, 0);
    sp->x0 = desc->x;
    sp->y0 = desc->y;
    sp->u0 = desc->u;
    sp->v0 = desc->v;
    sp->w = desc->w;
    sp->h = desc->h;
    sp->clut = func_80012850(desc->clut_x, desc->clut_y + clut_dy);
    addPrim(&D_800B1514->ot[ot_idx], sp);
    D_800AF060 += sizeof(Sprt);
    tp = (DrTPage *)D_800AF060;
    func_80014438(tp, 0, 0, desc->tpage, 0);
    addPrim(&D_800B1514->ot[ot_idx], tp);
    D_800AF060 += sizeof(DrTPage);
}

/* Draw a language flag: darkened flat quad when unselected, or 12-strip waving Gouraud banner when selected. */
void euBoot_DrawFlagBanner(SpriteDesc *desc, s32 x, s32 y, u8 selected, s16 clut_dy) {
    if (!selected) {
        PolyFT4 *p = (PolyFT4 *)D_800AF060;

        setPolyFT4(p);
        p->r0 = 0x30;
        p->g0 = 0x30;
        p->b0 = 0x30;
        setSemiTrans(p, 0);
        p->x0 = desc->x;
        p->y0 = desc->y;
        p->x1 = p->x0 + 0x50;
        p->y1 = p->y0;
        p->x2 = p->x0;
        p->y2 = desc->y + 0x38;
        p->x3 = p->x1;
        p->y3 = p->y2;
        p->u0 = desc->u;
        p->v0 = desc->v;
        p->u1 = p->u0 + (u8)desc->w;
        p->v1 = p->v0;
        p->u2 = p->u0;
        p->v2 = p->v0 + (u8)desc->h;
        p->u3 = p->u1;
        p->v3 = p->v2;
        p->clut = func_80012850(desc->clut_x, desc->clut_y + clut_dy);
        p->tpage = desc->tpage;
        addPrim(&D_800B1514->ot[0], p);
        D_800AF060 += sizeof(PolyFT4);
    } else {
        switch (D_800B11EC) {
        case 0:
            {
                s32 i;
                s32 phase = 0xC2;

                for (i = 12; i >= 0; i--) {
                    D_800AEA60[i].phase = phase;
                    phase -= 0x10;
                }
                D_800B11EC++;
            }
        case 1:
            {
                s32 i;
                s32 cur_x = x;
                s32 cur_y = y;
                s16 u = desc->u;
                s16 v = desc->v;

                for (i = 0; i < 12; i++) {
                    s32 s0 = D_80095AC4[D_800AEA60[i].phase];
                    s32 s1 = D_80095AC4[D_800AEA60[i + 1].phase];
                    s32 c0 = D_80095CC4[D_800AEA60[i].phase];
                    s32 c1 = D_80095CC4[D_800AEA60[i + 1].phase];
                    s32 col0, col1;
                    PolyGT4 *p = (PolyGT4 *)D_800AF060;

                    col0 = (u32)c0 >> 7;
                    col1 = (u32)c1 >> 7;
                    col0 += 0x60;
                    col1 += 0x60;
                    setPolyGT4(p);
                    p->r0 = col0;
                    p->g0 = col0;
                    p->b0 = col0;
                    p->r2 = col0;
                    p->g2 = col0;
                    p->b2 = col0;
                    p->r1 = col1;
                    p->g1 = col1;
                    p->b1 = col1;
                    p->r3 = col1;
                    p->g3 = col1;
                    p->b3 = col1;
                    setSemiTrans(p, 0);
                    p->x0 = cur_x;
                    p->y0 = cur_y - ((s0 * 2) >> 12);
                    p->x1 = cur_x + 9;
                    p->y1 = cur_y - ((s1 * 2) >> 12);
                    p->x2 = cur_x;
                    p->y2 = cur_y + 0x47 - ((s0 * 2) >> 12);
                    p->x3 = cur_x + 9;
                    p->y3 = cur_y + 0x47 - ((s1 * 2) >> 12);
                    p->u0 = u;
                    p->v0 = v;
                    p->u1 = u + 9;
                    p->v1 = v;
                    p->u2 = u;
                    p->v2 = v + 0x47;
                    p->u3 = u + 9;
                    p->v3 = v + 0x47;
                    p->clut = func_80012850(desc->clut_x, desc->clut_y + clut_dy);
                    p->tpage = desc->tpage;
                    addPrim(&D_800B1514->ot[0], p);
                    D_800AF060 += sizeof(PolyGT4);
                    D_800AEA60[i].phase = (D_800AEA60[i].phase + 4) & 0xFF;
                    cur_x += 9;
                    u += 9;
                }
                D_800AEA60[i].phase = (D_800AEA60[i].phase + 4) & 0xFF;
            }
            break;
        }
    }
}

/* Display the wide splash screen for 150 frames, then restore the menu display environment. */
void euBoot_ShowSplashScreen(void) {
    s32 state = 0;
    s32 timer;

    do {
        switch (state) {
        case 0:
            func_80013490(0);
            func_80012674(&D_800B11F0[0].draw, 0, 0xE0, 0x40, 0x10);
            func_80012744(&D_800B11F0[0].disp, 0x180, 0, 0x280, 0x100);
            func_80012674(&D_800B11F0[1].draw, 0, 0xE0, 0x40, 0x10);
            func_80012744(&D_800B11F0[1].disp, 0x180, 0, 0x280, 0x100);
            D_800B11F0[0].disp.screen_x = 0;
            D_800B11F0[0].disp.screen_y = 0xC;
            D_800B11F0[0].disp.screen_w = 0x100;
            D_800B11F0[0].disp.screen_h = 0x100;
            D_800B11F0[1].disp.screen_x = 0;
            D_800B11F0[1].disp.screen_y = 0xC;
            D_800B11F0[1].disp.screen_w = 0x100;
            D_800B11F0[1].disp.screen_h = 0x100;
            D_800B11F0[1].draw.isbg = 0;
            D_800B11F0[0].draw.isbg = 0;
            D_800B11F0[1].draw.dfe = 1;
            D_800B11F0[0].draw.dfe = 1;
            D_800B11F0[1].draw.dtd = 1;
            D_800B11F0[0].draw.dtd = 1;
            D_800B11F0[0].draw.r0 = 0;
            D_800B11F0[0].draw.g0 = 0;
            D_800B11F0[0].draw.b0 = 0;
            D_800B11F0[1].draw.r0 = 0;
            D_800B11F0[1].draw.g0 = 0;
            D_800B11F0[1].draw.b0 = 0;
            func_80013DF8(&D_800B11F0[0].disp);
            func_80013BA0(&D_800B11F0[0].draw);
            func_80013490(1);
            timer = 0x96;
            state = 1;
            break;
        case 1:
            if (--timer == 0) {
                func_80013490(0);
                euBoot_SetupDisplayEnvs(0, 0, 0);
                state = 2;
            }
            break;
        }
        func_8001A858(0);
    } while (state < 2);
}

/* Initialize controller state flags and start pad polling. */
void euBoot_PadInit(void) {
    D_800B11C2 = 1;
    D_800B11C4 = 0;
    D_800B11C5 = 0;
    D_800B11C6 = 0;
    D_800B11C7 = 0;
    D_800B11CA = 0;
    D_800B11CB = 0;
    func_8001D624(D_800B14D0, D_800B14D0 + 0x22);
    func_8001B654();
}

/* Return a directional button bit for an extreme analog axis byte (mode 0: X, mode 1: Y). */
inline s16 euBoot_AnalogAxisToDir(u8 *p, s16 mode) {
    s16 v = 0;
    s16 lo, hi;
    u8 c = *p;

    switch (mode) {
    case 0: lo = 0x80; hi = 0x20; break;
    case 1: lo = 0x10; hi = 0x40; break;
    }
    if (c == 0) v = lo;
    if (c == 0xFF) v = hi;
    return v;
}

/* Read controller port 0 buttons and map extreme analog positions when no d-pad directions are held. */
s16 euBoot_PadReadButtons(s32 unused) {
    u16 type, buttons;

    if (*(volatile u8 *)D_800B14D0 != 0) {
        return 0;
    }
    func_8001B7A0(0, 2, 0);
    buttons = ~D_800B14D2;
    type = D_800B11C0 = (D_800B14D1 >> 4) & 7;
    switch (type) {
    case 4:
        D_800B11C8 = 0x80;
        D_800B11C9 = 0x80;
        break;
    case 7:
        D_800B11C8 = D_800B14D6;
        D_800B11C9 = D_800B14D7;
        if (!(buttons & 0xF0)) {
            buttons &= 0xFF0F;
            buttons |= euBoot_AnalogAxisToDir(&D_800B11C8, 0);
            buttons |= euBoot_AnalogAxisToDir(&D_800B11C9, 1);
        }
        break;
    default:
        return 0;
    }
    return buttons;
}

/* Poll controller buttons and compute newly pressed button edges. */
void euBoot_PadUpdate(void) {
    u16 cur;

    D_800B11D4[0] = D_800B11D0;
    cur = euBoot_PadReadButtons(0);
    D_800B11D0 = cur;
    D_800B10D0 = cur & ~D_800B11D4[0];
}

/* Upload a TIM image (pixel data and optional CLUT) to VRAM. */
void euBoot_LoadTim(void *tim_data) {
    TimImage tim;

    func_8001697C(tim_data);
    func_8001698C(&tim);
    func_8001352C(0);
    func_800137F0(tim.prect, tim.paddr);
    if (tim.mode & 8) {
        func_800137F0(tim.crect, tim.caddr);
    }
    func_8001352C(0);
}

/* Trigger a menu sound effect from the D_800AC2E4 parameter table. */
void euBoot_PlaySfx(s32 id) {
    SfxParam *sfx;

    func_80028F78(0, 0x800000);
    sfx = &D_800AC2E4[id];
    func_80022D24(0x17, D_800B3874, sfx->a, sfx->b, sfx->c, 0, sfx->d, sfx->d);
}

/* Stop and close the active sequence and key off all SPU voices. */
void euBoot_SoundStopAll(void) {
    if (D_800B2FE8 != -1) {
        func_8002238C(D_800B2FE8);
        func_8001E500(D_800B2FE8);
        D_800B2FE8 = -1;
    }
    func_80028F78(0, 0xFFFFFF);
}

/* Initialize the sound system, load both VAB banks, configure reverb, and start menu BGM. */
void euBoot_SoundInit(void) {
    SpuRevAttr rev;
    s16 vab;

    func_8001E6F4();
    func_800223E0(D_800B2D30, 4, 1);
    func_800225C0(4);
    func_80026588(0);
    func_80028F78(0, 0xFFFFFF);
    func_80026598(0x10);
    D_800AF0A8.mask = 0x2C3;
    D_800AF0A8.mvol_l = 0x3FFF;
    D_800AF0A8.mvol_r = 0x3FFF;
    D_800AF0A8.cd_vol_l = 0x7FFF;
    D_800AF0A8.cd_vol_r = 0x7FFF;
    D_800AF0A8.cd_mix = 1;
    func_80029328(&D_800AF0A8);
    func_80020FF8();
    func_800291D4(0x1010);
    func_80029174(D_80096CD4, 0xE790);
    func_8002922C(1);
    vab = func_80026698(D_800A5464, -1, 0x1010);
    D_800AF068 = vab;
    func_800265C8(vab);
    func_800291D4(0x10000);
    func_80029174(D_800A6884, 0x4C40);
    func_8002922C(1);
    vab = func_80026698(D_800AB4C4, -1, 0x10000);
    D_800B3874 = vab;
    func_800265C8(vab);
    rev.mask = 7;
    rev.mode = 0x101;
    rev.depth_l = 0x1800;
    rev.depth_r = 0x1800;
    func_80028CE0(1);
    func_80028318(&rev);
    func_8002813C(1);
    func_80028D30(&rev);
    func_80028DA8(1, 0xFFFF);
    func_80028DA8(0, 0xFF0000);
    D_800B2FE8 = func_8001E724(D_80095EC4, D_800AF068);
    func_80020D40(0x64, 0x64);
    func_80022764(D_800B2FE8, 0x64, 0x64);
    func_80020BB0(D_800B2FE8, 1, 1);
}
