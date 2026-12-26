#include "common.h"
#include "gte_macros.h"

extern s16 g_HudFlashTimer;
extern u8 sp_DialogSkipLocked;
void Task_SaveSubstatesAndTransition(s32);
extern s32 g_FollowEffectAnims[];
extern u8 g_EffectAltAnim[], g_EffectDefaultAnim[];
/* Per-type sprite setup table (12-byte entries). */
typedef struct {
    u16 unk0;   /* -> obj +0x1E */
    u8 pad2[2];
    s16 unk4;   /* index into scratchpad sp_TexSlots[] (texture/model data) */
    u8 pad6[2];
    s32 *tbl;   /* per-variant anim data */
} AnimSetA;
extern AnimSetA g_EffectAnimSets[];
typedef struct { s32 x, y, z; } Vec3A;
extern u8 *g_CurrentEffect;
extern s32 sp_EffectTexSlot;
extern void info_SetModeDirAnim(Obj *, s32, s32);
extern void info2_SetModeDirAnim(Obj *, s32, s32);
extern void info3_SetModeDirAnim(Obj *, s32, s32);
void Text_AppendGlyphCommand(u8 *, s16);
extern s32 g_BurstEmitterAnim[];

extern void (*g_EffectStateHandlers[])(u8 *);

/* Follow the parent at an eight-pixel offset selected by its direction. */

typedef union {
    Obj obj;
    struct {
        u8 pad0[0x94];
        s16 *commands;
        u8 pad98[0xB4 - 0x98];
        u16 delay, unkB6, unkB8, dx, dy, x, y;
        u16 width, height;
        u16 unkC6, index, list, unkCC, cursorX, cursorY, unkD2;
    } text;
} TextCmdObj;


typedef union {
    Obj obj;
    struct {
        u8 pad0[0x94];
        u8 *commands;
        u8 pad98[0xB4 - 0x98];
        u16 delay, unkB6, unkB8, dx, dy, x, y;
        u16 width, height;
        u16 unkC6, index, list, unkCC, cursorX, cursorY, unkD2;
    } text;
} TextObject;

/* Reserve a list, initialize its text object and locate the first command. */

typedef struct { u32 addr : 24; u32 len : 8; } TextTag;
void SetDrawLoad(void *packet, TileRect *rect);

/* The three uploads share the source cursor and rectangle. */
#define UPLOAD_TEXT_ROWS(rows, offsetY) { \
    packet = (TextTag *)sp_NextPrim; \
    rect.x = g_ImageSlots[slot].x; \
    rect.y = g_ImageSlots[slot].y + (offsetY); \
    rect.w = width; \
    rect.h = (rows); \
    SetDrawLoad(packet, &rect); \
    dest = (u16 *)(packet + 4); \
    for (i = 0; i < width * (rows); i++) { \
        *dest++ = *src++; \
    } \
    packet->addr = ((TextTag *)sp_CurFrameBuffer)[1].addr; \
    ((TextTag *)sp_CurFrameBuffer)[1].addr = (u32)packet; \
    sp_NextPrim += 0x44; \
}

void ImageSlot_ReleaseList(s32);

