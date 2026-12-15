#include "common.h"

#include "dspsub_ctx.h"
#include "agentS_obj.h"

extern u8 D_8009C363, D_8009C3F1[], D_8009C3FE, D_8009C61B, D_8009C1B2, D_8009BCF8;
extern u16 D_8007D5BC[][2];
extern u16 D_800A545C;
/* A scalar view of player byte 3 preserves the reset order. */
extern u8 D_800A539B;

extern u8 D_8009C36E, D_8009C26E;
/* Address the second column directly so GCC keeps the two preset lookups separate. */
extern u16 D_8007D5BE[][2];

/* Apply the requested player preset, using entry 4 as the fallback. */
void func_800E7A74(void) {
    s32 padding[4]; /* Preserve the original stack frame. */

    if (D_8009C36E == 1) {
        D_8009C61B = D_8009C3F1[7];
        if (!D_8009C26E) {
            D_800A5398.unk8 = D_8007D5BC[D_8009BCF8][0];
            D_800A545C = D_8007D5BE[D_8009C61B][0];
            D_800A539B = 0;
        } else if (D_8009BCF8 == 1 || D_8009BCF8 == 2 || D_8009BCF8 == 3) {
            D_800A5398.unk8 = D_8007D5BC[D_8009BCF8][0];
            D_800A545C = D_8007D5BC[D_8009C61B][1];
            D_800A539B = 0;
        } else {
            D_800A5398.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
            D_800A539B = 1;
        }
        D_8009C36E = 0;
    }
}

/* Restore menu settings and update the player preset when a request is pending. */
void func_800E7B8C(void) {
    s32 padding[2]; /* Preserve the original stack frame. */

    if (D_8009C363 == 1) {
        D_8009C104[0] = D_8009C3F1[0];
        D_8009C100[0] = D_8009C3F1[1];
        D_8009C104[1] = D_8009C3F1[2];
        D_8009C100[1] = D_8009C3F1[3];
        D_8009C104[2] = D_8009C3F1[4];
        D_8009C100[2] = D_8009C3F1[5];
        D_8009BCEC = D_8009C3F1[6];
        D_8009C61B = D_8009C3F1[7];
        if (D_8009C3FE || D_8009C1B2 == 255) {
            D_8009BCEC |= 0x40;
        }
        D_800A5398.unk8 = D_8007D5BC[D_8009BCF8][0];
        D_800A545C = D_8007D5BC[D_8009C61B][1];
        D_800A539B = 0;
        D_8009C363 = 0;
    }
}

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E7CB0);

typedef struct {
    s16 x, y, page, clut;
    void *frame;
    void *unkC;
    void *entry;
    void *font;
} D3Draw;

extern D3Draw D_800FFE68;
extern void *D_800FF000[];
extern u8 D_800F5AA0[];
void func_800EAEC8(s32, s32);

/* Draw the enabled menu entries in two columns. */
void func_800E8D68(D3Ctx *ctx) {
    s32 index;

    if (D_8009BCEC & 0x40) {
        D_800FFE68.x = 96;
        D_800FFE68.y = 136;
        D_800FFE68.page = ctx->unk10;
        D_800FFE68.clut = 0x7C15;
        D_800FFE68.entry = D_800FF000[1];
        D_800FFE68.font = D_800F5AA0;
        func_800EAEC8(5, 1);
    }
    index = D_8009C119;
    if (index >= 2) {
        D_800FFE68.x = 96;
        D_800FFE68.y = 152;
        D_800FFE68.page = ctx->unk10;
        D_800FFE68.clut = 0x7C15;
        if (index == 255) {
            index = 5;
        }
        D_800FFE68.entry = D_800FF000[index];
        D_800FFE68.font = D_800F5AA0;
        func_800EAEC8(5, 1);
    }
    if (D_8009C114 == 255) {
        D_800FFE68.x = 240;
        D_800FFE68.y = 136;
        D_800FFE68.page = ctx->unk10;
        D_800FFE68.clut = 0x7C15;
        D_800FFE68.entry = D_800FF000[6];
        D_800FFE68.font = D_800F5AA0;
        func_800EAEC8(5, 1);
    }
    if (D_8009C1A5 == 255) {
        D_800FFE68.x = 240;
        D_800FFE68.y = 152;
        D_800FFE68.page = ctx->unk10;
        D_800FFE68.clut = 0x7C15;
        D_800FFE68.entry = D_800FF000[7];
        D_800FFE68.font = D_800F5AA0;
        func_800EAEC8(5, 1);
    }
}

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} D3Sprite;

