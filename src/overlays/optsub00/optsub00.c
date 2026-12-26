#include "common.h"

/* Text/sprite draw request passed to optsub00_DrawGlyphs. */
typedef struct OptText {
    s16 x;
    s16 y;
    s16 kind;
    s16 pad;
    void *data;  /* 0x08 */
    void *font;  /* 0x0C */
    u8 *extra; /* 0x10 */
} OptText;

extern void optsub00_DrawSharedSprites(void);
extern void optsub00_RedrawPage1(void);
void optsub00_DrawRowHighlight(s32 index);
void optsub00_DrawScreenPosControls(s32 direction);
void optsub00_DrawTextKind9Mode(s16 x, s16 y, s32 idx, s32 mode);
void optsub00_DrawSignedOffset(s16 x, s16 y, s32 value);
void optsub00_DrawOptionRows(s32 first, s32 second);
void optsub00_DrawTextKind9(s16 x, s16 y, s32 idx);
extern void optsub00_DrawPage1Highlight(void);
extern void optsub00_DrawPage1(s32 page);
extern void optsub00_DrawTextKind2(s16 x, s16 y, s32 idx);
extern void optsub00_DrawGlyphs(OptText *t, s32 a, s32 b, s32 c);
extern u8 optsub00_seqHandlerTable[];
extern s16 optsub00_titleBounce;
extern s16 optsub00_titleBounceY;
extern s16 optsub00_titleBounceState;
extern s16 optsub00_titleBounceAmp;
extern u16 optsub00_titleBouncePhase;
extern u8 sp_LoadBusy;
extern s16 optsub00_cursorCoords[];
extern void *optsub00_textDataLarge[];
extern void *optsub00_textExtraLarge[];
extern void *optsub00_textDataSmall[];
extern u8 optsub00_fontLarge[];
extern u8 optsub00_fontSmall[];
extern u8 optsub00_textExtraSmall[];

extern OptPosition optsub00_bgSprites[];

/* Place a sprite list at the supplied offset on ordering-table entry 1. */
void optsub00_DrawSpriteListAtOffset(OptPosition *p, s32 x, s32 y, s32 flag) {
    OptSprite *prim;
    OptTag *mode;
    s16 dx = x;
    s16 dy = y;
    OptSprite *sprite = (OptSprite *)SCR;

    while (p->x != -1) {
        s32 code;
        /* Keep the code load ahead of the packet length store. */
        do {
            code = 0x65;
        } while (0);
        sprite->tag.len = 4;
        sprite->code = code;
        sprite->r = 128;
        sprite->g = 128;
        sprite->b = 128;
        sprite->x = p->x + dx;
        sprite->y = p->y + dy;
        sprite->u = p->u;
        sprite->v = p->v;
        sprite->w = p->w;
        sprite->h = p->h;
        sprite->clut = GetClut(p->clutX, p->clutY);
        prim = (OptSprite *)sp_NextPrim;
        *prim = *sprite;
        sp_NextPrim += sizeof(*prim);
        prim->tag.addr = ((OptTag *)sp_CurFrameBuffer)[1].addr;
        ((OptTag *)sp_CurFrameBuffer)[1].addr = (u32)prim;

        mode = (OptTag *)sp_NextPrim;
        SetDrawMode(mode, flag, 0, p->page, NULL);
        mode->addr = ((OptTag *)sp_CurFrameBuffer)[1].addr;
        ((OptTag *)sp_CurFrameBuffer)[1].addr = (u32)mode;
        sp_NextPrim += 12;
        p++;
    }
}

/* Return immediately. */
void optsub00_Nop(void) {
}

extern s16 optsub00_analogAvailable;
void optsub00_RedrawPage0(s32 index);

/* Update the main options selection, skipping the optional row when unavailable. */
s32 optsub00_MainMenu(void) {
#ifdef VERSION_JP
    u16 step = sp_CurThread->step;

    switch (step) {
    case 0:
        sp_CurThread->step = step + 1;
        break;
    case 1:
        if (sp_PadPressed & 0x4000) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step++;
        } else if (sp_PadPressed & 0x40) {
            Sound_KeyOnNote(10, 10);
            return 1;
        } else if (sp_PadPressed & 0x20) {
            Sound_KeyOn(8);
            if (++g_TextSpeed >= 3) {
                g_TextSpeed = 0;
            }
        }
        Sound_Update();
        break;
    case 2:
        if (sp_PadPressed & 0x1000) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step--;
        } else if (sp_PadPressed & 0x4000) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step++;
        } else if (sp_PadPressed & 0x40) {
            Sound_KeyOnNote(10, 10);
            return 1;
        } else if (sp_PadPressed & 0x20) {
            Sound_PlayGetChannel(8);
            if (++g_SoundMode >= 2) {
                g_SoundMode = 0;
            }
            if (g_SoundMode == 0) {
                SsSetStereo();
            } else {
                SsSetMono();
            }
        }
        Sound_Update();
        break;
    case 3:
        if (sp_PadPressed & 0x1000) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step--;
        } else if (sp_PadPressed & 0x40) {
            Sound_KeyOnNote(10, 10);
            return 1;
        } else if (sp_PadPressed & 0x20) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step = 0;
            sp_CurThread->exitRequest++;
        }
        Sound_Update();
        break;
    }
    optsub00_RedrawPage0(sp_CurThread->step);
    return 0;
