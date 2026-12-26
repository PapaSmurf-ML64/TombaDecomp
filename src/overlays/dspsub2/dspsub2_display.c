#include "common.h"
#ifdef VERSION_JP
#define dspsub2_cardFileCount D_800F5DAC_arr
#define dspsub2_cardBlockIndices D_800F5D6C_arr
#define dspsub2_cardSlotSummaries D_800F6088_arr
#endif
#include "dspsub2.h"
#ifdef VERSION_JP
#undef dspsub2_cardFileCount
#undef dspsub2_cardBlockIndices
#undef dspsub2_cardSlotSummaries
extern s16 dspsub2_cardFileCount;
extern s16 dspsub2_cardBlockIndices[];
extern CardSummary dspsub2_cardSlotSummaries[];
#endif

#ifndef VERSION_JP
void dspsub2_DrawYesNoPrompt(s32 opt1, s32 opt2, s32 sel);
#endif
void dspsub2_DrawMenuList(s32 kind, s32 depth, s32 palette, s32 bright);
void dspsub2_DrawFixedSprites(s32 depth, s32 x, s32 y);
void dspsub2_DrawTexRow(s32 row, s32 depth, s32 x, s32 y);
void dspsub2_DrawPromptWindow(s32 index);
#ifdef VERSION_JP
void dspsub2_DrawString(s32 depth);
#else
void dspsub2_DrawString(s32 depth, s32 newline);
#endif
void dspsub2_DrawLabeledDigits(s32 value, s32 posX, s32 posY, s32 bright);
void dspsub2_DrawPlayTime(s32 frames, s32 posX, s32 posY, s32 bright);
#ifdef VERSION_JP
void dspsub2_DrawTwoDigits(s32 n, s32 x, s32 y);
#else
void dspsub2_DrawTwoDigits(s32 n, s32 x, s32 y, s32 leadingZero);
#endif
void dspsub2_DrawMessage(s32 table, s32 idx, s32 x, s32 y);
void dspsub2_DrawSprite16(s32 index, s32 x, s32 y);

/* Text draw request at 0x800F5D48 used by dspsub2_DrawString. */
typedef struct DspText {
    s16 x;
    s16 y;
    s16 kind;
    u16 clut;
    void *unk8;
    u8 padC[0x10 - 0xC];
    void *data;  /* 0x10 */
    void *font;  /* 0x14 */
} DspText;
extern DspText dspsub2_cardDrawCtx;
extern void **dspsub2_cardMsgTables[];
extern u8 dspsub2_cardFontData[];

typedef struct {
    u32 tag : 24;
    u32 len : 8;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} CardSprite;

/* The menu option loops bind cursor to v0 to read the next entry before advancing
   the primitive buffer. Keeping a local sprite pointer shares the base address. */
#define CARD_SPRITE ((CardSprite *)0x1F800000)

extern s16 dspsub2_cardSlotLayout[];

/* Draw each background sprite and its texture page at the listed depth. */
void dspsub2_DrawBackground(CardMenu *menu, s32 unused) {
    CardSprite *sprite = CARD_SPRITE;
    /* Bind only the initial list address. This keeps the cursor in s5
       and the link mask in s4 while GCC derives a second layer pointer. */
    register s16 *base __asm__("$21") = dspsub2_cardSlotLayout;
    s16 *p = base;
    u32 *prim;
    u32 *mode;
#ifdef VERSION_JP
    s32 i;

    for (i = 0; i < 7; i++, p += 8) {
#else

    do {
#endif
        sprite->len = 4;
        sprite->code = 0x65;
        sprite->r = 128;
        sprite->g = 128;
        sprite->b = 128;
        sprite->code &= ~2;
        sprite->x = p[0];
        sprite->y = p[1];
        sprite->u = p[2];
        sprite->v = p[3];
        sprite->w = p[4];
        sprite->h = p[5];
        sprite->clut = GetClut(128, 511);
        prim = (u32 *)sp_NextPrim;
        *(CardSprite *)prim = *sprite;
        ((CardSprite *)prim)->tag = ((FrameBuffer *)sp_CurFrameBuffer)->ot[p[6] + 4];
        sp_NextPrim += sizeof(CardSprite);
        ((CardSprite *)&((FrameBuffer *)sp_CurFrameBuffer)->ot[p[6] + 4])->tag = (u32)prim;
        mode = (u32 *)sp_NextPrim;
        SetDrawMode(mode, 0, 0, (u16)GetTPage(1, 0, 128, 0), NULL);
        ((CardSprite *)mode)->tag = ((FrameBuffer *)sp_CurFrameBuffer)->ot[p[6] + 4];
        sp_NextPrim += 12;
        ((CardSprite *)&((FrameBuffer *)sp_CurFrameBuffer)->ot[p[6] + 4])->tag = (u32)mode;
#ifdef VERSION_JP
    }
#else
        p += 8;
    } while (*p != -1);
#endif
}

extern s16 dspsub2_menuRowCoordsA[];
extern s16 dspsub2_menuRowCoordsB[];
#ifdef VERSION_EU
extern s16 dspsub2_euOptionSprites[];
extern s16 sp_MsgBoxWidth;
extern s16 sp_MsgBoxHeight;
#endif
extern void dspsub2_DrawOptionSprites(s16 *text, s16 x, s16 y);
extern void dspsub2_DrawCursorTile(s16 x, s16 y);

/* Window rectangle passed to Gfx_DrawWindow. */
typedef struct DspWin {
    u8 pad0[8];
    s16 x, y, w, h;
    s16 unk10;
} DspWin;

extern s16 dspsub2_slotEntryCoords[][2];
extern void *dspsub2_cardDrawStyle;

/* Draw the save/load screen: background, mode label, the prompt for the
   current message and the visible part of the selected card's file list. */