/* Draw up to eight digits and the translucent sprite parts at their origin. */
void func_800E8F5C(u8 *ctx, s16 x, s16 y) {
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
        D3Sprite *sprite = (D3Sprite *)D_1F800164;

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

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9148);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9410);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9600);

/* NONMATCHING: counter loops allocate different registers, 161/195 words differ. */
INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9858);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9B64);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9F00);

typedef struct {
    s16 x, y, page, index;
} D3Position;

extern D3Position D_800FFA6C[], D_800FFA9C[];
void func_800EA54C(s32 layer);

/* Draw the current and total page numbers among the fixed menu icons. */
void func_800EA180(D3Ctx *ctx, s32 total) {
    D3Position *pos;
    s32 digit;

    for (pos = D_800FFA6C; pos->x != -1; pos++) {
        D_800FFE68.x = pos->x;
        D_800FFE68.y = pos->y;
        D_800FFE68.page = ctx->unk10 + pos->page;
        D_800FFE68.clut = 0x7C15;
        switch (pos->index) {
        case -1:
            digit = (ctx->pad14 + 1) / 10;
            if (digit == 0) {
                continue;
            }
            D_800FFE68.frame = ((void **)ctx->unk48[5])[digit];
            func_800EA54C(1);
            break;
        case -2:
            digit = (ctx->pad14 + 1) % 10;
            D_800FFE68.frame = ((void **)ctx->unk48[5])[digit];
            func_800EA54C(1);
            break;
        case -3:
            digit = total / 10;
            if (digit == 0) {
                continue;
            }
            D_800FFE68.frame = ((void **)ctx->unk48[5])[digit];
            func_800EA54C(1);
            break;
        case -4:
            digit = total % 10;
            D_800FFE68.frame = ((void **)ctx->unk48[5])[digit];
            func_800EA54C(1);
            break;
        default:
            D_800FFE68.frame = ((void **)ctx->unk48[4])[pos->index];
            func_800EA54C(1);
            break;
        }
    }
}

/* Draw the slot icon and its completion percentage through the tens place. */
void func_800EA3A0(D3Ctx *ctx, s32 slot) {
    D3Position *pos = &D_800FFA9C[slot];
    s32 percent;
    s16 offset;

    D_800FFE68.x = pos->x;
    D_800FFE68.y = pos->y;
    D_800FFE68.page = ctx->unk10 + pos->page;
    D_800FFE68.clut = 0x7C15;
    D_800FFE68.frame = ((void **)ctx->unk48[4])[pos->index];
    func_800EA54C(1);
    percent = (60 - D_8009C104[slot]) * 100 / 60;
    offset = 0;
    if (percent == 100) {
        D_800FFE68.x = pos->x + 38;
        D_800FFE68.y = pos->y;
        D_800FFE68.frame = ((void **)ctx->unk48[5])[1];
        func_800EA54C(1);
        offset = 8;
    }
    D_800FFE68.x = pos->x + (s16)(offset + 38);
    D_800FFE68.y = pos->y;
    D_800FFE68.frame = ((void **)ctx->unk48[5])[percent / 10 % 10];
    func_800EA54C(1);
}

/* NONMATCHING: sprite-part loop hoists the layer offset, 73/125 words differ. */
INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EA54C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EA740);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EA9B8);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EAEC8);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EB144);