#else
    u8 *pad = (u8 *)&g_DualShockPads;
    s32 status;

    switch (sp_CurThread->step) {
    case 0:
        status = func_80068AA8(0);
        if (status == 6 || status == 2) {
            pad[10] = func_80068C60(0, -1, 0);
            optsub00_analogAvailable = pad[10] != 0;
            sp_CurThread->step++;
        }
        break;
    case 1:
        if (sp_PadPressed & 0x40) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step++;
        } else if (sp_PadPressed & 0x2000) {
            Sound_KeyOnNote(10, 10);
            return 1;
        } else if (sp_PadPressed & 0x4000) {
            Sound_KeyOn(8);
            if (++g_TextSpeed >= 3) {
                g_TextSpeed = 0;
            }
        }
        break;
    case 2:
        if (sp_PadPressed & 0x10) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step--;
        } else if (sp_PadPressed & 0x40) {
            Sound_PlayGetChannel(8);
            if (optsub00_analogAvailable) {
                sp_CurThread->step++;
            } else {
                sp_CurThread->step = 4;
            }
        } else if (sp_PadPressed & 0x2000) {
            Sound_KeyOnNote(10, 10);
            return 1;
        } else if (sp_PadPressed & 0x4000) {
            Sound_PlayGetChannel(8);
            if (++g_SoundMode >= 2) {
                g_SoundMode = 0;
            }
            if (g_SoundMode == 0) {
                SsSetStereo();
            } else {
                SsSetMono();
            }
        }
        break;
    case 3:
        if (sp_PadPressed & 0x10) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step--;
        } else if (sp_PadPressed & 0x40) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step++;
        } else if (sp_PadPressed & 0x2000) {
            Sound_KeyOnNote(10, 10);
            return 1;
        } else if (sp_PadPressed & 0x4000) {
            s16 *setting;
            Sound_PlayGetChannel(8);
            setting = &g_RumbleEnabled;
            *setting ^= 1;
        }
        break;
    case 4:
        if (sp_PadPressed & 0x10) {
            Sound_PlayGetChannel(8);
            if (optsub00_analogAvailable) {
                sp_CurThread->step--;
            } else {
                sp_CurThread->step = 2;
            }
        } else if (sp_PadPressed & 0x40) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step++;
        } else if (sp_PadPressed & 0x2000) {
            Sound_KeyOnNote(10, 10);
            return 1;
        } else if (sp_PadPressed & 0x4000) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step = 0;
            sp_CurThread->exitRequest = 3;
        }
        break;
    case 5:
        if (sp_PadPressed & 0x10) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step--;
        } else if (sp_PadPressed & 0x2000) {
            Sound_KeyOnNote(10, 10);
            return 1;
        } else if (sp_PadPressed & 0x4000) {
            Sound_PlayGetChannel(8);
            sp_CurThread->step = 0;
            sp_CurThread->exitRequest = 2;
        }
        break;
    }
    Sound_Update();
    if (sp_CurThread->step) {
        optsub00_RedrawPage0(sp_CurThread->step);
    }
    return 0;
#endif
}

/* Option page 1 task: 0x2000 exits, 0x4000 cycles g_ControlScheme through
   0..5; redraws the page every frame. */
s32 optsub00_SoundPageTask(void) {
    u16 step = sp_CurThread->step;

    switch (step) {
    case 0:
        sp_CurThread->step = step + 1;
        break;
    case 1:
#ifdef VERSION_JP
        if (sp_PadPressed & 0x40) {
            Sound_KeyOnNote(10, 10);
            sp_CurThread->step = 0;
            sp_CurThread->exitRequest--;
        } else if (sp_PadPressed & 0x20) {
            Sound_PlayGetChannel(8);
            if (++g_ControlScheme >= 6) {
                g_ControlScheme = 0;
            }
            Camera_CopyStageParamsToScratch();
        }
#else
        if (sp_PadPressed & 0x2000) {
            Sound_KeyOnNote(10, 10);
            sp_CurThread->step = 0;
            sp_CurThread->exitRequest = 1;
        } else if (sp_PadPressed & 0x4000) {
            Sound_PlayGetChannel(8);
            if (++g_ControlScheme >= 6) {
                g_ControlScheme = 0;
            }
            Camera_CopyStageParamsToScratch();
        }
#endif
        Sound_Update();
        break;
    }
    optsub00_RedrawPage1();
    return 0;
}

#ifndef VERSION_JP
extern s32 optsub00_padRepeatHeld, optsub00_padRepeatTimer;
extern s16 optsub00_savedScreenOffsetX, optsub00_savedScreenOffsetY;
void optsub00_RedrawPage2(s32 direction);

