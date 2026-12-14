#include "common.h"

#include "dspsub_ctx.h"

/* NONMATCHING: indexed player values, table reads and stores reordered, 53/72 words differ. */
INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E7B1C);

/* NONMATCHING: restore counters and player values, final lookup scheduling, 16/73 words differ. */
INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E7C34);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E7D58);

typedef struct {
    s16 x, y, page, clut;
    void *frame;
    void *unkC;
    void *entry;
    void *font;
} DDraw;

extern DDraw D_8011030C;
extern void *D_80108374[];
extern u8 D_800FEE44[];
void func_800EAF70(s32, s32);

/* Draw the enabled menu entries in two columns. */
void func_800E8E10(D3Ctx *ctx) {
    s32 index;

    if (D_8009BCEC & 0x40) {
        D_8011030C.x = 96;
        D_8011030C.y = 136;
        D_8011030C.page = ctx->unk10;
        D_8011030C.clut = 0x7C15;
        D_8011030C.entry = D_80108374[1];
        D_8011030C.font = D_800FEE44;
        func_800EAF70(5, 1);
    }
    index = D_8009C119;
    if (index >= 2) {
        D_8011030C.x = 96;
        D_8011030C.y = 152;
        D_8011030C.page = ctx->unk10;
        D_8011030C.clut = 0x7C15;
        if (index == 255) {
            index = 5;
        }
        D_8011030C.entry = D_80108374[index];
        D_8011030C.font = D_800FEE44;
        func_800EAF70(5, 1);
    }
    if (D_8009C114 == 255) {
        D_8011030C.x = 240;
        D_8011030C.y = 136;
        D_8011030C.page = ctx->unk10;
        D_8011030C.clut = 0x7C15;
        D_8011030C.entry = D_80108374[6];
        D_8011030C.font = D_800FEE44;
        func_800EAF70(5, 1);
    }
    if (D_8009C1A5 == 255) {
        D_8011030C.x = 240;
        D_8011030C.y = 152;
        D_8011030C.page = ctx->unk10;
        D_8011030C.clut = 0x7C15;
        D_8011030C.entry = D_80108374[7];
        D_8011030C.font = D_800FEE44;
        func_800EAF70(5, 1);
    }
}

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} DSprite;

/* Draw up to eight digits and the translucent sprite parts at their origin. */
void func_800E9004(u8 *ctx, s16 x, s16 y) {
    s32 count = 0;
    u8 *digit = ctx + 0x3C;
    s32 offset = ctx[0x3C] == 0 ? 8 : 0;
    s32 i;
    u16 index;
    s16 *header;
    u8 *part;
    s32 remaining;

    for (i = 0; i < 8; i++, digit++) {
        if (i == 7 || *digit || count) {
            s32 dx = offset - 60;

            func_8004F2CC(ctx, x + dx, y, *(*(u16 ***)(ctx + 0x24))[*digit]);
            count++;
            offset += 8;
        }
    }
    index = *(*(u16 ***)(ctx + 0x20))[2];
    header = *(s16 **)(ctx + 0x18) + index * 2;
    /* Reload the bank pointer for the part offset, as the original does. */
    part = *(u8 *volatile *)(ctx + 0x18) + header[1];
    remaining = header[0];
    do {
        DSprite *sprite = (DSprite *)D_1F800164;

        SetSprt(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 1);
        sprite->x = x + (s8)part[14];
        sprite->y = y + (s8)part[15];
        sprite->u = part[0];
        sprite->v = part[1];
        sprite->w = part[10];
        sprite->h = part[11];
        sprite->clut = *(u16 *)(part + 2);
        part += 16;
        AddPrim(D_1F8001E0 + 4, sprite);
        D_1F800164 += sizeof(*sprite);
    } while (--remaining);
    func_8004F24C(21, 1);
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E91F0);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E94B8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E96A8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E9900);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E9C0C);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E9FA8);

typedef struct {
    s16 x, y, page, index;
} DPosition;

extern DPosition D_80108DE0[], D_80108E10[];
void func_800EA5F4(s32 layer);