typedef struct { s16 x, y, w, h; } D3Rect;
extern u8 D_800EDBA8[];
extern u8 D_800EE7A8[];
extern void *D_800F45A4[];
extern void *D_800F45AC[];
extern void *D_800F45D8[];
extern void *D_800F45E0[];
extern void *D_800F45EC[];
extern u8 D_800F4650[];
extern u8 D_800F497C[];
extern u8 D_800F467C[];
extern void *D_1F8003A0;

/* Load the menu image, install the data tables and reset the cursor context. */
void func_800EB5A0(D3Ctx *ctx) {
    D3Rect r;

    r.x = 0x120;
    r.y = 0x1E0;
    r.w = 48;
    r.h = 31;
    LoadImage(&r, D_800EDBA8);
    D_1F8003A0 = D_800EE7A8;
    ctx->unk48[0] = D_800F45AC;
    ctx->unk48[1] = D_800F45EC;
    ctx->unk48[2] = D_800F45E0;
    /* These views of the contiguous pointer tables repeat D_800F45E0 and
       D_800F45EC without GCC reusing their earlier address loads. */
    ctx->unk48[3] = &D_800F45D8[2];
    ctx->unk48[4] = &D_800F45A4[18];
    ctx->unk48[5] = D_800F4650;
    ctx->unk48[6] = D_800F497C;
    ctx->unk48[7] = D_800F467C;
    ctx->unk10 = 1;
    ctx->unk1E = -1;
}


/* Cursor up from the bottom row (3) to row 2; returns 1 if it moved. */
s32 func_800EB674(D3Ctx *c) {
    s16 row = c->unk16;

    if (row < 4) {
        if (row < 3) {
            return 0;
        }
        c->unk16 = 2;
        return 1;
    }
    return 0;
}

/* Move the cursor between rows and return whether the input changed it. */
s32 func_800EB6A8(D3Ctx *c) {
    s16 row = c->unk16;

    if (row < 4) {
        u16 buttons = D_1F8001FC;

        if (buttons & 0x10) {
            func_8001FFE8(8);
            row = --c->unk16;
            if (row < 0) {
                c->unk16 = 8;
            } else if (row < 4) {
                if (row < 3) {
                    return 1;
                }
                c->unk16 = 2;
            }
            return 1;
        } else if (buttons & 0x40) {
            s32 adjusted;

            if ((u32)row >= 3 && (u16)(row - 4) >= 3) {
                return 1;
            }
            row = c->unk16 = row + 1;
            if (row < 4) {
                if (row >= 3) {
                    c->unk16 = 2;
                    adjusted = 1;
                } else {
                    adjusted = 0;
                }
            } else {
                adjusted = 0;
            }
            if (adjusted) {
                goto moved;
            }
            goto play_sound;
        }
    } else if (D_1F8001FC & 0x40) {
        c->unk16 = 0;
    play_sound:
        func_8001FFE8(8);
    moved:
        return 1;
    }
    return 0;
}


/* Handle directional input in the global eight-entry paged list. */
s32 func_800EB7DC(D3Ctx *c) {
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
        if ((s16)(c->unk1E % 8) < 7 && c->unk1E < D_8009C60C - 1) {
            c->unk1E++;
            func_8001FFE8(8);
        }
    } else {
        if (buttons & 0x80) {
            if (c->unk1E >= 8) {
                func_8001FFE8(8);
                c->unk1E -= 8;
            }
        } else if (buttons & 0x20) {
            /* The scalar store keeps the count load after this update. */
            *(s16 *)((u8 *)c + 0x1E) += 8;
            if (c->unk1E >= D_8009C60C) {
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

/* Handle directional input within a list of eight-entry pages. */
s32 func_800EB964(D3Ctx *c, s32 count) {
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
        if ((s16)(c->unk1E % 8) < 7 && c->unk1E < count - 1) {
            c->unk1E++;
            func_8001FFE8(8);
        }
    } else {
        if (buttons & 0x80) {
            if (c->unk1E >= 8) {
                func_8001FFE8(8);
                c->unk1E -= 8;
            }
        } else if (buttons & 0x20) {
            c->unk1E += 8;
            if (c->unk1E >= count) {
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

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EBAD4);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EC7AC);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EC96C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800ECED8);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800ED0B8);