void dspsub2_DrawSaveScreen(void) {
    CardMenu *menu;
    CardState *card;
    CardSummary *entry;
    s32 i;
    s32 msg;
    s32 sel;
    s32 top;
    s16 row;

    /* The original passes this pointer before it is set. */
    dspsub2_DrawBackground(menu, 0);
    dspsub2_cardDrawCtx.kind = 1;
#ifdef VERSION_EU
    dspsub2_DrawTexRow(((CardMenu *)g_CardMenuState)->saving, 2, 16, 32);
#else
    dspsub2_DrawTexRow(((CardMenu *)g_CardMenuState)->saving, 2, 16, 16);
#endif
    menu = (CardMenu *)g_CardMenuState;
    switch (((CardMenu *)g_CardMenuState)->phase) {
    case 0: /* keeps the signed range test before cases 2 to 4 */
        break;
#ifdef VERSION_JP
    case 1:
    case 2:
    case 3:
        card = &dspsub2_cardStates[menu->slot];
        switch (menu->message) {
        case 0:
            dspsub2_DrawPromptWindow(0);
            break;
        case 1:
            dspsub2_DrawPromptWindow(1);
            break;
        case 2:
            dspsub2_DrawPromptWindow(2);
            break;
        case 3:
            if (menu->saving || card->saves) {
                dspsub2_DrawPromptWindow(0xB);
            } else {
                dspsub2_DrawPromptWindow(0xE);
            }
            break;
        case 4:
            dspsub2_DrawPromptWindow(3);
            break;
        case 5:
            dspsub2_DrawPromptWindow(4);
            break;
        case 6:
            dspsub2_DrawPromptWindow(5);
            break;
        case 7:
            dspsub2_DrawPromptWindow(0xD);
            break;
        case 8:
            dspsub2_DrawPromptWindow(6);
            break;
        case 9:
            dspsub2_DrawPromptWindow(7);
            break;
        case 10:
            dspsub2_DrawPromptWindow(8);
            break;
        case 11:
            dspsub2_DrawPromptWindow(9);
            break;
        case 12:
            dspsub2_DrawPromptWindow(0xA);
            break;
        case 13:
            dspsub2_DrawPromptWindow(0xC);
            break;
        case 14:
            dspsub2_DrawPromptWindow(0x10);
            break;
        }
        if (card->poll != -1 && card->poll >= 0 && card->poll == 0 && card->status == 2) {
            if (dspsub2_cardFileCount != 0) {
                top = dspsub2_scrollTopY - 0x60;
                dspsub2_cardDrawCtx.kind = 1;
                dspsub2_DrawFixedSprites(2, dspsub2_slotEntryCoords[menu->selection][0], dspsub2_scrollCurY - top);
            }
            for (i = 0; i < dspsub2_cardFileCount; i++) {
                entry = &dspsub2_cardSlotSummaries[dspsub2_cardBlockIndices[i]];
                if (entry->stage == -1) {
                    if (menu->saving) {
                        dspsub2_cardDrawCtx.x = dspsub2_slotEntryCoords[i][0];
                        row = dspsub2_scrollTopY - 0x60;
                        dspsub2_cardDrawCtx.y = dspsub2_slotEntryCoords[i][1] - row;
                        dspsub2_cardDrawCtx.kind = 1;
                        dspsub2_cardDrawCtx.unk8 = dspsub2_cardDrawStyle;
                        dspsub2_DrawMenuList(1, 3, entry->slot, i == menu->selection);
                    }
                } else {
                    dspsub2_cardDrawCtx.x = dspsub2_slotEntryCoords[i][0];
                    row = dspsub2_scrollTopY - 0x60;
                    dspsub2_cardDrawCtx.y = dspsub2_slotEntryCoords[i][1] - row;
                    dspsub2_cardDrawCtx.kind = 1;
                    dspsub2_cardDrawCtx.unk8 = dspsub2_cardDrawStyle;
                    sel = i == menu->selection;
                    dspsub2_DrawMenuList(0, 3, entry->slot, sel);
                    dspsub2_DrawLabeledDigits(entry->adventurePoints, dspsub2_cardDrawCtx.x + 0x54, dspsub2_cardDrawCtx.y + 4, sel);
                    dspsub2_DrawPlayTime(entry->playFrames, dspsub2_cardDrawCtx.x + 0x54, dspsub2_cardDrawCtx.y + 0xC, sel);
                    dspsub2_DrawTwoDigits(entry->lives, dspsub2_cardDrawCtx.x + 0x20, dspsub2_cardDrawCtx.y + 2);
                    dspsub2_DrawTwoDigits(entry->eventProgress, dspsub2_cardDrawCtx.x + 0x84, dspsub2_cardDrawCtx.y + 0x16);
                    dspsub2_DrawMessage(entry->stage, entry->area, dspsub2_cardDrawCtx.x + 4, dspsub2_cardDrawCtx.y + 0x18);
                }
            }
            if (dspsub2_scrollTopY > 0) {
                dspsub2_DrawSprite16(0, 0x98, 0x51);
            }
            if (dspsub2_scrollTopY < (((dspsub2_cardFileCount - 1) >> 1) - 1) * 56) {
                dspsub2_DrawSprite16(1, 0x98, 0xC6);
            }
        }
        break;
#else
    case 1:
        if (dspsub2_cardOpStatus == 0) {
            msg = 1;
        } else if (dspsub2_cardActiveSlot == 0) {
            msg = 2;
        } else {
            msg = 0x11;
        }
        dspsub2_DrawPromptWindow(msg);
        dspsub2_DrawYesNoPrompt(dspsub2_cardSlotPresent[0], dspsub2_cardSlotPresent[1], dspsub2_cardActiveSlot);
        break;
    case 2:
    case 3:
    case 4:
        card = &dspsub2_cardStates[menu->slot];
        switch (menu->message) {
        case 0:
            if (!menu->saving) {
                dspsub2_DrawPromptWindow(0);
            } else {
                dspsub2_DrawPromptWindow(0x13);
            }
            break;
        case 1:
            dspsub2_DrawPromptWindow(1);
            break;
        case 2:
            dspsub2_DrawPromptWindow(2);
            break;
        case 3:
            if (menu->saving || card->saves) {
                dspsub2_DrawPromptWindow(0xB);
            } else {
                dspsub2_DrawPromptWindow(0xE);
            }
            break;
        case 4:
            dspsub2_DrawPromptWindow(3);
            break;
        case 5:
            if (menu->saving) {
                dspsub2_DrawPromptWindow(4);
            } else {
                dspsub2_DrawPromptWindow(0xE);
            }
            break;
        case 6:
            dspsub2_DrawPromptWindow(5);
            break;
        case 7:
            dspsub2_DrawPromptWindow(0xD);
            break;
        case 8:
            dspsub2_DrawPromptWindow(6);
            break;
        case 9:
            dspsub2_DrawPromptWindow(7);
            break;
        case 10:
            dspsub2_DrawPromptWindow(8);
            break;
        case 11:
            dspsub2_DrawPromptWindow(9);
            break;
        case 12:
            dspsub2_DrawPromptWindow(0xA);
            break;
        case 13:
            dspsub2_DrawPromptWindow(0xC);
            break;
        case 14:
            dspsub2_DrawPromptWindow(0x10);
            break;
#ifdef VERSION_EU
        case 15:
            if (!menu->saving) {
                dspsub2_DrawPromptWindow(0x15);
            } else {
                dspsub2_DrawPromptWindow(0x14);
            }
            break;
#endif
        }
        /* Three separate tests on the poll result, as in the original. */
        if (card->poll != -1 && card->poll >= 0 && card->poll == 0 && card->status == 2) {
            if (dspsub2_cardFileCount[menu->slot] != 0) {
#ifdef VERSION_EU
                dspsub2_cardDrawCtx.kind = 1;
                dspsub2_DrawFixedSprites(2, dspsub2_slotEntryCoords[menu->selection][0], (s16)(dspsub2_scrollCurY - (s16)(dspsub2_scrollTopY - 0x58)));
#else
                top = dspsub2_scrollTopY - 0x48;
                dspsub2_cardDrawCtx.kind = 1;
                dspsub2_DrawFixedSprites(2, dspsub2_slotEntryCoords[menu->selection][0], dspsub2_scrollCurY - top);
#endif
            }
            for (i = 0; i < dspsub2_cardFileCount[menu->slot]; i++) {
                entry = &dspsub2_cardSlotSummaries[menu->slot][dspsub2_cardBlockIndices[menu->slot][i]];
                if (entry->stage == -1) {
                    if (menu->saving) {
                        dspsub2_cardDrawCtx.x = dspsub2_slotEntryCoords[i][0];
#ifdef VERSION_EU
                        row = dspsub2_scrollTopY - 0x58;
#else
                        row = dspsub2_scrollTopY - 0x48;
#endif
                        dspsub2_cardDrawCtx.y = dspsub2_slotEntryCoords[i][1] - row;
                        dspsub2_cardDrawCtx.kind = 1;
                        dspsub2_cardDrawCtx.unk8 = dspsub2_cardDrawStyle;
                        dspsub2_DrawMenuList(1, 3, entry->slot, i == menu->selection);
                    }
                } else {
                    dspsub2_cardDrawCtx.x = dspsub2_slotEntryCoords[i][0];
#ifdef VERSION_EU
                    row = dspsub2_scrollTopY - 0x58;
#else
                    row = dspsub2_scrollTopY - 0x48;
#endif
                    dspsub2_cardDrawCtx.y = dspsub2_slotEntryCoords[i][1] - row;
                    dspsub2_cardDrawCtx.kind = 1;
                    dspsub2_cardDrawCtx.unk8 = dspsub2_cardDrawStyle;
                    sel = i == menu->selection;
                    dspsub2_DrawMenuList(0, 3, entry->slot, sel);
#ifdef VERSION_EU
                    dspsub2_DrawLabeledDigits(entry->adventurePoints, (s16)(dspsub2_cardDrawCtx.x + 0xC0), (s16)(dspsub2_cardDrawCtx.y + 3), sel);
                    dspsub2_DrawPlayTime(entry->playFrames, (s16)(dspsub2_cardDrawCtx.x + 0x7C), (s16)(dspsub2_cardDrawCtx.y + 3), sel);
                    dspsub2_DrawTwoDigits(entry->lives, (s16)(dspsub2_cardDrawCtx.x + 0x38), (s16)(dspsub2_cardDrawCtx.y + 2), 0);
                    dspsub2_DrawTwoDigits(entry->slot + 1, (s16)(dspsub2_cardDrawCtx.x + 10), (s16)(dspsub2_cardDrawCtx.y + 6), 1);
                    dspsub2_DrawTwoDigits(entry->eventProgress, (s16)(dspsub2_cardDrawCtx.x + 0x68), (s16)(dspsub2_cardDrawCtx.y + 2), 0);
                    dspsub2_DrawMessage(entry->stage, entry->area, (s16)(dspsub2_cardDrawCtx.x + 0x20), (s16)(dspsub2_cardDrawCtx.y + 0x14));
#else
                    dspsub2_DrawLabeledDigits(entry->adventurePoints, dspsub2_cardDrawCtx.x + 0xC0, dspsub2_cardDrawCtx.y + 3, sel);
                    dspsub2_DrawPlayTime(entry->playFrames, dspsub2_cardDrawCtx.x + 0x7C, dspsub2_cardDrawCtx.y + 3, sel);
                    dspsub2_DrawTwoDigits(entry->lives, dspsub2_cardDrawCtx.x + 0x38, dspsub2_cardDrawCtx.y + 2, 0);
                    dspsub2_DrawTwoDigits(entry->slot + 1, dspsub2_cardDrawCtx.x + 10, dspsub2_cardDrawCtx.y + 6, 1);
                    dspsub2_DrawTwoDigits(entry->eventProgress, dspsub2_cardDrawCtx.x + 0x68, dspsub2_cardDrawCtx.y + 2, 0);
                    dspsub2_DrawMessage(entry->stage, entry->area, dspsub2_cardDrawCtx.x + 0x20, dspsub2_cardDrawCtx.y + 0x14);
#endif
                }
            }
            if (dspsub2_scrollTopY > 0) {
#ifdef VERSION_EU
                dspsub2_DrawSprite16(0, 8, 0x48);
#else
                dspsub2_DrawSprite16(0, 8, 0x38);
#endif
            }
            if (dspsub2_scrollTopY < (dspsub2_cardFileCount[menu->slot] - 3) * 40) {
#ifdef VERSION_EU
                dspsub2_DrawSprite16(1, 8, 0xC8);
#else
                dspsub2_DrawSprite16(1, 8, 0xB8);
#endif
            }
        }
        break;
#endif
    }
}

