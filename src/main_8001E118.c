#include "common.h"
#include "script.h"

extern s32 g_SoundSubBankTable[];
extern u8 g_SoundInitialized;
s32 Seq_StartStage(s16);
extern s32 Sound_QueueCommand(s32, s32);
s32 Loader_PublishEntries(s32);
extern void Loader_Thread(void);
extern void func_8006E048(void);
extern void SsEnd(void);
extern void SpuSetKey(s32, s32);
extern void SsSeqSetVol(s16, s16, s16);
extern u8 g_MovieCdIndex[];
extern s16 g_MovieFileIndices[];
extern u8 g_CdFileTable[][8];
extern s32 SpuReserveReverbWorkArea(s32);
extern s32 SpuSetReverbDepth(void *);
extern u32 SpuSetReverbVoice(s32, u32);
extern s32 Sound_AllocVoice(s32);
extern s16 g_SfxVoiceIds[];
extern s16 g_BgmSeqId, g_BgmFadePaused, g_BgmSavedVol;
extern u8 sp_LoadBusy;
extern void Pool_ResetAll(void);
extern u8 g_SfxBankIndex[], g_SfxEntryIndex[];
extern Frame8 *g_SfxBankTable[];
typedef struct { s32 a, b; } IntPair;
extern IntPair g_LoaderRing[];
extern s32 sp_LoaderAllocPtr, sp_SoundLoadEnd, sp_RandSeed;
extern s32 g_SoundLoadTable[];
extern u16 g_SfxPitchOverride, g_SfxVolOverride;
/* Keep the transition flag and mode stores ordered. */
extern volatile u8 g_CardMenuBusy;
extern volatile u16 g_CardMenuCmd, g_CardMenuArg2;
extern u16 g_CardMenuArg1;
extern u16 sp_SavedThreadMode, sp_SavedThreadStep;
extern u8 g_SpuKeyStatus[];
extern s16 g_SfxVoiceQueue[], g_SfxQueuePriority[];
extern s16 g_SfxVoicePriority[];
extern u8 g_PrimBuffers[], g_MovieInputBuf1[], g_MovieOutputBuf0[], g_MovieOutputBuf1[];

extern u8 g_StageLoadedOnce, g_KeepBgmOnEntry;
void Loader_QueueSound(s32);
void Loader_QueueEntry(s32, s32);
void Sound_StopAll(void);
s32 dspsub2_SaveLoadInput(void);

extern s32 g_ScorePointTable[];
extern u8 g_ScoreIndexTableA[], g_ScoreIndexTableB[];
void Stage_CreateAreaObjects(s32 i, s32 mode, s32 duration, s32 arg);
void Hud_DrawDigits(s32 i, s32 mode);
void Seq_Mute(void);

/* Select one of two audio tables and return the entry's cache status. */
u8 Audio_CheckCacheStatus(s32 i, s32 alternate, s32 arg) {
    if (!alternate) {
        Score_Update(g_ScorePointTable[g_ScoreIndexTableA[i]]);
        if (i != 10) {
            Stage_CreateAreaObjects(i, 0, 60, arg);
            Hud_DrawDigits(i, 0);
            Sound_PlayGetChannel(42);
            Effect_SpawnOverlaySprite(0);
        }
    } else {
        Score_Update(g_ScorePointTable[g_ScoreIndexTableB[i]]);
        if (i != 10) {
            Stage_CreateAreaObjects(i, 1, 1, arg);
            Hud_DrawDigits(i, 1);
            Seq_PlaySecondary(2);
#ifndef VERSION_JP
            Seq_Mute();
#endif
        }
    }
    return g_EventFlags[i];
}

