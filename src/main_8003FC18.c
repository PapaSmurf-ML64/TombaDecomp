#include "common.h"

extern u8 g_EvSomethingsCookin;
extern u8 g_FlagDirtyMirrorState;
extern s32 g_ItemEffectModels[];
extern u8 g_FlagAbility40Got;

/* Common tail of the collect handlers: release the linked object and advance state. */
#define ITEM_FINISH(o) \
    if (!((o)->variant & 0x80)) { StageFlags_Set((o)->brightness); } \
    (o)->state++;

/* Spawn descriptor read by Obj_SpawnFromDesc. */
typedef struct SpawnDesc {
    u8 kind;    /* 0x0: selects spawner (0..8) */
    u8 unk1;
    u8 unk2;
    u8 id;      /* 0x3: unique id (already-spawned check) */
    u8 pad4;
    u8 quiet;   /* 0x5: nonzero = no spawn sound */
} SpawnDesc;

extern void x01_SpawnItem19(s32, u8, s16, s16);

/* Spawn an object described by d unless id d->id already exists; optionally
   register the id (mark) and play spawn sound 0x15. */
void Obj_SpawnFromDesc(SpawnDesc *d, s32 a1, s32 a2, s32 a3, s32 mark) {
    if (StageFlags_Test(d->id) == 0) {
        switch (d->kind) {
        case 0: Obj_SpawnVelMode0(d->unk1, d->unk2, a1); break;
        case 1: Obj_SpawnVelMode1(d->unk1, d->unk2, a1); break;
        case 2: Obj_SpawnVelMode2(d->unk1, d->unk2, a1, a2, a3); break;
        case 3: Obj_SpawnVelMode3(d->unk1, d->unk2, a1, a2, a3); break;
        case 4: Obj_SpawnVelMode4(d->unk1, d->unk2, a1, a2, a3); break;
        case 5: Obj_SpawnVelMode5(d->unk1, d->unk2, a1); break;
        case 6: x01_SpawnItem19(a1, d->id, a2, a3); break;
        case 8: Obj_SpawnVelMode8(d->unk1, d->unk2, a1); break;
        }
        if (mark) {
            AreaFlags_Set(d->id);
        }
        if (d->quiet == 0) {
            Sound_PlayGetChannel(0x15);
        }
    }
}

extern u8 g_EvJunglePigBag;
extern s16 g_ItemClutXTable[];
extern s16 g_ItemClutYTable[];

/* Item object init: set up graphics from the item descriptor (CLUT, texture,
   size; item 2 with variant >= 4 is drawn double size). Item 0x64 skips
   straight to state 2 while g_EvJunglePigBag is clear. */