/* Adjust both display rectangles, restoring the saved position on cancel. */
s32 optsub00_ScreenPosTask(void) {
    s32 direction; /* The original sets the highlight only during step 1. */
    s32 held;

    switch (sp_CurThread->step) {
    case 0:
        optsub00_padRepeatHeld = 0;
        optsub00_padRepeatTimer = 0;
        optsub00_savedScreenOffsetX = g_ScreenOffsetX;
        optsub00_savedScreenOffsetY = g_ScreenOffsetY;
        sp_CurThread->step++;
        break;
    case 1:
        direction = 0;
        if (g_PadHeld[0] & 0x10) {
            direction = 1;
        } else if (g_PadHeld[0] & 0x40) {
            direction = 2;
        } else if (g_PadHeld[0] & 0x80) {
            direction = 3;
        } else if (g_PadHeld[0] & 0x20) {
            direction = 4;
        }

        held = ~g_RawPad1Buttons & 0xF0;
        if (held != optsub00_padRepeatHeld) {
            optsub00_padRepeatHeld = held;
            optsub00_padRepeatTimer = 16;
        } else if (--optsub00_padRepeatTimer == 0) {
            optsub00_padRepeatTimer = 6;
            sp_PadPressed |= held;
        }

        if (sp_PadPressed & 0x10) {
#ifdef VERSION_EU
            if (g_ScreenOffsetY > 4) {
#else
            if (g_ScreenOffsetY > 0) {
#endif
                g_ScreenOffsetY--;
                Sound_PlayGetChannel(8);
            }
        } else if (sp_PadPressed & 0x40) {
#ifdef VERSION_EU
            if (g_ScreenOffsetY < 20) {
#else
            if (g_ScreenOffsetY < 16) {
#endif
                g_ScreenOffsetY++;
                Sound_PlayGetChannel(8);
            }
        } else if (sp_PadPressed & 0x80) {
            if (g_ScreenOffsetX > -8) {
                g_ScreenOffsetX--;
                Sound_PlayGetChannel(8);
            }
        } else if (sp_PadPressed & 0x20) {
#ifdef VERSION_EU
            if (g_ScreenOffsetX < 24) {
#else
            if (g_ScreenOffsetX < 8) {
#endif
                g_ScreenOffsetX++;
                Sound_PlayGetChannel(8);
            }
        } else if (sp_PadPressed & 0x4000) {
            Sound_KeyOnNote(10, 10);
            sp_CurThread->step = 0;
            sp_CurThread->exitRequest = 1;
        } else if (sp_PadPressed & 0x2000) {
            g_ScreenOffsetX = optsub00_savedScreenOffsetX;
            g_ScreenOffsetY = optsub00_savedScreenOffsetY;
            Sound_KeyOnNote(27, 28);
            sp_CurThread->step = 0;
            sp_CurThread->exitRequest = 1;
        }

        g_DispEnv0ScreenW = 256;
#ifdef VERSION_EU
        g_DispEnv0ScreenH = 256;
        g_DispEnv1ScreenW = 256;
        g_DispEnv1ScreenH = 256;
#else
        g_DispEnv0ScreenH = 224;
        g_DispEnv1ScreenW = 256;
        g_DispEnv1ScreenH = 224;
#endif
        g_DispEnv0ScreenX = g_ScreenOffsetX;
        g_DispEnv0ScreenY = g_ScreenOffsetY;
        g_DispEnv1ScreenX = g_ScreenOffsetX;
        g_DispEnv1ScreenY = g_ScreenOffsetY;
        Sound_Update();
        break;
    }
    optsub00_RedrawPage2(direction);
    return 0;
}
#endif

/* Installs optsub00_seqHandlerTable as the current handler table (g_SeqDataAddrs). */
void optsub00_InstallHandlers(void) {
    g_SeqDataAddrs[0] = optsub00_seqHandlerTable;
}

/* Draw the fixed sprite list at its original coordinates. */
void optsub00_DrawFixedSprites(void) {
    optsub00_DrawSpriteListAtOffset(optsub00_bgSprites, 0, 0, 1);
}

/* Resets the option-screen view parameters. */
void optsub00_ResetTitleBounce(void) {
    optsub00_titleBounceAmp = 0x1000;
    optsub00_titleBounce = 0;
    optsub00_titleBounceY = 0;
    optsub00_titleBounceState = 0;
    optsub00_titleBouncePhase = 0x40;
}

extern OptPosition optsub00_titleTopSprites[];
extern OptPosition optsub00_titleBottomSprites[];

/* Probably animates the option title: a decaying bounce (|sin| scaled by
   optsub00_titleBounceAmp, which shrinks by 0x20 per frame), then draws the two title
   layers. */
void optsub00_DrawTitle(s32 *paused) {
#ifdef VERSION_EU
    TileRect r;
#endif
    if (*paused == 0) {
        optsub00_titleBounceY = (s16)Math_SinTableScale((u8)optsub00_titleBouncePhase, optsub00_titleBounceAmp) >> 4;
        if (optsub00_titleBounceY < 0) {
            optsub00_titleBounceY = -optsub00_titleBounceY;
        }
        optsub00_titleBouncePhase += 2;
        if (optsub00_titleBounceAmp > 0) {
            optsub00_titleBounceAmp -= 0x20;
        }
    }
#ifdef VERSION_EU
    r.x = 0;
    r.y = 0;
    r.w = 320;
    r.h = 8;
    Gfx_AddTileFront(&r, 0, 0, 1);
#endif
    optsub00_DrawSpriteListAtOffset(optsub00_titleTopSprites, 0, (s16)-optsub00_titleBounceY, 0);
    optsub00_DrawSpriteListAtOffset(optsub00_titleBottomSprites, 0, 0, 0);
}

/* Probably redraws option page 0. */
void optsub00_RedrawPage0(s32 index) {
    sp_LoadBusy = 1;
    optsub00_DrawRowHighlight(index);
    optsub00_DrawOptionRows(g_TextSpeed, g_SoundMode);
    optsub00_DrawSharedSprites();
}

/* Probably redraws option page 1. */
void optsub00_RedrawPage1(void) {
    sp_LoadBusy = 1;
    optsub00_DrawPage1Highlight();
    optsub00_DrawPage1(g_ControlScheme);
    optsub00_DrawSharedSprites();
}

#ifndef VERSION_JP
/* Probably redraws option page 2. */
void optsub00_RedrawPage2(s32 direction) {
    sp_LoadBusy = 1;
    optsub00_DrawScreenPosControls(direction);
    optsub00_DrawSharedSprites();
}
#endif

/* Submit a translucent sprite and its texture page to the same ordering-table entry. */
void optsub00_SubmitTransSprite(s16 *entry, s16 tpage, u8 layer) {
    OptSprite *sprite = (OptSprite *)SCR;
    OptSprite *prim;
    OptTag *mode;

    sprite->tag.len = 4;
    sprite->code = 0x64;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code = 0x66;
    sprite->x = entry[0];
    sprite->y = entry[1];
    sprite->u = entry[2];
    sprite->v = entry[3];
    sprite->w = entry[4];
    sprite->h = entry[5];
    sprite->clut = GetClut(entry[6], entry[7]);

    prim = (OptSprite *)sp_NextPrim;
    *prim = *sprite;
    sp_NextPrim += sizeof(*prim);
    prim->tag.addr = ((OptTag *)sp_CurFrameBuffer)[4 + layer].addr;
    ((OptTag *)sp_CurFrameBuffer)[4 + layer].addr = (u32)prim;

    mode = (OptTag *)sp_NextPrim;
    SetDrawMode(mode, 0, 0, tpage, NULL);
    mode->addr = ((OptTag *)sp_CurFrameBuffer)[4 + layer].addr;
    ((OptTag *)sp_CurFrameBuffer)[4 + layer].addr = (u32)mode;
    sp_NextPrim += 12;
}

extern s16 optsub00_screenTileRects[][4];
extern s16 optsub00_tileRects[][4];

/* Highlight the selected row, accounting for the optional menu entry. */
void optsub00_DrawRowHighlight(s32 index) {
    STile *tile = SCR;
    STile *prim;

    tile->len = 3;
    tile->code = 0x60;
    tile->r0 = 0;
    tile->g0 = 0xFF;
    tile->b0 = 0;
    tile->code = 0x62;
#ifdef VERSION_JP
    tile->x0 = optsub00_tileRects[index][0];
    tile->y0 = optsub00_tileRects[index][1];
    tile->w = optsub00_tileRects[index][2];
    tile->h = optsub00_tileRects[index][3];
#else
    if (index >= 4 && optsub00_analogAvailable == 0) {
        tile->x0 = optsub00_screenTileRects[index - 4][0];
        tile->y0 = optsub00_screenTileRects[index - 4][1];
        tile->w = optsub00_screenTileRects[index - 4][2];
        tile->h = optsub00_screenTileRects[index - 4][3];
    } else {
        tile->x0 = optsub00_tileRects[index][0];
        tile->y0 = optsub00_tileRects[index][1];
        tile->w = optsub00_tileRects[index][2];
        tile->h = optsub00_tileRects[index][3];
    }
#endif
    prim = (STile *)sp_NextPrim;
    *prim = *tile;
    {
        u32 *ot = (u32 *)sp_CurFrameBuffer;
        prim->addr = ((STile *)&ot[6])->addr;
        ((STile *)&ot[6])->addr = (u32)prim;
        sp_NextPrim += 0x10;
    }
}

/* Draws a semi-transparent green 0x38 x 0x18 tile at (0x60, 0x3C)
   (probably the page-1 selection highlight). */
void optsub00_DrawPage1Highlight(void) {
    u32 *prim;

    prim = (u32 *)sp_NextPrim;
    SCR->len = 3;
    SCR->code = 0x60;
    SCR->r0 = 0;
    SCR->g0 = 0xFF;
    SCR->b0 = 0;
    SCR->code = 0x62;
#ifdef VERSION_EU
    SCR->x0 = 0x1C;
    SCR->y0 = 0x4C;
#if defined(VERSION_EU_SLOT_1) || defined(VERSION_EU_SLOT_2) || defined(VERSION_EU_SLOT_3) || defined(VERSION_EU_SLOT_8)
    SCR->w = 72;
#elif defined(VERSION_EU_SLOT_4)
    SCR->w = 80;
#elif defined(VERSION_EU_SLOT_5)
    SCR->w = 120;
#elif defined(VERSION_EU_SLOT_6)
    SCR->w = 136;
#elif defined(VERSION_EU_SLOT_7)
    SCR->w = 88;
#else
    SCR->w = 0x40;
#endif
    SCR->h = 0x18;
#elif defined(VERSION_JP)
    SCR->x0 = 0x60;
    SCR->y0 = 0x4C;
    SCR->w = 0x30;
    SCR->h = 0x18;
#else
    SCR->x0 = 0x60;
    SCR->y0 = 0x3C;
    SCR->w = 0x38;
    SCR->h = 0x18;
#endif
    *(STile *)prim = *SCR;
    {
        u32 *ot = (u32 *)sp_CurFrameBuffer;
        *prim = (*prim & 0xFF000000) | (ot[6] & 0xFFFFFF);
        sp_NextPrim += 0x10;
        ot[6] = (ot[6] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
    }
}

extern s16 optsub00_optionRowSprites[];
#ifdef VERSION_JP
extern s16 optsub00_jpModeSpritesA[][8];
extern s16 optsub00_jpModeSpritesB[][8];
#endif

/* Draw the options menu, shifting its last rows up when the third option is hidden. */
void optsub00_DrawOptionRows(s32 first, s32 second) {
    s32 tpage = GetTPage(0, 0, 512, 0);
    s16 *p = optsub00_optionRowSprites;

    while (*p != -1) {
        s16 *q = p;
        p += 8;
        optsub00_SubmitTransSprite(q, (s16)tpage, 0);
    }
#ifdef VERSION_JP
    optsub00_SubmitTransSprite(optsub00_jpModeSpritesA[first], (s16)tpage, 0);
    optsub00_SubmitTransSprite(optsub00_jpModeSpritesB[second], (s16)tpage, 0);
#elif defined(VERSION_EU)
    optsub00_DrawTextKind9(136, 30, 0);
    optsub00_DrawTextKind9(80, 60, 1);
    optsub00_DrawTextKind9(176, 60, first + 6);
    optsub00_DrawTextKind9(80, 84, 2);
    optsub00_DrawTextKind9(176, 84, second + 9);
    optsub00_DrawTextKind2(96, 192, 0x14);
    optsub00_DrawTextKind2(96, 208, 0x16);
    if (optsub00_analogAvailable) {
        optsub00_DrawTextKind9(80, 108, 3);
        optsub00_DrawTextKind9(176, 108, (u16)g_RumbleEnabled + 11);
        optsub00_DrawTextKind9(80, 132, 4);
        optsub00_DrawTextKind9(80, 156, 5);
    } else {
        optsub00_DrawTextKind9(80, 108, 4);
        optsub00_DrawTextKind9(80, 132, 5);
    }
#else
    optsub00_DrawTextKind9(136, 14, 0);
    optsub00_DrawTextKind9(80, 44, 1);
    optsub00_DrawTextKind9(176, 44, first + 6);
    optsub00_DrawTextKind9(80, 68, 2);
    optsub00_DrawTextKind9(176, 68, second + 9);
    optsub00_DrawTextKind2(96, 176, 0x14);
    optsub00_DrawTextKind2(96, 192, 0x16);
    if (optsub00_analogAvailable) {
        optsub00_DrawTextKind9(80, 92, 3);
        optsub00_DrawTextKind9(176, 92, (u16)g_RumbleEnabled + 11);
        optsub00_DrawTextKind9(80, 116, 4);
        optsub00_DrawTextKind9(80, 140, 5);
    } else {
        optsub00_DrawTextKind9(80, 92, 4);
        optsub00_DrawTextKind9(80, 116, 5);
    }
#endif
}

extern s16 *optsub00_page1SpriteLists[];
extern s16 optsub00_sharedPageSprites[];

/* Draws option page 1: sprite list `page`, the shared list optsub00_sharedPageSprites and
   three text labels. */
void optsub00_DrawPage1(s32 page) {
#ifdef VERSION_EU
    s32 tpage;
    s16 *p;

    switch (page) {
    case 0:
        optsub00_DrawTextKind2(0x20, 0x54, 0x18);
        optsub00_DrawTextKind2(0xE4, 0x3C, 0x19);
        optsub00_DrawTextKind2(0xF4, 0x5C, 0x1A);
        optsub00_DrawTextKind2(0xE4, 0x9C, 0x1B);
        optsub00_DrawTextKind2(0x54, 0x84, 0x1C);
        break;
    case 1:
        optsub00_DrawTextKind9(0x38, 0x50, 0x0F);
        optsub00_DrawTextKind2(0xE4, 0x3C, 0x1B);
        optsub00_DrawTextKind2(0xF4, 0x5C, 0x19);
        optsub00_DrawTextKind2(0xE4, 0x9C, 0x1C);
        optsub00_DrawTextKind2(0x54, 0x84, 0x1A);
        break;
    case 2:
        optsub00_DrawTextKind9(0x38, 0x50, 0x10);
        optsub00_DrawTextKind2(0xE4, 0x3C, 0x19);
        optsub00_DrawTextKind2(0xF4, 0x5C, 0x1C);
        optsub00_DrawTextKind2(0xE4, 0x9C, 0x1B);
        optsub00_DrawTextKind2(0x54, 0x84, 0x1A);
        break;
    case 3:
        optsub00_DrawTextKind9(0x38, 0x50, 0x11);
        optsub00_DrawTextKind2(0xE4, 0x3C, 0x19);
        optsub00_DrawTextKind2(0xF4, 0x5C, 0x1A);
        optsub00_DrawTextKind2(0xE4, 0x9C, 0x1C);
        optsub00_DrawTextKind2(0x54, 0x84, 0x1B);
        break;
    case 4:
        optsub00_DrawTextKind9(0x38, 0x50, 0x12);
        optsub00_DrawTextKind2(0xE4, 0x3C, 0x1B);
        optsub00_DrawTextKind2(0xF4, 0x5C, 0x1C);
        optsub00_DrawTextKind2(0xE4, 0x9C, 0x1A);
        optsub00_DrawTextKind2(0x54, 0x84, 0x19);
        break;
    case 5:
        optsub00_DrawTextKind9(0x38, 0x50, 0x13);
        optsub00_DrawTextKind2(0xE4, 0x3C, 0x1C);
        optsub00_DrawTextKind2(0xF4, 0x5C, 0x1B);
        optsub00_DrawTextKind2(0xE4, 0x9C, 0x1A);
        optsub00_DrawTextKind2(0x54, 0x84, 0x19);
        break;
    }
    tpage = GetTPage(0, 0, 0x200, 0);
    p = optsub00_sharedPageSprites;
    while (*p != -1) {
        s16 *q = p;
        p += 8;
        optsub00_SubmitTransSprite(q, (s16)tpage, 0);
    }
    optsub00_DrawTextKind9(0x74, 0x28, 0x5);
    optsub00_DrawTextKind2(0x60, 0xC0, 0x14);
    optsub00_DrawTextKind2(0x60, 0xD0, 0x16);
    optsub00_DrawTextKind2(0x20, 0x40, 0x17);
#else
    s32 tpage = GetTPage(0, 0, 0x200, 0);
    s16 *p = optsub00_page1SpriteLists[page];

    while (*p != -1) {
        s16 *q = p;
        p += 8;
        optsub00_SubmitTransSprite(q, (s16)tpage, 0);
    }
    p = optsub00_sharedPageSprites;
    while (*p != -1) {
        s16 *q = p;
        p += 8;
        optsub00_SubmitTransSprite(q, (s16)tpage, 0);
    }
#ifndef VERSION_JP
    optsub00_DrawTextKind2(0x60, 0xB0, 0x14);
    optsub00_DrawTextKind2(0x60, 0xC0, 0x16);
    optsub00_DrawTextKind2(0x20, 0x48, 0x17);
#endif
#endif
}

#ifndef VERSION_JP
extern s16 optsub00_screenPosSprites[];

/* Draw the screen-position controls, selected direction and signed offsets. */
void optsub00_DrawScreenPosControls(s32 direction) {
    s32 tpage = GetTPage(0, 0, 512, 0);
    s16 *p = optsub00_screenPosSprites;

    while (*p != -1) {
        s16 *q = p;
        p += 8;
        optsub00_SubmitTransSprite(q, (s16)tpage, 0);
    }
#ifdef VERSION_EU
    optsub00_DrawTextKind9(104, 32, 4);
    optsub00_DrawTextKind9(160, 96, 0xD);
    optsub00_DrawTextKind9(160, 128, 0xE);
    optsub00_DrawTextKind9Mode(32, 112, 0x1D, direction == 3 ? 3 : 0);
    optsub00_DrawTextKind9Mode(96, 112, 0x1E, direction == 4 ? 3 : 0);
    optsub00_DrawTextKind9Mode(64, 80, 0x1F, direction == 1 ? 3 : 0);
    optsub00_DrawTextKind9Mode(64, 144, 0x20, direction == 2 ? 3 : 0);
    optsub00_DrawSignedOffset(256, 96, g_ScreenOffsetX - 4);
    optsub00_DrawSignedOffset(256, 128, g_ScreenOffsetY - 12);
    optsub00_DrawTextKind2(96, 192, 0x16);
    optsub00_DrawTextKind2(96, 208, 0x15);
#else
    optsub00_DrawTextKind9(104, 16, 4);
    optsub00_DrawTextKind9(160, 80, 0xD);
    optsub00_DrawTextKind9(160, 112, 0xE);
    optsub00_DrawTextKind9Mode(32, 96, 0x1D, direction == 3 ? 3 : 0);
    optsub00_DrawTextKind9Mode(96, 96, 0x1E, direction == 4 ? 3 : 0);
    optsub00_DrawTextKind9Mode(64, 64, 0x1F, direction == 1 ? 3 : 0);
    optsub00_DrawTextKind9Mode(64, 128, 0x20, direction == 2 ? 3 : 0);
    optsub00_DrawSignedOffset(256, 80, g_ScreenOffsetX);
    optsub00_DrawSignedOffset(256, 112, g_ScreenOffsetY - 8);
    optsub00_DrawTextKind2(96, 176, 0x16);
    optsub00_DrawTextKind2(96, 192, 0x15);
#endif
}
#endif

/* Draw the shared sprite list at ordering-table entry 8. */
void optsub00_DrawSharedSprites(void) {
    s32 tpage = GetTPage(1, 0, 384, 0);
    s16 *p = optsub00_cursorCoords;

    while (*p != -1) {
        s16 *q = p;
        p += 8;
        optsub00_SubmitTransSprite(q, (s16)tpage, 4);
    }
}

#ifndef VERSION_JP
/* Draws text entry `idx` (kind 6) at (x, y). */
void optsub00_DrawTextKind6(s16 x, s16 y, s32 idx) {
    OptText t;

    t.x = x;
    t.y = y;
    t.kind = 6;
    t.data = optsub00_textDataLarge[idx];
    t.font = optsub00_fontLarge;
    t.extra = optsub00_textExtraLarge[idx];
    optsub00_DrawGlyphs(&t, 0, 1, 1);
}

/* Draws text entry `idx` (kind 9). */
void optsub00_DrawTextKind9(s16 x, s16 y, s32 idx) {
    OptText t;

    t.x = x;
    t.y = y;
    t.kind = 9;
    t.data = optsub00_textDataSmall[idx];
    t.font = optsub00_fontSmall;
    optsub00_DrawGlyphs(&t, 0, 1, 0);
}

/* Draws text entry `idx` (kind 2) with extra data optsub00_textExtraSmall. */
void optsub00_DrawTextKind2(s16 x, s16 y, s32 idx) {
    OptText t;

    t.x = x;
    t.y = y;
    t.kind = 2;
    t.data = optsub00_textDataSmall[idx];
    t.font = optsub00_fontSmall;
    t.extra = optsub00_textExtraSmall;
    optsub00_DrawGlyphs(&t, 0, 1, 2);
}

/* Draws text entry `idx` (kind 9) with caller-chosen mode. */
void optsub00_DrawTextKind9Mode(s16 x, s16 y, s32 idx, s32 mode) {
    OptText t;

    t.x = x;
    t.y = y;
    t.kind = 9;
    t.data = optsub00_textDataSmall[idx];
    t.font = optsub00_fontSmall;
    optsub00_DrawGlyphs(&t, 0, 1, mode);
}

extern void *optsub00_digitGlyphs[];
extern void *optsub00_plusSignGlyph;
extern void *optsub00_minusSignGlyph;

/* Draw the offset sign followed by one or two digits. */
void optsub00_DrawSignedOffset(s16 x, s16 y, s32 value) {
    OptText t;

    t.x = x;
    t.y = y;
    t.kind = 9;
    t.font = optsub00_fontSmall;
    if (value > 0) {
        t.data = optsub00_plusSignGlyph;
        optsub00_DrawGlyphs(&t, 0, 1, 0);
    } else if (value < 0) {
        value = -value;
        t.data = optsub00_minusSignGlyph;
        optsub00_DrawGlyphs(&t, 0, 1, 0);
    }
    t.x += 8;
    if (value >= 10) {
        t.data = optsub00_digitGlyphs[value / 10];
        t.font = optsub00_fontSmall;
        optsub00_DrawGlyphs(&t, 0, 1, 0);
        value %= 10;
        t.x += 8;
    }
    t.data = optsub00_digitGlyphs[value];
    t.font = optsub00_fontSmall;
    optsub00_DrawGlyphs(&t, 0, 1, 0);
}

typedef struct {
    u8 u, v, w, h, offset;
} OptGlyph;

/* Draw a command stream of glyphs and add its texture page to the same layer. */
void optsub00_DrawGlyphs(OptText *t, s32 layer, s32 lines, s32 palette) {
    u8 unused[0x60];  /* Preserve the stack location of the five-byte glyph. */
    OptGlyph glyph;
    OptSprite *sprite = (OptSprite *)SCR;
    OptSprite *prim;
    OptTag *mode;
    s16 *stream = t->data;
    s16 x = t->x;
    s16 y = t->y;
    OptGlyph *font = t->font;
    s16 cmd;

    while ((cmd = *stream++) != -1) {
        switch (cmd) {
        case -6:
            stream += 3;
            break;
        case -3:
            if (lines) {
                x = t->x;
                y += 8;
            }
            break;
        case -1: /* Keep the terminator in the seven-entry dispatch table. */
        case -7:
        case -5:
            break;
        default:
            glyph.u = font[cmd].u;
            glyph.v = font[cmd].v;
            glyph.w = font[cmd].w;
            glyph.h = font[cmd].h;
            if (cmd == 0) {
                x += glyph.w;
                break;
            }
            glyph.offset = font[cmd].offset;
            sprite->tag.len = 4;
            sprite->code = 0x64;
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
            sprite->x = x;
            if (!glyph.offset) {
                sprite->x = x;
                sprite->y = y;
                sprite->u = glyph.u;
                sprite->v = glyph.v;
                x += glyph.w;
            } else {
                sprite->x = x - 10;
                sprite->y = y - 10;
                sprite->u = glyph.u;
                sprite->v = glyph.v;
            }
            sprite->w = glyph.w;
            sprite->h = glyph.h;
            switch (palette) {
            case 0: sprite->clut = 0x7808; break;
            case 1: sprite->clut = ((*t->extra++ + 480) << 6) | 0x15; break;
            case 2: sprite->clut = 0x7C15; break;
            case 3: sprite->clut = 0x7855; break;
            }
            prim = (OptSprite *)sp_NextPrim;
            *prim = *sprite;
            prim->tag.addr = ((OptTag *)sp_CurFrameBuffer)[layer].addr;
            ((OptTag *)sp_CurFrameBuffer)[layer].addr = (u32)prim;
            sp_NextPrim += sizeof(*prim);
            break;
        }
    }
    mode = (OptTag *)sp_NextPrim;
    SetDrawMode(mode, 0, 0, t->kind, NULL);
    mode->addr = ((OptTag *)sp_CurFrameBuffer)[layer].addr;
    ((OptTag *)sp_CurFrameBuffer)[layer].addr = (u32)mode;
    sp_NextPrim += 12;
}

extern s16 optsub00_previewGlyphs[];
void optsub00_DrawPaletteQuad(s16 index, s16 coord, s16 step, u8 palette);

/* Draw the palette preview and the labels for the selected mode. */
void optsub00_DrawPalettePreview(s32 start, s32 mode) {
    s16 *glyph = optsub00_previewGlyphs;
    u8 *palette = optsub00_textExtraLarge[2];
    s16 index = -1;
    s16 coord = start;
    OptText t;

#ifdef VERSION_EU_SLOT_1
#define OPT_ARC_HALF 40
#define OPT_ARC_SPAN 80
#else
#define OPT_ARC_HALF 32
#define OPT_ARC_SPAN 64
#endif
    while (*glyph != -3) {
        if (((coord + OPT_ARC_HALF) & 0xFF) < OPT_ARC_SPAN && index == -1) {
            index = 0;
        }
        if (*glyph != 0) {
            if (((coord + OPT_ARC_HALF) & 0xFF) < OPT_ARC_SPAN) {
                optsub00_DrawPaletteQuad(*glyph, index, -1, *palette++);
            } else {
                optsub00_DrawPaletteQuad(*glyph, coord, 4, *palette++);
            }
        }
        if (index >= 0) {
            index++;
        }
        glyph++;
        coord += 4;
    }
#undef OPT_ARC_HALF
#undef OPT_ARC_SPAN
#ifdef VERSION_EU
#define OPT_PREVIEW_LABEL_Y 184
#else
#define OPT_PREVIEW_LABEL_Y 166
#endif
#if defined(VERSION_EU_SLOT_1)
#define OPT_LABEL0_X 214
#define OPT_LABEL1A_X 92
#define OPT_LABEL1B_X 224
#define OPT_LABEL2_X 116
#elif defined(VERSION_EU_SLOT_2)
#define OPT_LABEL0_X 212
#define OPT_LABEL1A_X 100
#define OPT_LABEL1B_X 216
#define OPT_LABEL2_X 112
#elif defined(VERSION_EU_SLOT_3)
#define OPT_LABEL0_X 180
#define OPT_LABEL1A_X 80
#define OPT_LABEL1B_X 212
#define OPT_LABEL2_X 96
#elif defined(VERSION_EU_SLOT_5)
#define OPT_LABEL0_X 216
#define OPT_LABEL1A_X 92
#define OPT_LABEL1B_X 216
#define OPT_LABEL2_X 112
#elif defined(VERSION_EU_SLOT_6)
#define OPT_LABEL0_X 204
#define OPT_LABEL1A_X 84
#define OPT_LABEL1B_X 216
#define OPT_LABEL2_X 112
#elif defined(VERSION_EU_SLOT_7)
#define OPT_LABEL0_X 204
#define OPT_LABEL1A_X 100
#define OPT_LABEL1B_X 208
#define OPT_LABEL2_X 100
#elif defined(VERSION_EU_SLOT_8)
#define OPT_LABEL0_X 200
#define OPT_LABEL1A_X 92
#define OPT_LABEL1B_X 208
#define OPT_LABEL2_X 104
#else
#define OPT_LABEL0_X 204
#define OPT_LABEL1A_X 100
#define OPT_LABEL1B_X 208
#define OPT_LABEL2_X 112
#endif
    if (sp_CurThread->exitRequest == 0) {
        switch (mode) {
        case 0:
            t.x = OPT_LABEL0_X;
            t.y = OPT_PREVIEW_LABEL_Y;
            t.kind = 6;
            t.data = optsub00_textDataLarge[4];
            t.font = optsub00_fontLarge;
            t.extra = optsub00_textExtraLarge[4];
            optsub00_DrawGlyphs(&t, 0, 1, 1);
            break;
        case 1:
            t.x = OPT_LABEL1A_X;
            t.y = OPT_PREVIEW_LABEL_Y;
            t.kind = 6;
            t.data = optsub00_textDataLarge[3];
            t.font = optsub00_fontLarge;
            t.extra = optsub00_textExtraLarge[3];
            optsub00_DrawGlyphs(&t, 0, 1, 1);
            t.x = OPT_LABEL1B_X;
            t.y = OPT_PREVIEW_LABEL_Y;
            t.kind = 6;
            t.data = optsub00_textDataLarge[4];
            t.font = optsub00_fontLarge;
            t.extra = optsub00_textExtraLarge[4];
            optsub00_DrawGlyphs(&t, 0, 1, 1);
            break;
        case 2:
            t.x = OPT_LABEL2_X;
            t.y = OPT_PREVIEW_LABEL_Y;
            t.kind = 6;
            t.data = optsub00_textDataLarge[3];
            t.font = optsub00_fontLarge;
            t.extra = optsub00_textExtraLarge[3];
            optsub00_DrawGlyphs(&t, 0, 1, 1);
            break;
        }
    }
#undef OPT_LABEL0_X
#undef OPT_LABEL1A_X
#undef OPT_LABEL1B_X
#undef OPT_LABEL2_X
#undef OPT_PREVIEW_LABEL_Y
}

typedef struct {
    OptTag tag;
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
} OptQuad;

/* Draw one palette preview glyph with straight or curved horizontal spacing. */
void optsub00_DrawPaletteQuad(s16 index, s16 coord, s16 step, u8 palette) {
    s16 next = (coord + step) & 255;
    s16 left, right;
    u8 *font;
    OptQuad *q;

    if (next > 64 && next < 192) {
        return;
    }
    font = optsub00_fontLarge;
    if (step == -1) {
#ifdef VERSION_EU_SLOT_1
        left = coord * font[index * 5 + 2] - Math_SinTableScale(216, 90);
#else
        left = coord * font[index * 5 + 2] - Math_SinTableScale(224, 90);
#endif
        right = font[index * 5 + 2] + left;
    } else {
        left = -Math_SinTableScale(coord & 255, 90);
        right = -Math_SinTableScale(next, 90);
    }
    Math_CosScale2(coord & 255, 255);

    q = (OptQuad *)sp_NextPrim;
    q->tag.len = 9;
    q->code = 0x2C;
    q->r = 128;
    q->g = 128;
    q->b = 128;
    q->code &= 0xFD;
#ifdef VERSION_EU
    q->x0 = left + 160;
    q->y0 = 184;
    q->x1 = right + 160;
    q->y1 = 184;
    q->x2 = q->x0;
    q->y2 = 184 + font[index * 5 + 3];
#else
    q->x0 = left + 160;
    q->y0 = 168;
    q->x1 = right + 160;
    q->y1 = 168;
    q->x2 = q->x0;
    q->y2 = 168 + font[index * 5 + 3];
#endif
    q->x3 = q->x1;
    q->y3 = q->y2;
    q->u0 = font[index * 5];
    q->v0 = font[index * 5 + 1];
    q->u1 = q->u0 + font[index * 5 + 2];
    q->v1 = q->v0;
    q->u2 = q->u0;
    q->v2 = q->v0 + font[index * 5 + 3];
    q->u3 = q->u1;
    q->v3 = q->v2;
    q->clut = ((palette + 480) << 6) | 0x15;
#ifdef VERSION_EU
    q->tpage = 0x26;
#else
    q->tpage = (GetGraphType() == 1 || GetGraphType() == 2) ? 0x86 : 0x26;
#endif
    q->tag.addr = ((OptTag *)sp_CurFrameBuffer)->addr;
    ((OptTag *)sp_CurFrameBuffer)->addr = (u32)q;
    sp_NextPrim += sizeof(*q);
}
#endif