/* Draw the current and total page numbers among the fixed menu icons. */
void func_800EA228(D3Ctx *ctx, s32 total) {
    DPosition *pos;
    s32 digit;

    for (pos = D_80108DE0; pos->x != -1; pos++) {
        D_8011030C.x = pos->x;
        D_8011030C.y = pos->y;
        D_8011030C.page = ctx->unk10 + pos->page;
        D_8011030C.clut = 0x7C15;
        switch (pos->index) {
        case -1:
            digit = (ctx->pad14 + 1) / 10;
            if (digit == 0) {
                continue;
            }
            D_8011030C.frame = ((void **)ctx->unk48[5])[digit];
            func_800EA5F4(1);
            break;
        case -2:
            digit = (ctx->pad14 + 1) % 10;
            D_8011030C.frame = ((void **)ctx->unk48[5])[digit];
            func_800EA5F4(1);
            break;
        case -3:
            digit = total / 10;
            if (digit == 0) {
                continue;
            }
            D_8011030C.frame = ((void **)ctx->unk48[5])[digit];
            func_800EA5F4(1);
            break;
        case -4:
            digit = total % 10;
            D_8011030C.frame = ((void **)ctx->unk48[5])[digit];
            func_800EA5F4(1);
            break;
        default:
            D_8011030C.frame = ((void **)ctx->unk48[4])[pos->index];
            func_800EA5F4(1);
            break;
        }
    }
}

/* Draw the slot icon and its completion percentage through the tens place. */
void func_800EA448(D3Ctx *ctx, s32 slot) {
    DPosition *pos = &D_80108E10[slot];
    s32 percent;
    s16 offset;

    D_8011030C.x = pos->x;
    D_8011030C.y = pos->y;
    D_8011030C.page = ctx->unk10 + pos->page;
    D_8011030C.clut = 0x7C15;
    D_8011030C.frame = ((void **)ctx->unk48[4])[pos->index];
    func_800EA5F4(1);
    percent = (60 - D_8009C104[slot]) * 100 / 60;
    offset = 0;
    if (percent == 100) {
        D_8011030C.x = pos->x + 38;
        D_8011030C.y = pos->y;
        D_8011030C.frame = ((void **)ctx->unk48[5])[1];
        func_800EA5F4(1);
        offset = 8;
    }
    D_8011030C.x = pos->x + (s16)(offset + 38);
    D_8011030C.y = pos->y;
    D_8011030C.frame = ((void **)ctx->unk48[5])[percent / 10 % 10];
    func_800EA5F4(1);
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA5F4);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA7E8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EAA60);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EAF70);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EB1EC);

typedef struct { s16 x, y, w, h; } DRect;
extern u8 D_800F09B4[];
extern u8 D_800F15B4[];
extern u8 D_800F6C48[];
extern void *D_800FD948[];
extern void *D_800FD950[];
extern void *D_800FD97C[];
extern void *D_800FD984[];
extern void *D_800FD990[];
extern u8 D_800FD9F4[];
extern u8 D_800FDD20[];
extern u8 D_800FDA20[];
extern void *D_1F8003A0;
extern void *D_1F8003A4;

/* Load the menu image, install the data tables and reset the cursor context. */
void func_800EB648(D3Ctx *ctx) {
    DRect r;

    r.x = 0x120;
    r.y = 0x1E0;
    r.w = 48;
    r.h = 31;
    LoadImage(&r, D_800F09B4);
    D_1F8003A0 = D_800F15B4;
    D_1F8003A4 = D_800F6C48;
    ctx->unk48[0] = D_800FD950;
    ctx->unk48[1] = D_800FD990;
    ctx->unk48[2] = D_800FD984;
    /* These views of the contiguous pointer tables repeat D_800FD984 and
       D_800FD990 without GCC reusing their earlier address loads. */
    ctx->unk48[3] = &D_800FD97C[2];
    ctx->unk48[4] = &D_800FD948[18];
    ctx->unk48[5] = D_800FD9F4;
    ctx->unk48[6] = D_800FDD20;
    ctx->unk48[7] = D_800FDA20;
    ctx->unk10 = 1;
    ctx->unk1E = -1;
}

