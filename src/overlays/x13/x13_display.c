#include "common.h"

typedef struct {
    s16 op, arg;
} X13Command;

extern X13Command *x13_spawnList[];
extern s16 x13_endingTextPosX[], x13_endingTextPosY[];
extern u16 g_EndingBonusFlag;
extern s32 x13_playTimeHours, x13_playTimeMinutes, x13_eventsTotal, x13_eventsCleared;
#ifdef VERSION_JP
extern char g_DebugTextBuf[];
extern int sprintf(char *, const char *, ...);
#else
void x13_DrawScoreboard(s32, s32, s32, s32);
#endif

/* Dispatch script records, including the progress display and its messages. */
void x13_DispatchScriptRecordsIncludingProg(Obj *obj) {
    u8 state = obj->state;
    X13Command *cmd;
    /* Share a base register for the player and its X coordinate in command 9. */
    void *player;
    s32 i;
    s16 *x;
    u16 pos;
    /* Retain the original frame size. */
    u8 pad[16];

    switch (state) {
    case 0:
        /* Scalar stores keep the script indices ahead of the state change. */
        *(s16 *)&obj->animSelect = 0;
        *(s16 *)&obj->workA = 0;
        obj->active = 2;
        *(u16 *)&obj->timer = 0;
        g_FlagEndingHidden = 0;
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
        cmd = x13_spawnList[obj->animSelect];
        cmd += obj->workA;
        player = &g_Player;
        switch (cmd->op) {
        case 0:
#ifndef VERSION_JP
            sp_CurThread->mode = 2;
            sp_CurThread->exitRequest = 0;
            sp_CurThread->step = 0;
#endif
            break;
        case 1:
#ifdef VERSION_JP
            ((struct { u8 v; } *)&g_FlagEndingHidden)->v = cmd->arg;
            obj->workA++;
            break;
#else
            g_FlagEndingHidden = cmd->arg;
            /* Share the script increment with the final display state. */
            goto advance;
#endif
        case 2:
            if (!obj->timer) {
                obj->timer = cmd->arg;
            } else if (!--obj->timer) {
                obj->substate = 0;
                obj->workA++;
            }
            break;
        case 3:
            switch (obj->substate) {
            case 0:
                if (*(u16 *)&((Obj *)player)->state == 0x6505) {
                    g_GameplayActive = 1;
                    g_InputLocked = 1;
                    obj->timer = 1;
                    obj->substate++;
                }
                break;
            case 1:
                if (!--obj->timer) {
                    g_Player.state = 5;
                    g_Player.substate = 0x64;
                    g_Player.substate2 = 0;
                    g_PlayerDirFlags = 1;
                    common_SetHudAnimAndLatch(player, 0, 0);
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 4:
            i = (g_FlagEndingHidden & 15) * 2;
            obj->parent = Text_CreateAtPos(2, cmd->arg, x13_endingTextPosX[i], x13_endingTextPosY[i]);
            obj->workA++;
            break;
        case 5:
            if (obj->parent->state >= 2) {
                obj->parent->state++;
                obj->workA++;
            }
            break;
        case 6:
            Audio_StartUncachedEntry(cmd->arg, 0, 0);
            obj->workA++;
            break;
        case 7:
            Audio_InvalidateAndRestart(cmd->arg, 0);
            obj->workA++;
            break;
        case 9:
            player = &g_PlayerX;
            pos = *(s16 *)player;
            g_GameState.areaTransitionState = 3;
            *(s16 *)player = pos + 1;
#ifdef VERSION_JP
            obj->workA++;
            break;
#else
            goto advance;
#endif
        case 10:
            x = &g_PlayerX;
            (*x)++;
            if (g_GameState.areaTransitionState == 1) {
                g_Player.state = 5;
                g_Player.substate = 0x40;
                g_Player.substate2 = 0;
                g_Player.inView = 0;
                obj->workA++;
            }
            break;
        case 11:
            g_GameState.areaTransitionState = 4;
            obj->workA++;
            break;
        case 12:
            if (!g_GameState.areaTransitionState) {
                obj->workA++;
            }
            break;
        case 13:
            sp_MainState = 1;
            sp_MovieId = 20;
            sp_FadeLevel = 2;
            Seq_PrepareStage(0);
            Thread_Open(1, Movie_Thread);
            obj->workA++;
            break;
        case 14:
            Seq_StartStageDefault();
            obj->workA++;
            break;
        case 15:
            switch (obj->substate) {
            case 0:
                g_PlayerDirFlags = 0;
                common_SetHudAnimAndLatch(player, 1, 0);
                obj->substate++;
                break;
            case 1:
                x = &g_PlayerX;
                if (++*x >= 261) {
                    g_PlayerDirFlags = 1;
                    common_SetHudAnimAndLatch(player, 0, 0);
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 16:
            switch (obj->substate) {
            case 0:
                g_PlayerDirFlags = 0;
                common_SetHudAnimAndLatch(player, 1, 0);
                obj->substate++;
                break;
            case 1:
                x = &g_PlayerX;
                if (++*x >= 331) {
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 17:
#ifdef VERSION_JP
            switch (obj->substate) {
            case 0:
                x13_playTimeHours = g_PlayTimeFrames / 216000 % 1000;
                x13_playTimeMinutes = g_PlayTimeFrames / 3600 % 60;
                x13_eventsTotal = 0;
                for (i = 0; i < 256; i++) {
                    if (i != 18 && g_EventFlags[i]) {
                        x13_eventsTotal++;
                    }
                }
                x13_eventsCleared = 0;
                for (i = 0; i < 256; i++) {
                    if (i != 18 && g_EventFlags[i] == 0xFF) {
                        x13_eventsCleared++;
                    }
                }
                obj->timer = 600;
                obj->substate++;
                /* Fall through. */
            case 1:
                sprintf(g_DebugTextBuf, "TIME  %3d:%2d", x13_playTimeHours, x13_playTimeMinutes);
                Text_DrawGlyphs8(0x20, 0x40, 0, g_DebugTextBuf);
                sprintf(g_DebugTextBuf, "AP    %8ld", g_AdventurePoints);
                Text_DrawGlyphs8(0x20, 0x58, 0, g_DebugTextBuf);
                sprintf(g_DebugTextBuf, "EVENT %3d / %3d", x13_eventsCleared, x13_eventsTotal);
                Text_DrawGlyphs8(0x20, 0x70, 0, g_DebugTextBuf);
                if (sp_PadPressed & 0x800) {
                    obj->substate++;
                }
                break;
            case 2:
                if (g_EvTheFlowerTower != 0xFF) {
                    obj->parent = Text_CreateAtPos(3, 0, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 4;
                }
                break;
            case 3:
            case 5:
            case 7:
                if (!--obj->timer || obj->parent->state == 2) {
                    obj->parent->state = 3;
                    obj->substate++;
                }
                break;
            case 4:
                if (g_EvPlantFlowerGarden != 0xFF) {
                    obj->parent = Text_CreateAtPos(3, 1, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 6;
                }
                break;
            case 6:
                if (!g_EndingBonusFlag) {
                    obj->parent = Text_CreateAtPos(3, 2, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 8;
                }
                break;
            case 8:
                if (g_EvTheCuteWitch != 0xFF) {
                    obj->parent = Text_CreateAtPos(3, 3, 160, 160);
                    obj->timer = 360;
                }
                obj->substate++;
                break;
            case 9:
                if (!--obj->timer || obj->parent->state == 2) {
                    obj->parent->state = 3;
                    sp_CurThread->mode = 2;
                    sp_CurThread->exitRequest = 0;
                    sp_CurThread->step = 0;
                }
                break;
            }
            break;
#else
            switch (obj->substate) {
            case 0:
#ifdef VERSION_EU
                x13_playTimeHours = g_PlayTimeFrames / 180000 % 1000;
                x13_playTimeMinutes = g_PlayTimeFrames / 3000 % 60;
#else
                x13_playTimeHours = g_PlayTimeFrames / 216000 % 1000;
                x13_playTimeMinutes = g_PlayTimeFrames / 3600 % 60;
#endif
                x13_eventsTotal = 0;
                for (i = 0; i < 256; i++) {
                    if (i != 18 && g_EventFlags[i]) {
                        x13_eventsTotal++;
                    }
                }
                x13_eventsCleared = 0;
                for (i = 0; i < 256; i++) {
                    if (i != 18 && g_EventFlags[i] == 0xFF) {
                        x13_eventsCleared++;
                    }
                }
                obj->substate++;
                /* Fall through. */
            case 1:
                x13_DrawScoreboard(x13_playTimeHours, x13_playTimeMinutes, x13_eventsTotal, x13_eventsCleared);
                if (sp_PadPressed & 0x6008) {
                    if (g_EvTheFlowerTower == 0xFF && g_EvPlantFlowerGarden == 0xFF && g_EndingBonusFlag && g_EvTheCuteWitch == 0xFF) {
                        g_GameState.areaTransitionState = 3;
                        obj->substate = 11;
                    } else {
                        obj->timer = 1;
                        obj->substate++;
                    }
                }
                break;
            case 2:
                if (g_EvTheFlowerTower != 0xFF) {
                    obj->parent = Text_CreateAtPos(3, 0, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 4;
                }
                break;
            case 3:
                if (!--obj->timer || obj->parent->substate3 == 1) {
                    if (g_EvPlantFlowerGarden == 0xFF && g_EndingBonusFlag && g_EvTheCuteWitch == 0xFF) {
                        obj->timer = 1;
                        obj->substate = 9;
                    } else {
                        obj->parent->state = 3;
                        obj->substate++;
                    }
                }
                break;
            case 4:
                if (g_EvPlantFlowerGarden != 0xFF) {
                    obj->parent = Text_CreateAtPos(3, 1, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 6;
                }
                break;
            case 5:
                if (!--obj->timer || obj->parent->substate3 == 1) {
                    if (g_EndingBonusFlag && g_EvTheCuteWitch == 0xFF) {
                        obj->timer = 1;
                        obj->substate = 9;
                    } else {
                        obj->parent->state = 3;
                        obj->substate++;
                    }
                }
                break;
            case 6:
                if (!g_EndingBonusFlag) {
                    obj->parent = Text_CreateAtPos(3, 2, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 8;
                }
                break;
            case 7:
                if (!--obj->timer || obj->parent->substate3 == 1) {
                    if (g_EvTheCuteWitch != 0xFF) {
                        obj->parent->state = 3;
                        obj->substate++;
                    } else {
                        obj->timer = 1;
                        obj->substate = 9;
                    }
                }
                break;
            case 8:
                if (g_EvTheCuteWitch != 0xFF) {
                    obj->parent = Text_CreateAtPos(3, 3, 160, 160);
                    obj->timer = 360;
                } else {
                    obj->timer = 1;
                }
                obj->substate++;
                break;
            case 9:
                if (!--obj->timer || obj->parent->substate3 == 1) {
                    obj->parent->substate3 = 1;
                    g_GameState.areaTransitionState = 3;
                    obj->substate++;
                }
                break;
            case 11:
                x13_DrawScoreboard(x13_playTimeHours, x13_playTimeMinutes, x13_eventsTotal, x13_eventsCleared);
                /* Fall through. */
            case 10:
                if (g_GameState.areaTransitionState == 1) {
                advance:
                    obj->workA++;
                }
                break;
            }
            break;
#endif
        }
#ifdef VERSION_JP
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
#endif
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

#ifndef VERSION_JP
typedef struct {
    s16 x, y;
    u8 u, v;
} X13SpriteRecord;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} X13Tag;

typedef struct {
    X13Tag tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} X13Sprite;

extern X13SpriteRecord x13_scoreboardRow0[], x13_scoreboardRow1[], x13_scoreboardRow2[], x13_scoreboardRow3[];
void x13_DrawSprite8x16(X13SpriteRecord *record);
void x13_DrawNumber(s32 value, s16 x, s16 y);
void x13_DrawUpThreeDigitsSeparator(s32 first, s32 second, s16 x, s16 y);

/* Draw four sprite lists and the four rows of numbers beside them. */
void x13_DrawScoreboard(s32 first, s32 second, s32 third, s32 fourth) {
    X13SpriteRecord *record;

    for (record = x13_scoreboardRow0; record->x != -1; ) {
        x13_DrawSprite8x16(record++);
    }
    for (record = x13_scoreboardRow1; record->x != -1; ) {
        x13_DrawSprite8x16(record++);
    }
    for (record = x13_scoreboardRow2; record->x != -1; ) {
        x13_DrawSprite8x16(record++);
    }
    for (record = x13_scoreboardRow3; record->x != -1; ) {
        x13_DrawSprite8x16(record++);
    }
    x13_DrawNumber(g_AdventurePoints, 192, 60);
    x13_DrawUpThreeDigitsSeparator(first, second, 192, 92);
    x13_DrawNumber(third, 192, 124);
    x13_DrawNumber(fourth, 192, 156);
#ifndef VERSION_EU
    if (GetGraphType() != 1) {
        GetGraphType();
    }
#endif
    Gfx_AddDrawMode(14, 5);
}

/* Link an 8 by 16 sprite from the record into ordering-table entry 5. */
void x13_DrawSprite8x16(X13SpriteRecord *record) {
    X13Sprite *sprite = (X13Sprite *)sp_NextPrim;

    sprite->tag.len = 4;
    sprite->code = 0x65;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code &= ~2;
    sprite->x = record->x;
    sprite->y = record->y;
    sprite->u = record->u;
    sprite->v = record->v;
    sprite->w = 8;
    sprite->h = 16;
    sprite->clut = 0x7812;
    sprite->tag.addr = ((X13Tag *)sp_CurFrameBuffer)[5].addr;
    ((X13Tag *)sp_CurFrameBuffer)[5].addr = (u32)sprite;
    sp_NextPrim += sizeof(*sprite);
}

void x13_DrawGlyph(s32, s16, s16);

/* Draw the low eight decimal digits, skipping leading zeros. */
void x13_DrawNumber(s32 value, s16 x, s16 y) {
    s32 digits[8];
    s32 i;
    s32 started;

    digits[0] = value / 10000000 % 10;
    digits[1] = value / 1000000 % 10;
    digits[2] = value / 100000 % 10;
    digits[3] = value / 10000 % 10;
    digits[4] = value / 1000 % 10;
    digits[5] = value / 100 % 10;
    digits[6] = value / 10 % 10;
    digits[7] = value % 10;
    started = 0;
    for (i = 0; i < 8; i++) {
        if (started || digits[i] != 0 || i == 7) {
            x13_DrawGlyph(digits[i], x, y);
            x += 8;
            started = 1;
        }
    }
}

/* Draw up to three digits, a separator and two zero-padded digits. */
void x13_DrawUpThreeDigitsSeparator(s32 first, s32 second, s16 x, s16 y) {
    s32 digit1 = first / 100 % 10;
    s32 digit2 = first / 10 % 10;
    s32 digit3 = first % 10;

    if (digit1 != 0) {
        x13_DrawGlyph(digit1, x, y);
        x13_DrawGlyph(digit2, x + 8, y);
        x13_DrawGlyph(digit3, x + 16, y);
        x += 24;
    } else if (digit2 != 0) {
        x13_DrawGlyph(digit2, x, y);
        x13_DrawGlyph(digit3, x + 8, y);
        x += 16;
    } else {
        x13_DrawGlyph(digit3, x, y);
        x += 8;
    }
    x13_DrawGlyph(10, x, y);
    x += 8;
    /* Reuse the first two digit slots to preserve register allocation. */
    digit1 = second / 10 % 10;
    digit2 = second % 10;
    x13_DrawGlyph(digit1, x, y);
    x += 8;
    x13_DrawGlyph(digit2, x, y);
}

extern u16 x13_glyphUVs[][2];

/* Draw one glyph at the supplied coordinates using its texture entry. */
void x13_DrawGlyph(s32 glyph, s16 x, s16 y) {
    X13Sprite *sprite = (X13Sprite *)sp_NextPrim;

    sprite->tag.len = 4;
    sprite->code = 0x65;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code &= ~2;
    sprite->x = x;
    sprite->y = y;
    sprite->u = x13_glyphUVs[glyph][0];
    sprite->v = x13_glyphUVs[glyph][1];
    sprite->w = 8;
    sprite->h = 16;
    sprite->clut = 0x7812;
    sprite->tag.addr = ((X13Tag *)sp_CurFrameBuffer)[5].addr;
    ((X13Tag *)sp_CurFrameBuffer)[5].addr = (u32)sprite;
    sp_NextPrim += sizeof(*sprite);
}
#endif