/* Position the text list, expire it, and release its slot ownership. */
void Text_UpdateAndExpireList(u8 *o) {
    u8 state = o[4];

    switch (state) {
    case 0:
        o[4] = state + 1;
        if (*(u16 *)(o + 0xB6) == 2 && *(u16 *)(o + 0xB4) == 0) {
            *(u16 *)(o + 0x20) = 40;
        } else {
            *(u16 *)(o + 0x20) = 120;
        }
        break;
    case 1:
        g_TextListHeaders[*(u16 *)(o + 0xCA)].x = *(u16 *)(o + 0xBE);
        g_TextListHeaders[*(u16 *)(o + 0xCA)].y = *(u16 *)(o + 0xC0);
        o[1] = 1;
        ObjList3_Push(o);
        if (--*(s16 *)(o + 0x20) == 0 || g_TextListHeaders[*(u16 *)(o + 0xCA)].state == -1) {
            g_TextListHeaders[*(u16 *)(o + 0xCA)].state = -1;
            goto advance;
        }
        break;
    case 2: {
        s32 i;
        s32 list = *(u16 *)(o + 0xCA);

        for (i = 0; i < g_TextListHeaders[list].count; i++) {
            s32 k = g_TextDisplayLists[(u16)list][i].id;
            u16 mask = g_ImageSlots[k].mask & ~(1u << (u16)list);

            g_ImageSlots[k].mask = mask;
            if (mask == 0) {
                g_ImageSlots[k].id = -1;
            }
            list = *(u16 *)(o + 0xCA);
        }
        g_TextListHeaders[*(u16 *)(o + 0xCA)].count = -1;
    advance:
        o[4]++;
        break;
    }
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

extern u8 g_TextSlotIdx;
extern u8 *g_CmdPairTable[], g_StageCmdPairs[], *g_StageCmdEntries[];
extern u16 g_TextWidthTable[], g_TextBoxWidths[];
extern u8 g_StageCmdOffsets[];
extern s8 g_SkipCmdIds[];
void Text_AppendCommandStream(u8 *, s32);

/* Reserve a message list and append the selected stage text and its decorations. */
#ifdef VERSION_JP
u8 *Text_AllocObject(s32 id, s32 mode) {
    s32 i;
    /* Match JP saved-register allocation for the stage table pointers and command stream. */
    u8 *pair;
    register u8 *entry asm("s2");
    TextObject *t;
    s16 *commands;
    s16 skip;
    register s16 v asm("s2");
    u16 orgX;
    u16 *start;

    g_TextSlotIdx = 0xFF;
    for (i = 2; i >= 0; i--) {
        if (g_TextListHeaders[i].count == -1) {
            g_TextSlotIdx = i;
            g_TextListHeaders[i].state = i;
            break;
        }
    }
    if (g_TextSlotIdx == 0xFF) {
        return NULL;
    }
    if (mode == 1) {
        Sound_PlayGetChannel(12);
    }
    if ((u32)(mode - 2) < 2) {
        pair = g_CmdPairTable[id];
        pair += g_Stage * 2;
        if (pair[0] == 0xFF) {
            pair = g_StageCmdPairs;
            pair += g_Stage * 2;
        }
    } else {
        entry = g_StageCmdEntries[g_Stage];
        entry += id;
    }
    skip = 0;
    t = Actor_AllocEffect();
    if (t) {
        t->obj.active = 1;
        t->obj.type = 0x1C;
        t->obj.drawMode = 12;
        *(u16 *)((u8 *)t + 0x1E) = 20;
        *(u16 *)((u8 *)t + 0x2C) = 0;
        t->obj.depth = 0;
        *(s32 *)((u8 *)t + 0x10) = 160 << 16;
        t->obj.z.w = 0;
        t->text.delay = id;
        t->text.unkB6 = mode;
        t->obj.y.w = (180 - (2 - g_TextSlotIdx) * 20) << 16;
        if ((u32)(mode - 2) < 2) {
            t->text.width = g_TextBoxWidths[id] + 16;
        } else if (mode == 0) {
            t->text.width = g_TextWidthTable[id] + 64;
        } else {
            t->text.width = g_TextWidthTable[id] + 76;
        }
        *(u16 *)((u8 *)t + 0xC4) = 20;
        *(u16 *)((u8 *)t + 0xC6) = 0xFFFF;
        orgX = *(u16 *)((u8 *)t + 0x12);
        *(u16 *)((u8 *)t + 0xBC) = 0;
        *(u16 *)((u8 *)t + 0xBA) = -(*(u16 *)((u8 *)t + 0xC2) >> 1);
        *(u16 *)((u8 *)t + 0xC0) = *(u16 *)((u8 *)t + 0x16) + *(volatile u16 *)((u8 *)t + 0xBC);
        *(u16 *)((u8 *)t + 0xBE) = orgX + *(volatile u16 *)((u8 *)t + 0xBA);
        *(u16 *)((u8 *)t + 0xCA) = g_TextSlotIdx;
        *(u16 *)((u8 *)t + 0xCC) = 1;
        *(u16 *)((u8 *)t + 0xCE) = 8;
        *(u16 *)((u8 *)t + 0xD0) = 7;
        *(u16 *)((u8 *)t + 0x20) = 1;
        *(u16 *)((u8 *)t + 0x22) = 0;
        g_TextListHeaders[((volatile TextObject *)t)->text.list].count = 0;

        {
            register u8 *base asm("a0") = (u8 *)sp_TextResTable[0];
            if ((u32)(mode - 2) < 2) {
                start = (u16 *)(pair[0] * 2 + (u32)base);
                t->text.index = start[8] + pair[1];
            } else {
                u32 stage = g_Stage;
                u16 value = *entry;
                start = (u16 *)(base + (g_StageCmdOffsets[stage] * 2 + 16));
                if ((u8)value == 0xFF) {
                    commands = (s16 *)(g_StageCmdPairs + stage * 2);
                    start = (u16 *)(((u8 *)commands)[0] * 2 + (u32)base);
                    t->text.index = start[8] + ((u8 *)commands)[1];
                } else {
                    t->text.index = value + *start;
                }
            }
        }

        {
            register u8 *base asm("a0") = (u8 *)sp_TextResTable[0];
            base += *(s16 *)(base + 8);
            start = (u16 *)(base + t->text.index * 2);
            commands = (s16 *)(base + (s16)*start);
        }
        while (1) {
            v = *commands++;
            if ((u16)(v + 2) < 2) {
                break;
            }
            if (skip && v != -12) {
                continue;
            }
            switch (v) {
            case -1:
            case -2:
            case -4:
            case -7:
                break;
            case -3:
                t->text.cursorX = t->text.x + 8;
                t->text.cursorY += 13;
                break;
            case -5:
                t->text.cursorX = t->text.x + 8;
                t->text.cursorY = t->text.y + 8;
                break;
            case -6: {
                u16 oldW = t->text.width;
                u16 oldH = t->text.height;
                u16 deltaX;
                u16 x, y;

                t->text.width = *commands++;
                t->text.height = *commands++;
                deltaX = *commands++;
                t->text.dy = 0;
                t->text.dx = -(*(volatile u16 *)&t->text.width >> 1);
                t->text.cursorX = 8;
                t->text.cursorY = 8;
                x = t->text.x + (oldW >> 1);
                t->text.x = deltaX + (u16)(x + ((volatile TextObject *)t)->text.dx);
                y = t->text.y + oldH;
                t->text.y = y + ((volatile TextObject *)t)->text.dy;
                break;
            }
            case -8:
                t->text.unkC6 = *commands++;
                break;
            case -12:
                if (mode != 1) {
                    skip ^= 1;
                }
                break;
            default: {
                s32 n;
                register s32 shf asm("v0");
                register u32 old asm("v1");
                s16 glyph;
                register s32 k asm("v1");

                old = (u16)g_TextListHeaders[t->text.list].count++;
                shf = old << 16;
                n = shf >> 16;
                glyph = ImageSlot_Acquire(t->text.list, v & 0xFFF, 0);
                if ((v & 0x7000) == 0x4000) {
                    g_TextDisplayLists[t->text.list][n].id = glyph | 0x4000;
                    g_TextDisplayLists[t->text.list][n].x = t->text.width - 16;
                    g_TextDisplayLists[t->text.list][n].y = t->text.height - 16;
                } else {
                    g_TextDisplayLists[t->text.list][n].id = glyph;
                    g_TextDisplayLists[t->text.list][n].x = t->text.cursorX;
                    g_TextDisplayLists[t->text.list][n].y = t->text.cursorY;
                }
                k = v & 0x7000;
                switch (k) {
                case 0x5000:
                default:
                    t->text.cursorX += g_ImageSlots[glyph].advance;
                    break;
                case 0x6000:
                    break;
                }
                break;
            }
            }
        }
    }
    return (u8 *)t;
}
#else
u8 *Text_AllocObject(s32 id, s32 mode) {
    s32 i;
    /* Keep both stage lookups in saved registers across allocation and the
       text block base separate from the temporary table address. */
    register u8 *pair asm("s1");
    register u8 *entry asm("s5");
    register u8 *base asm("a1");
    TextObject *t;
    s16 *commands;
    s16 skip;
    s16 v;
    u16 orgX;
    u16 *start;

    g_TextSlotIdx = 0xFF;
    for (i = 2; i >= 0; i--) {
        if (g_TextListHeaders[i].count == -1) {
            g_TextSlotIdx = i;
            g_TextListHeaders[i].state = i;
            break;
        }
    }
    if (g_TextSlotIdx == 0xFF) {
        return NULL;
    }
#ifdef VERSION_EU
    if (mode == 1 || mode == 4) {
#else
    if (mode == 1) {
#endif
        Sound_PlayGetChannel(12);
    }
    if ((u32)(mode - 2) < 2) {
        pair = g_CmdPairTable[id];
        pair += g_Stage * 2;
        if (pair[0] == 0xFF) {
            pair = g_StageCmdPairs;
            pair += g_Stage * 2;
        }
    } else {
        entry = g_StageCmdEntries[g_Stage];
        entry += id;
    }
    skip = 0;
    t = Actor_AllocEffect();
    if (t) {
        t->obj.active = 1;
        t->obj.type = 0x1C;
        t->obj.drawMode = 12;
        /* Byte offsets keep GCC from reordering initialization around the
           list index load and folding the position reads below. */
        *(u16 *)((u8 *)t + 0x1E) = 20;
        *(u16 *)((u8 *)t + 0x2C) = 0;
        t->obj.depth = 0;
        *(s32 *)((u8 *)t + 0x10) = 160 << 16;
#ifdef VERSION_EU
        t->obj.y.w = (212 - (3 - g_TextSlotIdx) * 20) << 16;
#else
        t->obj.y.w = (180 - (3 - g_TextSlotIdx) * 20) << 16;
#endif
        t->obj.z.w = 0;
        t->text.delay = id;
        t->text.unkB6 = mode;
        switch (mode) {
        case 0:
#if defined(VERSION_EU_SLOT_1)
            t->text.width = g_TextWidthTable[id] + 72;
#elif defined(VERSION_EU_SLOT_3)
            t->text.width = g_TextWidthTable[id] + 64;
#elif defined(VERSION_EU_SLOT_4) || defined(VERSION_EU_SLOT_8)
            t->text.width = g_TextWidthTable[id] + 104;
#elif defined(VERSION_EU_SLOT_5)
            t->text.width = g_TextWidthTable[id] + 80;
#elif defined(VERSION_EU_SLOT_6) || defined(VERSION_EU_SLOT_7)
            t->text.width = g_TextWidthTable[id] + 56;
#else
            t->text.width = g_TextWidthTable[id] + 96;
#endif
            break;
#if defined(VERSION_EU_SLOT_4) || defined(VERSION_EU_SLOT_5)
        case 2:
        case 3:
            t->text.width = g_TextBoxWidths[id] + 16;
            break;
        case 1:
        case 4:
            t->text.width = g_TextWidthTable[id] + 88;
            break;
#else
        case 1:
#if defined(VERSION_EU_SLOT_1) || defined(VERSION_EU_SLOT_2) || defined(VERSION_EU_SLOT_7)
            t->text.width = g_TextWidthTable[id] + 80;
#elif defined(VERSION_EU_SLOT_3)
            t->text.width = g_TextWidthTable[id] + 64;
#elif defined(VERSION_EU_SLOT_6) || defined(VERSION_EU_SLOT_8)
            t->text.width = g_TextWidthTable[id] + 72;
#elif defined(VERSION_EU)
            t->text.width = g_TextWidthTable[id] + 88;
#else
            t->text.width = g_TextWidthTable[id] + 120;
#endif
            break;
        case 2:
        case 3:
            t->text.width = g_TextBoxWidths[id] + 16;
            break;
#ifdef VERSION_EU
        case 4:
#if defined(VERSION_EU_SLOT_1) || defined(VERSION_EU_SLOT_6) || defined(VERSION_EU_SLOT_7) || defined(VERSION_EU_SLOT_8)
            t->text.width = g_TextWidthTable[id] + 96;
#elif defined(VERSION_EU_SLOT_3)
            t->text.width = g_TextWidthTable[id] + 80;
#else
            t->text.width = g_TextWidthTable[id] + 120;
#endif
            break;
#endif
#endif
        }

        /* Center the text and set up the origin and cursor. Volatile reads
           preserve the reloads of the offsets and list index. */
        orgX = *(u16 *)((u8 *)t + 0x12);
        *(u16 *)((u8 *)t + 0xC4) = 20;
        *(u16 *)((u8 *)t + 0xC6) = 0xFFFF;
        *(u16 *)((u8 *)t + 0xBA) = -(*(u16 *)((u8 *)t + 0xC2) >> 1);
        *(u16 *)((u8 *)t + 0xBC) = 0;
        *(u16 *)((u8 *)t + 0xC0) = *(u16 *)((u8 *)t + 0x16) + *(volatile u16 *)((u8 *)t + 0xBC);
        *(u16 *)((u8 *)t + 0xBE) = orgX + *(volatile u16 *)((u8 *)t + 0xBA);
        *(u16 *)((u8 *)t + 0xCA) = g_TextSlotIdx;
        *(u16 *)((u8 *)t + 0xCC) = 1;
        *(u16 *)((u8 *)t + 0xCE) = 8;
        *(u16 *)((u8 *)t + 0xD0) = 6;
        *(u16 *)((u8 *)t + 0x20) = 1;
        *(u16 *)((u8 *)t + 0x22) = 0;
        g_TextListHeaders[((volatile TextObject *)t)->text.list].count = 0;

        base = (u8 *)sp_TextResTable[0];
        if ((u32)(mode - 2) < 2) {
            start = (u16 *)(pair[0] * 2 + (u32)base);
            t->text.index = start[8] + pair[1];
        } else {
            u32 stage = g_Stage;
            u16 value = *entry;
            start = (u16 *)(base + (g_StageCmdOffsets[stage] * 2 + 16));
            if ((u8)value == 0xFF) {
                /* Reuse the command pointer for the fallback byte pair. */
                commands = (s16 *)(g_StageCmdPairs + stage * 2);
                start = (u16 *)(((u8 *)commands)[0] * 2 + (u32)base);
                t->text.index = start[8] + ((u8 *)commands)[1];
            } else {
                t->text.index = value + *start;
            }
        }
#ifdef VERSION_EU
        if (mode == 1 || mode == 4) {
#else
        if (mode == 1) {
#endif
            s32 j;
            for (j = 0; ; j++) {
                if (g_SkipCmdIds[j] == -1) {
                    Text_AppendCommandStream((u8 *)t, 0);
                    break;
                }
                if (g_SkipCmdIds[j] == id) {
                    Text_AppendCommandStream((u8 *)t, 1);
                    break;
                }
            }
        }

        base = (u8 *)sp_TextResTable[0];
        base += *(s16 *)(base + 8);
        start = (u16 *)(base + t->text.index * 2);
        commands = (s16 *)(base + (s16)*start);
        while (1) {
            v = *commands++;
            if ((u16)(v + 2) < 2) {
                if (mode == 0 || mode == 3) {
                    Text_AppendCommandStream((u8 *)t, 2);
                }
                break;
            }
            if (skip && v != -12) {
                continue;
            }
            switch (v) {
            case -1:
            case -2:
            case -3:
            case -4:
            case -7:
                break;
            case -5:
                t->text.cursorX = t->text.x + 8;
                t->text.cursorY = t->text.y + 8;
                break;
            case -6: {
                u16 half, y, x;
                /* Keep height separate from the reloaded Y offset. */
                register u16 height asm("v1") = t->text.height;

                half = t->text.width >> 1;
                commands += 2;
                t->text.dx = -half;
                t->text.dy = 0;
                y = ((volatile TextObject *)t)->text.y + height;
                t->text.y = y + ((volatile TextObject *)t)->text.dy;
                x = ((volatile TextObject *)t)->text.x + half;
                t->text.x = x + ((volatile TextObject *)t)->text.dx;
                break;
            }
            case -8:
                t->text.unkC6 = *commands++;
                break;
            case -12:
#ifdef VERSION_EU
                if (mode != 1 && mode != 4) {
#else
                if (mode != 1) {
#endif
                    skip ^= 1;
                }
                break;
            default:
                Text_AppendGlyphCommand((u8 *)t, v);
                break;
            }
        }
    }
    return (u8 *)t;
}

/* Walks the halfword command list a1 of the table at scratchpad sp_TextResTable and calls Text_AppendGlyphCommand for each entry; -1/-2 end, -3/-7 are skipped, -6 skips two more words. */
void Text_AppendCommandStream(u8 *o, s32 idx) {
    u8 *base = (u8 *)sp_TextResTable[0];
    u8 *tbl = base + *(s16 *)(base + 8);
    s16 *p;
    s16 v;
    idx *= 2;
    p = (s16 *)(tbl + *(s16 *)(tbl + idx));
    while (1) {
        v = *p++;
        if ((u16)(v + 2) < 2) break;
        if (v == -3) continue;
        if (v == -7) continue;
        if (v == -6) { p += 2; continue; }
        Text_AppendGlyphCommand(o, v);
    }
}

/* Appends command v to list o+0xCA: allocates a slot via ImageSlot_Acquire(list, v & 0xFFF) and records it with a position (type 0x4000: o+0xC2/0xC4 - 16, else the cursor o+0xCE/0xD0); except for type 0x6000 the cursor x advances by the slot's width. */
void Text_AppendGlyphCommand(u8 *o, s16 v) {
    s32 n;
    s32 id;
    s32 k;
    n = g_TextListHeaders[*(u16 *)(o + 0xCA)].count++;
    id = ImageSlot_Acquire(*(u16 *)(o + 0xCA), v & 0xFFF, 0);
    if ((v & 0x7000) == 0x4000) {
        g_TextDisplayLists[*(u16 *)(o + 0xCA)][n].id = id | 0x4000;
        g_TextDisplayLists[*(u16 *)(o + 0xCA)][n].x = *(u16 *)(o + 0xC2) - 0x10;
        g_TextDisplayLists[*(u16 *)(o + 0xCA)][n].y = *(u16 *)(o + 0xC4) - 0x10;
    } else {
        g_TextDisplayLists[*(u16 *)(o + 0xCA)][n].id = id;
        g_TextDisplayLists[*(u16 *)(o + 0xCA)][n].x = *(u16 *)(o + 0xCE);
        g_TextDisplayLists[*(u16 *)(o + 0xCA)][n].y = *(u16 *)(o + 0xD0);
    }
    k = v & 0x7000;
    switch (k) {
    case 0x5000:
    default:
        *(u16 *)(o + 0xCE) += g_ImageSlots[id].advance;
        break;
    case 0x6000:
        break;
    }
}
#endif

void info2_CharTaskSelectA(Obj *);
void info2_CharTaskSelectB(Obj *);