/* Move the cursor to the opposite row for the current column. */
s32 func_800EB72C(D3Ctx *ctx) {
    /* Preserve the retail row registers and leaf stack frame. */
    register s32 row __asm__("$5") = ctx->unk16;
    register s32 moveRow __asm__("$6") = row;
    volatile u8 frame[1];
    register s32 next __asm__("$2");

    if (row >= 4) {
        return 0;
    }
    switch ((s32)ctx->unk12) {
    case 0:
        next = moveRow + 4;
        goto move;
    case 1:
        next = row < 3;
        if (next) {
            return 0;
        }
        next = 2;
    move:
        ctx->unk16 = next;
        return 1;
    case 2:
        goto clear;
    case 3:
    clear:
        if (row > 0) {
            ctx->unk16 = 0;
            return 1;
        }
        break;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EB7BC);

/* Handle directional input within a list of eight-entry pages. */
static inline s32 moveCursor(D3Ctx *c, s32 count, s32 useGlobal) {
    /* Keep the signed index and the rounded quotient in separate registers. */
    register s32 index __asm__("$3");
    u16 buttons = D_1F8001FC;
    register s32 page __asm__("$4");

    if (buttons & 0x10) {
        if ((s16)(c->unk1E % 8) > 0) {
            c->unk1E--;
            func_8001FFE8(8);
        }
    } else if (buttons & 0x40) {
        if ((s16)(c->unk1E % 8) < 7 && c->unk1E < (useGlobal ? D_8009C60C : count) - 1) {
            c->unk1E++;
            func_8001FFE8(8);
        }
    } else {
        if (buttons & 0x80) {
            if (c->unk1E >= 8) {
                if (useGlobal) {
                    func_8001FFE8(8);
                    c->unk1E -= 8;
                } else {
                    c->unk1E -= 8;
                    func_8001FFE8(8);
                }
            }
        } else if (buttons & 0x20) {
            /* The scalar store keeps the global count load after the update. */
            *(s16 *)((u8 *)c + 0x1E) += 8;
            if (c->unk1E >= (useGlobal ? D_8009C60C : count)) {
                c->unk1E -= 8;
            } else {
                func_8001FFE8(8);
            }
        } else {
            return 0;
        }
        index = c->unk1E;
        page = index;
        if (index < 0) {
            page = index + 7;
        }
        page >>= 3;
        if (page != c->pad14) {
            c->pad14 = page;
        }
    }
    return 1;
}

/* Navigate the list whose length is stored in D_8009C60C. */
s32 func_800EBCE0(D3Ctx *c) {
    return moveCursor(c, 0, 1);
}

/* Navigate a list of the supplied length. */
s32 func_800EBE68(D3Ctx *c, s32 count) {
    return moveCursor(c, count, 0);
}

s32 func_800EEE28(void);

/* Navigate the progress list, including unused slots on the last page. */
s32 func_800EBFC8(D3Ctx *c) {
    s32 count = (func_800EEE28() + 7) / 8 * 8;
    return moveCursor(c, count, 0);
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EC148);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EC284);

/* Separate symbols preserve independent stores into the menu text object. */
extern u8 D_801093D0; /* obj.unk0 */
extern u8 D_801093D2; /* obj.unk2 */
extern u8 D_801093DA; /* obj.unkA */
extern u8 D_801093DC; /* obj.unkC */
extern u8 D_801093DF; /* obj.unkF */
extern s32 D_801093E0; /* obj.x.w */
extern s32 D_801093E4; /* obj.y.w */
extern s32 D_801093E8; /* obj.z.w */
extern u16 D_801093EE; /* obj.unk1E */
extern u16 D_801093F0; /* obj.unk20 */
extern u16 D_801093F2; /* obj.unk22 */
extern u16 D_801093FC; /* obj.unk2C */
extern u8 *D_80109464; /* text.commands */
extern u16 D_80109484; /* text.delay */
extern u16 D_80109486; /* text.unkB6 */
extern u16 D_80109488; /* text.unkB8 */
extern s16 D_8010948A; /* text.dx */
extern s16 D_8010948C; /* text.dy */
extern u16 D_8010948E; /* text.x */
extern u16 D_80109490; /* text.y */
extern u16 D_80109492; /* text.width */
extern u16 D_80109494; /* text.height */
extern u16 D_80109496; /* text.unkC6 */
extern u16 D_80109498; /* text.index */
extern u16 D_8010949A; /* text.list */
extern u16 D_8010949C; /* text.unkCC */
extern u16 D_8010949E; /* text.cursorX */
extern u16 D_801094A0; /* text.cursorY */
extern u16 D_801094A2; /* text.unkD2 */