/* Start an uncached audio entry and record its activation. */
u8 Audio_StartUncachedEntry(s32 i, s32 unused, s32 arg) {
    if (g_EventFlags[i] == 0) {
        if (i == 1) {
            if (*(s32 *)&g_Stage == 0) {
                g_EvWiseMan100++;
            }
        } else {
            g_EventFlags[i]++;
        }
        Score_Update(g_ScorePointTable[g_ScoreIndexTableA[i]]);
        if (i != 10) {
            Stage_CreateAreaObjects(i, 0, 60, arg);
            Hud_DrawDigits(i, 0);
            Sound_PlayGetChannel(42);
            Effect_SpawnOverlaySprite(0);
        }
    }
    return g_EventFlags[i];
}

/* Invalidate an audio entry and restart eligible streams in alternate mode. */
u8 Audio_InvalidateAndRestart(s32 i, s32 arg) {
    u8 index;

    if (g_EventFlags[i] != 0xFF) {
        /* Publish the invalidation before loading the selected audio entry. */
        do {
            index = g_ScoreIndexTableB[i];
            g_EventFlags[i] = 0xFF;
        } while (0);
        Score_Update(g_ScorePointTable[index]);
        if (i != 10) {
            Stage_CreateAreaObjects(i, 1, 1, arg);
            Hud_DrawDigits(i, 1);
            Seq_PlaySecondary(2);
#ifndef VERSION_JP
            Seq_Mute();
#endif
        }
    }
    return g_EventFlags[i];
}

/* Lookup byte table g_EventFlags[i]. */
u8 EventFlags_Get(s32 i) { return g_EventFlags[i]; }

extern s16 g_PlayerRefOriginX;
extern u8 *sp_FontGlyphData;
extern u8 *volatile sp_HudAnimSlots[];
extern u8 *g_StageSlotEntries[];
extern SVec2 g_DefaultActorPos;
extern s16 g_ActorInitParamTable[], g_ActorInitPosX[][2], g_ActorInitPosY[][2];
extern s8 **g_Stage00ObjLayouts;
extern s8 **g_Stage01ObjLayouts;
extern s8 **g_Stage03ObjLayouts;
extern s8 **g_Stage04ObjLayouts;
extern s8 **g_Stage06ObjLayouts;
extern s8 **g_Stage07ObjLayouts;
extern s8 **g_Stage09ObjLayouts;
extern s8 **g_Stage10ObjLayouts;
extern s8 **g_Stage11ObjLayouts;
extern s8 **g_Stage12ObjLayouts;
extern s8 **g_Stage13ObjLayouts;
extern s8 **g_Stage14ObjLayouts;
extern s8 **g_Stage16ObjLayouts;
extern s8 **g_Stage17ObjLayouts;
extern s8 **g_Stage18ObjLayouts;
extern s8 **g_Stage02Info3ObjLayouts;
extern s8 **g_Stage02InfoObjLayouts;
extern s8 **g_Stage02ObjLayouts;
extern s8 **g_Info2ObjLayouts;
extern s8 **g_Stage05ObjLayouts;
extern s8 **g_Stage08ObjLayouts;

#ifdef VERSION_JP
extern s8 *g_JpStageSlotLayouts[];
extern u8 g_JpStageSlotLayoutIdx[];
#endif