#ifndef VERSION_JP
/* Probably a yes/no prompt: draws the two option labels (if enabled), the
   cursor on option `sel` (1 or 2) and the window frame. */
void dspsub2_DrawYesNoPrompt(s32 opt1, s32 opt2, s32 sel) {
    DspWin w;

    if (sel != 0) {
#ifdef VERSION_EU
        dspsub2_DrawOptionSprites(dspsub2_euOptionSprites, 0x74, 0x70);
        if (opt1 != 0) {
            dspsub2_DrawOptionSprites(dspsub2_menuRowCoordsA, 0x68, 0x88);
        }
        if (opt2 != 0) {
            dspsub2_DrawOptionSprites(dspsub2_menuRowCoordsB, 0xA8, 0x88);
        }
        if (sel == 1) {
            dspsub2_DrawCursorTile(0x68, 0x80);
        } else if (sel == 2) {
            dspsub2_DrawCursorTile(0xA8, 0x80);
        }
        dspsub2_cardDrawCtx.kind = 1;
        Gfx_AddDrawMode(1, 1);
        w.unk10 = -1;
        w.x = 0x60;
        w.y = 0x60;
        w.w = 0x80;
        w.h = 0x38;
#else
        if (opt1 != 0) {
            dspsub2_DrawOptionSprites(dspsub2_menuRowCoordsA, 0x68, 0x78);
        }
        if (opt2 != 0) {
            dspsub2_DrawOptionSprites(dspsub2_menuRowCoordsB, 0xA8, 0x78);
        }
        if (sel == 1) {
            dspsub2_DrawCursorTile(0x68, 0x70);
        } else if (sel == 2) {
            dspsub2_DrawCursorTile(0xA8, 0x70);
        }
        dspsub2_cardDrawCtx.kind = 1;
        Gfx_AddDrawMode(1, 1);
        w.unk10 = -1;
        w.x = 0x60;
        w.y = 0x68;
        w.w = 0x80;
        w.h = 0x20;
#endif
        Gfx_DrawWindow(&w, 0, 0x14);
    }
}