/* Reserve a menu text list and resolve the first command in the selected bank. */
void *func_800ECF9C(s32 group, s32 message, s32 bank) {
    s32 i;
    u32 offset;
    u8 *base;
    u8 *object;
    s32 groupOffset;

    i = 0;
    object = &D_801093D0;
    for (; i < 4; i++) {
        if (D_800A39B0[i].count == -1) {
            *object = 1;
            D_801093D2 = 0x1A;
            D_801093DA = 10;
            D_801093DC = group;
            D_801093EE = 20;
            D_801093DF = 50;
            D_801093FC = 0;
            D_801093E0 = 160 << 16;
            D_801093E4 = 120 << 16;
            D_801093E8 = 0;
            D_80109484 = 4;
            D_80109492 = 256;
            D_80109494 = 48;
            D_80109486 = 0xFFFF;
            D_80109488 = 0;
            D_8010948A = -128;
            D_8010948C = -48;
            D_8010948E = 32;
            D_80109490 = 72;
            D_80109496 = 0xFFFF;
            D_8010949A = i;
            D_8010949C = 1;
            D_8010949E = 8;
            D_801094A0 = 6;
            D_801094A2 = 0xFFFF;
            D_801093F0 = 1;
            D_801093F2 = 0;
            D_800A39B0[i].count = 0;
            /* The command lookup reloads the bank after writing the index. */
            base = (u8 *)*(volatile s32 *)&D_1F800398[bank];
            groupOffset = group * 2 + 16;
            D_80109498 = *(u16 *)(base + groupOffset) + message;
            offset = D_80109498 * 2;
            base = (u8 *)*(volatile s32 *)&D_1F800398[bank];
            base += *(u16 *)(base + 8);
            base += *(u16 *)(base + offset);
            D_80109464 = base;
            return (void *)object;
        }
    }
    return NULL;
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800ED160);

/* NONMATCHING: area midpoint, position copy and point loads scheduled differently, 112/131 words differ. */
INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800ED494);

typedef struct {
    s16 x, y, z, anim;
} DspPlacement;

typedef struct { s32 x, y, z; } DspPosition;

extern DspPlacement *D_801091FC[];
extern u8 D_80109720[][0xD4];
extern void *D_800FDD64[];
extern s32 D_1F8002EC[];

/* Populate menu objects from each enabled list of positions and animations. */
void func_800ED698(void) {
    s32 count = 0;
    s32 i;
    DspPlacement *entry;
    Obj *obj;

    for (i = 0; i < 8; i++) {
        if (D_8009C62C[i] == 0) {
            entry = D_801091FC[i];
            while (entry->anim != -1) {
                obj = (Obj *)D_80109720[count];
                obj->unk1E = 5;
                obj->unkD = 1;
                obj->unk2E = 1;
                obj->unk8 = 0x7FC8;
                obj->unk24 = D_800FDD64[entry->anim];
                obj->unk3C = D_1F8002EC[0];
                obj->unkF = 0;
                obj->unkA = 1;
                obj->x.w = entry->x << 16;
                obj->y.w = entry->y << 16;
                obj->z.w = entry->z << 16;
                *(DspPosition *)&obj->unk30 = *(DspPosition *)&obj->x;
                entry++;
                count++;
            }
        }
    }
}

extern s16 D_801102C8, D_801102D0;

/* Move the menu position with a modifier or return the pressed direction. */
s32 func_800ED7CC(void) {
    u16 held = ~D_8009EB5A;

    if (held & 0xC00) {
        if (held & 0x10) {
            D_801102C8 += 2;
        } else if (held & 0x40) {
            D_801102C8 -= 2;
        } else if (held & 0x80) {
            D_801102D0 += 2;
        } else if (held & 0x20) {
            D_801102D0 -= 2;
        }
    } else {
        u16 pressed = D_1F8001FC;

        if (pressed & 0x80) {
            return 4;
        }
        if (pressed & 0x20) {
            return 0;
        }
        if (pressed & 0x10) {
            return 2;
        }
        if (pressed & 0x40) {
            return 6;
        }
    }
    return -1;
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800ED8D0);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EDAC4);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EE650);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EEBBC);