/* Create the objects listed for this index in the current stage and area. */
void Stage_CreateAreaObjects(s32 i, s32 mode, s32 duration, s32 arg) {
    s16 x, y;
    u16 *data;
#ifdef VERSION_JP
    u8 *slotEntry;
    s32 count, first, special;
    s8 *p;
    Obj *o;
    s32 type;

    if (i == 1) {
        x = g_PlayerX - g_PlayerRefOriginX;
        y = g_PlayerY - sp_CamPosY;
        duration = 1;
    }
    data = (u16 *)sp_FontGlyphData;
    data = (u16 *)((u8 *)data + data[4]);
    slotEntry = g_StageSlotEntries[g_Stage];
    slotEntry += i;
    data = (u16 *)((u8 *)data + *(*slotEntry == 255 ? data + 1 : data + *slotEntry));
    count = 0;
    if (*slotEntry == 255) {
        p = g_JpStageSlotLayouts[7];
    } else {
        p = g_JpStageSlotLayouts[g_JpStageSlotLayoutIdx[i]];
    }
    first = 0;
    {
        u8 *bc9b = &g_StageLayoutActive;
        *bc9b = 1;
        special = 0;
        for (; *p != -1; p += 4) {
            s16 *depth;
            u8 *state;
            SVec2 *pos;
            s32 one;
            u8 *flag;

            o = (Obj *)PoolD4b_Alloc();
            do {
                one = 1;
                pos = &g_DefaultActorPos;
                flag = bc9b + 0xC;
                depth = &g_PlayerZ;
                state = (u8 *)depth + 0x84;
                break;
            } while (1);
            if (o) {
                register s32 enabled asm("v0") = 1;
                o->active = enabled;
                o->type = enabled;
                o->subtype = mode;
                o->renderFlags = enabled;
                o->clut = 0x7D16;
                o->tpage = 0;
                o->depth = -90;
                o->dirFlags = one;
                {
                    register s32 flags asm("v1") = o->dispatchList;
                    flags |= 0x80;
                    o->dispatchList = flags;
                }
                o->timer = duration;
                {
                    register u8 *volatile *slot asm("v1") = sp_HudAnimSlots;
                    register u8 *header asm("v0") = *slot;
                    register u8 *base asm("v1") = *slot;
                    *(u8 **)((u8 *)o + 0xA0) = base + *(s32 *)(header + 4);
                }
                if (i == one) {
                    register s32 fy asm("a0");
                    s32 z, fx;
                    do {
                        o->x.w = fx = (x - 160) << 16;
                        o->y.w = fy = y << 16;
                        o->z.w = (*depth + 10) << 16;
                        o->originX = fx;
                        o->originY = fy;
                        break;
                    } while (1);
                    z = *depth + 10;
                    o->originZ = z << 16;
                } else {
                    o->x.w = pos->x << 16;
                    o->y.w = pos->y << 16;
                    o->z.w = 0;
                    o->originX = pos->x << 16;
                    o->originY = pos->y << 16;
                    o->originZ = 0;
                }
                o->variant = count++;
                {
                    register s32 entry asm("v0") = *data++;
                    register s32 t asm("a0") = p[3] & 15;
                    *(u16 *)o->padBC = entry & 0xFFF;
                    *(u16 *)((u8 *)o + 0xC0) = g_ActorInitParamTable[t];
                    o->clut2 = p[1] * 12;
                    *(u16 *)&o->auxParamA = p[2] * 12;
                    *(u16 *)o->padC8 = g_ActorInitPosX[t][0];
                    *(u16 *)(o->padC8 + 2) = g_ActorInitPosY[t][0];
                }
                *(u16 *)&o->auxParamB = (u8)p[3];
                if (arg && !first) {
                    /* Keep local 1 in v1 so loop-invariant one stays in t1. */
                    register s32 oneFlag asm("v1") = 1;
                    *(u16 *)(o->padCD + 3) = *flag;
                    *flag = oneFlag;
                    flag[3] = oneFlag;
                    if (!state[0] || state[0xE] < 2) {
                        ((Obj *)(state - 0x9E))->state = 5;
                        ((Obj *)(state - 0x9E))->substate = 0;
                        ((Obj *)(state - 0x9E))->substate2 = 0;
                        ((Obj *)(state - 0x9E))->substate3 = 0;
                    } else if (!flag[1]) {
                        flag[-1] = oneFlag;
                    }
                    *(u16 *)(o->padCD + 1) = arg;
                    first = 1;
                } else {
                    *(u16 *)(o->padCD + 1) = 0;
                }
                if (i == 15 && mode == one && !special) {
                    special = 1;
                    o->lastAnimIndex = 39;
                    *(u16 *)(o->padCD + 1) = 2;
                } else {
                    o->lastAnimIndex = 0;
                }
            }
        }
    }
#else
    /* Keep the masked halfword in v0 while forming the type index. */
    register s32 entry asm("v0");
    s32 count, first, special;
#ifdef VERSION_EU
    s16 num;
#endif
    s8 **table, *p;
    Obj *o;
    s32 type;

    if (i == 1) {
        x = g_PlayerX - g_PlayerRefOriginX;
        y = g_PlayerY - sp_CamPosY;
        duration = 1;
    }
    data = (u16 *)sp_FontGlyphData;
    data = (u16 *)((u8 *)data + data[4]);
    entry = g_StageSlotEntries[g_Stage][i];
    data = (u16 *)((u8 *)data + *(entry == 255 ? data + 1 : data + entry));
    count = 0;
    /* Only stage and area pairs with a table are valid here. */
    switch (g_Stage) {
    case 0: table = g_Stage00ObjLayouts; break;
    case 1: table = g_Stage01ObjLayouts; break;
    case 2:
        switch (g_Area) {
        case 0: table = g_Stage02InfoObjLayouts; break;
        case 1: case 2: case 4: case 5: table = g_Stage02ObjLayouts; break;
        case 3: table = g_Stage02Info3ObjLayouts; break;
        }
        break;
    case 3: table = g_Stage03ObjLayouts; break;
    case 4: table = g_Stage04ObjLayouts; break;
    case 5:
        switch (g_Area) {
        case 0: case 2: table = g_Info2ObjLayouts; break;
        case 1: case 3: table = g_Stage05ObjLayouts; break;
        }
        break;
    case 6: table = g_Stage06ObjLayouts; break;
    case 7: table = g_Stage07ObjLayouts; break;
    case 8:
        switch (g_Area) {
        case 0: case 2: table = g_Info2ObjLayouts; break;
        case 1: case 3: table = g_Stage08ObjLayouts; break;
        }
        break;
    case 9: table = g_Stage09ObjLayouts; break;
    case 10: table = g_Stage10ObjLayouts; break;
    case 11: table = g_Stage11ObjLayouts; break;
    case 12: table = g_Stage12ObjLayouts; break;
    case 13: table = g_Stage13ObjLayouts; break;
    case 14: table = g_Stage14ObjLayouts; break;
    case 16: table = g_Stage16ObjLayouts; break;
    case 17: table = g_Stage17ObjLayouts; break;
    case 18: table = g_Stage18ObjLayouts; break;
    case 19:
        switch (g_Area) {
        case 0: table = g_Stage02InfoObjLayouts; break;
        case 1: table = g_Stage02ObjLayouts; break;
        case 2: table = g_Info2ObjLayouts; break;
        }
        break;
    }
    first = 0;
    special = 0;
    p = table[i];
    g_StageLayoutActive = 1;
#ifdef VERSION_EU
    num = 0;
#endif
    for (; *p != -1; p += 4) {
        s16 *depth;
        u8 *state;
        SVec2 *pos;
        s32 one;

        o = (Obj *)PoolD4b_Alloc();
        /* Group these loop invariants so GCC hoists them in this order.
           Depth and state refer to player offsets 0x1A and 0x9E. */
        do {
            one = 1;
            pos = &g_DefaultActorPos;
            depth = &g_PlayerZ;
            state = (u8 *)depth + 0x84;
            break;
        } while (1);
        if (o) {
            /* Separate byte stores from the shared halfword and comparison constant. */
            register s32 enabled asm("v0") = 1;
            o->active = enabled;
            o->type = enabled;
            o->subtype = mode;
            o->renderFlags = enabled;
            o->clut = 0x7D16;
            o->tpage = 0;
            o->depth = -90;
            o->dirFlags = one;
#ifdef VERSION_EU
            o->dispatchList |= 0x80;
            o->timer = duration;
            {
                u8 *volatile *slot = sp_HudAnimSlots;
                *(u8 **)((u8 *)o + 0xA0) = *slot + *(s32 *)(*slot + 4);
            }
            num++;
            if (i == one) {
                s32 fy;
                s32 z, fx;
                do {
                    o->x.w = fx = (x - 160) << 16;
                    o->y.w = fy = y << 16;
                    o->z.w = (*depth + 10) << 16;
                    o->originX = fx;
                    o->originY = fy;
                    break;
                } while (1);
                z = *depth + 10;
                o->originZ = z << 16;
            } else {
                o->x.w = pos->x << 16;
                o->y.w = pos->y << 16;
                o->z.w = 0;
                o->originX = pos->x << 16;
                o->originY = pos->y << 16;
                o->originZ = 0;
            }
            o->variant = count++;
            entry = *data++;
            {
                /* Keep type in a0 so EU0 avoids extra nop before sll by 2. */
                register s32 t asm("a0") = p[3] & 15;
                *(u16 *)o->padBC = entry & 0xFFF;
                *(u16 *)((u8 *)o + 0xC0) = g_ActorInitParamTable[t];
                o->clut2 = p[1] * 10;
                *(u16 *)&o->auxParamA = p[2] * 14;
                *(u16 *)o->padC8 = g_ActorInitPosX[t][0];
                *(u16 *)(o->padC8 + 2) = g_ActorInitPosY[t][0];
            }
#else
            /* Reuse v1 for flags and the slot address. The volatile slot is
               read twice, with v0 holding the first pointer across the reload. */
            {
                register s32 flags asm("v1") = o->dispatchList;
                flags |= 0x80;
                o->dispatchList = flags;
            }
            o->timer = duration;
            {
                register u8 *volatile *slot asm("v1") = sp_HudAnimSlots;
                register u8 *header asm("v0") = *slot;
                register u8 *base asm("v1") = *slot;
                *(u8 **)((u8 *)o + 0xA0) = base + *(s32 *)(header + 4);
            }
            if (i == one) {
                /* Keep Y in a0 across the saved stores. The single pass
                   keeps GCC from combining the two player depth reads. */
                register s32 fy asm("a0");
                s32 z, fx;
                do {
                    o->x.w = fx = (x - 160) << 16;
                    o->y.w = fy = y << 16;
                    o->z.w = (*depth + 10) << 16;
                    o->originX = fx;
                    o->originY = fy;
                    break;
                } while (1);
                z = *depth + 10;
                o->originZ = z << 16;
            } else {
                o->x.w = pos->x << 16;
                o->y.w = pos->y << 16;
                o->z.w = 0;
                o->originX = pos->x << 16;
                o->originY = pos->y << 16;
                o->originZ = 0;
            }
            o->variant = count++;
            entry = *data++;
            type = p[3] & 15;
            *(u16 *)o->padBC = entry & 0xFFF;
            *(u16 *)((u8 *)o + 0xC0) = g_ActorInitParamTable[type];
            o->clut2 = p[1] * 10;
            *(u16 *)&o->auxParamA = p[2] * 14;
            *(u16 *)o->padC8 = g_ActorInitPosX[type][0];
            *(u16 *)(o->padC8 + 2) = g_ActorInitPosY[type][0];
#endif
            *(u16 *)&o->auxParamB = (u8)p[3];
            *(u16 *)(o->padCD + 1) = 0;
            if (g_PlayerControlMode != 3 && !first) {
                if (arg) {
                    u8 *flag = &g_InputLocked;
                    enabled = *flag;
                    *(u16 *)(o->padCD + 3) = enabled;
                    enabled = 1;
                    *flag = enabled;
                    g_EventLocked = enabled;
                    if (arg != 4 && (!state[0] || state[0xE] < 2)) {
                        ((Obj *)(state - 0x9E))->state = 5;
                        ((Obj *)(state - 0x9E))->substate = 0;
                        ((Obj *)(state - 0x9E))->substate2 = 0;
                        ((Obj *)(state - 0x9E))->substate3 = 0;
                    } else if (!g_ItemUseActive) {
                        enabled = 1;
                        g_HudHidden = enabled;
                    }
                    *(u16 *)(o->padCD + 1) = arg;
                }
                *(u16 *)(o->padCD + 1) |= 0x8000;
                first = 1;
            }
            if (i == 15 && mode == one && !special) {
                special = 1;
                o->lastAnimIndex = 39;
                *(u16 *)(o->padCD + 1) = 0x8002;
            } else {
                o->lastAnimIndex = 0;
            }
        }
    }
#ifdef VERSION_EU
#if defined(VERSION_EU_SLOT_1)
#define EU_EXTRA_ICONS 8
#elif defined(VERSION_EU_SLOT_2)
#define EU_EXTRA_ICONS 10
#elif defined(VERSION_EU_SLOT_3) || defined(VERSION_EU_SLOT_4) || defined(VERSION_EU_SLOT_6)
#define EU_EXTRA_ICONS 9
#elif defined(VERSION_EU_SLOT_5)
#define EU_EXTRA_ICONS 11
#elif defined(VERSION_EU_SLOT_7)
#define EU_EXTRA_ICONS 5
#else
#define EU_EXTRA_ICONS 6
#endif
    if (num < EU_EXTRA_ICONS && mode == 1) {
        for (; num < EU_EXTRA_ICONS; num++) {
            s16 *depth;
            u8 *state;
            SVec2 *pos;
            s32 one;

            o = (Obj *)PoolD4b_Alloc();
            do {
                one = 1;
                pos = &g_DefaultActorPos;
                depth = &g_PlayerZ;
                state = (u8 *)depth + 0x84;
                break;
            } while (1);
            if (o) {
                /* Separate byte stores from the shared halfword and comparison constant. */
                register s32 enabled asm("v0") = 2;
                o->active = enabled;
                enabled = 1;
                o->type = enabled;
                o->subtype = mode;
                o->renderFlags = enabled;
                o->clut = 0x7D16;
                o->tpage = 0;
                o->depth = -90;
                o->dirFlags = one;
                o->dispatchList |= 0x80;
                o->timer = duration;
                {
                    u8 *volatile *slot = sp_HudAnimSlots;
                    *(u8 **)((u8 *)o + 0xA0) = *slot + *(s32 *)(*slot + 4);
                }
                if (i == one) {
                    s32 fy;
                    s32 z, fx;
                    do {
                        o->x.w = fx = (x - 160) << 16;
                        o->y.w = fy = y << 16;
                        o->z.w = (*depth + 10) << 16;
                        o->originX = fx;
                        o->originY = fy;
                        break;
                    } while (1);
                    z = *depth + 10;
                    o->originZ = z << 16;
                } else {
                    o->x.w = pos->x << 16;
                    o->y.w = pos->y << 16;
                    o->z.w = 0;
                    o->originX = pos->x << 16;
                    o->originY = pos->y << 16;
                    o->originZ = 0;
                }
                o->variant = count++;
                type = num & 15;
                *(u16 *)((u8 *)o + 0xC0) = g_ActorInitParamTable[type];
                o->clut2 = 0;
                *(u16 *)&o->auxParamA = 0;
                *(u16 *)o->padC8 = g_ActorInitPosX[type][0];
                *(u16 *)(o->padC8 + 2) = g_ActorInitPosY[type][0];
                *(u16 *)&o->auxParamB = num | 0x80;
                *(u16 *)(o->padCD + 1) = 0;
                if (g_PlayerControlMode != 3 && !first) {
                    if (arg) {
                        u8 *flag = &g_InputLocked;
                        enabled = *flag;
                        *(u16 *)(o->padCD + 3) = enabled;
                        enabled = 1;
                        *flag = enabled;
                        g_EventLocked = enabled;
                        if (arg != 4 && (!state[0] || state[0xE] < 2)) {
                            ((Obj *)(state - 0x9E))->state = 5;
                            ((Obj *)(state - 0x9E))->substate = 0;
                            ((Obj *)(state - 0x9E))->substate2 = 0;
                            ((Obj *)(state - 0x9E))->substate3 = 0;
                        } else if (!g_ItemUseActive) {
                            enabled = 1;
                            g_HudHidden = enabled;
                        }
                        *(u16 *)(o->padCD + 1) = arg;
                    }
                    *(u16 *)(o->padCD + 1) |= 0x8000;
                    first = 1;
                }
                if (i == 15 && mode == one && !special) {
                    special = 1;
                    o->lastAnimIndex = 39;
                    *(u16 *)(o->padCD + 1) = 0x8002;
                } else {
                    o->lastAnimIndex = 0;
                }
            }
        }
    }
#endif
#endif
}