/* Draw the sprite list for a menu option. */
void dspsub2_DrawOptionSprites(s16 *p, s16 x, s16 y) {
#ifdef VERSION_EU
    register u8 *cursor asm("v0");
    s32 next;
    CardSprite *prim;
    u32 *ot;

    do {
        prim = (CardSprite *)sp_NextPrim;
        prim->len = 4;
        prim->code = 0x64;
        prim->r = 128;
        prim->g = 128;
        prim->b = 128;
        prim->code &= ~2;
        prim->x = x + p[0];
        prim->y = y + p[1];
        prim->u = p[2];
        prim->v = p[3];
        prim->w = p[4];
        prim->h = p[5];
        prim->clut = GetClut(p[6], p[7]);
        ot = (u32 *)sp_CurFrameBuffer;
        prim->tag = ot[1];
        ot[1] = (ot[1] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
        cursor = sp_NextPrim;
        p += 8;
        next = *p;
        sp_NextPrim = cursor + sizeof(CardSprite);
    } while (next != -1);
#else
    register u8 *cursor asm("v0");
    s32 next;
    u32 *prim;
    u32 *ot;
    CardSprite *sprite = CARD_SPRITE;

    do {
        sprite->len = 4;
        sprite->code = 0x64;
        sprite->r = 128;
        sprite->g = 128;
        sprite->b = 128;
        sprite->code &= ~2;
        sprite->x = x + p[0];
        sprite->y = y + p[1];
        sprite->u = p[2];
        sprite->v = p[3];
        sprite->w = p[4];
        sprite->h = p[5];
        sprite->clut = GetClut(p[6], p[7]);
        prim = (u32 *)sp_NextPrim;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)sp_CurFrameBuffer;
        ((CardSprite *)prim)->tag = ot[1];
        ot[1] = (ot[1] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
        cursor = sp_NextPrim;
        p += 8;
        next = *p;
        sp_NextPrim = cursor + sizeof(CardSprite);
    } while (next != -1);
#endif
}

/* Draws a 0x30 x 0x10 green tile at (x, y) (probably a cursor). */
void dspsub2_DrawCursorTile(s16 x, s16 y) {
    u32 *prim;

    SCR->x0 = x;
    prim = (u32 *)sp_NextPrim;
    SCR->len = 3;
    SCR->code = 0x60;
    SCR->r0 = 0;
    SCR->g0 = 0xFF;
    SCR->b0 = 0;
    SCR->code = 0x60;
    SCR->y0 = y;
    SCR->w = 0x30;
    SCR->h = 0x10;
    *(STile *)prim = *SCR;
    {
        u32 *ot = (u32 *)sp_CurFrameBuffer;
        *prim = (*prim & 0xFF000000) | (ot[1] & 0xFFFFFF);
        sp_NextPrim += 0x10;
        ot[1] = (ot[1] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
    }
}
#endif

extern s16 dspsub2_cardFrameSprites[], dspsub2_cardPanelSprites[];
extern void *dspsub2_panelTextData;

/* Draw either menu list, with an inset message for the second list. */
void dspsub2_DrawMenuList(s32 kind, s32 depth, s32 palette, s32 bright) {
    register u8 *cursor asm("v0");
    s32 next;
    u32 *prim;
    u32 *ot;
    CardSprite *sprite = CARD_SPRITE;
    s16 *p;
    s16 x, y;

    if (!kind) {
        p = dspsub2_cardFrameSprites;
    } else {
        s16 *pos = &dspsub2_cardDrawCtx.x;

        dspsub2_cardDrawCtx.kind = 4;
        x = *pos;
        y = dspsub2_cardDrawCtx.y;
        *pos += 16;
        dspsub2_cardDrawCtx.y += 16;
        dspsub2_cardDrawCtx.clut = GetClut(336, 496);
        p = dspsub2_cardPanelSprites;
        dspsub2_cardDrawCtx.font = dspsub2_cardFontData;
        dspsub2_cardDrawCtx.data = dspsub2_panelTextData;
#ifdef VERSION_JP
        dspsub2_DrawString(6);
#else
        dspsub2_DrawString(6, 0);
#endif
        *pos = x;
        dspsub2_cardDrawCtx.y = y;
    }

    do {
        sprite->len = 4;
        sprite->code = 0x64;
        if (bright) {
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
        } else {
            sprite->r = 80;
            sprite->g = 80;
            sprite->b = 80;
        }
        sprite->code &= ~2;
        sprite->x = dspsub2_cardDrawCtx.x + p[0];
        sprite->y = dspsub2_cardDrawCtx.y + p[1];
        sprite->u = p[2];
        sprite->v = p[3];
        sprite->w = p[4];
        sprite->h = p[5];
#ifdef VERSION_JP
        if (p[0] == 0) {
#else
        if ((u32)p >= (u32)dspsub2_cardPanelSprites) {
#endif
            sprite->clut = GetClut(320, palette + 496);
        } else {
            sprite->clut = GetClut(p[6], p[7]);
        }
        prim = (u32 *)sp_NextPrim;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)sp_CurFrameBuffer;
        ((CardSprite *)prim)->tag = ot[depth + 4];
        ot[depth + 4] = (ot[depth + 4] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
        cursor = sp_NextPrim;
        p += 8;
        next = *p;
        sp_NextPrim = cursor + sizeof(CardSprite);
    } while (next != -1);
    dspsub2_cardDrawCtx.kind = 1;
    Gfx_AddDrawMode(1, depth + 4);
}

extern s16 dspsub2_menuRowCoordsC[];

/* Draw the fixed menu sprite list at the requested depth. */
void dspsub2_DrawFixedSprites(s32 depth, s32 posX, s32 posY) {
#ifdef VERSION_JP
    /* Keep the OT link address mask in a3. */
    register u32 mask asm("a3");
    u32 *prim;
    u32 *ot;
    CardSprite *sprite = CARD_SPRITE;

    sprite->len = 4;
    sprite->code = 0x64;
    sprite->code |= 1;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code &= ~2;
    sprite->x = posX - 4;
    sprite->y = posY - 4;
    sprite->u = 0;
    sprite->v = 0x70;
    sprite->w = 0xA0;
    sprite->h = 0x30;
    sprite->clut = GetClut(0x130, 0x1F2);
    mask = 0xFFFFFF;
    prim = (u32 *)sp_NextPrim;
    *(CardSprite *)prim = *sprite;
    ot = (u32 *)sp_CurFrameBuffer;
    *prim = (*prim & 0xFF000000) | (ot[depth] & mask);
    ot[depth] = (ot[depth] & 0xFF000000) | ((u32)prim & mask);
    sp_NextPrim += sizeof(CardSprite);
    Gfx_AddDrawMode(dspsub2_cardDrawCtx.kind, depth);
#else
    s16 x = posX;
    s16 y = posY;
    register u8 *cursor asm("v0");
    s32 next;
    u32 *prim;
    u32 *ot;
    CardSprite *sprite = CARD_SPRITE;
    s16 *p = dspsub2_menuRowCoordsC;

    do {
        sprite->len = 4;
        sprite->code = 0x65;
        sprite->r = 128;
        sprite->g = 128;
        sprite->b = 128;
        sprite->code &= ~2;
        sprite->x = x + p[0];
        sprite->y = y + p[1];
        sprite->u = p[2];
        sprite->v = p[3];
        sprite->w = p[4];
        sprite->h = p[5];
        sprite->clut = GetClut(304, 498);
        prim = (u32 *)sp_NextPrim;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)sp_CurFrameBuffer;
        ((CardSprite *)prim)->tag = ot[depth];
        ot[depth] = (ot[depth] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
        cursor = sp_NextPrim;
        p += 8;
        next = *p;
        sp_NextPrim = cursor + sizeof(CardSprite);
    } while (next != -1);
    Gfx_AddDrawMode(dspsub2_cardDrawCtx.kind, depth);
#endif
}

/* Draw either of the two texture rows at the requested depth. */
void dspsub2_DrawTexRow(s32 row, s32 depth, s32 x, s32 y) {
    /* Reuse v0 for both command writes and a3 for the low 24 bits of each link. */
    register s32 value asm("v0");
    register u32 mask asm("a3");
    u32 *prim;
    u32 *ot;
    CardSprite *sprite = CARD_SPRITE;

    value = 4;
    sprite->len = value;
    value = 0x65;
    sprite->code = value;
    value = 128;
    sprite->r = value;
    sprite->g = value;
    sprite->b = value;
    value = 0x65;
    sprite->code = value;
    sprite->x = x;
    sprite->y = y;
    if (row) {
        sprite->u = 168;
        sprite->v = 120;
    } else {
        sprite->u = 168;
        sprite->v = 136;
    }
    sprite->w = 40;
    sprite->h = 16;
    sprite->clut = GetClut(304, 499);
    mask = 0xFFFFFF;
    prim = (u32 *)sp_NextPrim;
    *(CardSprite *)prim = *sprite;
    ot = (u32 *)sp_CurFrameBuffer;
    *prim = (*prim & 0xFF000000) | (ot[depth] & mask);
    ot[depth] = (ot[depth] & 0xFF000000) | ((u32)prim & mask);
    sp_NextPrim += sizeof(CardSprite);
    Gfx_AddDrawMode(dspsub2_cardDrawCtx.kind, depth);
}

extern s16 dspsub2_dialogBoxRects[][4];
#ifdef VERSION_EU
extern s16 dspsub2_confirmRectA[][4], dspsub2_confirmRectB[][4], dspsub2_confirmRectC[][4];
#else
extern s16 dspsub2_confirmRectA[][2], dspsub2_confirmRectB[][2], dspsub2_confirmRectC[][2];
#endif
extern void *dspsub2_dialogTextTable[], *dspsub2_dialogTextDefault;

/* Draw the card prompt, its optional selection marker and the footer. */
void dspsub2_DrawPromptWindow(s32 index) {
    DspWin w;
    s16 *rect = dspsub2_dialogBoxRects[index];
#ifdef VERSION_EU
    s16 y = rect[1] - (s16)(rect[3] / 2 - 128);
    STile *tile = SCR;
    s16 x = 0x40;
#else
    s16 x = rect[0] - (s16)(rect[2] / 2 - 160);
    s16 y = rect[1] - (s16)(rect[3] / 2 - 112);
    STile *tile = SCR;
#endif
    STile *prim;

    dspsub2_cardDrawCtx.x = x + 8;
    dspsub2_cardDrawCtx.y = y + 8;
    dspsub2_cardDrawCtx.kind = 4;
    dspsub2_cardDrawCtx.clut = GetClut(336, 496);
    dspsub2_cardDrawCtx.data = dspsub2_dialogTextTable[index];
    dspsub2_cardDrawCtx.font = dspsub2_cardFontData;
#ifdef VERSION_JP
    dspsub2_DrawString(1);
    w.unk10 = -1;
    w.x = x;
    w.y = y;
    w.w = rect[2];
    w.h = rect[3];
    Gfx_DrawWindow(&w, 0, 20);
#else
    dspsub2_DrawString(1, 1);
    if (index == 7 || index == 12 || index == 16) {
        tile->len = 3;
        tile->code = 0x60;
        tile->r0 = 0;
        tile->g0 = 255;
        tile->b0 = 0;
        tile->code &= ~2;
        switch (index) {
        case 7:
            tile->x0 = x + dspsub2_confirmRectA[dspsub2_confirmChoice][0];
            tile->y0 = y + dspsub2_confirmRectA[dspsub2_confirmChoice][1];
#ifdef VERSION_EU
            tile->w = dspsub2_confirmRectA[dspsub2_confirmChoice][2];
            tile->h = dspsub2_confirmRectA[dspsub2_confirmChoice][3];
#endif
            break;
        case 12:
            tile->x0 = x + dspsub2_confirmRectB[dspsub2_confirmChoice][0];
            tile->y0 = y + dspsub2_confirmRectB[dspsub2_confirmChoice][1];
#ifdef VERSION_EU
            tile->w = dspsub2_confirmRectB[dspsub2_confirmChoice][2];
            tile->h = dspsub2_confirmRectB[dspsub2_confirmChoice][3];
#endif
            break;
        case 16:
            tile->x0 = x + dspsub2_confirmRectC[dspsub2_confirmChoice][0];
            tile->y0 = y + dspsub2_confirmRectC[dspsub2_confirmChoice][1];
#ifdef VERSION_EU
            tile->w = dspsub2_confirmRectC[dspsub2_confirmChoice][2];
            tile->h = dspsub2_confirmRectC[dspsub2_confirmChoice][3];
#endif
            break;
        }
#ifndef VERSION_EU
        tile->w = 24;
        tile->h = 12;
#endif
        prim = (STile *)sp_NextPrim;
        *prim = *tile;
        prim->addr = ((STile *)(sp_CurFrameBuffer + 4))->addr;
        ((STile *)(sp_CurFrameBuffer + 4))->addr = (u32)prim;
        sp_NextPrim += sizeof(*prim);
    }
    w.unk10 = -1;
    w.x = x;
    w.y = y;
#ifdef VERSION_EU
    w.w = sp_MsgBoxWidth + 16;
    w.h = sp_MsgBoxHeight + 16;
    Gfx_DrawWindow(&w, 0, 20);
    dspsub2_cardDrawCtx.x = 0x50;
    dspsub2_cardDrawCtx.y = 0xD4;
    dspsub2_cardDrawCtx.kind = 4;
    dspsub2_cardDrawCtx.clut = GetClut(336, 496);
    dspsub2_cardDrawCtx.data = dspsub2_dialogTextDefault;
    dspsub2_cardDrawCtx.font = dspsub2_cardFontData;
    dspsub2_DrawString(1, 2);
#else
    w.w = rect[2];
    w.h = rect[3];
    Gfx_DrawWindow(&w, 0, 20);
    dspsub2_cardDrawCtx.x = 40;
    dspsub2_cardDrawCtx.y = 196;
    dspsub2_cardDrawCtx.kind = 4;
    dspsub2_cardDrawCtx.clut = GetClut(336, 496);
    dspsub2_cardDrawCtx.data = dspsub2_dialogTextDefault;
    dspsub2_cardDrawCtx.font = dspsub2_cardFontData;
    dspsub2_DrawString(1, 1);
#endif
#endif
}

/* Font glyph record: texture position, size and a flag for glyphs drawn
   up and to the left of the pen without advancing it. */
typedef struct {
    u8 u, v, w, h, overlay;
} DspGlyph;

/* Draw the text string in dspsub2_cardDrawCtx at the given depth. Codes -7 to -1
   are controls: -6 skips three halfwords, -3 starts a new line when
   newline is set; other codes index the font. */
#ifdef VERSION_JP
void dspsub2_DrawString(s32 depth) {
#else
void dspsub2_DrawString(s32 depth, s32 newline) {
#endif
    DrawEnvBuf env;
    u8 glyph[5];
    CardSprite *sprite = CARD_SPRITE;
#ifdef VERSION_EU
    /* Keep the text cursor and Y coordinate in t0/t1 so global-alloc leaves a3 for x. */
    register s16 *s asm("t0");
    s16 c;
    u16 x;
    register u16 y asm("t1");
    s16 lineW;
#else
    s16 *s;
    s16 c;
    u16 x, y;
#endif
    DspGlyph *font;
    u32 *prim;
    u32 *ot;

    GetDrawEnv(&env);
    Gfx_AddDrawMode((u16)env.tpage, depth);
    s = dspsub2_cardDrawCtx.data;
    x = dspsub2_cardDrawCtx.x;
    y = dspsub2_cardDrawCtx.y;
    font = dspsub2_cardDrawCtx.font;
#ifdef VERSION_EU
    lineW = 0;
    sp_MsgBoxWidth = 0;
    sp_MsgBoxHeight = 0;
#endif
    while ((c = *s++) != -1) {
#ifdef VERSION_EU
        if (newline == 2 && c == 0xA8) {
            dspsub2_cardDrawCtx.x = 0x50;
            dspsub2_cardDrawCtx.y += 16;
            x = dspsub2_cardDrawCtx.x;
            y = dspsub2_cardDrawCtx.y;
        }
#endif
        switch (c) {
        case -7:
        case -5:
        case -1:
            break;
        case -6:
            s += 3;
            break;
        case -3:
#ifdef VERSION_JP
            y += 14;
            x = dspsub2_cardDrawCtx.x;
#else
            if (newline) {
#ifdef VERSION_EU
                sp_MsgBoxHeight += 8;
                y += 9;
                x = dspsub2_cardDrawCtx.x;
                if (sp_MsgBoxWidth < lineW) {
                    sp_MsgBoxWidth = lineW;
                }
                lineW = 0;
#else
                y += 9;
                x = dspsub2_cardDrawCtx.x;
#endif
            }
#endif
            break;
        default:
            glyph[0] = font[c].u;
            glyph[1] = font[c].v;
            glyph[2] = font[c].w;
            glyph[3] = font[c].h;
#ifdef VERSION_EU
            lineW += 8;
#endif
            glyph[4] = font[c].overlay;
            sprite->len = 4;
            sprite->code = 0x64;
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
            sprite->x = x;
            if (glyph[4] == 0) {
                if (glyph[2] >= 11) {
                    sprite->y = y - 2;
                } else {
                    sprite->y = y;
                }
                sprite->u = glyph[0];
                sprite->v = glyph[1];
                x += glyph[2];
            } else {
                sprite->x = x - 11;
                sprite->y = y - 10;
                sprite->u = glyph[0];
                sprite->v = glyph[1];
            }
            sprite->w = glyph[2];
            sprite->h = glyph[3];
            sprite->clut = dspsub2_cardDrawCtx.clut;
            prim = (u32 *)sp_NextPrim;
            *(CardSprite *)prim = *sprite;
            ot = (u32 *)sp_CurFrameBuffer;
#ifdef VERSION_EU
            ((CardSprite *)prim)->tag = ((CardSprite *)&ot[depth])->tag;
            ((CardSprite *)&ot[depth])->tag = (u32)prim;
#else
            ((CardSprite *)prim)->tag = ot[depth];
            ot[depth] = (ot[depth] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
#endif
            sp_NextPrim += sizeof(CardSprite);
            break;
        }
    }
#ifdef VERSION_EU
    if (lineW > sp_MsgBoxWidth) {
        sp_MsgBoxWidth = lineW;
    }
#endif
    Gfx_AddDrawMode(dspsub2_cardDrawCtx.kind, depth);
}

extern u8 dspsub2_iconSpriteSizes[], dspsub2_iconSpriteV[];

/* Struct-aliased tag word preserves GCC's bitfield scheduling while binding the mask register. */
typedef struct {
    u32 w;
} TagWord;

/* Draw a two-character label and up to eight decimal digits, suppressing leading zeros. */
void dspsub2_DrawLabeledDigits(s32 value, s32 posX, s32 posY, s32 bright) {
#ifdef VERSION_JP
    s16 x, y;
    s32 selected;
    u8 digits[8];
    u8 *digit;
    s32 i;
    s32 shown;
    CardSprite *sprite = CARD_SPRITE;
    u32 *prim;
    u32 *ot;
    FrameBuffer *page;
    u32 *mode;
    /* Reuse v0 for U/size so loop.c does not hoist 8; use a1 for the mode mask. */
    register s32 sz asm("v0");
    register u32 mask asm("a1");

    selected = bright;
    x = posX;
    y = posY;
    for (i = 0; i < 2; i++) {
        sprite->len = 4;
        sprite->code = 0x64;
        if (selected) {
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
        } else {
            sprite->r = 80;
            sprite->g = 80;
            sprite->b = 80;
        }
        sprite->code &= 0xFD;
        sprite->x = x + (i - 3) * 8;
        sprite->y = y;
        sz = *(u16 *)(dspsub2_iconSpriteSizes + (i << 2));
        sprite->u = sz;
        sprite->v = *(u16 *)(dspsub2_iconSpriteV + (i << 2));
        sz = 8;
        sprite->w = sz;
        sprite->h = sz;
        sprite->clut = GetClut(368, 496);
        prim = (u32 *)sp_NextPrim;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)sp_CurFrameBuffer;
        ((CardSprite *)prim)->tag = ((CardSprite *)&ot[6])->tag;
        sp_NextPrim += sizeof(CardSprite);
        ((CardSprite *)&ot[6])->tag = (u32)prim;
    }

    digit = digits;
    *digit++ = value / 10000000 % 10;
    *digit++ = value / 1000000 % 10;
    *digit++ = value / 100000 % 10;
    *digit++ = value / 10000 % 10;
    *digit++ = value / 1000 % 10;
    *digit++ = value / 100 % 10;
    *digit++ = value / 10 % 10;
    *digit++ = value % 10;

    digit = digits;
    shown = 0;
    for (i = 0; i < 8; i++, digit++) {
        if (i == 7 || *digit || shown) {
            sprite->len = 4;
            sprite->code = 0x64;
            if (selected) {
                sprite->r = 128;
                sprite->g = 128;
                sprite->b = 128;
            } else {
                sprite->r = 80;
                sprite->g = 80;
                sprite->b = 80;
            }
            sprite->code &= 0xFD;
            sprite->x = x + i * 8;
            sprite->y = y;
            sprite->u = *digit * 8;
            sprite->v = 24;
            sprite->w = 8;
            sprite->h = 8;
            sprite->clut = GetClut(368, 496);
            prim = (u32 *)sp_NextPrim;
            *(CardSprite *)prim = *sprite;
            ot = (u32 *)sp_CurFrameBuffer;
            ((CardSprite *)prim)->tag = ((CardSprite *)&ot[6])->tag;
            sp_NextPrim += sizeof(CardSprite);
            shown++;
            ((CardSprite *)&ot[6])->tag = (u32)prim;
        }
    }

    mode = (u32 *)sp_NextPrim;
    SetDrawMode(mode, 0, 0, (u16)GetTPage(0, 0, 320, 256), NULL);
    mask = 0xFFFFFF;
    page = (FrameBuffer *)sp_CurFrameBuffer;
    *mode = (*mode & 0xFF000000) | (page->ot[6] & mask);
    sp_NextPrim += 12;
    page->ot[6] = (page->ot[6] & 0xFF000000) | ((u32)mode & mask);
#else
    s16 x, y;
    s32 selected;
    u8 digits[8];
    u8 *digit;
    s32 i;
    /* Keep loop invariants, cursors, counters and OT masks in the original registers
     * without binding value so GCC keeps the units remainder in v0. */
    register s32 column asm("s2");
    register u8 *dp asm("s6");
    register s32 shown asm("s4");
    register s32 lit2 asm("s7");
    register s32 dim2 asm("s5");
    register s32 lit1 asm("s7");
    register s32 dim1 asm("s6");
    register u32 m1 asm("s4");
    register u32 m2 asm("s3");
    /* Reuse v0 for the U load and 8x8 size so loop.c does not hoist 8 out of loop 1. */
    register s32 sz asm("v0");
    CardSprite *sprite = CARD_SPRITE;
    u32 *prim;
    u32 *ot;
    FrameBuffer *page;
    u32 *mode;
    /* Use a1 for the mode packet mask after the digit loop. */
    register u32 mask asm("a1");

    selected = bright;
    x = posX;
    y = posY;
    i = 0;
    lit1 = 128;
    dim1 = 80;
    m1 = 0xFFFFFF;
    for (; i < 2; i++) {
        sprite->len = 4;
        sprite->code = 0x64;
        if (selected) {
            sprite->r = lit1;
            sprite->g = lit1;
            sprite->b = lit1;
        } else {
            sprite->r = dim1;
            sprite->g = dim1;
            sprite->b = dim1;
        }
        sprite->code &= 0xFD;
#ifdef VERSION_JP
        sprite->x = x + (i - 3) * 8;
#else
        sprite->x = x + (i - 2) * 8;
#endif
        sprite->y = y;
        sz = *(u16 *)(dspsub2_iconSpriteSizes + (i << 2));
        sprite->u = sz;
        sprite->v = *(u16 *)(dspsub2_iconSpriteV + (i << 2));
        sz = 8;
        sprite->w = sz;
        sprite->h = sz;
        sprite->clut = GetClut(368, 496);
        prim = (u32 *)sp_NextPrim;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)sp_CurFrameBuffer;
        ((TagWord *)prim)->w = (((TagWord *)prim)->w & 0xFF000000) | (((TagWord *)&ot[6])->w & m1);
        sp_NextPrim += sizeof(CardSprite);
        ((TagWord *)&ot[6])->w = (((TagWord *)&ot[6])->w & 0xFF000000) | ((u32)prim & m1);
    }

    digit = digits;
    *digit++ = value / 10000000 % 10;
    *digit++ = value / 1000000 % 10;
    *digit++ = value / 100000 % 10;
    *digit++ = value / 10000 % 10;
    *digit++ = value / 1000 % 10;
    *digit++ = value / 100 % 10;
    *digit++ = value / 10 % 10;
    *digit++ = value % 10;

    dp = digits;
#ifndef VERSION_JP
    if (digits[0] || digits[1]) {
        column = 0;
    } else {
        column = 1;
    }
#endif
    shown = 0;
    i = 0;
    lit2 = 128;
    dim2 = 80;
    m2 = 0xFFFFFF;
    for (; i < 8; i++, dp++) {
        if (i == 7 || *dp || shown) {
            sprite->len = 4;
            sprite->code = 0x64;
            if (selected) {
                sprite->r = lit2;
                sprite->g = lit2;
                sprite->b = lit2;
            } else {
                sprite->r = dim2;
                sprite->g = dim2;
                sprite->b = dim2;
            }
            sprite->code &= 0xFD;
#ifdef VERSION_JP
            sprite->x = x + i * 8;
#else
            sprite->x = x + column++ * 8;
#endif
            sprite->y = y;
            sprite->u = *dp * 8;
            sprite->v = 24;
            sprite->w = 8;
            sprite->h = 8;
            sprite->clut = GetClut(368, 496);
            shown++;
            prim = (u32 *)sp_NextPrim;
            *(CardSprite *)prim = *sprite;
            ot = (u32 *)sp_CurFrameBuffer;
            ((TagWord *)prim)->w = (((TagWord *)prim)->w & 0xFF000000) | (((TagWord *)&ot[6])->w & m2);
            sp_NextPrim += sizeof(CardSprite);
            ((TagWord *)&ot[6])->w = (((TagWord *)&ot[6])->w & 0xFF000000) | ((u32)prim & m2);
        }
    }

    mode = (u32 *)sp_NextPrim;
    SetDrawMode(mode, 0, 0, (u16)GetTPage(0, 0, 320, 256), NULL);
    mask = 0xFFFFFF;
    page = (FrameBuffer *)sp_CurFrameBuffer;
    *mode = (*mode & 0xFF000000) | (page->ot[6] & mask);
    sp_NextPrim += 12;
    page->ot[6] = (page->ot[6] & 0xFF000000) | ((u32)mode & mask);
#endif
}

#ifdef VERSION_JP
extern u8 dspsub2_jpSpriteSizeTbl[], dspsub2_jpSpriteVTable[];
#endif

/* Draw the elapsed hours and minutes, skipping leading zeros. */
void dspsub2_DrawPlayTime(s32 frames, s32 posX, s32 posY, s32 bright) {
#ifdef VERSION_JP
    s16 x, y;
    s32 selected;
    u8 digits[5];
    u8 *digit;
    s32 i;
    s32 totalHours, hours, minutes;
    /* Reuse v0 for U/size so loop.c does not hoist 8 out of loop 1. */
    register s32 sz asm("v0");
    CardSprite *sprite = CARD_SPRITE;
    u32 *prim;
    u32 *ot;
    FrameBuffer *page;
    u32 *mode;

    selected = bright;
    x = posX;
    y = posY;
    for (i = 0; i < 4; i++) {
        sprite->len = 4;
        sprite->code = 0x64;
        if (selected) {
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
        } else {
            sprite->r = 80;
            sprite->g = 80;
            sprite->b = 80;
        }
        sprite->code &= 0xFD;
        sprite->x = x + (i - 3) * 8;
        sprite->y = y;
        sz = *(u16 *)(dspsub2_jpSpriteSizeTbl + (i << 2));
        sprite->u = sz;
        sprite->v = *(u16 *)(dspsub2_jpSpriteVTable + (i << 2));
        sz = 8;
        sprite->w = sz;
        sprite->h = sz;
        sprite->clut = GetClut(368, 496);
        prim = (u32 *)sp_NextPrim;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)sp_CurFrameBuffer;
        ((CardSprite *)prim)->tag = ((CardSprite *)&ot[6])->tag;
        sp_NextPrim += sizeof(CardSprite);
        ((CardSprite *)&ot[6])->tag = (u32)prim;
    }

    totalHours = frames / 216000;
    hours = totalHours % 1000;
    minutes = frames / 3600 - totalHours * 60;
    digit = digits;
    *digit++ = hours / 100 % 10;
    *digit++ = hours / 10 % 10;
    *digit++ = hours % 10;
    *digit++ = minutes / 10 % 10;
    *digit = minutes % 10;
    for (i = 0, digit = digits; i < 6; i++) {
        sprite->len = 4;
        sprite->code = 0x64;
        if (selected) {
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
        } else {
            sprite->r = 80;
            sprite->g = 80;
            sprite->b = 80;
        }
        sprite->code &= 0xFD;
        sprite->x = x + (i + 2) * 8;
        sprite->y = y;
        if (i == 3) {
            sprite->u = 80;
            sprite->v = 24;
        } else {
            sprite->u = *digit++ * 8;
            sprite->v = 24;
        }
        sprite->w = 8;
        sprite->h = 8;
        sprite->clut = GetClut(368, 496);
        prim = (u32 *)sp_NextPrim;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)sp_CurFrameBuffer;
        ((CardSprite *)prim)->tag = ((CardSprite *)&ot[6])->tag;
        sp_NextPrim += sizeof(CardSprite);
        ((CardSprite *)&ot[6])->tag = (u32)prim;
    }
    mode = (u32 *)sp_NextPrim;
    SetDrawMode(mode, 0, 0, (u16)GetTPage(0, 0, 320, 256), NULL);
    page = (FrameBuffer *)sp_CurFrameBuffer;
    ((CardSprite *)mode)->tag = ((CardSprite *)&page->ot[6])->tag;
    sp_NextPrim += 12;
    ((CardSprite *)&page->ot[6])->tag = (u32)mode;
#else
    s16 x, y;
    s32 selected;
    u8 digits[5];
    u8 *digit;
    s32 i;
    /* Keep the digit count in s4 and the brightness pair in s6/s5
     * so the compiler leaves s3 for the ordering table mask. */
    register s32 shown asm("s4");
    CardSprite *sprite = CARD_SPRITE;
    u32 *prim;
    u32 *ot;
    FrameBuffer *page;
    u32 *mode;
    /* Use a1 for the mode packet mask after the digit loop. */
    register u32 mask asm("a1");
    register s32 lit asm("s6");
    register s32 dim asm("s5");
#ifdef VERSION_EU
    s32 totalHours = frames / 180000;
    s32 hours = totalHours % 1000;
    s32 minutes = frames / 3000 - totalHours * 60;
#else
    s32 hours = frames / 216000 % 1000;
    s32 minutes = frames / 3600 % 60;
#endif

    selected = bright;
    x = posX;
    y = posY;
    /* Advancing this pointer preserves the order of the divisions. */
    digit = digits;
    *digit++ = hours / 100 % 10;
    *digit++ = hours / 10 % 10;
    *digit++ = hours % 10;
    *digit++ = minutes / 10 % 10;
    *digit = minutes % 10;
    digit = digits;
    shown = 0;
    i = 0;
    lit = 128;
    dim = 80;
    for (; i < 6; i++, digit++) {
        if (i == 2 || *digit || shown) {
            sprite->len = 4;
            sprite->code = 0x64;
            if (selected) {
                sprite->r = lit;
                sprite->g = lit;
                sprite->b = lit;
            } else {
                sprite->r = dim;
                sprite->g = dim;
                sprite->b = dim;
            }
            sprite->code &= 0xFD;
            sprite->x = x + i * 8;
            sprite->y = y;
            if (i == 3) {
                digit--;
                /* The colon U coordinate shares the dim value of 80. */
                sprite->u = dim;
                sprite->v = 24;
            } else {
                sprite->u = *digit * 8;
                sprite->v = 24;
            }
            sprite->w = 8;
            sprite->h = 8;
            sprite->clut = GetClut(368, 496);
            shown++;
            prim = (u32 *)sp_NextPrim;
            *(CardSprite *)prim = *sprite;
            ot = (u32 *)sp_CurFrameBuffer;
            ((CardSprite *)prim)->tag = ot[6];
            ((CardSprite *)&ot[6])->tag = (u32)prim;
            sp_NextPrim += sizeof(CardSprite);
        }
    }
    mode = (u32 *)sp_NextPrim;
    SetDrawMode(mode, 0, 0, (u16)GetTPage(0, 0, 320, 256), NULL);
    mask = 0xFFFFFF;
    page = (FrameBuffer *)sp_CurFrameBuffer;
    *mode = (*mode & 0xFF000000) | (page->ot[6] & mask);
    sp_NextPrim += 12;
    page->ot[6] = (page->ot[6] & 0xFF000000) | ((u32)mode & mask);
#endif
}

extern u16 dspsub2_digitSpriteU[], dspsub2_digitSpriteV[], dspsub2_digitSpriteW[], dspsub2_digitSpriteH[];

/* Draw two decimal digits, optionally suppressing the leading zero. */
#ifdef VERSION_JP
void dspsub2_DrawTwoDigits(s32 n, s32 posX, s32 posY) {
#else
void dspsub2_DrawTwoDigits(s32 n, s32 posX, s32 posY, s32 leadingZero) {
#endif
    s16 x = posX;
    s16 y = posY;
    u8 digits[2];
    u8 *digit;
    s32 i;
#ifndef VERSION_JP
    /* Keep the column separate from the sprite tag mask across the loop. */
    register s32 column __asm__("s4");
#endif
    CardSprite *sprite = CARD_SPRITE;
    u32 *prim;
    u32 *ot;
    FrameBuffer *page;
    u32 *mode;
    /* Keep the mode packet address mask separate from its length mask. */
    register u32 mask __asm__("$5");

    digits[1] = n % 10;
    digits[0] = n / 10 % 10;
    digit = digits;
#ifndef VERSION_JP
    column = 0;
#endif
    for (i = 0; i < 2; i++, digit++) {
#ifdef VERSION_JP
        if (i || *digit) {
#else
        if (i || *digit || leadingZero) {
#endif
            s32 command = 0x65;
            sprite->len = 4;
            sprite->code = command;
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
#ifdef VERSION_JP
            sprite->x = x + i * 8;
            sprite->y = y;
#else
            sprite->x = x + column * 8;
            sprite->y = y;
            column++;
#endif
            sprite->u = dspsub2_digitSpriteU[*digit * 8];
            sprite->v = dspsub2_digitSpriteV[*digit * 8];
            sprite->w = dspsub2_digitSpriteW[*digit * 8];
            sprite->h = dspsub2_digitSpriteH[*digit * 8];
            sprite->clut = GetClut(304, 496);
            prim = (u32 *)sp_NextPrim;
            *(CardSprite *)prim = *sprite;
            ot = (u32 *)sp_CurFrameBuffer;
            ((CardSprite *)prim)->tag = ot[6];
            ((CardSprite *)&ot[6])->tag = (u32)prim;
            sp_NextPrim += sizeof(CardSprite);
        }
    }
    mode = (u32 *)sp_NextPrim;
    SetDrawMode(mode, 0, 0, (u16)GetTPage(0, 0, 64, 0), NULL);
    mask = 0xFFFFFF;
    page = (FrameBuffer *)sp_CurFrameBuffer;
    *mode = (*mode & 0xFF000000) | (page->ot[6] & mask);
    sp_NextPrim += 12;
    page->ot[6] = (page->ot[6] & 0xFF000000) | ((u32)mode & mask);
}

/* Draws text `idx` of message table `table` at (x, y). */
void dspsub2_DrawMessage(s32 table, s32 idx, s32 x, s32 y) {
    dspsub2_cardDrawCtx.x = x;
    dspsub2_cardDrawCtx.y = y;
    dspsub2_cardDrawCtx.kind = 4;
    dspsub2_cardDrawCtx.clut = GetClut(0x150, 0x1F0);
    dspsub2_cardDrawCtx.data = dspsub2_cardMsgTables[table][idx];
    dspsub2_cardDrawCtx.font = dspsub2_cardFontData;
#ifdef VERSION_JP
    dspsub2_DrawString(5);
#else
    dspsub2_DrawString(5, 0);
#endif
}

extern u16 dspsub2_badgeSpriteU[], dspsub2_badgeSpriteV[];

/* Submit a 16 by 16 sprite and set its texture page in ordering table entry 2. */
void dspsub2_DrawSprite16(s32 index, s32 x, s32 y) {
    /* A separate command temporary keeps the X store before the packet header. */
    s32 value;
    CardSprite *sprite = CARD_SPRITE;
    u32 *prim;
    u32 *ot;
    u32 *page;

    sprite->x = x;
    sprite->len = 4;
    value = 0x65;
    sprite->code = value;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code &= ~2;
    sprite->y = y;
    sprite->u = dspsub2_badgeSpriteU[index * 2];
    sprite->v = dspsub2_badgeSpriteV[index * 2];
    sprite->w = 16;
    sprite->h = 16;
    sprite->clut = GetClut(304, 496);
    prim = (u32 *)sp_NextPrim;
    *(CardSprite *)prim = *sprite;
    ot = (u32 *)sp_CurFrameBuffer;
    ((CardSprite *)prim)->tag = ot[2];
    ((CardSprite *)&ot[2])->tag = (u32)prim;
    sp_NextPrim += sizeof(CardSprite);
    prim = (u32 *)sp_NextPrim;
    SetDrawMode(prim, 0, 0, (u16)GetTPage(0, 0, 64, 0), NULL);
    page = (u32 *)sp_CurFrameBuffer;
    ((CardSprite *)prim)->tag = page[2];
    ((CardSprite *)&page[2])->tag = (u32)prim;
    sp_NextPrim += 12;
}