extern u8 D_801074A8[];
extern u8 D_8009C10B[];

/* Returns 1 + the index of the last entry of D_801074A8 whose flag in
   D_8009C10B is set (0xFF entries are empty). */
s32 func_800EEE28(void) {
    s32 last = 0;
    s32 i;

    for (i = 0; i < 0x100; i++) {
        if (D_801074A8[i] != 0xFF && D_8009C10B[D_801074A8[i]] != 0) {
            last = i;
        }
    }
    return last + 1;
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EEE84);

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} DspQuad;

/* Draw an 8-by-8 textured square centered on the given menu position. */
void func_800EFA10(s32 pos, s32 depth) {
    DspQuad *p = (DspQuad *)D_1F800164;
    u32 *ot;

    ((u8 *)p)[3] = 9;
    p->code = 0x2C;
    p->x0 = pos - 4;
    p->y0 = (pos >> 16) - 4;
    p->x1 = p->x0 + 8;
    p->y1 = p->y0;
    p->x2 = p->x0;
    p->y2 = p->y0 + 8;
    p->x3 = p->x1;
    p->y3 = p->y2;
    p->r = 255;
    p->g = 255;
    p->b = 255;
    p->u0 = 0x70;
    p->v0 = 0x90;
    p->u1 = p->u0 + 8;
    p->v1 = p->v0;
    p->u2 = p->u0;
    p->v2 = p->v0 + 8;
    p->u3 = p->u1;
    p->v3 = p->v2;
    p->tpage = 0x85;
    p->clut = 0x7FC8;
    ot = (u32 *)((depth * 4) + (u32)D_1F8001E0);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (ot[-5] & 0xFFFFFF);
    D_1F800164 += sizeof(*p);
    ot[-5] = (ot[-5] & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EFB3C);

/* Text window state at 0x801102F4. */
typedef struct DText {
    s32 mode;   /* 0x801102F4 */
    u8 pad4[0x18 - 4];
    s16 x, y;
    u16 unk4;
    s16 unk6;   /* colour? */
    u8 pad8[0x10 - 8];
    void *msg;  /* 0x10 */
    void *font; /* 0x14 */
} DText;
extern DText D_801102F4;
extern void *D_80108124[];
extern void **D_801082D8[];

extern void *D_80107F08[], *D_80107F28[];
extern void *D_80107D8C, *D_80107DA0;

/* Select the message for the stage and mode, then open the text window. */
void func_800EFEEC(D3Ctx *ctx, s32 index) {
    s32 stage = D_8009BCC8;
    void *message;
    s16 y;

    D_801102F4.x = 0x10;
    D_801102F4.y = 0xB8;
    if (stage == 0xE) {
        D_801102F4.msg = D_80107F08[D_8009BCCA];
    } else {
        D_801102F4.msg = D_80107F28[index];
    }
    switch (D_801102F4.mode) {
    case 0x26:
    case 0x27:
    case 0x2E:
        message = D_80107D8C;
        goto set_message;
    case 0xC:
        message = D_80107DA0;
    set_message:
        D_801102F4.msg = message;
        break;
    }
    y = ctx->unk10;
    D_801102F4.unk6 = 0x7B92;
    D_801102F4.font = D_800FEE44;
    D_801102F4.unk4 = y;
    func_800EAF70(5, 0);
}

extern void **D_801082E0;

/* Select the indexed message and open its text window. */
void func_800EFFF8(D3Ctx *ctx, s32 category, s32 index) {
    s32 stage = D_8009BCC8;
    s16 y;
    u32 mode;

    D_801102F4.x = 0x10;
    D_801102F4.y = 0xC8;
    if (stage == 0xE) {
        D_801102F4.msg = D_80108124[D_8009BCCA];
    } else {
        D_801102F4.msg = D_801082D8[category][index];
    }
    mode = D_801102F4.mode;
    if (mode == 0xC) {
        /* Reuse the mode temporary for the alternate table address. */
        mode = (u32)D_801082E0;
        D_801102F4.msg = ((void **)mode)[2];
    }
    y = ctx->unk10;
    D_801102F4.unk6 = 0x7B92;
    D_801102F4.font = D_800FEE44;
    D_801102F4.unk4 = y;
    func_800EAF70(5, 0);
}