typedef struct { u32 addr : 24; u32 len : 8; } SpriteLoadTag;

/* Reuse a cached sprite or upload four strips to the last free cell. */
s16 SpriteCache_Acquire(s32 item) {
    s16 slot = -1;
    s32 i, strip;
    u16 *src, *dest;
    u16 width, height, advance, attr;
    SpriteLoadTag *packet;
    TileRect rect;

    for (i = 0; i < 48; i++) {
        if (g_SpriteUVTable[i].itemId == item) {
            g_SpriteUVTable[i].refCount++;
            return (s16)i;
        }
        if (g_SpriteUVTable[i].itemId == -1) {
            slot = i;
        }
    }
    if (slot == -1) {
        return -1;
    }
    g_SpriteUVTable[slot].refCount = 1;
    src = (u16 *)sp_TextResTable[1];
    dest = (u16 *)((item * 2) + (u32)src);
    src = (u16 *)((u8 *)src + dest[0x48]);
    width = *src++;
    height = *src++;
    advance = *src++;
    attr = *src++;
    g_SpriteUVTable[slot].itemId = item;
    g_SpriteUVTable[slot].flags = 0;
    g_SpriteUVTable[slot].w = advance;
    g_SpriteUVTable[slot].h = height;
    g_SpriteUVTable[slot].attr = attr;

#ifdef VERSION_JP
    for (strip = 0; strip < 5; strip++) {
        packet = (SpriteLoadTag *)sp_NextPrim;
        rect.x = g_SpriteUVTable[slot].u;
        rect.y = g_SpriteUVTable[slot].v + (height / 5) * strip;
        rect.w = width;
        rect.h = height / 5;
        SetDrawLoad(packet, &rect);
        dest = (u16 *)(packet + 4);
        for (i = 0; i < width * (height / 5); i++) {
            *dest++ = *src++;
        }
        packet->addr = ((SpriteLoadTag *)sp_CurFrameBuffer)[1].addr;
        ((SpriteLoadTag *)sp_CurFrameBuffer)[1].addr = (u32)packet;
        sp_NextPrim += 0x44;
    }
#else
    for (strip = 0; strip < 4; strip++) {
        packet = (SpriteLoadTag *)sp_NextPrim;
        rect.x = g_SpriteUVTable[slot].u;
        rect.y = g_SpriteUVTable[slot].v + strip * (height >> 2);
        rect.w = width;
        rect.h = height >> 2;
        SetDrawLoad(packet, &rect);
        dest = (u16 *)(packet + 4);
        for (i = 0; i < width * (height >> 2); i++) {
            *dest++ = *src++;
        }
        packet->addr = ((SpriteLoadTag *)sp_CurFrameBuffer)[1].addr;
        ((SpriteLoadTag *)sp_CurFrameBuffer)[1].addr = (u32)packet;
        sp_NextPrim += 0x44;
    }
#endif
    return slot;
}