void Item_InitFromDesc(Obj *o) {
    ItemDesc *d;
    s32 row;

    if (o->subtype == ITEM_JEWEL_OF_WIND && g_EvJunglePigBag == 0) {
        o->state = 2;
        return;
    }
    o->onFlaggedCell = 0;
    o->hitFlag = 0;
    d = (ItemDesc *)g_ItemDescs[g_ItemDescIds[o->subtype]];
    o->drawMode = d->drawMode;
    o->tpage = d->tpage;
    o->depth = -9;
    o->renderFlags = d->renderFlags;
    o->boxHalfW = d->box[0];
    o->boxW = d->box[1];
    o->boxHalfH = d->box[2];
    o->boxH = d->box[3];
    o->model = sp_TexSlots[d->texSlot];
    o->dirFlags = 1;
    if (o->subtype == PICKUP_AP_GEM) {
#ifdef VERSION_JP
        if (o->variant >= 4) {
#else
        if ((o->variant & 0x7F) >= 4) {
#endif
            o->scale = 0x2000;
            o->boxHalfW = d->box[0] * 2;
            o->boxW = d->box[1] * 2;
            o->boxHalfH = d->box[2] * 2;
            o->boxH = d->box[3] * 2;
        } else {
            o->scale = 0x1000;
        }
    }
    switch (d->clutMode) {
    case 0:
        o->clut = GetClut(d->clutX, d->clutY);
        break;
    case 1:
        o->clut = GetClut(d->clutX, d->clutY + (o->variant & 0x7F));
        break;
    case 2:
        o->clut = GetClut(g_ItemClutXTable[(o->variant & 0x7F) * 4], g_ItemClutYTable[(o->variant & 0x7F) * 4]);
        break;
#ifndef VERSION_JP
    case 3:
        if (g_InvJumpingPants == 0) {
            row = 0;
        } else if (g_InvDashingPants == 0) {
            row = 1;
        } else {
            row = 2;
        }
        o->clut = GetClut(d->clutX, d->clutY + row);
        break;
#endif
    }
    switch (d->texMode) {
    case 0:
        o->anim = *d->tex;
        break;
    case 1:
        o->anim = d->tex[o->variant & 0x7F];
        break;
    }
    Anim_ReloadCountdown(o);
}

/* Item handler: no side effect, just finish. */
void ItemHandler_Nop(Obj *o) {
    ITEM_FINISH(o);
}

extern u8 g_FlagGotPipe;
extern u8 g_FlagFlowerGardenReady;

/* Item handler for special items: own event id, release, then a per-item
   effect/sound (0x91 also calls Score_Update(100000), probably a score
   bonus). */
void ItemHandler_CollectInventoryItem(Obj *o) {
    Inventory_Add(o->subtype, 1, 1);
    if (!(o->variant & 0x80)) {
        StageFlags_Set(o->brightness);
    }
    switch (o->subtype) {
    case ITEM_BOMB:
#ifdef VERSION_JP
        Audio_InvalidateAndRestart(0x69, 1);
#else
        Audio_InvalidateAndRestart(0x69, 4);
#endif
        break;
    case ITEM_PIPE:
        g_FlagGotPipe = 1;
        break;
    case ITEM_GOLD_FLOWER:
        g_FlagFlowerGardenReady = 1;
        break;
    case ITEM_TEAR_JAR:
        Audio_InvalidateAndRestart(0x41, 1);
        break;
    case ITEM_MIGHTY_FISH_FOOD:
        Audio_InvalidateAndRestart(0x99, 0);
        break;
    case ITEM_WHAT_THE_THIEF_FORGOT:
        Audio_StartUncachedEntry(0xBF, 1, 1);
        break;
    case ITEM_BOSS_JEWEL:
        Audio_InvalidateAndRestart(0x51, 1);
        Score_Update(100000);
        break;
    case ITEM_SEASHELL_NECKLACE:
        Audio_StartUncachedEntry(0x70, 0, 0);
        break;
    }
    o->state++;
}

/* Apply the health pickup and mirror the capped health to the HUD. */
void Item_ApplyHealth(Obj *obj) {
#ifndef VERSION_JP
    if (g_GameState.paused == 0)
#endif
    {
        s16 *hp;
        u16 current;
        u8 limit;
        u32 mirrored;

        common_SpawnStageScoreDisplay(100, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        Sound_PlayGetChannel(9);
        if (!(obj->variant & 0x80)) {
            StageFlags_Set(obj->brightness);
        }
        /* Reuse the byte temporary for the pickup subtype and health cap. */
        limit = obj->variant & 0x7F;
        if (limit == 0) {
            hp = &g_PlayerHealth;
            current = *hp + 1;
        } else {
            hp = &g_PlayerHealth;
            current = *hp + 2;
        }
        *hp = current;
        limit = g_MaxHealth;
        if ((s16)current > limit) {
            *hp = limit;
        }
        mirrored = (u16)g_PlayerHealth;
        g_PlayerPrevHealth = mirrored;
        g_HudHealth = mirrored;
        obj->state++;
    }
}

/* Item handler: spawn effect at the object position using model table g_ItemEffectModels. */
void ItemHandler_CollectApGem(Obj *o) {
    common_SpawnStageScoreDisplay(g_ItemEffectModels[(o->variant & 0x7F) * 2], o->x.h.i, o->y.h.i, o->z.h.i);
    if (!(o->variant & 0x80)) {
        StageFlags_Set(o->brightness);
    }
    Sound_PlayGetChannel(9);
    o->state++;
}

/* Item handler: event 0xF, increments g_EvSomethingsCookin only when it equals 3 (odd; probably a stage-progress flag). */
void ItemHandler_CollectBakedYam(Obj *o) {
    u8 *p;
    Inventory_Add(ITEM_BAKED_YAM, 1, 1);
    p = &g_EvSomethingsCookin;
    if (*p == 3) {
        *p = *p + 1;
    }
    ITEM_FINISH(o);
}

/* Item handler: sets g_FlagDirtyMirrorState = 5, event 0x13, sound/effect 0xB6. */
void ItemHandler_CollectDirtyMirror(Obj *o) {
    g_FlagDirtyMirrorState = 5;
    Inventory_Add(ITEM_DIRTY_MIRROR, 1, 1);
    Audio_StartUncachedEntry(0xB6, 0, 0);
    ITEM_FINISH(o);
}

/* Item handler: only when g_GameState == 0, probably awards something (0x15). */
void ItemHandler_RefillHealth(Obj *o) {
#ifndef VERSION_JP
    if (g_GameState.paused == 0)
#endif
    {
        Health_Refill();
        Text_AllocObject(0x15, 3);
        Sound_PlayGetChannel(0xA);
        ITEM_FINISH(o);
    }
}

/* Item handler: set event flag 0x15, then finish. */
void ItemHandler_CollectWoodBoomerang(Obj *o) {
    Inventory_Add(0x15, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: set event flag 0x16, then finish. */
void ItemHandler_CollectStoneBoomerang(Obj *o) {
    Inventory_Add(0x16, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: set event flag 0x17, then finish. */
void ItemHandler_CollectIronBoomerang(Obj *o) {
    Inventory_Add(0x17, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: increments counter g_PlayerLives up to 99 (probably lives/coins). */
void ItemHandler_AddLife(Obj *o) {
    u8 *p = &g_PlayerLives;
    if (*p < 99) {
        *p = *p + 1;
        Text_AllocObject(0x14, 3);
        Sound_PlayGetChannel(0xA);
    }
    ITEM_FINISH(o);
}

extern u8 g_FlagHeartUpgradeAnim;
extern u8 g_HudHeartAnim[];

/* Item handler (only when g_GameState == 0): raise max hp g_MaxHealth by
   g_MaxHealthStep (capped at 16) and refill hp, then set g_FlagHeartUpgradeAnim = 1 and
   point g_HudHeartAnimPtr at g_HudHeartAnim (probably a message/HUD script). */
void Item_RaiseMaxHealth(Obj *o) {
#ifndef VERSION_JP
    if (g_GameState.paused == 0)
#endif
    {
        u8 *p = &g_MaxHealth;
        u32 hp;
        if (*p < 16) {
            *p += g_MaxHealthStep;
            if (*p > 16) {
                *p = 16;
            }
            Sound_PlayGetChannel(0xA);
            hp = *p;
            g_PlayerHealth = hp;
            g_PlayerPrevHealth = hp;
            g_HudHealth = hp;
        }
        g_FlagHeartUpgradeAnim = 1;
        g_HudHeartAnimPtr = g_HudHeartAnim;
        Sound_PlayGetChannel(0xA);
        ITEM_FINISH(o);
    }
}

extern u8 g_MainEventPhaseB;
extern u8 g_PlayerSubstate3;

/* Item handler with a timed cutscene: on collect set event 8, play 0xA9,
   lock the game (BCA7/BCAA = 1) and put the player in state 5 for 300
   frames, then unlock and return the player to state 1. */
void ItemHandler_CollectBitingPlantFlower(Obj *o) {
#ifdef VERSION_JP
    Inventory_Add(8, 1, 1);
    Audio_StartUncachedEntry(0xA9, 0, 0);
    if (g_Stage == 0) {
        g_MainEventPhaseB = 2;
    }
    ITEM_FINISH(o);
#else
    switch (o->substate) {
    case 0:
        Inventory_Add(8, 1, 1);
        Audio_StartUncachedEntry(0xA9, 0, 0);
        if (g_Stage == 0) {
            g_MainEventPhaseB = 2;
        }
        if (!(o->variant & 0x80)) {
            StageFlags_Set(o->brightness);
        }
        *(s16 *)((u8 *)o + 0x22) = 300; /* cast keeps it before the global stores */
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_PlayerSubstate3 = 0;
        o->substate++;
        break;
    case 1:
        if (--o->timer2 == 0) {
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_PlayerSubstate3 = 0;
            o->state++;
        }
        break;
    }
#endif
}

/* Item handler: event 0x21, effect 0xB9. */
void ItemHandler_CollectGrapple(Obj *o) {
    Inventory_Add(0x21, 1, 1);
    Audio_InvalidateAndRestart(0xB9, 0);
    ITEM_FINISH(o);
}

/* Item handler: set event flag 0x22, then finish. */
void ItemHandler_CollectGrappleJack(Obj *o) {
    Inventory_Add(0x22, 1, 1);
    ITEM_FINISH(o);
}

extern u8 g_EvLostAndFound;

/* Item handler with a three-step progress counter g_EvLostAndFound: 0 -> sound
   0x13 and reward 0x16; 1 -> reward 0x17 and advance; 2 -> event 0x8E and
   effect 0x13. */
void ItemHandler_CollectCrystalBalls(Obj *o) {
    u8 *p = &g_EvLostAndFound;
    switch (*p) {
    case 0:
        Audio_StartUncachedEntry(0x13, 0, 0);
        Text_AllocObject(0x16, 3);
        break;
    case 1:
        Text_AllocObject(0x17, 3);
        *p = *p + 1;
        break;
    case 2:
        Inventory_Add(0x8E, 1, 1);
        Audio_InvalidateAndRestart(0x13, 0);
        break;
    }
    ITEM_FINISH(o);
}

/* Item handler: effect 0xBB, then the object's own event id. */
void ItemHandler_CollectMysteriousMushroom(Obj *o) {
    Audio_InvalidateAndRestart(0xBB, 0);
    Inventory_Add(o->subtype, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: sound 0xF, release, then the object's own event id. */
void ItemHandler_CollectFlowerSeeds(Obj *o) {
    Audio_StartUncachedEntry(0xF, 0, 0);
    if (!(o->variant & 0x80)) {
        StageFlags_Set(o->brightness);
    }
    Inventory_Add(o->subtype, 1, 1);
    o->state++;
}

/* Item handler for ids 0x25..0x2B: collect (event + jingle), then after a
   360-frame timer play a per-item follow-up sound and finish. */
void ItemHandler_CollectEvilPigBag(Obj *o) {
    s32 snd;
    switch (o->substate) {
    case 0:
        Inventory_Add(o->subtype, 1, 1);
#ifndef VERSION_JP
        if (!(o->variant & 0x80)) {
            StageFlags_Set(o->brightness);
        }
#endif
        switch (o->subtype) {
        case 0x25: snd = 0x1D; goto play1;
        case 0x26: snd = 0x35; goto play1;
        case 0x27: snd = 0x7B; goto play1;
        case 0x28: snd = 0xAC; goto play1;
        case 0x29: snd = 0xA8; goto play1;
        case 0x2A: snd = 0xB7; goto play1;
        case 0x2B: snd = 0xAE;
        play1:
            Audio_InvalidateAndRestart(snd, 2);
        }
        o->timer2 = 360;
        o->substate++;
        break;
    case 1:
        if (--o->timer2 == 0) {
            switch (o->subtype) {
            case 0x25: snd = 0x1E; goto play2;
            case 0x26: snd = 0x6F; goto play2;
            case 0x27: snd = 0x7C; goto play2;
            case 0x28: snd = 0x22; goto play2;
            case 0x29: snd = 0x50; goto play2;
            case 0x2A: snd = 0x55; goto play2;
            case 0x2B: snd = 0x36;
            play2:
                Audio_StartUncachedEntry(snd, 0, 3);
            }
#ifdef VERSION_JP
            ITEM_FINISH(o);
#else
            o->state++;
#endif
        }
        break;
    }
}

/* Item handler: own event id only on stage 10 or when unkC == 1. */
void ItemHandler_CollectBananas(Obj *o) {
    if (g_Stage == 10 || o->variant == 1) {
        Inventory_Add(o->subtype, 1, 1);
    }
    ITEM_FINISH(o);
}

extern u8 g_BlueGemLevel;
extern u8 g_GreenGemLevel;

/* Item handler for gates 0x62..0x64 that need 9 of a collectable
   (counters g_GemLevels/g_GreenGemLevel/g_BlueGemLevel): with 9, play the open sound,
   set the own event and finish; otherwise play a refusal sound, show
   message 0x26 (every 120 frames) and step the state back. */
void ItemHandler_CollectJewel(Obj *o) {
    switch (o->subtype) {
    case 0x62:
        if (g_GemLevels[0] == 9) {
            Audio_InvalidateAndRestart(0x3A, 1);
            Inventory_Add(o->subtype, 1, 1);
            ITEM_FINISH(o);
            return;
        }
        break;
    case 0x63:
        if (g_GreenGemLevel == 9) {
            Audio_InvalidateAndRestart(0x5A, 0);
            Inventory_Add(o->subtype, 1, 1);
            ITEM_FINISH(o);
            return;
        }
        Audio_StartUncachedEntry(0x5A, 0, 0);
        break;
    case 0x64:
        if (g_BlueGemLevel == 9) {
            Audio_InvalidateAndRestart(0x81, 1);
            Inventory_Add(o->subtype, 1, 1);
            ITEM_FINISH(o);
            return;
        }
        Audio_StartUncachedEntry(0x81, 0, 1);
        break;
    default:
        return;
    }
    if (o->timer2 == 0) {
        Text_AllocObject(0x26, 2);
        o->timer2 = 120;
    }
    o->state--;
}

/* Item handler: effect 0x73, then the object's own event id. */
void ItemHandler_CollectOrdinaryMushroom(Obj *o) {
    Audio_InvalidateAndRestart(0x73, 0);
    Inventory_Add(o->subtype, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: reward 0xC, set progress bit 0x40, set two flags. */
void ItemHandler_CollectWaterBucket(Obj *o) {
    u32 *flags;
    Text_AllocObject(0xC, 3);
    flags = &g_AbilityFlags;
    *flags |= 0x40;
    Sound_PlayGetChannel(0xA);
    if (!(o->variant & 0x80)) {
        StageFlags_Set(o->brightness);
    }
#ifndef VERSION_JP
    g_FlagAbility40Got = 1;
    g_HungryMonkeyHintFlag = 1;
#endif
    o->state++;
}

/* Item handler: picks event 0x1D/0x18/0x1C depending on three flags. */
void ItemHandler_CollectJumpingPants(Obj *o) {
    s32 id;
    if (g_InvJumpingPants == 0) {
        id = 0x1D;
    } else if (g_InvDashingPants == 0) {
        id = 0x18;
    } else if (g_InvFlashPants == 0) {
        id = 0x1C;
    } else {
        goto skip;
    }
    Inventory_Add(id, 1, 1);
skip:
    Sound_PlayGetChannel(0xA);
    ITEM_FINISH(o);
}