extern SVec2 g_ModeAnimSelects[];

/* Create one object per decimal digit, starting with the units digit. */
void Hud_DrawDigits(s32 i, s32 mode) {
    s32 digits[8];
    s32 value, count, j, n;
    Obj *obj;

    if (!mode) {
        value = g_ScorePointTable[g_ScoreIndexTableA[i]];
    } else {
        value = g_ScorePointTable[g_ScoreIndexTableB[i]];
    }
    if (!value) {
        return;
    }
    n = value;
    digits[0] = n % 10;
    n /= 10;
    digits[1] = n % 10;
    n /= 10;
    digits[2] = n % 10;
    n /= 10;
    digits[3] = n % 10;
    n /= 10;
    digits[4] = n % 10;
    n /= 10;
    digits[5] = n % 10;
    n /= 10;
    digits[6] = n % 10;
    n /= 10;
    digits[7] = n % 10;

    if (value < 10) {
        count = 1;
    } else if (value < 100) {
        count = 2;
    } else if (value < 1000) {
        count = 3;
    } else if (value < 10000) {
        count = 4;
    } else if (value < 100000) {
        count = 5;
    } else if (value < 1000000) {
        count = 6;
    } else if (value < 10000000) {
        count = 7;
    } else {
        count = 8;
    }
    for (j = 0; j < count; j++) {
        obj = Actor_AllocEffect();
        if (obj) {
            obj->active = 1;
            obj->type = OBJ_EFFECT_TIMED_SPRITE;
            obj->subtype = mode;
            obj->variant = digits[j];
            obj->renderFlags = 1;
            obj->clut = 0x7D16;
            obj->dirFlags = 1;
            obj->depth = 0;
            obj->x.w = (count * 8 + 160 - j * 16) << 16;
#ifdef VERSION_EU
            obj->y.w = 160 << 16;
#elif defined(VERSION_JP)
            obj->y.w = 112 << 16;
#else
            obj->y.w = 144 << 16;
#endif
            obj->z.w = 0;
            obj->dispatchList |= 0x80;
            obj->animSelect = g_ModeAnimSelects[mode].x;
            obj->workA = g_ModeAnimSelects[mode].y;
        }
    }
}

#ifndef VERSION_EU
typedef struct {
    u8 *input[2];
    s32 inputIndex;
    u8 *output[2];
    s32 outputIndex;
    TileRect display[2];
    s32 displayIndex;
    TileRect strip;
    s32 complete;
} MovieBuffer;

typedef struct {
    u8 pad0[8];
    u32 frame;
    u8 padC[4];
    u16 width, height;
} MovieFrameHeader;

extern s16 g_MovieFrameCounts[];
extern u8 g_CdMixParams[];
s32 StGetNext(u32 **data, MovieFrameHeader **header);
s32 CdMix(void *mix);
s32 DecDCTvlc(void *data, void *dest);
s32 StFreeRing(void *data);

/* Submit a streamed movie frame to the alternating decoder buffers. */
s32 Movie_AcquireFrame(MovieBuffer *buf) {
    /* Keep the descriptor in s1 while s0 holds the ring pointer. */
    register MovieBuffer *b __asm__("$17") = buf;
    u32 *data;
    MovieFrameHeader *header;
    u32 *frame;

    /* The single pass keeps the stream call in its own scheduling block. */
    do {
        if (StGetNext(&data, &header)) {
            frame = 0;
            break;
        }
        if (header->frame >= g_MovieFrameCounts[sp_MovieId] - 3) {
            *(s16 *)((u8 *)sp_CurThread + 0x48) = 3;
            CdMix(g_CdMixParams);
        }
        if (sp_MovieId == 21 && !*((u8 *)sp_CurThread + 0x68) && header->frame >= 15) {
            Seq_ReplacePrimary(0);
            *((u8 *)sp_CurThread + 0x68) = 1;
        }
        frame = data;
        b->display[0].w = b->display[1].w = header->width;
        b->display[0].h = b->display[1].h = header->height;
        b->strip.h = header->height;
    } while (0);

    if (!frame) {
        return 0;
    }
    b->inputIndex = 1 - b->inputIndex;
    DecDCTvlc(frame, b->input[b->inputIndex]);
    StFreeRing(frame);
    sp_CurThread->step = 1;
    return 1;
}
#endif

