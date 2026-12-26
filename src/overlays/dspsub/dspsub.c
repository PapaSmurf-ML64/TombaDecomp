#include "common.h"
#include "gte_macros.h"

#include "dspsub_ctx.h"

#ifndef VERSION_JP
/* Apply the requested player preset. */
void dspsub_RestorePlayerSettings(void) {
    s32 padding[4]; /* Preserve the original stack frame. */

    if (g_PsychicFishActive == 1) {
        g_EquippedPants = g_SacredFishSaved[7];
        if (!g_MouseFormActive) {
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
            /* A separate view of the second column keeps both lookup paths. */
            g_PlayerClut2 = g_PantsClutTable[g_EquippedPants][0];
            g_PlayerSubtype = 0;
        } else if (g_PlayerOutfit == 1 || g_PlayerOutfit == 2 || g_PlayerOutfit == 3) {
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
            g_PlayerClut2 = g_PlayerClutTable[g_EquippedPants][1];
            g_PlayerSubtype = 0;
        } else {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
            g_PlayerSubtype = 1;
        }
        g_PsychicFishActive = 0;
    }
}

/* Restore the saved counters and player settings. */
void dspsub_RestoreSavedCounters(void) {
    s32 padding[2]; /* Preserve the original stack frame. */

    if (g_SacredFishActive == 1) {
        g_GemExp[0] = g_SacredFishSaved[0];
        g_GemLevels[0] = g_SacredFishSaved[1];
        g_GemExp[1] = g_SacredFishSaved[2];
        g_GemLevels[1] = g_SacredFishSaved[3];
        g_GemExp[2] = g_SacredFishSaved[4];
        g_GemLevels[2] = g_SacredFishSaved[5];
        g_AbilityFlags = g_SacredFishSaved[6];
        g_EquippedPants = g_SacredFishSaved[7];
        if (g_HungryMonkeyHintFlag || g_EvAHungryMonkey == 255) {
            g_AbilityFlags |= 0x40;
        }
        g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
        g_PlayerClut2 = g_PlayerClutTable[g_EquippedPants][1];
        g_PlayerSubtype = 0;
        g_SacredFishActive = 0;
    }
}
#endif

extern u8 dspsub_menuCategories[], dspsub_menuItemIds[], dspsub_menuItemList[];
extern u8 dspsub_menuSortOrder[][5];

/* Supply this overlay's item tables and preset functions. */
#define MENU_SORT_ORDER dspsub_menuSortOrder
#define MENU_CATEGORIES dspsub_menuCategories
#define MENU_ITEM_IDS dspsub_menuItemIds
#define MENU_LIST dspsub_menuItemList
#define MENU_APPLY_PRESET dspsub_RestorePlayerSettings
#define MENU_RESTORE_SETTINGS dspsub_RestoreSavedCounters

/* Apply the selected item's effect and return the menu transition. */
s32 dspsub_ApplyItemEffect(s32 item) {
#ifdef VERSION_JP
    /* Preserve the 0x30 stack frame of the JP version. */
    u8 pad[0x18];
    Obj *obj;
    u8 *model;
    s32 offset;
    /* Reload the model pointer twice. Keep its address in v1 and use
     * a1 for the count or the health pointer in the healing cases. */
    register u8 *volatile *modelPtr __asm__("$3");
    register s32 count __asm__("$5");
    u8 *base;
    register s16 *health __asm__("$5");

    switch (item) {
    case 10: {
        u8 *flag = &g_BucketEquipped;
        if (*flag) {
            *flag = 0;
        } else {
            *flag = 1;
        }
        Sound_PlayGetChannel(25);
        if (item != 148) {
            g_PlayerState = 1;
            g_PlayerSubstate = 48;
            g_PlayerSubstate2 = 0;
        }
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 2;
    }
    case 12: {
        u8 *flag = &g_TearJarEquipped;
        if (*flag) {
            *flag = 0;
        } else {
            *flag = 1;
        }
        Sound_PlayGetChannel(25);
        if (item != 148) {
            g_PlayerState = 1;
            g_PlayerSubstate = 48;
            g_PlayerSubstate2 = 0;
        }
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 2;
    }
    case 20: {
        u8 *flag;
        Sound_PlayGetChannel(25);
        if (item != 148) {
            g_PlayerState = 1;
            g_PlayerSubstate = 48;
            g_PlayerSubstate2 = 0;
        }
        flag = &g_ParasolEquipped;
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        if (*flag) {
            *flag = 0;
            g_PlayerParasolFlag = 0;
            return 3;
        }
        *flag = 1;
        g_PlayerParasolFlag = 1;
        return 1;
    }
    case 130: {
        u8 *flag = &g_MushroomEffect;
        switch (*flag) {
        case 0:
            *flag = 1;
            break;
        case 1:
            *flag = 2;
            break;
        case 2:
            *flag = 1;
            break;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 146: {
        u8 *flag = &g_MushroomEffect;
        switch (*flag) {
        case 0:
            *flag = 0;
            break;
        case 1:
            *flag = 0;
            break;
        case 2:
            *flag = 0;
            break;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 24: {
        g_EquippedPants = 2;
        if (g_MouseFormActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
        } else {
            g_PlayerClut2 = g_PantsClutTable[2][0];
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 28: {
        g_EquippedPants = 3;
        if (g_MouseFormActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
        } else {
            g_PlayerClut2 = g_PantsClutTable[3][0];
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 29: {
        g_EquippedPants = 1;
        if (g_MouseFormActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
        } else {
            g_PlayerClut2 = g_PantsClutTable[1][0];
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 32: {
        g_EquippedPants = 0;
        if (g_MouseFormActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
        } else {
            g_PlayerClut2 = g_PantsClutTable[0][0];
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 96: {
        u8 *flag = &g_PsychicFishActive;
        if (!*flag) {
            *flag = 1;
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
            Sound_PlayGetChannel(25);
            return 1;
        }
        if (!g_MouseFormActive) {
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
            g_PlayerClut2 = g_PlayerClutTable[g_EquippedPants][1];
        } else {
            u8 v = g_PlayerOutfit;
            if (v == 1 || v == 2 || v == 3) {
                g_Player.clut = g_PlayerClutTable[v][0];
                g_PlayerClut2 = g_PantsClutTable[g_EquippedPants][0];
            }
        }
        g_PsychicFishActive = 0;
        Sound_PlayGetChannel(25);
        return 4;
    }
    case 132: {
        u8 *flag = &g_SacredFishActive;
        if (!*flag) {
            /* Keep saved stats in their original temporaries and prevent CSE on unk464[0]. */
            register u8 b0 asm("t2") = ((struct { u8 x; } *)g_GemExp)->x;
            register u8 b1 asm("a1") = g_GameState.gemLevels[0];
            register u8 b2 asm("a2") = g_GameState.gemExp[1];
            register u8 b3 asm("a3") = g_GameState.gemLevels[1];
            register u8 b4 asm("t0") = g_GameState.gemExp[2];
            register u8 b5 asm("t1") = g_GameState.gemLevels[2];
            register u32 b6 asm("v1") = 60;
            register u8 b7 asm("a0");

            g_GameState.gemLevels[4] = b6;
            g_GameState.gemLevels[5] = b6;
            g_GameState.gemLevels[6] = b6;
            b6 = g_AbilityFlags;
            b7 = g_EquippedPants;
            g_GemLevels[0] = 9;
            g_BlueGemLevel = 9;
            g_GreenGemLevel = 9;
            g_EquippedPants = 3;
            g_SacredFishSaved[6] = b6;
            b6 |= 0x40;
            g_SacredFishSaved[0] = b0;
            g_SacredFishSaved[1] = b1;
            g_SacredFishSaved[2] = b2;
            g_SacredFishSaved[3] = b3;
            g_SacredFishSaved[4] = b4;
            g_SacredFishSaved[5] = b5;
            g_SacredFishSaved[7] = b7;
            g_AbilityFlags = b6;
            {
                register u16 v1 asm("v1") = g_PlayerClutTable[g_PlayerOutfit][0];

                g_PlayerClut2 = g_PlayerClutTable[3][1];
                *flag = 1;
                g_Player.clut = v1;
            }
            Sound_PlayGetChannel(25);
            return 1;
        }
        {
            /* Keep restored bytes in their original temporaries so loads stay grouped before stores. */
            register u8 r0 asm("a0") = g_SacredFishSaved[0];
            register u8 r1 asm("a1") = g_SacredFishSaved[1];
            register u8 r2 asm("a2") = g_SacredFishSaved[2];
            register u8 r3 asm("a3") = g_SacredFishSaved[3];
            register u8 r4 asm("t0") = g_SacredFishSaved[4];
            register u8 r5 asm("t1") = g_SacredFishSaved[5];
            register u8 r6 asm("t2") = g_SacredFishSaved[6];
            register u32 bcf8 asm("v0") = g_PlayerOutfit;
            register u32 r7 asm("v1") = g_SacredFishSaved[7];

            bcf8 <<= 2;
            g_GemExp[0] = r0;
            g_GemLevels[0] = r1;
            g_GemExp[1] = r2;
            g_GemLevels[1] = r3;
            g_GemExp[2] = r4;
            g_GemLevels[2] = r5;
            g_AbilityFlags = r6;
            g_EquippedPants = r7;
            {
                u16 u8v = *(u16 *)((u8 *)g_PlayerClutTable + bcf8);

                r7 <<= 2;
                g_Player.clut = u8v;
                {
                    u16 c = *(u16 *)((u8 *)g_PantsClutTable + r7);

                    *flag = 0;
                    g_PlayerClut2 = c;
                }
            }
        }
        Sound_PlayGetChannel(25);
        return 5;
    }
    case 98: {
        u8 *active = &g_PlayerOutfit;
        if (*active == 1) {
            *active = 0;
            if (g_MouseFormActive || g_PsychicFishActive) {
                g_Player.clut = g_PlayerClutTable[4][0];
                g_PlayerClut2 = g_PlayerClutTable[4][1];
            } else {
                register u16 (*table)[2] __asm__("$3") = g_PlayerClutTable;
                register u16 value __asm__("$4") = table[0][0];
                u16 *col = (u16 *)table + 1;
                g_Player.clut = value;
                g_PlayerClut2 = col[g_EquippedPants * 2];
            }
            g_GemExp[0] = 60;
            g_PlayerJewelAura = 0;
            g_HudGaugeCharge[0] = 0;
            return 2;
        }
        *active = 1;
        if (g_MouseFormActive || g_PsychicFishActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
        } else {
            g_Player.clut = g_PlayerClutTable[1][0];
            g_PlayerClut2 = g_PantsClutTable[g_EquippedPants][0];
        }
        g_GemExp[0] = 60;
        g_HudGaugeFlashTime[0] = 6;
        {
            u8 *flag = &g_PlayerJewelAura;
            *flag |= 1;
        }
        g_HudGaugeCharge[0] = 0;
        g_HudGaugeCharge[1] = 0;
        g_HudGaugeCharge[2] = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 99: {
        u8 *active = &g_PlayerOutfit;
        if (*active == 2) {
            *active = 0;
            if (g_MouseFormActive || g_PsychicFishActive) {
                g_Player.clut = g_PlayerClutTable[4][0];
                g_PlayerClut2 = g_PlayerClutTable[4][1];
            } else {
                register u16 (*table)[2] __asm__("$3") = g_PlayerClutTable;
                register u16 value __asm__("$4") = table[0][0];
                u16 *col = (u16 *)table + 1;
                g_Player.clut = value;
                g_PlayerClut2 = col[g_EquippedPants * 2];
            }
            g_GemExp[2] = 60;
            g_PlayerJewelAura = 0;
            g_HudGaugeCharge[2] = 0;
            return 2;
        }
        *active = 2;
        if (g_MouseFormActive || g_PsychicFishActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
        } else {
            g_Player.clut = g_PlayerClutTable[2][0];
            g_PlayerClut2 = g_PantsClutTable[g_EquippedPants][0];
        }
        g_GemExp[2] = 60;
        g_PlayerJewelAura = 1;
        g_HudGaugeFlashTime[2] = 6;
        g_HudGaugeCharge[0] = 0;
        g_HudGaugeCharge[1] = 0;
        g_HudGaugeCharge[2] = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 100: {
        u8 *active = &g_PlayerOutfit;
        if (*active == 3) {
            *active = 0;
            if (g_MouseFormActive || g_PsychicFishActive) {
                g_Player.clut = g_PlayerClutTable[4][0];
                g_PlayerClut2 = g_PlayerClutTable[4][1];
            } else {
                register u16 (*table)[2] __asm__("$3") = g_PlayerClutTable;
                register u16 value __asm__("$4") = table[0][0];
                u16 *col = (u16 *)table + 1;
                g_Player.clut = value;
                g_PlayerClut2 = col[g_EquippedPants * 2];
            }
            g_GemExp[1] = 60;
            g_PlayerJewelAura = 0;
            g_HudGaugeCharge[1] = 0;
            return 2;
        }
        *active = 3;
        if (g_MouseFormActive || g_PsychicFishActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
        } else {
            g_Player.clut = g_PlayerClutTable[3][0];
            g_PlayerClut2 = g_PantsClutTable[g_EquippedPants][0];
        }
        g_GemExp[1] = 60;
        g_PlayerJewelAura = 1;
        g_HudGaugeFlashTime[1] = 6;
        g_HudGaugeCharge[0] = 0;
        g_HudGaugeCharge[1] = 0;
        g_HudGaugeCharge[2] = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 27: {
        g_EquippedWeapon = 0;
        Archive_LoadEntry(0);
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 33: {
        g_EquippedWeapon = 8;
        Archive_LoadEntry(1);
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 34: {
        g_EquippedWeapon = 9;
        Archive_LoadEntry(2);
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 21: {
        g_EquippedWeapon = 5;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 22: {
        g_EquippedWeapon = 6;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 23: {
        g_EquippedWeapon = 7;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 5: {
        g_NextStage = 0;
        g_NextArea = 3;
        g_NextEntry = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_Player.active = 3;
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 1;
    }
    case 124: {
        g_NextStage = 4;
        g_NextArea = 15;
        g_NextEntry = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_Player.active = 3;
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 1;
    }
    case 151: {
        g_NextStage = 10;
        g_NextArea = 8;
        g_NextEntry = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_Player.active = 3;
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 1;
    }
    case 152: {
        g_NextStage = 2;
        g_NextArea = 4;
        g_NextEntry = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_Player.active = 3;
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 1;
    }
    case 11: {
        obj = Actor_AllocProp();
        if (obj) {
            modelPtr = &sp_ModelFile;
            count = 1;
            model = *modelPtr;
            base = *modelPtr;
            offset = *(s32 *)(model + 0x24);
            obj->dispatchList = 4;
            obj->type = OBJ_PROP_X01_INTERACT_EVENT;
            obj->subtype = 1;
            obj->interactFlag = 0;
            obj->brightness = 0;
            obj->active = 2;
            obj->variant = 0;
            obj->dirFlags = 0;
            obj->drawMode = 17;
            obj->depth = 0;
            *(u8 **)&obj->pad9F[1] = base + offset;
            Inventory_Remove(11, count);
            g_EvLookAndSee = 2;
        }
        return 1;
    }
    case 111: {
        health = &g_PlayerHealth;
        *health += 4;
        if (*health > g_MaxHealth) {
            *health = g_MaxHealth;
        }
        g_PlayerPrevHealth = *health;
        g_HudHealth = *health;
        Inventory_Remove(item, 1);
        return 1;
    }
    case 154: {
        g_FlagYanLunchBoxActive = 0;
        g_PlayerHealth = g_MaxHealth;
        g_PlayerPrevHealth = g_PlayerHealth;
        g_HudHealth = g_PlayerHealth;
        Inventory_Remove(item, 1);
        return 1;
    }
    case 30: {
        if (g_Stage == 19) {
            break;
        }
        /* fall through */
    }
    case 112: {
        health = &g_PlayerHealth;
        *health += 8;
        if (*health > g_MaxHealth) {
            *health = g_MaxHealth;
        }
        g_PlayerPrevHealth = *health;
        g_HudHealth = *health;
        Inventory_Remove(item, 1);
        return 1;
    }
    case 31: {
        if (g_Stage == 19) {
            break;
        }
        /* fall through */
    }
    case 113: {
        g_PlayerHealth = g_MaxHealth;
        g_PlayerPrevHealth = g_PlayerHealth;
        g_HudHealth = g_PlayerHealth;
        Inventory_Remove(item, 1);
        return 1;
    }
    case 63: {
        g_NextVitalityAP = g_AdventurePoints + 100000;
        Audio_InvalidateAndRestart(15, 1);
        Inventory_Remove(63, 1);
        g_FlagFlowerSeedsUsed = 1;
        return 1;
    }
    default: {
        if (item == 3 && !g_Stage) {
            g_InputLocked = 1;
        }
        switch (item) {
        case 8:
            Audio_InvalidateAndRestart(169, 1);
            break;
        case 117:
            Inventory_Remove(117, 1);
            break;
        case 156:
            g_FlagHealingHerbsUsed = 1;
            Inventory_Remove(156, 1);
            break;
        case 157:
            g_FlagKnowledgeFruitUsed = 1;
            Inventory_Remove(157, 1);
            break;
        case 158:
            g_FlagSeaweedUsed = 1;
            Inventory_Remove(158, 1);
            break;
        case 60:
            if (g_Stage == 17) {
                Inventory_Remove(60, 1);
            }
            break;
        }
        break;
    }
    }
    if (item != 148) {
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
    }
    g_ItemUseActive = 1;
    g_ActiveItemId = item;
    return 1;
#else
#include "dspsub_items.h"
#endif
}

#undef MENU_APPLY_PRESET
#undef MENU_RESTORE_SETTINGS

#ifdef VERSION_JP
extern u8 *dspsub_jpColTableA[];
extern u8 *dspsub_jpColTableB[];
extern u8 dspsub_jpColState0, dspsub_jpColState1;

/* Resolve the warp destination stage and area, accounting for cleared curses. */
void dspsub_ResolveWarpDest(s32 column, s32 row) {
    u8 *table = dspsub_jpColTableA[column];

    switch (column) {
    case 1:
        if (g_EvilPigsDefeated & 1) {
            table = dspsub_jpColTableB[column];
        }
        break;
    case 3:
        if (row == 1) {
            if (g_EvilPigsDefeated & 4) {
                table = dspsub_jpColTableB[column];
            }
        } else {
            if (g_EvilPigsDefeated & 2) {
                table = dspsub_jpColTableB[column];
            }
        }
        break;
    case 4:
        if (g_EvilPigsDefeated & 0x10) {
            table = dspsub_jpColTableB[column];
        }
        break;
    case 5:
        if (g_EvilPigsDefeated & 8) {
            table = dspsub_jpColTableB[column];
        }
        break;
    case 6:
        if (g_EvilPigsDefeated & 0x20) {
            table = dspsub_jpColTableB[column];
        }
        break;
    case 7:
        if (g_EvilPigsDefeated & 0x80) {
            table = dspsub_jpColTableB[column];
        }
        break;
    case 8:
        if (g_EvilPigsDefeated & 0x40) {
            table = dspsub_jpColTableB[column];
        }
        break;
    }
    table += row * 2;
    dspsub_jpColState0 = table[0];
    dspsub_jpColState1 = table[1];
}
#endif

typedef struct {
    s16 x, y, page, clut;
    void *frame;
    void *unkC;
    void *entry;
    void *font;
} DDraw;

typedef struct {
    s16 x, y, page, index;
} DPosition;

void dspsub_DrawFrameSprites(s32 layer);
#ifndef VERSION_JP
void dspsub_DrawFrameQuads(s32 layer);
#endif

extern DDraw dspsub_textDrawCtx;
extern void *dspsub_menuLabelEntries[];
extern u8 dspsub_defaultFont[];
#ifdef VERSION_JP
void dspsub_DrawGlyphStream(s32);
#else
void dspsub_DrawGlyphStream(s32, s32);
#endif

/* Draw the enabled menu entries in two columns. */
void dspsub_DrawMenuEntries(D3Ctx *ctx) {
    s32 index;

    if (g_AbilityFlags & 0x40) {
#ifdef VERSION_JP
        dspsub_textDrawCtx.x = 176;
        dspsub_textDrawCtx.y = 96;
        dspsub_textDrawCtx.page = ctx->page + 1;
        dspsub_textDrawCtx.clut = 0x7C15;
        dspsub_textDrawCtx.entry = dspsub_menuLabelEntries[1];
        dspsub_textDrawCtx.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5);
#else
#ifdef VERSION_EU_SLOT_2
        dspsub_textDrawCtx.x = 80;
        dspsub_textDrawCtx.y = 168;
        dspsub_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU_SLOT_4)
        dspsub_textDrawCtx.x = 112;
        dspsub_textDrawCtx.y = 152;
        dspsub_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU)
        dspsub_textDrawCtx.x = 96;
        dspsub_textDrawCtx.y = 152;
        dspsub_textDrawCtx.page = ctx->page + 1;
#else
        dspsub_textDrawCtx.x = 96;
        dspsub_textDrawCtx.y = 136;
        dspsub_textDrawCtx.page = ctx->page;
#endif
        dspsub_textDrawCtx.clut = 0x7C15;
        dspsub_textDrawCtx.entry = dspsub_menuLabelEntries[1];
        dspsub_textDrawCtx.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5, 1);
#endif
    }
    index = g_EvBeginnersDwarfLang;
    if (index >= 2) {
#ifdef VERSION_JP
        dspsub_textDrawCtx.x = 176;
        dspsub_textDrawCtx.y = 111;
        dspsub_textDrawCtx.page = ctx->page + 1;
        dspsub_textDrawCtx.clut = 0x7C15;
        if (index == 255) {
            index = 5;
        }
        dspsub_textDrawCtx.entry = dspsub_menuLabelEntries[index];
        dspsub_textDrawCtx.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5);
#else
#ifdef VERSION_EU_SLOT_2
        dspsub_textDrawCtx.x = 112;
        dspsub_textDrawCtx.y = 152;
        dspsub_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU_SLOT_4)
        dspsub_textDrawCtx.x = 112;
        dspsub_textDrawCtx.y = 168;
        dspsub_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU)
        dspsub_textDrawCtx.x = 96;
        dspsub_textDrawCtx.y = 168;
        dspsub_textDrawCtx.page = ctx->page + 1;
#else
        dspsub_textDrawCtx.x = 96;
        dspsub_textDrawCtx.y = 152;
        dspsub_textDrawCtx.page = ctx->page;
#endif
        dspsub_textDrawCtx.clut = 0x7C15;
        if (index == 255) {
            index = 5;
        }
        dspsub_textDrawCtx.entry = dspsub_menuLabelEntries[index];
        dspsub_textDrawCtx.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5, 1);
#endif
    }
    if (g_EvICantSwim == 255) {
#ifdef VERSION_JP
        dspsub_textDrawCtx.x = 176;
        dspsub_textDrawCtx.y = 126;
        dspsub_textDrawCtx.page = ctx->page + 1;
        dspsub_textDrawCtx.clut = 0x7C15;
        dspsub_textDrawCtx.entry = dspsub_menuLabelEntries[6];
        dspsub_textDrawCtx.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5);
#else
#ifdef VERSION_EU_SLOT_2
        dspsub_textDrawCtx.x = 232;
        dspsub_textDrawCtx.y = 168;
        dspsub_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU)
        dspsub_textDrawCtx.x = 240;
        dspsub_textDrawCtx.y = 152;
        dspsub_textDrawCtx.page = ctx->page + 1;
#else
        dspsub_textDrawCtx.x = 240;
        dspsub_textDrawCtx.y = 136;
        dspsub_textDrawCtx.page = ctx->page;
#endif
        dspsub_textDrawCtx.clut = 0x7C15;
        dspsub_textDrawCtx.entry = dspsub_menuLabelEntries[6];
        dspsub_textDrawCtx.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5, 1);
#endif
    }
    if (g_EvWhatsUnderwater == 255) {
#ifdef VERSION_JP
        dspsub_textDrawCtx.x = 176;
        dspsub_textDrawCtx.y = 141;
        dspsub_textDrawCtx.page = ctx->page + 1;
        dspsub_textDrawCtx.clut = 0x7C15;
        dspsub_textDrawCtx.entry = dspsub_menuLabelEntries[7];
        dspsub_textDrawCtx.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5);
#else
#ifdef VERSION_EU_SLOT_2
        dspsub_textDrawCtx.x = 232;
        dspsub_textDrawCtx.y = 152;
        dspsub_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU)
        dspsub_textDrawCtx.x = 240;
        dspsub_textDrawCtx.y = 168;
        dspsub_textDrawCtx.page = ctx->page + 1;
#else
        dspsub_textDrawCtx.x = 240;
        dspsub_textDrawCtx.y = 152;
        dspsub_textDrawCtx.page = ctx->page;
#endif
        dspsub_textDrawCtx.clut = 0x7C15;
        dspsub_textDrawCtx.entry = dspsub_menuLabelEntries[7];
        dspsub_textDrawCtx.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5, 1);
#endif
    }
}

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} DSprite;

#ifndef VERSION_JP
/* Draw up to eight digits and the translucent sprite parts at their origin. */
void dspsub_DrawDigits(u8 *ctx, s16 x, s16 y) {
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

            Gfx_DrawTransSprtFrame(ctx, x + dx, y, *(*(u16 ***)(ctx + 0x24))[*digit]);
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
        DSprite *sprite = (DSprite *)sp_NextPrim;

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
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    } while (--remaining);
    Gfx_AddDrawMode(21, 1);
}
#endif

extern void *dspsub_textFrameViews[];
extern DPosition dspsub_tabPosA[], dspsub_tabPosB[], dspsub_tabPosC[], dspsub_tabPosD[];
extern s16 dspsub_menuIconFrames[][12];

/* Draw menu frames. The caller must supply mode 0 through 3 or 7. */
void dspsub_DrawMenuFrames(D3Ctx *ctx) {
    DPosition *p;
    s16 frame;

    switch (ctx->cursorCol) {
    case 0:
    case 1:
    case 2:
        p = dspsub_tabPosA;
        break;
    case 3:
        p = dspsub_tabPosC;
        break;
    case 7:
        p = dspsub_tabPosB;
        break;
    }
    while (p->x != -1) {
#ifdef VERSION_JP
        dspsub_textDrawCtx.x = p->x;
        dspsub_textDrawCtx.y = p->y;
        dspsub_textDrawCtx.page = ctx->page + p->page;
        dspsub_textDrawCtx.clut = 0x7C15;
        frame = dspsub_menuIconFrames[ctx->cursorCol][p->index];
        if (frame != -1) {
            dspsub_textDrawCtx.frame = ((void **)ctx->handlers[4])[frame];
            dspsub_DrawFrameSprites(1);
            if (p->index == ctx->cursorRow) {
                dspsub_textDrawCtx.x = p->x - 10;
                dspsub_textDrawCtx.y = p->y - 5;
                dspsub_textDrawCtx.page = ctx->page;
                dspsub_textDrawCtx.clut = 0x79D2;
                dspsub_textDrawCtx.frame = ((void **)ctx->handlers[0])[5];
                dspsub_DrawFrameSprites(1);
                if (ctx->cursorCol == 3) {
                    dspsub_textDrawCtx.x = p->x + 22;
                } else {
                    dspsub_textDrawCtx.x = p->x + 30;
                }
                dspsub_textDrawCtx.y = p->y - 5;
                dspsub_textDrawCtx.page = ctx->page;
                dspsub_textDrawCtx.clut = 0x7A12;
                dspsub_textDrawCtx.frame = ((void **)ctx->handlers[0])[6];
                dspsub_DrawFrameSprites(1);
            }
        }
#else
        dspsub_textDrawCtx.x = p->x;
        dspsub_textDrawCtx.y = p->y;
        dspsub_textDrawCtx.page = ctx->page + p->page;
        frame = dspsub_menuIconFrames[ctx->cursorCol][p->index];
        if (frame != -1) {
            if (p->index < 4) {
                if (p->index == ctx->cursorRow) {
                    dspsub_textDrawCtx.clut = 0xF912;
                    dspsub_textDrawCtx.frame = ((void **)ctx->handlers[0])[7];
                    dspsub_DrawFrameSprites(2);
                    dspsub_textDrawCtx.clut = 0x7BD2;
                } else {
                    dspsub_textDrawCtx.clut = 0x7912;
                }
            } else if (p->index == ctx->cursorRow) {
                dspsub_textDrawCtx.clut = 0x7F52;
            } else if ((p->index == 4 && ctx->cursorCol == 1) ||
                       (p->index == 5 && ctx->cursorCol == 2) ||
                       (p->index == 6 && ctx->cursorCol == 0) ||
                       (p->index == 7 && ctx->cursorCol == 3) ||
                       (p->index == 4 && ctx->cursorCol == 7)) {
                dspsub_textDrawCtx.clut = 0x7F92;
            } else {
                dspsub_textDrawCtx.clut = 0x7852;
            }
            if (p->x == -2) {
                p = dspsub_tabPosD;
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawCtx.y = p->y;
                dspsub_textDrawCtx.page = ctx->page + p->page;
                dspsub_textDrawCtx.frame = dspsub_textFrameViews[0];
                dspsub_DrawFrameQuads(1);
                p++;
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawCtx.y = p->y;
                dspsub_textDrawCtx.page = ctx->page + p->page;
                dspsub_textDrawCtx.frame = dspsub_textFrameViews[1];
                dspsub_DrawFrameQuads(1);
            } else {
                dspsub_textDrawCtx.frame = ((void **)ctx->handlers[0])[frame];
                dspsub_DrawFrameSprites(1);
            }
        }
#endif
        p++;
    }
}

extern void *dspsub_textDrawStream; /* dspsub_textDrawCtx.entry, stored independently of the font. */
extern DPosition dspsub_eventListPos[];
extern u8 dspsub_itemGridSlots[];
extern void *dspsub_eventNameTable[], *dspsub_unknownEventName;

extern s16 dspsub_textDrawY, dspsub_textDrawPage, dspsub_textDrawClut;
extern void *dspsub_textDrawFont;

/* Draw icons for fully marked entries with the palette selected by item index. */
void dspsub_DrawCompletedIcons(D3Ctx *ctx) {
    DPosition *p = dspsub_eventListPos;
    s16 index;

    for (; p->x != -1; p++) {
        dspsub_textDrawCtx.x = p->x;
        dspsub_textDrawCtx.y = p->y;
        dspsub_textDrawCtx.page = ctx->page + p->page + 2;
#ifdef VERSION_EU
        index = dspsub_itemGridSlots[ctx->pad14 * 10 + p->index] - 1;
#elif defined(VERSION_JP)
        index = dspsub_itemGridSlots[ctx->pad14 * 16 + p->index] - 1;
#else
        index = dspsub_itemGridSlots[ctx->pad14 * 8 + p->index] - 1;
#endif
        if (index < 255) {
            switch (index) {
            case 86: dspsub_textDrawClut = 0x7D12; break;
            case 87: dspsub_textDrawClut = 0x7D52; break;
            case 88: dspsub_textDrawClut = 0x7D92; break;
            case 116: dspsub_textDrawClut = 0x7DD2; break;
            case 151: dspsub_textDrawClut = 0x7A93; break;
            case 157: dspsub_textDrawClut = 0x7AD3; break;
            case 159: dspsub_textDrawClut = 0x7B13; break;
            case 164: dspsub_textDrawClut = 0x7B53; break;
            default: dspsub_textDrawClut = 0; break;
            }
            if (index < 0) {
                index = 0;
            }
            if (g_EventFlags[index] == 255) {
                dspsub_textDrawFont = ((void **)ctx->handlers[7])[index];
                dspsub_DrawFrameSprites(1);
            }
        }
    }
}

/* Draw a page of entries and highlight the selected row with a green tile. */
void dspsub_DrawEntryPage(D3Ctx *ctx) {
    DPosition *p = dspsub_eventListPos;
    STile *tile = SCR;
    STile *prim;
    s16 index;
    void *entry;

    for (; p->x != -1; p++) {
        dspsub_textDrawCtx.x = p->x + 20;
#ifdef VERSION_JP
        dspsub_textDrawCtx.y = p->y - 3;
        dspsub_textDrawCtx.page = ctx->page + p->page;
        index = dspsub_itemGridSlots[ctx->pad14 * 16 + p->index] - 1;
#elif defined(VERSION_EU)
        dspsub_textDrawCtx.y = p->y - 8;
        dspsub_textDrawCtx.page = ctx->page + p->page;
        index = dspsub_itemGridSlots[ctx->pad14 * 10 + p->index] - 1;
#else
        dspsub_textDrawCtx.y = p->y - 8;
        dspsub_textDrawCtx.page = ctx->page;
        index = dspsub_itemGridSlots[ctx->pad14 * 8 + p->index] - 1;
#endif
        if (!g_EventFlags[index] || g_EventFlags[index] == 255) {
            dspsub_textDrawCtx.clut = 0x7C15;
        } else {
            dspsub_textDrawCtx.clut = 0x7C55;
        }
        entry = g_EventFlags[index] ? dspsub_eventNameTable[index] : dspsub_unknownEventName;
        dspsub_textDrawStream = entry;
        dspsub_textDrawCtx.font = dspsub_defaultFont;
#ifdef VERSION_JP
        dspsub_DrawGlyphStream(5);
        if (ctx->selectedIndex == ctx->pad14 * 16 + p->index) {
            tile->len = 3;
            tile->code = 0x60;
            tile->r0 = 0;
            tile->g0 = 255;
            tile->b0 = 0;
            tile->w = 154;
            tile->h = 18;
            tile->code |= 2;
            tile->x0 = dspsub_textDrawCtx.x - 32;
            tile->y0 = dspsub_textDrawCtx.y - 6;
            prim = (STile *)sp_NextPrim;
            *prim = *tile;
            prim->addr = ((STile *)(sp_CurFrameBuffer + 24))->addr;
            ((STile *)(sp_CurFrameBuffer + 24))->addr = (u32)prim;
            sp_NextPrim += sizeof(*prim);
        }
#else
        dspsub_DrawGlyphStream(5, 1);
#ifdef VERSION_EU
        if (ctx->selectedIndex == ctx->pad14 * 10 + p->index) {
#else
        if (ctx->selectedIndex == ctx->pad14 * 8 + p->index) {
#endif
            tile->len = 3;
            tile->code = 0x60;
            tile->r0 = 0;
            tile->g0 = 255;
            tile->b0 = 0;
            tile->w = 240;
            tile->h = 18;
            tile->code |= 2;
            tile->x0 = dspsub_textDrawCtx.x - 32;
            tile->y0 = dspsub_textDrawCtx.y - 1;
            prim = (STile *)sp_NextPrim;
            *prim = *tile;
            prim->addr = ((STile *)(sp_CurFrameBuffer + 24))->addr;
            ((STile *)(sp_CurFrameBuffer + 24))->addr = (u32)prim;
            sp_NextPrim += sizeof(*prim);
        }
#endif
    }
}

/* Use the individual draw fields to keep the stores in the original order. */

/* Count full and nonempty entries, excluding index 18. */
void dspsub_CountEntries(D3Ctx *ctx) {
    u8 digits[3];
    s32 i, count;

    count = 0;
    for (i = 0; i < 256; i++) {
        if (i != 18 && g_EventFlags[i] == 255) {
            count++;
        }
    }
    {
        s32 i;
#ifdef VERSION_JP
        s16 y = 48;
#else
        s16 y = 200;
#endif
        struct { s16 y, page, clut; } *row;
        u8 *d;
        /* Keep the tens digit live until after storing the units. */
        s16 tens;
        digits[0] = count / 100 % 10;
        tens = count / 10 % 10;
        digits[2] = count % 10;
        digits[1] = tens;
        d = digits;
        i = 0;
        row = (void *)&dspsub_textDrawCtx.y;
        for (; i < 3; i++) {
            dspsub_textDrawCtx.x = 8 + i * 10;
            row->y = y;
            dspsub_textDrawPage = ctx->page;
            row->clut = 0x7C15;
            dspsub_textDrawFont = ((void **)ctx->handlers[5])[*d++];
            dspsub_DrawFrameSprites(1);
        }
    }
#ifdef VERSION_JP
    dspsub_textDrawCtx.x = 38;
    dspsub_textDrawY = 48;
#else
    dspsub_textDrawCtx.x = 32;
    dspsub_textDrawY = 200;
#endif
    /* Read the raw halfword after writing the separator position. */
    dspsub_textDrawPage = *(u16 *)&ctx->page;
    dspsub_textDrawClut = 0x7C15;
    dspsub_textDrawFont = (*(void ***)&ctx->handlers[4])[24];
    dspsub_DrawFrameSprites(1);

    count = 0;
    for (i = 0; i < 256; i++) {
        if (i != 18 && g_EventFlags[i]) {
            count++;
        }
    }
    {
        s32 i;
#ifdef VERSION_JP
        s16 y = 48;
#else
        s16 y = 200;
#endif
        struct { s16 y, page, clut; } *row;
        u8 *d;
        /* Keep the tens digit live until after storing the units. */
        s16 tens;
        digits[0] = count / 100 % 10;
        tens = count / 10 % 10;
        digits[2] = count % 10;
        digits[1] = tens;
        d = digits;
        i = 0;
        row = (void *)&dspsub_textDrawCtx.y;
        for (; i < 3; i++) {
#ifdef VERSION_JP
            dspsub_textDrawCtx.x = 48 + i * 10;
#else
            dspsub_textDrawCtx.x = 40 + i * 10;
#endif
            row->y = y;
            dspsub_textDrawPage = ctx->page;
            row->clut = 0x7C15;
            dspsub_textDrawFont = ((void **)ctx->handlers[5])[*d++];
            dspsub_DrawFrameSprites(1);
        }
    }
}

extern DPosition dspsub_itemListPos[];
extern u8 dspsub_itemNameIndices[], dspsub_itemIconCluts[];
extern void *dspsub_itemNameTable[];

void dspsub_DrawItemIcon(s32 item, s32 selected, s32 marked, s32 row);

/* Draw item icons with the selected slot and item-specific marker flags. */
void dspsub_DrawItemIconPage(D3Ctx *ctx) {
    DPosition *p = dspsub_itemListPos;
    s16 index;
    s32 selected, marked;

    for (; p->x != -1; p++) {
        dspsub_textDrawCtx.x = p->x;
        dspsub_textDrawCtx.y = p->y;
        dspsub_textDrawCtx.frame = g_MenuItemIconFrame;
        dspsub_textDrawCtx.page = ctx->page + 2;
#ifdef VERSION_EU
        index = ctx->pad14 * 10 + p->index;
#elif defined(VERSION_JP)
        index = ctx->pad14 * 16 + p->index;
#else
        index = ctx->pad14 * 8 + p->index;
#endif
        if (index < g_InventoryTotal) {
            selected = index == ctx->selectedIndex;
            marked = 0;
            switch (dspsub_menuItemList[index]) {
            case 10:
                if (g_BucketEquipped == 1) {
                    marked = 1;
                }
                break;
            case 12:
                if (g_TearJarEquipped == 1) {
                    marked = 1;
                }
                break;
            case 20:
                if (g_ParasolEquipped == 1) {
                    marked = 1;
                }
                break;
            case 24:
#ifdef VERSION_JP
                if (g_EquippedPants == 2) {
#else
                if (g_GameState.savedPants == 255 && g_GameState.equippedPants == 2) {
#endif
                    marked = 1;
                }
                break;
            case 28:
#ifdef VERSION_JP
                if (g_EquippedPants == 3) {
#else
                if (g_GameState.savedPants == 255 && g_GameState.equippedPants == 3) {
#endif
                    marked = 1;
                }
                break;
            case 29:
#ifdef VERSION_JP
                if (g_EquippedPants == 1) {
#else
                if (g_GameState.savedPants == 255 && g_GameState.equippedPants == 1) {
#endif
                    marked = 1;
                }
                break;
            case 32:
#ifdef VERSION_JP
                if (g_EquippedPants == 0) {
#else
                if (g_GameState.savedPants == 255 && g_GameState.equippedPants == 0) {
#endif
                    marked = 1;
                }
                break;
            case 98:
                if (g_PlayerOutfit == 1) {
                    marked = 1;
                }
                break;
            case 99:
                if (g_PlayerOutfit == 2) {
                    marked = 1;
                }
                break;
            case 100:
                if (g_PlayerOutfit == 3) {
                    marked = 1;
                }
                break;
            case 96:
                if (g_PsychicFishActive) {
                    marked = 1;
                }
                break;
            case 132:
                if (g_SacredFishActive) {
                    marked = 1;
                }
                break;
            case 27:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 &&
                    g_GameState.equippedWeapon == 0) {
                    marked = 1;
                }
                break;
            case 33:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 &&
                    g_GameState.equippedWeapon == 8) {
                    marked = 1;
                }
                break;
            case 34:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 &&
                    g_GameState.equippedWeapon == 9) {
                    marked = 1;
                }
                break;
            case 21:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 &&
                    g_GameState.equippedWeapon == 5) {
                    marked = 1;
                }
                break;
            case 22:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 &&
                    g_GameState.equippedWeapon == 6) {
                    marked = 1;
                }
                break;
            case 23:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 &&
                    g_GameState.equippedWeapon == 7) {
                    marked = 1;
                }
                break;
            }
            dspsub_DrawItemIcon(dspsub_menuItemList[index], selected, marked, ctx->cursorRow);
        }
    }
}

/* Draw item names and append counts for entries whose high flag is set. */
void dspsub_DrawItemNames(D3Ctx *ctx) {
    /* Bind the record pointer so GCC does not split the sentinel and position reads across two registers. */
    register DPosition *p __asm__("s3") = dspsub_itemListPos;
    s32 index, count;

    for (; p->x != -1; p++) {
        dspsub_textDrawCtx.x = p->x + 24;
#ifdef VERSION_JP
        dspsub_textDrawCtx.y = p->y + 5;
        dspsub_textDrawCtx.page = ctx->page + 1;
        index = ctx->pad14 * 16 + p->index;
#elif defined(VERSION_EU)
        dspsub_textDrawCtx.y = p->y;
        dspsub_textDrawCtx.page = ctx->page + 1;
        index = ctx->pad14 * 10 + p->index;
#else
        dspsub_textDrawCtx.y = p->y;
        dspsub_textDrawCtx.page = ctx->page;
        index = ctx->pad14 * 8 + p->index;
#endif
        if (index < g_InventoryTotal) {
            dspsub_textDrawCtx.entry = dspsub_itemNameTable[dspsub_itemNameIndices[dspsub_menuItemList[index]]];
            dspsub_textDrawCtx.font = dspsub_defaultFont;
            if (index == ctx->selectedIndex) {
                dspsub_textDrawCtx.clut = 0x7C15;
            } else {
                dspsub_textDrawCtx.clut = (((dspsub_itemIconCluts[dspsub_menuItemList[index]] & 0x7F) + 496) << 6) | 0x15;
            }
#ifdef VERSION_JP
            dspsub_DrawGlyphStream(5);
            count = g_InventoryCounts[dspsub_menuItemList[index]];
            if (dspsub_itemIconCluts[dspsub_menuItemList[index]] & 0x80) {
                dspsub_textDrawCtx.x += 88;
                dspsub_textDrawCtx.y += 10;
#else
            dspsub_DrawGlyphStream(5, 1);
            count = g_InventoryCounts[dspsub_menuItemList[index]];
            if (dspsub_itemIconCluts[dspsub_menuItemList[index]] & 0x80) {
                dspsub_textDrawCtx.x += 176;
                dspsub_textDrawCtx.y += 16;
#endif
                dspsub_textDrawCtx.page = ctx->page;
                dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[10];
                dspsub_DrawFrameSprites(1);
#ifdef VERSION_JP
                if (count >= 10) {
                    dspsub_textDrawCtx.x += 10;
                    dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[count / 10 % 10];
                    dspsub_DrawFrameSprites(1);
                }
#else
                dspsub_textDrawCtx.x += 10;
                if (count >= 10) {
                    dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[count / 10 % 10];
                    dspsub_DrawFrameSprites(1);
                }
#endif
                dspsub_textDrawCtx.x += 10;
                dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[count % 10];
                dspsub_DrawFrameSprites(1);
            }
        }
    }
}

extern DPosition dspsub_pageIconPosA[], dspsub_pageIconPosB[];

/* Draw the current and total page numbers among the fixed menu icons. */
void dspsub_DrawPageNumbers(D3Ctx *ctx, s32 total) {
    DPosition *pos;
    s32 digit;

    for (pos = dspsub_pageIconPosA; pos->x != -1; pos++) {
        dspsub_textDrawCtx.x = pos->x;
        dspsub_textDrawCtx.y = pos->y;
        dspsub_textDrawCtx.page = ctx->page + pos->page;
        dspsub_textDrawCtx.clut = 0x7C15;
        switch (pos->index) {
        case -1:
            digit = (ctx->pad14 + 1) / 10;
            if (digit == 0) {
                continue;
            }
            dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[digit];
            dspsub_DrawFrameSprites(1);
            break;
        case -2:
            digit = (ctx->pad14 + 1) % 10;
            dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[digit];
            dspsub_DrawFrameSprites(1);
            break;
        case -3:
            digit = total / 10;
            if (digit == 0) {
                continue;
            }
            dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[digit];
            dspsub_DrawFrameSprites(1);
            break;
        case -4:
            digit = total % 10;
            dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[digit];
            dspsub_DrawFrameSprites(1);
            break;
        default:
            dspsub_textDrawCtx.frame = ((void **)ctx->handlers[4])[pos->index];
            dspsub_DrawFrameSprites(1);
            break;
        }
    }
}

/* Draw the slot icon and its completion percentage through the tens place. */
void dspsub_DrawSlotPercent(D3Ctx *ctx, s32 slot) {
    DPosition *pos = &dspsub_pageIconPosB[slot];
    s32 percent;
    s16 offset;

    dspsub_textDrawCtx.x = pos->x;
    dspsub_textDrawCtx.y = pos->y;
    dspsub_textDrawCtx.page = ctx->page + pos->page;
    dspsub_textDrawCtx.clut = 0x7C15;
    dspsub_textDrawCtx.frame = ((void **)ctx->handlers[4])[pos->index];
    dspsub_DrawFrameSprites(1);
    percent = (60 - g_GemExp[slot]) * 100 / 60;
    offset = 0;
    if (percent == 100) {
#ifdef VERSION_JP
        dspsub_textDrawCtx.x = pos->x + 30;
#else
        dspsub_textDrawCtx.x = pos->x + 38;
#endif
        dspsub_textDrawCtx.y = pos->y;
        dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[1];
        dspsub_DrawFrameSprites(1);
        offset = 8;
    }
#ifdef VERSION_JP
    if (percent >= 10) {
        dspsub_textDrawCtx.x = pos->x + (s16)(offset + 30);
        dspsub_textDrawCtx.y = pos->y;
        dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[percent / 10 % 10];
        dspsub_DrawFrameSprites(1);
    }
    dspsub_textDrawCtx.x = pos->x + (s16)(offset + 40);
    dspsub_textDrawCtx.y = pos->y;
    dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[percent % 10];
    dspsub_DrawFrameSprites(1);
#else
    dspsub_textDrawCtx.x = pos->x + (s16)(offset + 38);
    dspsub_textDrawCtx.y = pos->y;
    dspsub_textDrawCtx.frame = ((void **)ctx->handlers[5])[percent / 10 % 10];
    dspsub_DrawFrameSprites(1);
#endif
}

/* Draw a menu frame as sprites, using the palette's top bit for transparency. */
void dspsub_DrawFrameSprites(s32 layer) {
    DSprite *q = (DSprite *)SCR;
    DSprite *prim;
    s32 *remaining = (s32 *)(q + 1);
    u16 index = *(u16 *)dspsub_textDrawCtx.frame;
    s16 *header = (s16 *)sp_UiSpriteModels[0] + index * 2;
    /* Reload the frame bank before applying the part offset. */
    u8 *part = (u8 *)*(volatile s32 *)sp_UiSpriteModels + header[1];

    *(u16 *)(remaining + 1) = index;
    *remaining = header[0];
    do {
        q->len = 4;
        q->code = 0x65;
        q->r = 128;
        q->g = 128;
        q->b = 128;
#ifdef VERSION_JP
        if (dspsub_textDrawCtx.clut & 0x80) {
#else
        if (dspsub_textDrawCtx.clut & 0x8000) {
#endif
            q->code |= 2;
        } else {
            q->code &= ~2;
        }
        q->x = dspsub_textDrawCtx.x + (s8)part[14];
        q->y = dspsub_textDrawCtx.y + (s8)part[15];
        q->u = part[0];
        q->v = part[1];
        q->w = part[10];
        q->h = part[11];
#ifdef VERSION_JP
        if (dspsub_textDrawCtx.clut & 0x7F) {
#else
        if (dspsub_textDrawCtx.clut & 0x7FFF) {
#endif
            q->clut = dspsub_textDrawCtx.clut;
        } else {
            q->clut = *(u16 *)(part + 2);
        }
        prim = (DSprite *)sp_NextPrim;
        *prim = *q;
        prim->addr = ((STile *)(sp_CurFrameBuffer + layer * 4 + 16))->addr;
        ((STile *)(sp_CurFrameBuffer + layer * 4 + 16))->addr = (u32)prim;
        sp_NextPrim += sizeof(*prim);
        part += 16;
    } while (--*remaining);
    Gfx_AddDrawMode(dspsub_textDrawCtx.page, layer + 4);
}

#ifndef VERSION_JP
typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 page;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1E;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad26;
} DQuad;

/* Draw the frame parts as textured quads, applying the requested palette. */
void dspsub_DrawFrameQuads(s32 layer) {
    DQuad *q = (DQuad *)SCR;
    DQuad *prim;
    s32 *remaining = (s32 *)(q + 1);
    u16 index = *(u16 *)dspsub_textDrawCtx.frame;
    s16 *header = (s16 *)sp_UiSpriteModels[0] + index * 2;
    /* Reload the frame bank before applying the part offset. */
    u8 *part = (u8 *)*(volatile s32 *)sp_UiSpriteModels + header[1];

    *(u16 *)(remaining + 1) = index;
    *remaining = header[0];
    do {
        q->len = 9;
        q->code = 0x2D;
        q->r = 128;
        q->g = 128;
        q->b = 128;
        if (dspsub_textDrawCtx.clut & 0x80) {
            q->code |= 2;
        } else {
            q->code &= ~2;
        }
        q->x0 = dspsub_textDrawCtx.x + (s8)part[14];
        q->y0 = dspsub_textDrawCtx.y + (s8)part[15];
        q->x1 = q->x0 + part[10];
        q->y1 = q->y0;
        q->x2 = q->x0;
        q->y2 = q->y0 + part[11];
        q->x3 = q->x1;
        q->y3 = q->y2;
        q->u0 = part[0];
        q->v0 = part[1];
        q->u1 = part[4];
        q->v1 = part[5];
        q->u2 = part[8];
        q->v2 = part[9];
        q->u3 = part[12];
        q->v3 = part[13];
        q->page = dspsub_textDrawCtx.page;
        if (dspsub_textDrawCtx.clut & 0x7F) {
            q->clut = dspsub_textDrawCtx.clut;
        } else {
            q->clut = *(u16 *)(part + 2);
        }
        prim = (DQuad *)sp_NextPrim;
        *prim = *q;
#ifdef VERSION_EU
        if (*remaining == 1) {
            prim->addr = ((STile *)(sp_CurFrameBuffer + layer * 4 + 12))->addr;
            ((STile *)(sp_CurFrameBuffer + layer * 4 + 12))->addr = (u32)prim;
        } else {
            prim->addr = ((STile *)(sp_CurFrameBuffer + layer * 4 + 16))->addr;
            ((STile *)(sp_CurFrameBuffer + layer * 4 + 16))->addr = (u32)prim;
        }
#else
        prim->addr = ((STile *)(sp_CurFrameBuffer + layer * 4 + 16))->addr;
        ((STile *)(sp_CurFrameBuffer + layer * 4 + 16))->addr = (u32)prim;
#endif
        sp_NextPrim += sizeof(*prim);
        part += 16;
    } while (--*remaining);
}
#endif

typedef struct {
    s16 next;
    u8 test, value;
    s16 arg1, arg2;
} DItemTest;

extern u8 dspsub_itemIconClutOffsets[], dspsub_itemTestIndex[];
extern DItemTest *dspsub_itemTestLists[];
extern s32 (*dspsub_itemTestFuncs[])(s32, s32, s32);

/* Draw an item icon, optional marker and the selection highlight. */
void dspsub_DrawItemIcon(s32 item, s32 selected, s32 marked, s32 row) {
    DSprite *sprite = (DSprite *)SCR;
    STile *tile = (STile *)(sprite + 1);
    u16 *index = (u16 *)(tile + 1);
    DSprite *prim;
    STile *highlight;
    register u8 *part asm("a1");
    DItemTest *start, *test;
    s32 active;

    sprite->len = 4;
    sprite->code = 0x64;
    sprite->code |= 1;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code &= ~2;
    sprite->w = 16;
    sprite->h = 16;
    sprite->x = dspsub_textDrawCtx.x;
    sprite->y = dspsub_textDrawCtx.y;
    sprite->u = item % 15 * 16 + 8;
    sprite->v = item / 15 * 16 + 8;
    sprite->clut = ((dspsub_itemIconClutOffsets[item] + 480) << 6) | 0x13;
    prim = (DSprite *)sp_NextPrim;
    *prim = *sprite;
    prim->addr = ((STile *)(sp_CurFrameBuffer + 20))->addr;
    ((STile *)(sp_CurFrameBuffer + 20))->addr = (u32)prim;
    sp_NextPrim += sizeof(*prim);
    Gfx_AddDrawMode(dspsub_textDrawCtx.page, 5);
    if (marked) {
        /* Keep the frame store between bank reads and reuse the bank register for part. */
        register u16 frame asm("a0") = *(volatile u16 *)dspsub_textDrawFont;
        volatile u32 *bank = &sp_CommonEffectModel;
        register s16 *header asm("v0") = (s16 *)*bank + frame * 2;
        s32 offset;

        *index = frame;
        offset = header[1];
        part = (u8 *)*bank + offset;
        sprite->len = 4;
        sprite->code = 0x65;
        sprite->r = 128;
        sprite->g = 128;
        sprite->b = 128;
        sprite->code &= ~2;
        sprite->x = dspsub_textDrawCtx.x + (s8)part[14] - 4;
        sprite->y = dspsub_textDrawCtx.y + (s8)part[15] + 8;
        sprite->u = part[0];
        sprite->v = part[1];
        sprite->w = part[10];
        sprite->h = part[11];
        sprite->clut = 0x78D7;
        prim = (DSprite *)sp_NextPrim;
        *prim = *sprite;
        prim->addr = ((STile *)(sp_CurFrameBuffer + 20))->addr;
        ((STile *)(sp_CurFrameBuffer + 20))->addr = (u32)prim;
        sp_NextPrim += sizeof(*prim);
        dspsub_textDrawCtx.page = 21;
        Gfx_AddDrawMode(21, 5);
    }
    if (selected) {
        tile->len = 3;
        tile->code = 0x60;
        tile->r0 = 0;
        tile->g0 = 255;
        tile->b0 = 0;
        if (!row) {
            test = start = dspsub_itemTestLists[dspsub_itemTestIndex[item]];
            for (;;) {
                active = dspsub_itemTestFuncs[test->test](test->value, test->arg1, test->arg2);
                if (test->next == -1) {
                    break;
                }
                if (active) {
                    test = start + test->next;
                } else {
                    test++;
                }
            }
            if (!active) {
                tile->r0 = 0;
                tile->g0 = 96;
                tile->b0 = 0;
            }
        }
#ifdef VERSION_JP
        tile->w = 146;
#else
        tile->w = 240;
#endif
        tile->h = 18;
        tile->code |= 2;
        tile->x0 = dspsub_textDrawCtx.x - 1;
        tile->y0 = dspsub_textDrawCtx.y - 1;
        highlight = (STile *)sp_NextPrim;
        *highlight = *tile;
        highlight->addr = ((STile *)(sp_CurFrameBuffer + 24))->addr;
        ((STile *)(sp_CurFrameBuffer + 24))->addr = (u32)highlight;
        sp_NextPrim += sizeof(*highlight);
    }
}

typedef struct {
    u8 u, v, w, h, offset;
} DGlyph;

extern DGlyph *dspsub_glyphTablePtr;

/* Draw a command stream of glyphs, moving wide glyphs up two pixels. */
#ifdef VERSION_JP
void dspsub_DrawGlyphStream(s32 layer) {
#else
void dspsub_DrawGlyphStream(s32 layer, s32 lines) {
#endif
    DrawEnvBuf env;
    DGlyph glyph;
    DSprite *sprite = (DSprite *)SCR;
    DSprite *prim;
    s16 *stream;
    s16 x, y;
    DGlyph *font;
    s16 cmd;

    GetDrawEnv(&env);
    Gfx_AddDrawMode((u16)env.tpage, layer);
    stream = dspsub_textDrawStream;
    x = dspsub_textDrawCtx.x;
    y = dspsub_textDrawY;
    font = dspsub_glyphTablePtr;
    while ((cmd = *stream++) != -1) {
        switch (cmd) {
        case -6:
            stream += 3;
            break;
        case -3:
#ifdef VERSION_JP
            x = dspsub_textDrawCtx.x;
            y += 8;
#else
            if (lines) {
                x = dspsub_textDrawCtx.x;
                y += 8;
            }
#endif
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
            glyph.offset = font[cmd].offset;
            sprite->len = 4;
            sprite->code = 0x64;
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
            sprite->x = x;
            if (!glyph.offset) {
                sprite->x = x;
                if (glyph.w > 10) {
                    sprite->y = y - 2;
                } else {
                    sprite->y = y;
                }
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
            sprite->clut = dspsub_textDrawClut;
            prim = (DSprite *)sp_NextPrim;
            *prim = *sprite;
            prim->addr = ((STile *)(sp_CurFrameBuffer + layer * 4))->addr;
            ((STile *)(sp_CurFrameBuffer + layer * 4))->addr = (u32)prim;
            sp_NextPrim += sizeof(*prim);
            break;
        }
    }
    Gfx_AddDrawMode(dspsub_textDrawPage, layer);
}

extern s16 dspsub_eventRowIdx, dspsub_eventRowCount, dspsub_eventSubRowIdx, dspsub_eventSubRowCount;
extern s16 dspsub_eventCategoryIds[], dspsub_warpSubAreaIds[];
extern void *dspsub_warpStageNames[], **dspsub_warpAreaNames[];

typedef struct {
    u8 pad0[8];
    s16 x, y, w, h, unk10;
} DWindow;

/* Draw the active columns with a green tile behind each selected row. */
void dspsub_DrawColumns(D3Ctx *ctx) {
    /* Preserve the unused stack space before the window. */
    u8 unused[0x60];
    DWindow w;
    STile *tile = (STile *)((u8 *)SCR + 20);
    STile *prim;
    s32 i;
    s16 y;
    DWindow *win;

    for (i = 0; i < dspsub_eventRowCount; i++) {
        y = i * 16 + 120;
#ifdef VERSION_EU
        dspsub_textDrawCtx.x = 12;
        dspsub_textDrawCtx.y = y - dspsub_eventRowCount * 8 + 6;
#elif defined(VERSION_JP)
        dspsub_textDrawCtx.x = 44;
        dspsub_textDrawCtx.y = y - dspsub_eventRowCount * 8 + 12;
#else
        dspsub_textDrawCtx.x = 28;
        dspsub_textDrawCtx.y = y - dspsub_eventRowCount * 8 + 6;
#endif
        dspsub_textDrawCtx.page = 2;
        dspsub_textDrawCtx.clut = 0x7C15;
        dspsub_textDrawCtx.entry = dspsub_warpStageNames[dspsub_eventCategoryIds[i]];
        dspsub_textDrawCtx.font = dspsub_defaultFont;
#ifdef VERSION_JP
        dspsub_DrawGlyphStream(1);
#else
        dspsub_DrawGlyphStream(1, 1);
#endif
    }
    tile->len = 3;
    tile->code = 0x60;
    tile->r0 = 0;
    tile->g0 = 255;
    tile->b0 = 0;
    tile->code &= ~2;
#ifdef VERSION_EU
    tile->x0 = 12;
    tile->w = 144;
#elif defined(VERSION_JP)
    tile->x0 = 44;
    tile->w = 112;
#else
    tile->x0 = 28;
    tile->w = 128;
#endif
    tile->h = 16;
    y = dspsub_eventRowIdx * 16 + 120;
    tile->y0 = y - dspsub_eventRowCount * 8 + 6;
    prim = (STile *)sp_NextPrim;
    *prim = *tile;
    prim->addr = ((STile *)(sp_CurFrameBuffer + 8))->addr;
    ((STile *)(sp_CurFrameBuffer + 8))->addr = (u32)prim;
    sp_NextPrim += sizeof(*prim);
    win = &w;
    w.unk10 = -1;
#ifdef VERSION_EU
    w.x = 8;
    w.y = 120 - dspsub_eventRowCount * 8;
    w.w = 152;
#elif defined(VERSION_JP)
    w.x = 40;
    w.y = 120 - dspsub_eventRowCount * 8;
    w.w = 120;
#else
    w.x = 24;
    w.y = 120 - dspsub_eventRowCount * 8;
    w.w = 136;
#endif
    w.h = dspsub_eventRowCount * 16 + 12;
    Gfx_DrawWindow(win, 0, 20);

    if (dspsub_eventSubRowIdx >= 0) {
        for (i = 0; i < dspsub_eventSubRowCount; i++) {
            y = i * 16 + 120;
            dspsub_textDrawCtx.x = 164;
#ifdef VERSION_JP
            dspsub_textDrawCtx.y = y - dspsub_eventSubRowCount * 8 + 12;
#else
            dspsub_textDrawCtx.y = y - dspsub_eventSubRowCount * 8 + 6;
#endif
            dspsub_textDrawCtx.page = 2;
            dspsub_textDrawCtx.clut = 0x7C15;
            dspsub_textDrawCtx.entry = dspsub_warpAreaNames[dspsub_eventCategoryIds[dspsub_eventRowIdx]][dspsub_warpSubAreaIds[i]];
            dspsub_textDrawCtx.font = dspsub_defaultFont;
#ifdef VERSION_JP
            dspsub_DrawGlyphStream(1);
#else
            dspsub_DrawGlyphStream(1, 1);
#endif
        }
        tile->len = 3;
        tile->code = 0x60;
        tile->r0 = 0;
        tile->g0 = 255;
        tile->b0 = 0;
        tile->code &= ~2;
        tile->x0 = 164;
        y = dspsub_eventSubRowIdx * 16 + 120;
        tile->y0 = y - dspsub_eventSubRowCount * 8 + 6;
#ifdef VERSION_EU
        tile->w = 144;
#elif defined(VERSION_JP)
        tile->w = 112;
#else
        tile->w = 128;
#endif
        tile->h = 16;
        prim = (STile *)sp_NextPrim;
        *prim = *tile;
        prim->addr = ((STile *)(sp_CurFrameBuffer + 8))->addr;
        ((STile *)(sp_CurFrameBuffer + 8))->addr = (u32)prim;
        sp_NextPrim += sizeof(*prim);
        win->unk10 = -1;
        win->x = 160;
        win->y = 120 - dspsub_eventSubRowCount * 8;
#ifdef VERSION_EU
        win->w = 152;
#elif defined(VERSION_JP)
        win->w = 120;
#else
        win->w = 136;
#endif
        win->h = dspsub_eventSubRowCount * 16 + 12;
        Gfx_DrawWindow(win, 0, 20);
    }
}

typedef struct { s16 x, y, w, h; } DRect;
extern u8 dspsub_menuFontTex[];
extern u8 dspsub_subMenuHandler0[];
extern u8 dspsub_subMenuHandler1[];
#ifdef VERSION_JP
extern void *dspsub_jpMenuTableA[];
extern void *dspsub_jpHandlerList3[];
extern void *dspsub_jpHandlerList4[];
#endif
extern void *dspsub_handlerTableView[];
extern void *dspsub_menuHandlers0[];
extern void *dspsub_menuHandlers2[];
extern void *dspsub_menuHandlers1[];
extern u8 dspsub_menuHandlers5[];
extern u8 dspsub_menuHandlers6[];
extern u8 dspsub_menuHandlers7[];
extern void *sp_SubMenuCallback1;

void dspsub_MenuInit(D3Ctx *ctx) {
    {
        DRect r;

        r.x = 0x120;
        r.y = 0x1E0;
        r.w = 48;
        r.h = 31;
        LoadImage(&r, dspsub_menuFontTex);
        sp_SubMenuCallback0 = dspsub_subMenuHandler0;
        sp_SubMenuCallback1 = dspsub_subMenuHandler1;
#ifdef VERSION_JP
        *(void **)((u8 *)ctx + 0x20) = dspsub_jpMenuTableA;
        ctx->handlers[0] = dspsub_menuHandlers0;
        ctx->handlers[1] = dspsub_menuHandlers1;
        ctx->handlers[2] = dspsub_menuHandlers2;
        ctx->handlers[3] = dspsub_jpHandlerList3;
        ctx->handlers[4] = dspsub_jpHandlerList4;
#else
        ctx->handlers[0] = dspsub_menuHandlers0;
        ctx->handlers[1] = dspsub_menuHandlers1;
        ctx->handlers[2] = dspsub_menuHandlers2;
        /* These views of the contiguous pointer tables repeat dspsub_menuHandlers2 and
           dspsub_menuHandlers1 without GCC reusing their earlier address loads. */
        ctx->handlers[3] = &dspsub_textFrameViews[2];
        ctx->handlers[4] = &dspsub_handlerTableView[18];
#endif
        ctx->handlers[5] = dspsub_menuHandlers5;
        ctx->handlers[6] = dspsub_menuHandlers6;
        ctx->handlers[7] = dspsub_menuHandlers7;
        ctx->page = 1;
        ctx->selectedIndex = -1;
    }
}

/* Move the cursor to the opposite row for the current column. */
s32 dspsub_CursorSwapRow(D3Ctx *ctx) {
    if (ctx->cursorRow < 4) {
        switch ((s32)ctx->cursorCol) {
        case 0:
            ctx->cursorRow += 4;
            return 1;
        case 1:
            if (ctx->cursorRow >= 3) {
                ctx->cursorRow = 2;
                return 1;
            }
            break;
        /* Keep these cases separate so GCC emits the same switch in each caller. */
        case 2:
            if (ctx->cursorRow > 0) {
                ctx->cursorRow = 0;
                return 1;
            }
            break;
        case 3:
            if (ctx->cursorRow > 0) {
                ctx->cursorRow = 0;
                return 1;
            }
            break;
        }
    }
    return 0;
}

/* Move between the menu rows and columns, optionally sounding a cursor tone. */
s32 dspsub_CursorMove(D3Ctx *ctx, s32 mode) {
#ifdef VERSION_JP
    /* Preserve the 0x30 stack frame of the JP version. */
    u8 pad[1];
    u16 buttons = sp_PadPressed;

    if (buttons & 0x8000) {
        s32 limit = (ctx->cursorCol == 0) ? 7 : 3;
        if (ctx->cursorRow > limit) {
            ctx->cursorRow -= 4;
            if (ctx->cursorRow < 4) {
                switch ((s32)ctx->cursorCol) {
                case 0:
                    ctx->cursorRow += 4;
                    break;
                case 1:
                    if (ctx->cursorRow >= 3) {
                        ctx->cursorRow = 2;
                    }
                    break;
                case 2:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                    }
                    break;
                case 3:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                    }
                    break;
                }
            }
            if (mode) {
                Sound_PlayGetChannel(8);
            }
        }
        return 1;
    } else if (buttons & 0x2000) {
        if (ctx->cursorRow < 8) {
            ctx->cursorRow += 4;
            if (ctx->cursorRow >= 8) {
                ctx->cursorRow = 11;
            }
            if (ctx->cursorRow < 4) {
                switch ((s32)ctx->cursorCol) {
                case 0:
                    ctx->cursorRow += 4;
                    break;
                case 1:
                    if (ctx->cursorRow >= 3) {
                        ctx->cursorRow = 2;
                    }
                    break;
                case 2:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                    }
                    break;
                case 3:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                    }
                    break;
                }
            }
            if (mode) {
                Sound_PlayGetChannel(8);
            }
        }
        return 1;
    } else if (buttons & 0x1000) {
        if ((u16)(ctx->cursorRow - 1) < 3 || (u16)(ctx->cursorRow - 5) < 3) {
            s32 adjusted;
            ctx->cursorRow--;
            if (ctx->cursorRow < 4) {
                switch ((s32)ctx->cursorCol) {
                case 0:
                    ctx->cursorRow += 4;
                    adjusted = 1;
                    goto rowAdjusted1;
                case 1:
                    if (ctx->cursorRow >= 3) {
                        ctx->cursorRow = 2;
                        adjusted = 1;
                        goto rowAdjusted1;
                    }
                    break;
                case 2:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                        adjusted = 1;
                        goto rowAdjusted1;
                    }
                    break;
                case 3:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                        adjusted = 1;
                        goto rowAdjusted1;
                    }
                    break;
                }
            }
            adjusted = 0;
        rowAdjusted1:
            if (!adjusted && mode) {
                Sound_PlayGetChannel(8);
            }
        }
        return 1;
    } else if (buttons & 0x4000) {
        if ((u16)ctx->cursorRow < 3 || (u16)(ctx->cursorRow - 4) < 3) {
            s32 adjusted;
            ctx->cursorRow++;
            if (ctx->cursorRow < 4) {
                switch ((s32)ctx->cursorCol) {
                case 0:
                    ctx->cursorRow += 4;
                    adjusted = 1;
                    goto rowAdjusted2;
                case 1:
                    if (ctx->cursorRow >= 3) {
                        ctx->cursorRow = 2;
                        adjusted = 1;
                        goto rowAdjusted2;
                    }
                    break;
                case 2:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                        adjusted = 1;
                        goto rowAdjusted2;
                    }
                    break;
                case 3:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                        adjusted = 1;
                        goto rowAdjusted2;
                    }
                    break;
                }
            }
            adjusted = 0;
        rowAdjusted2:
            if (!adjusted && mode) {
                Sound_PlayGetChannel(8);
            }
        }
        return 1;
    }
    return 0;
#else
    if (ctx->cursorRow < 4) {
        if (sp_PadPressed & 0x10) {
            if (mode) {
                Sound_PlayGetChannel(8);
            }
            ctx->cursorRow--;
            if (ctx->cursorRow < 0) {
                switch (ctx->cursorCol) {
                case 0: ctx->cursorRow = 6; break;
                case 1: ctx->cursorRow = 4; break;
                case 2: ctx->cursorRow = 5; break;
                case 3: ctx->cursorRow = 7; break;
                }
            } else {
                if (ctx->cursorRow < 4) {
                    switch ((s32)ctx->cursorCol) {
                    case 0:
                        ctx->cursorRow += 4;
                        break;
                    case 1:
                        if (ctx->cursorRow >= 3) {
                            ctx->cursorRow = 2;
                        }
                        break;
                    /* Keep these cases separate so GCC emits the same switch in each caller. */
                    case 2:
                        if (ctx->cursorRow > 0) {
                            ctx->cursorRow = 0;
                        }
                        break;
                    case 3:
                        if (ctx->cursorRow > 0) {
                            ctx->cursorRow = 0;
                        }
                        break;
                    }
                }
            }
            return 1;
        }
        if (sp_PadPressed & 0x40) {
            if ((u32)ctx->cursorRow < 3 || (u16)(ctx->cursorRow - 4) < 3) {
                s32 changed;
                ctx->cursorRow++;
                if (ctx->cursorRow < 4) {
                    switch ((s32)ctx->cursorCol) {
                    case 0:
                        ctx->cursorRow += 4;
                        changed = 1;
                        goto rowAdjusted;
                    case 1:
                        if (ctx->cursorRow >= 3) {
                            ctx->cursorRow = 2;
                            changed = 1;
                            goto rowAdjusted;
                        }
                        break;
                    /* Keep these cases separate so GCC emits the same switch in each caller. */
                    case 2:
                        if (ctx->cursorRow > 0) {
                            ctx->cursorRow = 0;
                            changed = 1;
                            goto rowAdjusted;
                        }
                        break;
                    case 3:
                        if (ctx->cursorRow > 0) {
                            ctx->cursorRow = 0;
                            changed = 1;
                            goto rowAdjusted;
                        }
                        break;
                    }
                }
                changed = 0;
            rowAdjusted:
                if (!changed && mode) {
                    Sound_PlayGetChannel(8);
                }
            }
            return 1;
        }
        if (sp_PadPressed & 0x80) {
            switch (ctx->cursorCol) {
            case 0: ctx->cursorRow = 5; break;
            case 1: break;
            case 2: ctx->cursorRow = 4; break;
            case 3: ctx->cursorRow = 6; break;
            }
            if (ctx->cursorRow < 4) {
                switch ((s32)ctx->cursorCol) {
                case 0:
                    ctx->cursorRow += 4;
                    break;
                case 1:
                    if (ctx->cursorRow >= 3) {
                        ctx->cursorRow = 2;
                    }
                    break;
                /* Keep these cases separate so GCC emits the same switch in each caller. */
                case 2:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                    }
                    break;
                case 3:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                    }
                    break;
                }
            }
            if (ctx->cursorCol == 1) {
                return 0;
            }
            Sound_PlayGetChannel(8);
            return 1;
        }
        if (sp_PadPressed & 0x20) {
            switch (ctx->cursorCol) {
            case 0: ctx->cursorRow = 7; break;
            case 1: ctx->cursorRow = 5; break;
            case 2: ctx->cursorRow = 6; break;
            }
            if (ctx->cursorRow < 4) {
                switch ((s32)ctx->cursorCol) {
                case 0:
                    ctx->cursorRow += 4;
                    break;
                case 1:
                    if (ctx->cursorRow >= 3) {
                        ctx->cursorRow = 2;
                    }
                    break;
                /* Keep these cases separate so GCC emits the same switch in each caller. */
                case 2:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                    }
                    break;
                case 3:
                    if (ctx->cursorRow > 0) {
                        ctx->cursorRow = 0;
                    }
                    break;
                }
            }
            if (ctx->cursorCol == 3) {
                return 0;
            }
            Sound_PlayGetChannel(8);
            return 1;
        }
    } else if (ctx->cursorRow < 8) {
        if (sp_PadPressed & 0x80) {
            if ((u16)(ctx->cursorRow - 5) < 3) {
                ctx->cursorRow--;
                if (mode) {
                    Sound_PlayGetChannel(8);
                }
            }
            return 1;
        }
        if (sp_PadPressed & 0x20) {
            if ((u16)(ctx->cursorRow - 4) < 3) {
                ctx->cursorRow++;
                if (mode) {
                    Sound_PlayGetChannel(8);
                }
            }
            return 1;
        }
        if (sp_PadPressed & 0x10) {
            ctx->cursorRow = 8;
            if (mode) {
                Sound_PlayGetChannel(8);
            }
            return 1;
        }
        if (sp_PadPressed & 0x40) {
            if (ctx->cursorCol == 1 || ctx->cursorCol == 2) {
                ctx->cursorRow = 0;
                if (mode) {
                    Sound_PlayGetChannel(8);
                }
                return 1;
            }
        }
    } else if (sp_PadPressed & 0x40) {
        switch (ctx->cursorCol) {
        case 0: ctx->cursorRow = 6; break;
        case 1: ctx->cursorRow = 4; break;
        case 2: ctx->cursorRow = 5; break;
        case 3: ctx->cursorRow = 7; break;
        }
        Sound_PlayGetChannel(8);
        return 1;
    }
    return 0;
#endif
}

/* Navigate the list whose length is stored in g_InventoryTotal. */
s32 dspsub_ListNavigate(D3Ctx *c) {
#ifdef VERSION_EU
    u16 buttons = sp_PadPressed;

    if (buttons & 0x10) {
        if ((s16)(c->selectedIndex % 10) > 0) {
            c->selectedIndex--;
            Sound_PlayGetChannel(8);
        }
        return 1;
    } else if (buttons & 0x40) {
        if ((s16)(c->selectedIndex % 10) < 9 && c->selectedIndex < g_InventoryTotal - 1) {
            c->selectedIndex++;
            Sound_PlayGetChannel(8);
        }
        return 1;
    } else if (buttons & 0x80) {
        if (c->selectedIndex >= 10) {
            Sound_PlayGetChannel(8);
            c->selectedIndex -= 10;
        }
        if ((s16)(c->selectedIndex / 10) != c->pad14) {
            c->pad14 = c->selectedIndex / 10;
        }
        return 1;
    } else if (buttons & 0x20) {
        /* The scalar store keeps the global count load after the update. */
        *(s16 *)((u8 *)c + 0x1E) += 10;
        if (c->selectedIndex >= g_InventoryTotal) {
            c->selectedIndex -= 10;
        } else {
            Sound_PlayGetChannel(8);
        }
        if ((s16)(c->selectedIndex / 10) != c->pad14) {
            c->pad14 = c->selectedIndex / 10;
        }
        return 1;
    }
    return 0;
#else
    /* Keep the signed index and the rounded quotient in separate registers. */
    register s32 index __asm__("$3");
    u16 buttons = sp_PadPressed;
    register s32 page __asm__("$4");

#ifdef VERSION_JP
    if (buttons & 0x1000) {
#else
    if (buttons & 0x10) {
#endif
        if ((s16)(c->selectedIndex % 8) > 0) {
            c->selectedIndex--;
            Sound_PlayGetChannel(8);
        }
#ifdef VERSION_JP
    } else if (buttons & 0x4000) {
#else
    } else if (buttons & 0x40) {
#endif
        if ((s16)(c->selectedIndex % 8) < 7 && c->selectedIndex < g_InventoryTotal - 1) {
            c->selectedIndex++;
            Sound_PlayGetChannel(8);
        }
    } else {
#ifdef VERSION_JP
        if (buttons & 0x8000) {
#else
        if (buttons & 0x80) {
#endif
            if (c->selectedIndex >= 8) {
                Sound_PlayGetChannel(8);
                c->selectedIndex -= 8;
            }
#ifdef VERSION_JP
        } else if (buttons & 0x2000) {
#else
        } else if (buttons & 0x20) {
#endif
            /* The scalar store keeps the global count load after the update. */
            *(s16 *)((u8 *)c + 0x1E) += 8;
            if (c->selectedIndex >= g_InventoryTotal) {
                c->selectedIndex -= 8;
            } else {
                Sound_PlayGetChannel(8);
            }
        } else {
            return 0;
        }
        index = c->selectedIndex;
        page = index;
#ifdef VERSION_JP
        if (index < 0) {
            page = index + 15;
        }
        page >>= 4;
#else
        if (index < 0) {
            page = index + 7;
        }
        page >>= 3;
#endif
        if (page != c->pad14) {
            c->pad14 = page;
        }
    }
    return 1;
#endif
}

/* Navigate a list of the supplied length. */
s32 dspsub_ListNavigateLen(D3Ctx *c, s32 count) {
#ifdef VERSION_EU
    u16 buttons = sp_PadPressed;

    if (buttons & 0x10) {
        if ((s16)(c->selectedIndex % 10) > 0) {
            c->selectedIndex--;
            Sound_PlayGetChannel(8);
        }
        return 1;
    } else if (buttons & 0x40) {
        if ((s16)(c->selectedIndex % 10) < 9 && c->selectedIndex < count - 1) {
            c->selectedIndex++;
            Sound_PlayGetChannel(8);
        }
        return 1;
    } else if (buttons & 0x80) {
        if (c->selectedIndex >= 10) {
            c->selectedIndex -= 10;
            Sound_PlayGetChannel(8);
        }
        if ((s16)(c->selectedIndex / 10) != c->pad14) {
            c->pad14 = c->selectedIndex / 10;
        }
        return 1;
    } else if (buttons & 0x20) {
        /* The scalar store keeps the global count load after the update. */
        *(s16 *)((u8 *)c + 0x1E) += 10;
        if (c->selectedIndex >= count) {
            c->selectedIndex -= 10;
        } else {
            Sound_PlayGetChannel(8);
        }
        if ((s16)(c->selectedIndex / 10) != c->pad14) {
            c->pad14 = c->selectedIndex / 10;
        }
        return 1;
    }
    return 0;
#else
    /* Keep the signed index and the rounded quotient in separate registers. */
    register s32 index __asm__("$3");
    u16 buttons = sp_PadPressed;
    register s32 page __asm__("$4");

#ifdef VERSION_JP
    if (buttons & 0x1000) {
#else
    if (buttons & 0x10) {
#endif
        if ((s16)(c->selectedIndex % 8) > 0) {
            c->selectedIndex--;
            Sound_PlayGetChannel(8);
        }
#ifdef VERSION_JP
    } else if (buttons & 0x4000) {
#else
    } else if (buttons & 0x40) {
#endif
        if ((s16)(c->selectedIndex % 8) < 7 && c->selectedIndex < count - 1) {
            c->selectedIndex++;
            Sound_PlayGetChannel(8);
        }
    } else {
#ifdef VERSION_JP
        if (buttons & 0x8000) {
#else
        if (buttons & 0x80) {
#endif
            if (c->selectedIndex >= 8) {
                c->selectedIndex -= 8;
                Sound_PlayGetChannel(8);
            }
#ifdef VERSION_JP
        } else if (buttons & 0x2000) {
#else
        } else if (buttons & 0x20) {
#endif
            /* The scalar store keeps the global count load after the update. */
            *(s16 *)((u8 *)c + 0x1E) += 8;
            if (c->selectedIndex >= count) {
                c->selectedIndex -= 8;
            } else {
                Sound_PlayGetChannel(8);
            }
        } else {
            return 0;
        }
        index = c->selectedIndex;
        page = index;
#ifdef VERSION_JP
        if (index < 0) {
            page = index + 15;
        }
        page >>= 4;
#else
        if (index < 0) {
            page = index + 7;
        }
        page >>= 3;
#endif
        if (page != c->pad14) {
            c->pad14 = page;
        }
    }
    return 1;
#endif
}

s32 dspsub_CountUnlockedMapNodes(void);

/* Navigate the progress list, including unused slots on the last page. */
s32 dspsub_ProgressListNavigate(D3Ctx *c) {
#ifdef VERSION_EU
    s32 count = (dspsub_CountUnlockedMapNodes() + 9) / 10 * 10;
    u16 buttons = sp_PadPressed;

    if (buttons & 0x10) {
        if ((s16)(c->selectedIndex % 10) > 0) {
            c->selectedIndex--;
            Sound_PlayGetChannel(8);
        }
        return 1;
    } else if (buttons & 0x40) {
        if ((s16)(c->selectedIndex % 10) < 9 && c->selectedIndex < count - 1) {
            c->selectedIndex++;
            Sound_PlayGetChannel(8);
        }
        return 1;
    } else if (buttons & 0x80) {
        if (c->selectedIndex >= 10) {
            c->selectedIndex -= 10;
            Sound_PlayGetChannel(8);
        }
        if ((s16)(c->selectedIndex / 10) != c->pad14) {
            c->pad14 = c->selectedIndex / 10;
        }
        return 1;
    } else if (buttons & 0x20) {
        /* The scalar store keeps the global count load after the update. */
        *(s16 *)((u8 *)c + 0x1E) += 10;
        if (c->selectedIndex >= count) {
            c->selectedIndex -= 10;
        } else {
            Sound_PlayGetChannel(8);
        }
        if ((s16)(c->selectedIndex / 10) != c->pad14) {
            c->pad14 = c->selectedIndex / 10;
        }
        return 1;
    }
    return 0;
#else
#ifdef VERSION_JP
    s32 count = (dspsub_CountUnlockedMapNodes() + 15) / 16 * 16;
#else
    s32 count = (dspsub_CountUnlockedMapNodes() + 7) / 8 * 8;
#endif
    /* Keep the signed index and the rounded quotient in separate registers. */
    register s32 index __asm__("$3");
    u16 buttons = sp_PadPressed;
    register s32 page __asm__("$4");

#ifdef VERSION_JP
    if (buttons & 0x1000) {
#else
    if (buttons & 0x10) {
#endif
        if ((s16)(c->selectedIndex % 8) > 0) {
            c->selectedIndex--;
            Sound_PlayGetChannel(8);
        }
#ifdef VERSION_JP
    } else if (buttons & 0x4000) {
#else
    } else if (buttons & 0x40) {
#endif
        if ((s16)(c->selectedIndex % 8) < 7 && c->selectedIndex < count - 1) {
            c->selectedIndex++;
            Sound_PlayGetChannel(8);
        }
    } else {
#ifdef VERSION_JP
        if (buttons & 0x8000) {
#else
        if (buttons & 0x80) {
#endif
            if (c->selectedIndex >= 8) {
                c->selectedIndex -= 8;
                Sound_PlayGetChannel(8);
            }
#ifdef VERSION_JP
        } else if (buttons & 0x2000) {
#else
        } else if (buttons & 0x20) {
#endif
            /* The scalar store keeps the global count load after the update. */
            *(s16 *)((u8 *)c + 0x1E) += 8;
            if (c->selectedIndex >= count) {
                c->selectedIndex -= 8;
            } else {
                Sound_PlayGetChannel(8);
            }
        } else {
            return 0;
        }
        index = c->selectedIndex;
        page = index;
#ifdef VERSION_JP
        if (index < 0) {
            page = index + 15;
        }
        page >>= 4;
#else
        if (index < 0) {
            page = index + 7;
        }
        page >>= 3;
#endif
        if (page != c->pad14) {
            c->pad14 = page;
        }
    }
    return 1;
#endif
}

/* Navigate from row six and dispatch the selected submenu or exit. */
s32 dspsub_SubmenuUpdate(D3Ctx *ctx) {
    switch (ctx->pad0[1]) {
    case 0:
        ctx->cursorRow = 6;
        ctx->pad0[1]++;
        /* fall through */
    case 1:
        if (dspsub_CursorMove(ctx, 1)) {
            return 0;
        }
#ifdef VERSION_JP
        if (sp_PadPressed & 0x40) {
#else
        if (sp_PadPressed & 0x2000) {
#endif
            Sound_Play(27, 28);
            return 1;
        }
#ifdef VERSION_JP
        if (sp_PadPressed & 0x820) {
#else
        if (sp_PadPressed & 0x4008) {
#endif
            switch (ctx->cursorRow) {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            case 4:
                ctx->cursorCol = 1;
                ctx->cursorRow = 0;
                ctx->selectedIndex = -1;
                ctx->pad0[1] = 0;
                break;
            case 5:
                ctx->cursorCol = 2;
                ctx->cursorRow = 0;
                ctx->selectedIndex = -1;
                ctx->pad0[1] = 0;
                break;
            case 6:
                ctx->cursorCol = 0;
                ctx->pad0[1] = 0;
                break;
            case 7:
                ctx->cursorCol = 3;
                ctx->pad0[1] = 0;
#ifndef VERSION_JP
                Sound_KeyOnNote(10, 10);
#endif
                return 2;
            case 8:
            case 9:
            case 10:
            case 11:
                Sound_Play(10, 10);
                return 1;
            }
            Sound_KeyOnNote(10, 10);
        }
        break;
    }
    return 0;
}

typedef union {
    Obj obj;
    struct {
        u8 pad[0x94];
        s16 *commands;
        u8 pad98[0xB4 - 0x98];
        u16 delay, unkB6, unkB8;
        s16 dx, dy;
        u16 x, y, width, height, unkC6, color, list, unkCC, cursorX, cursorY;
    } text;
} DMenuText;

extern u8 dspsub_mapViewState; /* obj.unk4 */
void dspsub_TextUpdate(DMenuText *o, s32 bank);

/* Separate symbols preserve independent stores into the menu text object. */
extern u8 dspsub_menuObj; /* obj.unk0 */
extern u8 (*dspsub_warpTablePairs[])[2];
extern s16 dspsub_warpGroupListA[], dspsub_warpGroupListB[], dspsub_warpGroupListC[];
extern s32 dspsub_selectedItemId;
#ifdef VERSION_JP
extern s32 dspsub_warpDestStage, dspsub_warpDestArea;
#else
extern u8 dspsub_warpDestStage, dspsub_warpDestArea;
#endif
void *dspsub_ReserveMenuTextList(s32 group, s32 message, s32 bank);

/* Navigate the item menu, use an item or display its description. */
s32 dspsub_InventoryUpdate(D3Ctx *ctx) {
    s32 pages, i, count, active, message;
    s32 pageCount;
    s16 selection;
    u16 *length;
    DItemTest *start, *test;
    u16 mask;
    s16 *list;
    u8 *destination;
    Obj *obj;

    switch (ctx->pad0[1]) {
    case 0:
        ctx->cursorRow = 0;
        ctx->pad14 = 0;
        {
            s32 i;
            u16 *count = &g_InventoryTotal;
            for (i = 0; i < *count; i++) {
                dspsub_menuItemList[i] = g_MenuItemList[i];
            }
        }
        ctx->pad0[1]++;
        /* fall through */
    case 1:
        if (dspsub_CursorMove(ctx, 1)) {
            return 0;
        }
#ifdef VERSION_EU
        pages = (g_GameState.inventoryTotal + 9) / 10;
#elif defined(VERSION_JP)
        pages = (g_GameState.inventoryTotal + 15) / 16;
#else
        pages = (g_GameState.inventoryTotal + 7) / 8;
#endif
#ifdef VERSION_JP
        if (sp_PadPressed & 0x4) {
#else
        if (sp_PadPressed & 0x400) {
#endif
            if (ctx->pad14 > 0) {
                Sound_PlayGetChannel(8);
                ctx->pad14--;
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x8) {
#else
        } else if (sp_PadPressed & 0x800) {
#endif
            if (ctx->pad14 < pages - 1) {
                Sound_PlayGetChannel(8);
                ctx->pad14++;
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x40) {
#else
        } else if (sp_PadPressed & 0x2000) {
#endif
            Sound_Play(27, 28);
            return 1;
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x820) {
#else
        } else if (sp_PadPressed & 0x4008) {
#endif
            switch (ctx->cursorRow) {
            case 0:
                if (g_InventoryTotal) {
#ifdef VERSION_EU
                    ctx->selectedIndex = ctx->pad14 * 10;
#elif defined(VERSION_JP)
                    ctx->selectedIndex = ctx->pad14 * 16;
#else
                    ctx->selectedIndex = ctx->pad14 * 8;
#endif
                    ctx->pad0[1]++;
                }
                break;
            case 1:
                if (g_InventoryTotal) {
#ifdef VERSION_EU
                    ctx->selectedIndex = ctx->pad14 * 10;
#elif defined(VERSION_JP)
                    ctx->selectedIndex = ctx->pad14 * 16;
#else
                    ctx->selectedIndex = ctx->pad14 * 8;
#endif
                    ctx->pad0[1] = 4;
                }
                break;
            case 2:
#include "dspsub_menu.h"
#undef MENU_SORT_ORDER
#undef MENU_CATEGORIES
#undef MENU_ITEM_IDS
#undef MENU_LIST
                break;
            case 3:
                break;
            case 4:
                ctx->cursorCol = 1;
                ctx->cursorRow = 0;
                ctx->selectedIndex = -1;
                ctx->pad0[1] = 0;
                break;
            case 5:
                ctx->cursorCol = 2;
                ctx->cursorRow = 0;
                ctx->selectedIndex = -1;
                ctx->pad0[1] = 0;
                break;
            case 6:
                ctx->cursorCol = 0;
                ctx->pad0[1] = 0;
                break;
            case 7:
                ctx->cursorCol = 3;
                ctx->pad0[1] = 0;
#ifndef VERSION_JP
                Sound_KeyOnNote(10, 10);
#endif
                return 2;
            case 8:
            case 9:
            case 10:
            case 11:
                Sound_Play(10, 10);
                return 1;
            }
            Sound_KeyOnNote(10, 10);
        }
        break;
    case 2: {
        if (dspsub_ListNavigate(ctx)) {
            return 0;
        }
#ifdef VERSION_EU
        pages = (g_GameState.inventoryTotal + 9) / 10;
#elif defined(VERSION_JP)
        pages = (g_GameState.inventoryTotal + 15) / 16;
#else
        pages = (g_GameState.inventoryTotal + 7) / 8;
#endif
#ifdef VERSION_JP
        if (sp_PadPressed & 0x4) {
#else
        if (sp_PadPressed & 0x400) {
#endif
            if (ctx->pad14 > 0) {
                ctx->pad14--;
#ifdef VERSION_EU
                ctx->selectedIndex -= 10;
#elif defined(VERSION_JP)
                ctx->selectedIndex -= 16;
#else
                ctx->selectedIndex -= 8;
#endif
                Sound_PlayGetChannel(8);
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x8) {
#else
        } else if (sp_PadPressed & 0x800) {
#endif
            if (ctx->pad14 < pages - 1) {
                ctx->pad14++;
#ifdef VERSION_EU
                selection = ctx->selectedIndex + 10;
#elif defined(VERSION_JP)
                selection = ctx->selectedIndex + 16;
#else
                selection = ctx->selectedIndex + 8;
#endif
                /* The scalar store keeps the count reload after the move. */
                *(s16 *)((u8 *)ctx + 0x1E) = selection;
                pageCount = g_GameState.inventoryTotal;
                if (selection >= pageCount) {
                    ctx->selectedIndex = pageCount - 1;
                }
                Sound_PlayGetChannel(8);
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x40) {
#else
        } else if (sp_PadPressed & 0x2000) {
#endif
            ctx->selectedIndex = -1;
            Sound_Play(27, 28);
            ctx->pad0[1] = 1;
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x820) {
#else
        } else if (sp_PadPressed & 0x4008) {
#endif
            if (ctx->cursorRow == 0) {
                dspsub_selectedItemId = dspsub_menuItemList[ctx->selectedIndex];
                test = start = dspsub_itemTestLists[dspsub_itemTestIndex[dspsub_selectedItemId]];
                for (;;) {
                    active = dspsub_itemTestFuncs[test->test](test->value, test->arg1, test->arg2);
                    if (test->next == -1) {
                        break;
                    }
                    if (active) {
                        test = start + test->next;
                    } else {
                        test++;
                    }
                }
                if (active) {
                    if (dspsub_selectedItemId == 7 || dspsub_selectedItemId == 14) {
                        dspsub_eventRowIdx = 0;
                        count = 0;
                        for (i = 0; i < 9; i++) {
                            if (g_VisitedAreaMasks[i]) {
                                dspsub_eventCategoryIds[count++] = i;
                            }
                        }
                        dspsub_eventRowCount = count;
                        dspsub_eventSubRowIdx = -1;
                        Sound_Play(10, 10);
                        ctx->pad0[2] = 0;
                        ctx->pad0[1]++;
                    } else {
                        switch (dspsub_ApplyItemEffect(dspsub_selectedItemId)) {
                        case 1:
#ifdef VERSION_EU
                            if (dspsub_selectedItemId == 20 || dspsub_selectedItemId == 21 ||
                                dspsub_selectedItemId == 22 || dspsub_selectedItemId == 23 ||
                                dspsub_selectedItemId == 27 || dspsub_selectedItemId == 33 ||
                                dspsub_selectedItemId == 34 || dspsub_selectedItemId == 32 ||
                                dspsub_selectedItemId == 28 || dspsub_selectedItemId == 29 ||
                                dspsub_selectedItemId == 24) {
                                Text_AllocObject(dspsub_selectedItemId, 4);
                            } else {
                                Text_AllocObject(dspsub_selectedItemId, 1);
                            }
#else
                            Text_AllocObject(dspsub_selectedItemId, 1);
#endif
                            return 1;
                        case 3:
                            Text_AllocObject(30, 2);
                            return 1;
                        case 4:
                            Text_AllocObject(31, 2);
                            return 1;
                        case 5:
                            Text_AllocObject(32, 2);
                            return 1;
                        case 2:
                            return 1;
                        }
                    }
                } else {
                    s32 item = dspsub_selectedItemId;
                    for (list = dspsub_warpGroupListA; *list != -1; list++) {
                        if (item == *list) {
                            message = 0;
                            goto showMessage;
                        }
                    }
                    for (list = dspsub_warpGroupListB; *list != -1; list++) {
                        if (item == *list) {
                            message = 1;
                            goto showMessage;
                        }
                    }
                    for (list = dspsub_warpGroupListC; *list != -1; list++) {
                        if (item == *list) {
#ifdef VERSION_JP
                            message = 3;
#else
                            message = 2;
                            if (g_InvBunkFlower < 5) {
                                message = 3;
                            }
#endif
                            goto showMessage;
                        }
                    }
                    message = 2;
showMessage:
                    dspsub_ReserveMenuTextList(0, message, 2);
                    dspsub_mapViewState = 0;
                    Sound_Play(10, 10);
                    ctx->pad0[1] = 6;
                }
            }
        }
        break;
    }
    case 3:
        switch (ctx->pad0[2]) {
        case 0:
            dspsub_eventSubRowIdx = -1;
            ctx->pad0[2]++;
            /* fall through */
        case 1:
#ifdef VERSION_JP
            if (sp_PadPressed & 0x1000) {
#else
            if (sp_PadPressed & 0x10) {
#endif
                if (dspsub_eventRowIdx > 0) {
                    dspsub_eventRowIdx--;
                    Sound_PlayGetChannel(8);
                }
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x4000) {
#else
            } else if (sp_PadPressed & 0x40) {
#endif
                if (dspsub_eventRowIdx < dspsub_eventRowCount - 1) {
                    dspsub_eventRowIdx++;
                    Sound_PlayGetChannel(8);
                }
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x40) {
#else
            } else if (sp_PadPressed & 0x2000) {
#endif
                dspsub_eventRowIdx = -1;
                Sound_Play(27, 28);
                ctx->pad0[1]--;
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x820) {
#else
            } else if (sp_PadPressed & 0x4008) {
#endif
                count = 0;
                mask = g_VisitedAreaMasks[dspsub_eventCategoryIds[dspsub_eventRowIdx]];
                for (i = 0; i < 9; i++, mask >>= 1) {
                    if (mask & 1) {
                        dspsub_warpSubAreaIds[count++] = i;
                    }
                }
                dspsub_eventSubRowCount = count;
                dspsub_eventSubRowIdx = 0;
                Sound_Play(10, 10);
                ctx->pad0[2]++;
            }
            break;
        case 2:
#ifdef VERSION_JP
            if (sp_PadPressed & 0x1000) {
#else
            if (sp_PadPressed & 0x10) {
#endif
                if (dspsub_eventSubRowIdx > 0) {
                    dspsub_eventSubRowIdx--;
                    Sound_PlayGetChannel(8);
                }
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x4000) {
#else
            } else if (sp_PadPressed & 0x40) {
#endif
                if (dspsub_eventSubRowIdx < dspsub_eventSubRowCount - 1) {
                    dspsub_eventSubRowIdx++;
                    Sound_PlayGetChannel(8);
                }
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x40) {
#else
            } else if (sp_PadPressed & 0x2000) {
#endif
                dspsub_eventSubRowIdx = -1;
                Sound_Play(27, 28);
                ctx->pad0[2]--;
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x820) {
                dspsub_ResolveWarpDest(dspsub_eventCategoryIds[dspsub_eventRowIdx], dspsub_warpSubAreaIds[dspsub_eventSubRowIdx]);
                g_NextStage = dspsub_jpColState0;
                g_NextArea = dspsub_jpColState1;
                g_NextEntry = 0;
                g_PlayerState = 1;
                g_PlayerSubstate = 48;
                g_PlayerSubstate2 = 0;
                g_Player.active = 3;
                g_ItemUseActive = 1;
                g_ActiveItemId = dspsub_selectedItemId;
#else
            } else if (sp_PadPressed & 0x4008) {
                /* Preserve the column in a0 and the row in v0 during lookup. */
                register s32 column __asm__("$4") = dspsub_eventCategoryIds[dspsub_eventRowIdx];
                register s32 row __asm__("$2") = dspsub_warpSubAreaIds[dspsub_eventSubRowIdx];
                destination = dspsub_warpTablePairs[column][row];
                dspsub_warpDestStage = destination[0];
                dspsub_warpDestArea = destination[1];
                g_NextStage = dspsub_warpDestStage;
                g_NextArea = dspsub_warpDestArea;
                g_NextEntry = 0;
                g_PlayerControlMode = 3;
                g_PlayerState = 1;
                g_PlayerSubstate = 48;
                g_PlayerSubstate2 = 0;
                g_Player.active = 3;
                g_ItemUseActive = 1;
                g_ActiveItemId = dspsub_selectedItemId;
#endif
                if (dspsub_selectedItemId == 14) {
                    obj = Actor_AllocEnemy();
                    if (obj) {
                        obj->active = 1;
                        obj->type = OBJ_ENEMY_TRANSITION_ROUTER;
                        obj->subtype = 1;
                    }
                    Text_AllocObject(14, 1);
                } else {
                    Text_AllocObject(7, 1);
                }
                dspsub_eventRowIdx = -1;
                Sound_Play(10, 10);
                return 1;
            }
            break;
        }
        break;
    case 4:
        length = &g_GameState.inventoryTotal;
        if (dspsub_ListNavigateLen(ctx, *length)) {
            return 0;
        }
#ifdef VERSION_EU
        pages = (g_GameState.inventoryTotal + 9) / 10;
#elif defined(VERSION_JP)
        pages = (g_GameState.inventoryTotal + 15) / 16;
#else
        pages = (g_GameState.inventoryTotal + 7) / 8;
#endif
#ifdef VERSION_JP
        if (sp_PadPressed & 0x4) {
#else
        if (sp_PadPressed & 0x400) {
#endif
            if (ctx->pad14 > 0) {
                ctx->pad14--;
#ifdef VERSION_EU
                ctx->selectedIndex -= 10;
#elif defined(VERSION_JP)
                ctx->selectedIndex -= 16;
#else
                ctx->selectedIndex -= 8;
#endif
                Sound_PlayGetChannel(8);
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x8) {
#else
        } else if (sp_PadPressed & 0x800) {
#endif
            if (ctx->pad14 < pages - 1) {
                ctx->pad14++;
#ifdef VERSION_EU
                selection = ctx->selectedIndex + 10;
#elif defined(VERSION_JP)
                selection = ctx->selectedIndex + 16;
#else
                selection = ctx->selectedIndex + 8;
#endif
                /* The scalar store keeps the count reload after the move. */
                *(s16 *)((u8 *)ctx + 0x1E) = selection;
                pageCount = g_GameState.inventoryTotal;
                if (selection >= pageCount) {
                    ctx->selectedIndex = pageCount - 1;
                }
                Sound_PlayGetChannel(8);
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x40) {
#else
        } else if (sp_PadPressed & 0x2000) {
#endif
            ctx->selectedIndex = -1;
            Sound_Play(27, 28);
            ctx->pad0[1] = 1;
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x820) {
#else
        } else if (sp_PadPressed & 0x4008) {
#endif
            dspsub_ReserveMenuTextList(1, dspsub_menuItemList[ctx->selectedIndex], 2);
            dspsub_mapViewState = 0;
            Sound_Play(10, 10);
            ctx->pad0[1]++;
        }
        break;
    case 5:
        dspsub_TextUpdate((DMenuText *)&dspsub_menuObj, 2);
        if (dspsub_mapViewState == 2) {
            ctx->pad0[1] = 4;
        }
        break;
    case 6:
        dspsub_TextUpdate((DMenuText *)&dspsub_menuObj, 2);
        if (dspsub_mapViewState == 2) {
            ctx->pad0[1] = 2;
        }
        break;
    }
    return 0;
}

/* Separate symbols preserve independent stores into the menu text object. */
extern u8 dspsub_textObjType; /* obj.unk2 */
extern u8 dspsub_textObjDrawMode; /* obj.unkA */
extern u8 dspsub_textObjVariant; /* obj.unkC */
extern u8 dspsub_textObjDepth; /* obj.unkF */
extern s32 dspsub_textObjX; /* obj.x.w */
extern s32 dspsub_textObjY; /* obj.y.w */
extern s32 dspsub_textObjZ; /* obj.z.w */
extern u16 dspsub_textObjTpage; /* obj.unk1E */
extern u16 dspsub_textObjTimer; /* obj.unk20 */
extern u16 dspsub_textObjTimer2; /* obj.unk22 */
extern u16 dspsub_textObjAnimTimer; /* obj.unk2C */
extern u8 *dspsub_textCommands; /* text.commands */
extern u16 dspsub_textDelay; /* text.delay */
extern u16 dspsub_textPrevChar; /* text.unkB6 */
extern u16 dspsub_textCharCount; /* text.unkB8 */
extern s16 dspsub_textOffsetX; /* text.dx */
extern s16 dspsub_textOffsetY; /* text.dy */
extern u16 dspsub_textBoxX; /* text.x */
extern u16 dspsub_textBoxY; /* text.y */
extern u16 dspsub_textBoxW; /* text.width */
extern u16 dspsub_textBoxH; /* text.height */
extern u16 dspsub_textSelectedIdx; /* text.unkC6 */
extern u16 dspsub_textMsgIndex; /* text.index */
extern u16 dspsub_textListIdx; /* text.list */
extern u16 dspsub_textPageFlag; /* text.unkCC */
extern u16 dspsub_textCursorX; /* text.cursorX */
extern u16 dspsub_textCursorY; /* text.cursorY */
extern u16 dspsub_textLastIndex; /* text.unkD2 */

/* Reserve a menu text list and resolve the first command in the selected bank. */
void *dspsub_ReserveMenuTextList(s32 group, s32 message, s32 bank) {
    s32 i;
    u32 offset;
    u8 *base;
    u8 *object;
    s32 groupOffset;

    i = 0;
    object = &dspsub_menuObj;
    for (; i < 4; i++) {
        if (g_TextListHeaders[i].count == -1) {
            *object = 1;
            dspsub_textObjType = 0x1A;
            dspsub_textObjDrawMode = 10;
            dspsub_textObjVariant = group;
            dspsub_textObjTpage = 20;
            dspsub_textObjDepth = 50;
            dspsub_textObjAnimTimer = 0;
            dspsub_textObjX = 160 << 16;
            dspsub_textObjY = 120 << 16;
            dspsub_textObjZ = 0;
            dspsub_textDelay = 4;
            dspsub_textBoxW = 256;
            dspsub_textBoxH = 48;
            dspsub_textPrevChar = 0xFFFF;
            dspsub_textCharCount = 0;
            dspsub_textOffsetX = -128;
            dspsub_textOffsetY = -48;
            dspsub_textBoxX = 32;
            dspsub_textBoxY = 72;
            dspsub_textSelectedIdx = 0xFFFF;
            dspsub_textListIdx = i;
            dspsub_textPageFlag = 1;
            dspsub_textCursorX = 8;
#ifdef VERSION_JP
            dspsub_textCursorY = 8;
#else
            dspsub_textCursorY = 6;
#endif
            dspsub_textLastIndex = 0xFFFF;
            dspsub_textObjTimer = 1;
            dspsub_textObjTimer2 = 0;
            g_TextListHeaders[i].count = 0;
            /* The command lookup reloads the bank after writing the index. */
            base = (u8 *)*(volatile s32 *)&sp_TextResTable[bank];
            groupOffset = group * 2 + 16;
            dspsub_textMsgIndex = *(u16 *)(base + groupOffset) + message;
            offset = dspsub_textMsgIndex * 2;
            base = (u8 *)*(volatile s32 *)&sp_TextResTable[bank];
            base += *(u16 *)(base + 8);
            base += *(u16 *)(base + offset);
            dspsub_textCommands = base;
            return (void *)object;
        }
    }
    return NULL;
}

/* Navigate progress pages and open the selected entry's text. */
s32 dspsub_ProgressPageUpdate(D3Ctx *ctx) {
    s32 pages;
    s32 index;

    switch (ctx->pad0[1]) {
    case 0:
        ctx->cursorRow = 0;
        ctx->pad14 = 0;
        ctx->pad0[1]++;
        /* fall through */
    case 1:
        if (dspsub_CursorMove(ctx, 1)) {
            return 0;
        }
#ifdef VERSION_EU
        pages = (dspsub_CountUnlockedMapNodes() + 9) / 10;
#elif defined(VERSION_JP)
        pages = (dspsub_CountUnlockedMapNodes() + 15) / 16;
#else
        pages = (dspsub_CountUnlockedMapNodes() + 7) / 8;
#endif
#ifdef VERSION_JP
        if (sp_PadPressed & 0x4) {
#else
        if (sp_PadPressed & 0x400) {
#endif
            if (ctx->pad14 > 0) {
                Sound_PlayGetChannel(8);
                ctx->pad14--;
#ifdef VERSION_EU
                ctx->selectedIndex -= 10;
#elif defined(VERSION_JP)
                ctx->selectedIndex -= 16;
#else
                ctx->selectedIndex -= 8;
#endif
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x8) {
#else
        } else if (sp_PadPressed & 0x800) {
#endif
            if (ctx->pad14 < pages - 1) {
                Sound_PlayGetChannel(8);
                ctx->pad14++;
#ifdef VERSION_EU
                ctx->selectedIndex += 10;
                if (ctx->selectedIndex >= pages * 10) {
                    ctx->selectedIndex = pages * 10;
                }
#elif defined(VERSION_JP)
                ctx->selectedIndex += 16;
                if (ctx->selectedIndex >= pages * 16) {
                    ctx->selectedIndex = pages * 16;
                }
#else
                ctx->selectedIndex += 8;
                if (ctx->selectedIndex >= pages * 8) {
                    ctx->selectedIndex = pages * 8;
                }
#endif
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x40) {
#else
        } else if (sp_PadPressed & 0x2000) {
#endif
            Sound_Play(27, 28);
            return 1;
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x820) {
#else
        } else if (sp_PadPressed & 0x4008) {
#endif
            switch (ctx->cursorRow) {
            case 0:
#ifdef VERSION_EU
                ctx->selectedIndex = ctx->pad14 * 10;
#elif defined(VERSION_JP)
                ctx->selectedIndex = ctx->pad14 * 16;
#else
                ctx->selectedIndex = ctx->pad14 * 8;
#endif
                ctx->pad0[1]++;
                break;
            case 1:
            case 2:
            case 3:
                break;
            case 4:
                ctx->cursorCol = 1;
                ctx->cursorRow = 0;
                ctx->selectedIndex = -1;
                ctx->pad0[1] = 0;
                break;
            case 5:
                ctx->cursorCol = 2;
                ctx->cursorRow = 0;
                ctx->selectedIndex = -1;
                ctx->pad0[1] = 0;
                break;
            case 6:
                ctx->cursorCol = 0;
                ctx->pad0[1] = 0;
                break;
            case 7:
                ctx->cursorCol = 3;
                ctx->pad0[1] = 0;
#ifndef VERSION_JP
                Sound_KeyOnNote(10, 10);
#endif
                return 2;
            case 8:
            case 9:
            case 10:
            case 11:
                Sound_Play(10, 10);
                return 1;
            }
            Sound_KeyOnNote(10, 10);
        }
        break;
    case 2:
        if (dspsub_ProgressListNavigate(ctx)) {
            return 0;
        }
#ifdef VERSION_EU
        pages = (dspsub_CountUnlockedMapNodes() + 9) / 10;
#elif defined(VERSION_JP)
        pages = (dspsub_CountUnlockedMapNodes() + 15) / 16;
#else
        pages = (dspsub_CountUnlockedMapNodes() + 7) / 8;
#endif
#ifdef VERSION_JP
        if (sp_PadPressed & 0x4) {
#else
        if (sp_PadPressed & 0x400) {
#endif
            if (ctx->pad14 > 0) {
                Sound_PlayGetChannel(8);
                ctx->pad14--;
#ifdef VERSION_EU
                ctx->selectedIndex -= 10;
#elif defined(VERSION_JP)
                ctx->selectedIndex -= 16;
#else
                ctx->selectedIndex -= 8;
#endif
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x8) {
#else
        } else if (sp_PadPressed & 0x800) {
#endif
            if (ctx->pad14 < pages - 1) {
                Sound_PlayGetChannel(8);
                ctx->pad14++;
#ifdef VERSION_EU
                ctx->selectedIndex += 10;
                if (ctx->selectedIndex >= pages * 10) {
                    ctx->selectedIndex = pages * 10;
                }
#elif defined(VERSION_JP)
                ctx->selectedIndex += 16;
                if (ctx->selectedIndex >= pages * 16) {
                    ctx->selectedIndex = pages * 16;
                }
#else
                ctx->selectedIndex += 8;
                if (ctx->selectedIndex >= pages * 8) {
                    ctx->selectedIndex = pages * 8;
                }
#endif
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x40) {
#else
        } else if (sp_PadPressed & 0x2000) {
#endif
            ctx->selectedIndex = -1;
            Sound_Play(27, 28);
            ctx->pad0[1] = 1;
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x820) {
#else
        } else if (sp_PadPressed & 0x4008) {
#endif
            index = dspsub_itemGridSlots[ctx->selectedIndex];
            if (g_PauseMenuMode[index]) {
                dspsub_ReserveMenuTextList(0, index - 1, 3);
                dspsub_mapViewState = 0;
                Sound_Play(10, 10);
                ctx->pad0[1]++;
            }
        }
        break;
    case 3:
        dspsub_TextUpdate((DMenuText *)&dspsub_menuObj, 3);
        if (dspsub_mapViewState == 2) {
            ctx->pad0[1] = 2;
        }
        break;
    }
    return 0;
}

typedef struct { s32 x, y, z; } DspPosition;

typedef struct { s16 x, y, z, pad; } DspAreaPoint;
typedef struct { u8 from, to, unk2, unk3, dir, pad5; } DspAreaLink;
typedef struct { u16 x, y, pad4[4]; } DspAreaView;

extern SViewCam dspsub_savedViewCam;
extern Obj dspsub_mapMarkerObj, dspsub_mapCursorObj, dspsub_mapBgObj;
extern u8 dspsub_mapBorderObjs[][0xD4];
extern void *dspsub_mapBorderAnims[];
extern s16 dspsub_mapBorderCoords[][2];
extern DspAreaPoint *dspsub_areaPoints[];
extern DspAreaView dspsub_areaViews[];
extern DspAreaLink dspsub_areaLinks[];
extern DspAreaPoint dspsub_mapNodeCoords[];
extern u8 *dspsub_mapRoutes[];
extern s32 sp_MenuAnimData[];
extern s16 dspsub_mapViewAngle, dspsub_mapViewZoom, dspsub_mapViewTilt, dspsub_mapPanOffsetX, dspsub_mapPanOffsetY, dspsub_mapPanOffsetZ;
/* Text window state at 0x801102F4. */
typedef struct DText {
    s32 mode;   /* 0x801102F4 */
#ifdef VERSION_JP
    u8 pad4[0x20 - 4];
#else
    u8 pad4[0x18 - 4];
#endif
    s16 x, y;
    u16 unk4;
    s16 unk6;   /* colour? */
    u8 pad8[0x10 - 8];
    void *msg;  /* 0x10 */
    void *font; /* 0x14 */
} DText;
extern DText dspsub_textWindowState;
void dspsub_MapViewClamp(Obj *obj);

extern void *dspsub_mapNodeAnim;
extern s16 *dspsub_stageAreaLinkIdx[];

/* Center the marker between the two endpoints of the current area link. */
Obj *dspsub_MapMarkerInit(void) {
    s16 *index;
    DspAreaLink *link;
    s16 x1, y1, z1, x2, y2, z2;
    Obj *marker = &dspsub_mapMarkerObj;

    /* Keep the halfword flag in t1 across the position copy. Separate
     * bindings for the byte state, table inputs and indices preserve
     * the startup load order in the single-pass blocks below. */
    register s32 enabled __asm__("$9");
    register s32 state __asm__("$4");
    register void *anim __asm__("$5");
    register s32 model __asm__("$6");
    register s32 stage __asm__("$3");
    register s32 area __asm__("$2");

    do {
        enabled = 1;
    } while (0);
    do {
        anim = dspsub_mapNodeAnim;
        model = sp_UiSpriteModels[0];
        stage = g_Stage;
    } while (0);
    do {
        marker->clut = 0x78D2;
        marker->depth = -30;
        area = g_Area;
        state = 1;
        marker->tpage = enabled;
        marker->renderFlags = state;
        marker->drawMode = state;
    } while (0);
    marker->dirFlags = enabled;
    marker->anim = anim;
    marker->model = model;
    index = &dspsub_stageAreaLinkIdx[stage][area];
    link = &dspsub_areaLinks[*index];
#ifdef VERSION_JP
    x1 = dspsub_mapNodeCoords[link->from].x;
    y1 = dspsub_mapNodeCoords[link->from].y;
    z1 = dspsub_mapNodeCoords[link->from].z;
    x2 = dspsub_mapNodeCoords[link->to].x;
    y2 = dspsub_mapNodeCoords[link->to].y;
    z2 = dspsub_mapNodeCoords[link->to].z;
#else
    x1 = dspsub_mapNodeCoords[link->from].x + 8;
    y1 = dspsub_mapNodeCoords[link->from].y + 2;
    z1 = dspsub_mapNodeCoords[link->from].z;
    x2 = dspsub_mapNodeCoords[link->to].x + 8;
    y2 = dspsub_mapNodeCoords[link->to].y + 2;
    z2 = dspsub_mapNodeCoords[link->to].z;
#endif
    marker->x.w = ((x1 + x2) / 2) << 16;
    marker->y.w = ((y1 + y2) / 2) << 16;
    marker->z.w = ((z1 + z2) / 2) << 16;
    *(DspPosition *)&marker->originX = *(DspPosition *)&marker->x;
    dspsub_textWindowState.mode = *index;
    marker->animSelect = 0;
    marker->workA = link->unk2;
    /* Keep the link field store before the final flag update. */
    ((volatile Obj *)marker)->workB = link->unk3;
    ((volatile Obj *)marker)->workC = enabled;
    return marker;
}

typedef struct {
    s16 x, y, z, anim;
} DspPlacement;

extern DspPlacement *dspsub_mapPlacements[];
extern u8 dspsub_mapObjs[][0xD4];
extern void *dspsub_mapObjAnims[];

/* Populate menu objects from each enabled list of positions and animations. */
void dspsub_PopulateMapObjects(void) {
    s32 count = 0;
    s32 i;
    DspPlacement *entry;
    Obj *obj;

    for (i = 0; i < 8; i++) {
        if (g_VisitedAreaMasks[i] == 0) {
            entry = dspsub_mapPlacements[i];
            while (entry->anim != -1) {
                obj = (Obj *)dspsub_mapObjs[count];
                obj->tpage = 5;
                obj->renderFlags = 1;
                obj->dirFlags = 1;
                obj->clut = 0x7FC8;
                obj->anim = dspsub_mapObjAnims[entry->anim];
                obj->model = sp_UiSpriteModels[0];
                obj->depth = 0;
                obj->drawMode = 1;
                obj->x.w = entry->x << 16;
                obj->y.w = entry->y << 16;
                obj->z.w = entry->z << 16;
                *(DspPosition *)&obj->originX = *(DspPosition *)&obj->x;
                entry++;
                count++;
            }
        }
    }
}

extern s16 dspsub_mapCursorX, dspsub_mapCursorY;

/* Move the menu position with a modifier or return the pressed direction. */
s32 dspsub_MapMoveOrReadDir(void) {
#ifdef VERSION_JP
    volatile u16 *held = (volatile u16 *)g_RawPadBuf;

    if (*held & 0xC) {
        if (*held & 0x1000) {
            dspsub_mapCursorX += 2;
        } else if (*held & 0x4000) {
            dspsub_mapCursorX -= 2;
        } else if (*held & 0x8000) {
            dspsub_mapCursorY += 2;
        } else if (*held & 0x2000) {
            dspsub_mapCursorY -= 2;
        }
    } else {
        u16 pressed = sp_PadPressed;

        if (pressed & 0x8000) {
            return 4;
        }
        if (pressed & 0x2000) {
            return 0;
        }
        if (pressed & 0x1000) {
            return 2;
        }
        if (pressed & 0x4000) {
            return 6;
        }
    }
    return -1;
#else
    u16 held = ~g_RawPad1Buttons;

    if (held & 0xC00) {
        if (held & 0x10) {
            dspsub_mapCursorX += 2;
        } else if (held & 0x40) {
            dspsub_mapCursorX -= 2;
        } else if (held & 0x80) {
            dspsub_mapCursorY += 2;
        } else if (held & 0x20) {
            dspsub_mapCursorY -= 2;
        }
    } else {
        u16 pressed = sp_PadPressed;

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
#endif
}

typedef struct {
    s16 minC8;
    s16 maxC8;
    s16 minD0;
    s16 maxD0;
    s16 unk8;
    s16 unkA;
} DspViewBounds;
extern DspViewBounds dspsub_mapCursorBounds[];

/* Project the map marker with the GTE, scroll the view when near screen edges, and clamp view angles. */
void dspsub_MapViewClamp(Obj *obj) {
    GteSVec v;
    s32 sxy;
    s16 x, y;
    s16 i, last;

    v.x = obj->x.h.i;
    v.y = obj->y.h.i;
    v.z = obj->z.h.i;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&sxy);

    x = (s16)sxy;
    y = (s16)((u32)sxy >> 16);
    if (x < 0x30) {
        dspsub_mapCursorY += 2;
    } else if (x > 0x110) {
        dspsub_mapCursorY -= 2;
    }
#ifdef VERSION_JP
    if (y < 0x30) {
#else
    if (y < 0x50) {
#endif
        dspsub_mapCursorX += 2;
    } else if (y > 0xB0) {
        dspsub_mapCursorX -= 2;
    }

    last = 0;
    for (i = 0; i < 8; i++) {
        if (g_VisitedAreaMasks[i] != 0) {
            last = i;
        }
    }

    if (dspsub_mapCursorY > dspsub_mapCursorBounds[last].maxD0) {
        dspsub_mapCursorY = dspsub_mapCursorBounds[last].maxD0;
    }
    if (dspsub_mapCursorY < dspsub_mapCursorBounds[last].minD0) {
        dspsub_mapCursorY = dspsub_mapCursorBounds[last].minD0;
    }
    if (dspsub_mapCursorX > dspsub_mapCursorBounds[last].maxC8) {
        dspsub_mapCursorX = dspsub_mapCursorBounds[last].maxC8;
    }
    if (dspsub_mapCursorX < dspsub_mapCursorBounds[last].minC8) {
        dspsub_mapCursorX = dspsub_mapCursorBounds[last].minC8;
    }
}


/* Probably: the menu's map mode. State 0 saves the view and sets up the map objects;
   later states move the marker (dspsub_mapMarkerObj) between linked area points with the pad,
   four frames per step. Returns 1 or 2 when leaving the mode, else 0. */
s32 dspsub_MapMode(D3Ctx *ctx) {
    Obj *marker = &dspsub_mapMarkerObj;
    DspAreaLink *link;
    u8 *route;
    DspAreaPoint *point;
    Obj *obj;
    s32 depth;
    s32 j;
    s32 dir;
    s32 i;

    switch (ctx->pad0[1]) {
    case 0:
        dspsub_savedViewCam = sp_ViewCam;
        dspsub_mapBgObj.tpage = 1;
        dspsub_mapBgObj.renderFlags = 1;
        dspsub_mapBgObj.drawMode = 1;
        dspsub_mapBgObj.dirFlags = 1;
        dspsub_mapBgObj.clut = 0x7A52;
        dspsub_mapBgObj.anim = dspsub_mapObjAnims[0];
        dspsub_mapBgObj.model = sp_UiSpriteModels[0];
        dspsub_mapBgObj.depth = -10;
        point = &dspsub_areaPoints[g_Stage][g_Area];
        dspsub_mapBgObj.x.w = point->x << 16;
#ifdef VERSION_JP
        dspsub_mapBgObj.y.w = point->y << 16;
        dspsub_mapBgObj.z.w = point->z << 16;
#else
        dspsub_mapBgObj.y.w = (point->y - 20) << 16;
        dspsub_mapBgObj.z.w = (point->z - 20) << 16;
#endif
        *(DspPosition *)&dspsub_mapBgObj.originX = *(DspPosition *)&dspsub_mapBgObj.x;
        dspsub_MapMarkerInit();
        dspsub_mapCursorObj.clut = 0x7D16;
        dspsub_mapCursorObj.active = 1;
        dspsub_mapCursorObj.type = 1;
        dspsub_mapCursorObj.subtype = 0;
        dspsub_mapCursorObj.tpage = 0;
        dspsub_mapCursorObj.renderFlags = 1;
        dspsub_mapCursorObj.depth = 0;
        dspsub_mapCursorObj.dirFlags = 1;
        /* 0xA0: data pointer, the block at sp_MenuAnimData plus its own offset at +4. */
        *(s32 *)((u8 *)&dspsub_mapCursorObj + 0xA0) = sp_MenuAnimData[0] + ((s32 *)sp_MenuAnimData[0])[1];
        dspsub_mapCursorObj.interactFlag = 1;
        dspsub_mapCursorObj.x.w = 0;
        dspsub_mapCursorObj.y.w = 0;
        dspsub_mapCursorObj.z.w = 0;
        *(DspPosition *)&dspsub_mapCursorObj.originX = *(DspPosition *)&dspsub_mapCursorObj.x;
        dspsub_mapCursorObj.variant = 0;
        dspsub_mapCursorObj.animSelect = 0;
        dspsub_PopulateMapObjects();
        for (i = 0, j = 0; j < 2; i++, j++) {
            obj = (Obj *)dspsub_mapBorderObjs[i];
            obj->tpage = 1;
            obj->renderFlags = 1;
            obj->dirFlags = 1;
            obj->clut = 0x7A92;
            obj->anim = dspsub_mapBorderAnims[j];
            /* Set before the model pointer so that 10 is hoisted out of the loop
               but the pointer address is not. */
            depth = 10;
            obj->model = sp_UiSpriteModels[0];
            obj->depth = depth;
            obj->drawMode = 1;
            obj->x.w = dspsub_mapBorderCoords[i][0] << 16;
            obj->y.w = dspsub_mapBorderCoords[i][1] << 16;
            obj->z.w = 0;
            *(DspPosition *)&obj->originX = *(DspPosition *)&obj->x;
        }
#ifdef VERSION_JP
        dspsub_warpDestArea = 1000;
        dspsub_mapPanOffsetX = 0;
        dspsub_mapPanOffsetY = 0;
        dspsub_mapPanOffsetZ = 0;
        dspsub_mapViewAngle = 0;
        dspsub_warpDestStage = 0;
        dspsub_mapViewZoom = 0x30E;
        dspsub_mapViewTilt = 100;
        dspsub_mapCursorX = dspsub_areaViews[g_Stage].x;
        dspsub_mapCursorY = dspsub_areaViews[g_Stage].y;
        ctx->pad0[1]++;
        break;
    case 1:
        if (sp_PadPressed & 0x60) {
            sp_ViewCam = dspsub_savedViewCam;
            return 1;
        }
        ctx->cursorRow = 11;
        /* Read the stage through the struct so the load stays after the ctx store. */
        if (g_GameState.stage == 14) {
            break;
        }
        link = &dspsub_areaLinks[dspsub_textWindowState.mode];
        dir = dspsub_MapMoveOrReadDir();
        if (dir == link->dir) {
            marker->originX = ((dspsub_mapNodeCoords[link->from].x << 16) - marker->x.w) / 4;
            marker->originY = ((dspsub_mapNodeCoords[link->from].y << 16) - marker->y.w) / 4;
            marker->originZ = ((dspsub_mapNodeCoords[link->from].z << 16) - marker->z.w) / 4;
            marker->animSelect = link->from;
            marker->workC = 1;
            ((s16 *)ctx)[2] = 4;
            Sound_PlayGetChannel(8);
            ctx->pad0[1]++;
        } else if (dir == (link->dir + 4) % 8) {
            marker->originX = ((dspsub_mapNodeCoords[link->to].x << 16) - marker->x.w) / 4;
            marker->originY = ((dspsub_mapNodeCoords[link->to].y << 16) - marker->y.w) / 4;
            marker->originZ = ((dspsub_mapNodeCoords[link->to].z << 16) - marker->z.w) / 4;
            marker->animSelect = link->to;
            marker->workC = 1;
            ((s16 *)ctx)[2] = 4;
            Sound_PlayGetChannel(8);
            ctx->pad0[1]++;
        }
        break;
    case 2:
        marker->x.w += marker->originX;
        marker->y.w += marker->originY;
        marker->z.w += marker->originZ;
        if (--((s16 *)ctx)[2] == 0) {
            marker->workC = 0;
            ctx->pad0[1]++;
        }
        break;
    case 3:
        if (sp_PadPressed & 0x40) {
            sp_ViewCam = dspsub_savedViewCam;
            Sound_Play(27, 28);
            return 1;
        }
        if (g_Stage == 14) {
            break;
        }
        route = dspsub_mapRoutes[marker->animSelect];
        dir = dspsub_MapMoveOrReadDir();
        while (route[0] != 0xFF) {
            link = &dspsub_areaLinks[route[2]];
            dspsub_textWindowState.mode = route[2];
            if (route[0] == dir && g_VisitedAreaMasks[link->unk2] != 0) {
                marker->originX = ((((dspsub_mapNodeCoords[link->from].x + dspsub_mapNodeCoords[link->to].x) / 2) << 16) - marker->x.w) / 4;
                marker->originY = ((((dspsub_mapNodeCoords[link->from].y + dspsub_mapNodeCoords[link->to].y) / 2) << 16) - marker->y.w) / 4;
                marker->originZ = ((((dspsub_mapNodeCoords[link->from].z + dspsub_mapNodeCoords[link->to].z) / 2) << 16) - marker->z.w) / 4;
                marker->workA = link->unk2;
                marker->workB = link->unk3;
                marker->workC = 1;
                ((s16 *)ctx)[2] = 4;
                Sound_PlayGetChannel(8);
                ctx->pad0[1]++;
                break;
            }
            route += 4;
        }
        break;
    case 4:
        marker->x.w += marker->originX;
        marker->y.w += marker->originY;
        marker->z.w += marker->originZ;
        if (--((s16 *)ctx)[2] == 0) {
            ctx->pad0[1] = 1;
        }
        break;
#else
        ctx->cursorRow = 7;
        dspsub_mapPanOffsetX = 0;
        dspsub_mapPanOffsetY = 0;
        dspsub_mapPanOffsetZ = 0;
        dspsub_mapViewAngle = 0;
        dspsub_mapViewZoom = 0x30E;
        dspsub_mapViewTilt = 100;
        /* Read the stage through the struct so the load stays after the ctx store. */
        dspsub_mapCursorX = dspsub_areaViews[g_GameState.stage].x;
        dspsub_mapCursorY = dspsub_areaViews[g_GameState.stage].y;
        ctx->selectedIndex = 0;
        ctx->pad0[1]++;
        break;
    case 1:
        if (dspsub_CursorMove(ctx, 1)) {
            return 0;
        }
        if (sp_PadPressed & 0x2000) {
            sp_ViewCam = dspsub_savedViewCam;
            Sound_Play(27, 28);
            return 1;
        }
        if (sp_PadPressed & 0x4008) {
            switch (ctx->cursorRow) {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            case 4:
                ctx->cursorCol = 1;
                ctx->cursorRow = 0;
                ctx->selectedIndex = -1;
                ctx->pad0[1] = 0;
                sp_ViewCam = dspsub_savedViewCam;
                Sound_KeyOnNote(10, 10);
                return 2;
            case 5:
                ctx->cursorCol = 2;
                ctx->cursorRow = 0;
                ctx->selectedIndex = -1;
                ctx->pad0[1] = 0;
                sp_ViewCam = dspsub_savedViewCam;
                Sound_KeyOnNote(10, 10);
                return 2;
            case 6:
                ctx->cursorCol = 0;
                ctx->pad0[1] = 0;
                sp_ViewCam = dspsub_savedViewCam;
                Sound_KeyOnNote(10, 10);
                return 2;
            case 7:
                ctx->cursorCol = 3;
                ctx->cursorRow = 0;
                if (ctx->selectedIndex == 0) {
                    marker->workC = 1;
                    ctx->pad0[1] = 2;
                } else {
                    marker->workC = 0;
                    ctx->pad0[1] = 4;
                }
                break;
            case 8:
            case 9:
            case 10:
            case 11:
                sp_ViewCam = dspsub_savedViewCam;
                Sound_Play(10, 10);
                return 1;
            }
            Sound_KeyOnNote(10, 10);
        }
        break;
    case 2:
        ctx->selectedIndex = 0;
        if (sp_PadPressed & 0x2000) {
            goto cancel;
        }
        if (g_Stage == 14) {
            break;
        }
        link = &dspsub_areaLinks[dspsub_textWindowState.mode];
        dir = dspsub_MapMoveOrReadDir();
        if (dir == link->dir) {
            marker->originX = (((dspsub_mapNodeCoords[link->from].x + 8) << 16) - marker->x.w) / 4;
            marker->originY = (((dspsub_mapNodeCoords[link->from].y + 2) << 16) - marker->y.w) / 4;
            marker->originZ = ((dspsub_mapNodeCoords[link->from].z << 16) - marker->z.w) / 4;
            marker->animSelect = link->from;
            marker->workC = 1;
            ((s16 *)ctx)[2] = 4;
            Sound_PlayGetChannel(8);
            ctx->pad0[1]++;
        } else if (dir == (link->dir + 4) % 8) {
            marker->originX = (((dspsub_mapNodeCoords[link->to].x + 8) << 16) - marker->x.w) / 4;
            marker->originY = (((dspsub_mapNodeCoords[link->to].y + 2) << 16) - marker->y.w) / 4;
            marker->originZ = ((dspsub_mapNodeCoords[link->to].z << 16) - marker->z.w) / 4;
            marker->animSelect = link->to;
            marker->workC = 1;
            ((s16 *)ctx)[2] = 4;
            Sound_PlayGetChannel(8);
            ctx->pad0[1]++;
        }
        break;
    case 3:
        marker->x.w += marker->originX;
        marker->y.w += marker->originY;
        marker->z.w += marker->originZ;
        if (--((s16 *)ctx)[2] == 0) {
            marker->workC = 0;
            ctx->pad0[1]++;
        }
        break;
    case 4:
        ctx->selectedIndex = 1;
        if (sp_PadPressed & 0x2000) {
        cancel:
            Sound_Play(27, 28);
            ctx->cursorRow = 7;
            ctx->pad0[1] = 1;
            return 0;
        }
        if (g_Stage == 14) {
            break;
        }
        route = dspsub_mapRoutes[marker->animSelect];
        dir = dspsub_MapMoveOrReadDir();
        while (route[0] != 0xFF) {
            link = &dspsub_areaLinks[route[2]];
            dspsub_textWindowState.mode = route[2];
            if (route[0] == dir && g_VisitedAreaMasks[link->unk2] != 0) {
                marker->originX = ((((dspsub_mapNodeCoords[link->from].x + 8 + dspsub_mapNodeCoords[link->to].x + 8) / 2) << 16) - marker->x.w) / 4;
                marker->originY = ((((dspsub_mapNodeCoords[link->from].y + 2 + dspsub_mapNodeCoords[link->to].y + 2) / 2) << 16) - marker->y.w) / 4;
                marker->originZ = ((((dspsub_mapNodeCoords[link->from].z + dspsub_mapNodeCoords[link->to].z) / 2) << 16) - marker->z.w) / 4;
                marker->workA = link->unk2;
                marker->workB = link->unk3;
                marker->workC = 1;
                ((s16 *)ctx)[2] = 4;
                Sound_PlayGetChannel(8);
                ctx->pad0[1]++;
                break;
            }
            route += 4;
        }
        break;
    case 5:
        marker->x.w += marker->originX;
        marker->y.w += marker->originY;
        marker->z.w += marker->originZ;
        if (--((s16 *)ctx)[2] == 0) {
            ctx->pad0[1] = 2;
        }
        break;
#endif
    }
    dspsub_MapViewClamp(marker);
    return 0;
}

#ifdef VERSION_JP
/* Browse item descriptions in mode 6. */
s32 dspsub_BrowseItemDescriptions(D3Ctx *ctx) {
    /* Preserve the 0x30 stack frame of the JP version. */
    u8 pad[1];
    s32 pages;
    s16 selection;
    s32 pageCount;
    u16 *length;

    switch (ctx->pad0[1]) {
    case 0:
        ctx->cursorRow = 0;
        ctx->pad14 = 0;
        ctx->selectedIndex = 0;
        {
            s32 i;
            u16 *count = &g_InventoryTotal;
            for (i = 0; i < *count; i++) {
                dspsub_menuItemList[i] = g_MenuItemList[i];
            }
        }
        ctx->pad0[1]++;
        /* fall through */
    case 1:
        length = &g_GameState.inventoryTotal;
        if (dspsub_ListNavigateLen(ctx, *length)) {
            return 0;
        }
        pages = (g_GameState.inventoryTotal + 15) / 16;
        if (sp_PadPressed & 0x4) {
            if (ctx->pad14 > 0) {
                ctx->pad14--;
                ctx->selectedIndex -= 16;
                Sound_PlayGetChannel(8);
            }
        } else if (sp_PadPressed & 0x8) {
            if (ctx->pad14 < pages - 1) {
                ctx->pad14++;
                selection = ctx->selectedIndex + 16;
                /* The scalar store keeps the count reload after the move. */
                *(s16 *)((u8 *)ctx + 0x1E) = selection;
                pageCount = g_GameState.inventoryTotal;
                if (selection >= pageCount) {
                    ctx->selectedIndex = pageCount - 1;
                }
                Sound_PlayGetChannel(8);
            }
        } else if (sp_PadPressed & 0x40) {
            Sound_Play(27, 28);
            return 1;
        } else if (sp_PadPressed & 0x820) {
            dspsub_ReserveMenuTextList(1, dspsub_menuItemList[ctx->selectedIndex], 2);
            dspsub_mapViewState = 0;
            Sound_Play(10, 10);
            ctx->pad0[1]++;
        }
        break;
    case 2:
        dspsub_TextUpdate((DMenuText *)&dspsub_menuObj, 2);
        if (dspsub_mapViewState == 2) {
            ctx->pad0[1] = 1;
        }
        break;
    }
    return 0;
}
#endif

/* Process timed menu text commands and draw the active list. */
void dspsub_TextUpdate(DMenuText *o, s32 bank) {
    s16 cmd;
    s16 slot;
    s16 n;

    switch (o->obj.state) {
    case 0:
        o->text.color = 0;
        o->obj.substate = 0;
        o->obj.state++;
        break;
    case 1:
        if (++o->obj.timer2 >= 60) {
            o->obj.timer2 = 0;
        }
        switch (o->obj.substate) {
        case 0:
#ifdef VERSION_JP
            if (g_PadHeld[0] & 0x820) {
#else
            if (g_PadHeld[0] & 0x4008) {
#endif
                o->obj.timer = 1;
            }
            for (;;) {
                if (--o->obj.timer != 0) {
                    goto draw;
                }
                o->obj.timer = o->text.delay;
                cmd = *o->text.commands++;
                switch (cmd) {
                case -1:
                    o->text.delay = 0;
                    o->obj.timer = 2;
                    ImageSlot_ReleaseList(o->text.list);
                    o->obj.state = 2;
                    break;
#ifdef VERSION_JP
                /* Placing -11 before -3 preserves the loop-invariant order of 1 before 8. */
                case -11:
                    o->text.delay = 1;
                    o->obj.timer = 2;
                    ImageSlot_ReleaseList(o->text.list);
                    o->obj.state = 3;
                    break;
                case -3:
                    o->text.cursorX = 8;
                    o->text.cursorY += 13;
                    o->obj.timer = 1;
                    break;
                case -2:
                    o->text.delay = 1;
                    o->obj.timer = 2;
                    ImageSlot_ReleaseList(o->text.list);
                    o->obj.state = 3;
                    break;
#else
                case -3:
                    o->text.cursorX = 8;
                    o->text.cursorY += 13;
                    o->obj.timer = 1;
                    break;
                /* Separate end cases let GCC keep the timer constant across calls. */
                case -2:
                    o->text.delay = 1;
                    o->obj.timer = 2;
                    ImageSlot_ReleaseList(o->text.list);
                    o->obj.state = 3;
                    break;
                case -11:
                    o->text.delay = 1;
                    o->obj.timer = 2;
                    ImageSlot_ReleaseList(o->text.list);
                    o->obj.state = 3;
                    break;
#endif
                case -4:
                    o->obj.substate = 1;
                    break;
                case -5:
                    ImageSlot_ReleaseList(o->text.list);
                    g_TextListHeaders[o->text.list].count = 0;
                    o->text.cursorX = 8;
#ifdef VERSION_JP
                    o->text.cursorY = 8;
#else
                    o->text.cursorY = 6;
#endif
                    o->obj.timer = 1;
                    break;
                case -6: {
                    s32 halfWidth = o->text.width >> 1;
                    s32 height = o->text.height;
                    s16 x, y;

                    o->text.width = *o->text.commands++;
                    o->text.height = *o->text.commands++;
                    o->text.dx = -(o->text.width >> 1);
                    o->text.dy = -o->text.height - 48;
                    x = o->text.x + halfWidth;
                    y = o->text.y + height + 48;
                    o->text.x = x + o->text.dx;
                    o->text.y = y + o->text.dy;
                    o->text.cursorX = 8;
#ifdef VERSION_JP
                    o->text.cursorY = 8;
#else
                    o->text.cursorY = 6;
#endif
                    o->obj.timer = 1;
                    break;
                }
                case -10: {
                    s32 dx = *o->text.commands++;
                    s32 dy = *o->text.commands++;

                    o->text.x += dx;
                    o->text.y += dy;
                    o->obj.timer = 1;
                    break;
                }
                case -7:
                    o->obj.timer = *o->text.commands++;
                    break;
                case -8:
                    o->text.unkC6 = *o->text.commands++;
                    o->text.unkB6 = *o->text.commands++;
                    o->obj.timer = 1;
                    break;
                case -9:
                    o->text.color = *o->text.commands++;
                    o->obj.timer = 1;
                    break;
                default:
                    n = g_TextListHeaders[o->text.list].count;
                    g_TextListHeaders[o->text.list].count = n + 1;
                    slot = ImageSlot_Acquire(o->text.list, cmd & 0xFFF, bank);
                    /* Keep each palette store with its coordinates so GCC shares only the palette write. */
                    if ((cmd & 0x7000) == 0x4000) {
                        g_TextDisplayLists[o->text.list][n].id = slot | 0xC000;
                        g_TextDisplayLists[o->text.list][n].x = o->text.width - 16;
                        g_TextDisplayLists[o->text.list][n].y = o->text.height - 16;
                        g_TextDisplayLists[o->text.list][n].clut = ((o->text.color + 496) << 6) | 0x15;
                    } else {
                        g_TextDisplayLists[o->text.list][n].id = slot | 0x8000;
                        g_TextDisplayLists[o->text.list][n].x = o->text.cursorX;
                        g_TextDisplayLists[o->text.list][n].y = o->text.cursorY;
                        g_TextDisplayLists[o->text.list][n].clut = ((o->text.color + 496) << 6) | 0x15;
                    }
                    switch (cmd & 0x7000) {
                    case 0x5000:
                        o->text.cursorX += g_ImageSlots[slot].advance;
                        o->obj.timer = 1;
                        break;
                    case 0x6000:
                        break;
                    default:
                        o->text.cursorX += g_ImageSlots[slot].advance;
                        break;
                    }
                    break;
                }
            }
        case 1:
#ifdef VERSION_JP
            if (sp_PadPressed & 0x860) {
#else
            if (sp_PadPressed & 0x6008) {
#endif
                o->obj.substate = 0;
            }
            break;
        }
draw:
        g_TextListHeaders[o->text.list].x = o->text.x;
        g_TextListHeaders[o->text.list].y = o->text.y;
        if (g_TextListHeaders[o->text.list].count != -1) {
            Text_DrawList(&dspsub_menuObj);
        }
        break;
    case 2:
    case 3:
        break;
    }
}

extern s32 dspsub_padRepeatDir, dspsub_padRepeatTimer;
s32 dspsub_MapMode(D3Ctx *ctx);

/* Initialize the menu, repeat held directions and dispatch the selected mode. */
s32 dspsub_MenuUpdate(void) {
    u8 *state = g_CardMenuState;
    D3Ctx *ctx = (D3Ctx *)g_CardMenuState;
    s32 direction;
    /* The caller must supply state 0 or 1 and mode 0 through 3. */
    s32 result;

    switch (*state) {
    case 0:
        {
            DRect r;

            r.x = 0x120;
            r.y = 0x1E0;
            r.w = 48;
            r.h = 31;
            LoadImage(&r, dspsub_menuFontTex);
            sp_SubMenuCallback0 = dspsub_subMenuHandler0;
            sp_SubMenuCallback1 = dspsub_subMenuHandler1;
#ifdef VERSION_JP
            *(void **)((u8 *)ctx + 0x20) = dspsub_jpMenuTableA;
            ctx->handlers[0] = dspsub_menuHandlers0;
            ctx->handlers[1] = dspsub_menuHandlers1;
            ctx->handlers[2] = dspsub_menuHandlers2;
            ctx->handlers[3] = dspsub_jpHandlerList3;
            ctx->handlers[4] = dspsub_jpHandlerList4;
#else
            ctx->handlers[0] = dspsub_menuHandlers0;
            ctx->handlers[1] = dspsub_menuHandlers1;
            ctx->handlers[2] = dspsub_menuHandlers2;
            /* These views of the contiguous pointer tables repeat dspsub_menuHandlers2 and
               dspsub_menuHandlers1 without GCC reusing their earlier address loads. */
            ctx->handlers[3] = &dspsub_textFrameViews[2];
            ctx->handlers[4] = &dspsub_handlerTableView[18];
#endif
            ctx->handlers[5] = dspsub_menuHandlers5;
            ctx->handlers[6] = dspsub_menuHandlers6;
            ctx->handlers[7] = dspsub_menuHandlers7;
            ctx->page = 1;
            ctx->selectedIndex = -1;
        }
        dspsub_eventRowIdx = -1;
        dspsub_padRepeatDir = 0;
        dspsub_padRepeatTimer = 0;
        g_CardMenuState[1] = 0;
        g_CardMenuState[2] = 0;
        g_CardMenuState[3] = 0;
        (*state)++;
        /* fall through */
    case 1:
#ifdef VERSION_JP
        direction = *(volatile u16 *)g_RawPadBuf & 0xF000;
#else
        direction = g_PadHeld[0] & 0xF0;
#endif
        if (direction != dspsub_padRepeatDir) {
            dspsub_padRepeatDir = direction;
            dspsub_padRepeatTimer = 32;
        } else if (--dspsub_padRepeatTimer == 0) {
            dspsub_padRepeatTimer = 4;
            sp_PadPressed |= direction;
        }
        switch (((D3Ctx *)state)->cursorCol) {
        case 0:
            result = dspsub_SubmenuUpdate((D3Ctx *)state);
            break;
        case 1:
            result = dspsub_InventoryUpdate((D3Ctx *)state);
            break;
        case 2:
            result = dspsub_ProgressPageUpdate((D3Ctx *)state);
            break;
        case 3:
            result = dspsub_MapMode((D3Ctx *)state);
            break;
#ifdef VERSION_JP
        case 6:
            result = dspsub_BrowseItemDescriptions((D3Ctx *)state);
            break;
#endif
        }
        break;
    }
    return result;
}

/* Returns 1 + the index of the last entry of dspsub_itemGridSlots whose flag in
   g_PauseMenuMode is set (0xFF entries are empty). */
s32 dspsub_CountUnlockedMapNodes(void) {
    s32 last = 0;
    s32 i;

    for (i = 0; i < 0x100; i++) {
        if (dspsub_itemGridSlots[i] != 0xFF && g_PauseMenuMode[dspsub_itemGridSlots[i]] != 0) {
            last = i;
        }
    }
    return last + 1;
}

/* Read the marker link fields and the object list fields separately so
 * the compiler does not keep the object bases live across calls. */
extern u16 dspsub_pendingMsgStage, dspsub_pendingMsgArea, dspsub_pendingMsgFlag;
extern u8 dspsub_mapObjDepths[];
extern u8 dspsub_mapObjDrawModes[];
extern DPosition dspsub_labelTextPos[], dspsub_labelIconPos[], dspsub_subAreaIconPos[];
extern DPosition dspsub_mapMarkerPosA[], dspsub_mapMarkerPosB[], dspsub_mapMarkerPosC[];
#ifdef VERSION_JP
extern DPosition dspsub_jpHpPosA[], dspsub_jpHpPosB[], dspsub_msgTriggerPos[];
extern void *dspsub_areaMsgStreams[], *dspsub_stageMsgByArea[], **dspsub_stageAreaMsgStreams[];
extern s16 g_JpHudMenuActive;
void Hud_DrawDigitBackdrop(void *, s32, s32);
void Render_DrawScreenSpaceParts(Obj *);
#else
extern void *dspsub_msgTriggerPos[], **dspsub_areaMsgStreams[], **dspsub_stageAreaMsgStreams[];
#ifdef VERSION_EU
extern void *dspsub_stageMsgByArea[];
#endif
#endif
extern u8 dspsub_labelFontIdx[];

void dspsub_DrawMapRoutes(void);
void dspsub_OpenStageMessage(D3Ctx *ctx, s32 index, s32 unused);
void dspsub_OpenIndexedMessage(D3Ctx *ctx, s32 category, s32 index);

/* Draw the selected menu mode, including the map objects when active. */
void dspsub_DrawScreen(void) {
#ifdef VERSION_JP
    D3Ctx *ctx = (D3Ctx *)g_CardMenuState;
    DPosition *p, *icon;
    DPosition *label;
    s32 pages, last, i, j;
    s32 offset;
    s32 k;

    switch (*(s16 *)&g_CardMenuCmd) {
    case 0:
        g_JpHudMenuActive = 1;
        dspsub_DrawMenuFrames(ctx);
        {
            DPosition *hp;
            /* Keep loop constants unhoisted and preserve the struct-alias store order. */
            register s32 neg1 asm("v0");

            switch (ctx->cursorCol) {
            case 1:
            case 2:
            case 3:
                hp = dspsub_jpHpPosB;
                break;
            case 0:
            case 7:
                hp = dspsub_jpHpPosA;
                break;
            }
            neg1 = *(u16 *)&ctx->page;
            neg1 += *(u16 *)&hp->page;
            dspsub_textDrawCtx.page = neg1;
            for (; neg1 = -1, hp->x != neg1; hp++) {
                register s32 clut asm("a0");
                register s32 four asm("v0");
                register s32 y asm("v0");

                dspsub_textDrawCtx.x = hp->x;
                y = *(u16 *)&hp->y;
                clut = 0x7A92;
                dspsub_textDrawClut = clut;
                ((DPosition *)&dspsub_textDrawY)->x = y;
                four = 4;
                if (hp->index == four) {
                    dspsub_textDrawClut = clut;
                }
                dspsub_textDrawFont = ((void **)ctx->handlers[0])[hp->index];
                dspsub_DrawFrameSprites(1);
            }
        }
        ((void (*)(void *, s32, s32))Hud_DrawHealthSegments)(g_HudState, 32, 186);
        g_HudGaugeFlashFrame[0] = 0;
        g_HudGaugeFlashFrame1 = 0;
        g_HudGaugeFlashFrame[2] = 0;
        Hud_DrawItemSlot(g_HudState, 0, 14, 94, 1);
        Hud_DrawItemSlot(g_HudState, 1, 14, 110, 1);
        Hud_DrawItemSlot(g_HudState, 2, 14, 126, 1);
        dspsub_DrawSlotPercent(ctx, 0);
        dspsub_DrawSlotPercent(ctx, 1);
        dspsub_DrawSlotPercent(ctx, 2);
        dspsub_DrawMenuEntries(ctx);
        for (label = dspsub_labelTextPos; label->x != -1; label++) {
            dspsub_textDrawCtx.x = label->x;
            dspsub_textDrawY = *(u16 *)&label->y;
            dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&label->page;
            dspsub_textDrawClut = 0x7C15;
            dspsub_textDrawFont = ((void **)ctx->handlers[4])[(s16)*(u16 *)&label->index];
            dspsub_DrawFrameSprites(1);
        }
        dspsub_textDrawCtx.x = 80;
        {
            s32 idx = g_GameState.mushroomEffect;
            dspsub_textDrawCtx.y = 184;
            icon = &dspsub_labelIconPos[idx];
            dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&icon->page;
            dspsub_textDrawClut = 0x7892;
            dspsub_textDrawFont = ((void **)ctx->handlers[3])[dspsub_labelFontIdx[idx]];
        }
        dspsub_DrawFrameSprites(1);
        dspsub_textWindowState.x = icon->x;
        dspsub_textDrawY = *(u16 *)&icon->y;
        dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&icon->page;
        dspsub_textDrawClut = 0x7C15;
        dspsub_textDrawFont = ((void **)ctx->handlers[4])[(s16)*(u16 *)&icon->index];
        dspsub_DrawFrameSprites(1);
        Hud_DrawDigitBackdrop(g_HudState, 152, 16);
        Hud_DrawCounterDigits(g_HudState, 24, 40);
        dspsub_textDrawClut = 0x7912;
        dspsub_textDrawPage = ctx->page;
        {
            void *frame;
            if (ctx->cursorCol >= 6) {
                dspsub_textDrawCtx.x = 32;
                dspsub_textDrawCtx.y = 16;
                frame = ((void **)ctx->handlers[1])[1];
            } else {
                dspsub_textDrawCtx.x = 32;
                if (ctx->cursorCol == 3) {
                    dspsub_textDrawCtx.y = 24;
                } else {
                    dspsub_textDrawCtx.y = 16;
                }
                frame = ((void **)ctx->handlers[1])[ctx->cursorCol];
            }
            dspsub_textDrawFont = frame;
        }
        dspsub_DrawFrameSprites(1);
        dspsub_textDrawCtx.x = 48;
        dspsub_textDrawY = 28;
        dspsub_textDrawPage = ctx->page + 1;
        dspsub_textDrawClut = 0x7C15;
        if (g_Stage == 9) {
            dspsub_textDrawStream = dspsub_areaMsgStreams[g_Area];
        } else {
            dspsub_textDrawStream = dspsub_stageMsgByArea[g_Stage];
        }
        dspsub_textWindowState.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5);
        dspsub_textWindowState.x = 48;
        dspsub_textWindowState.y = 44;
        dspsub_textWindowState.unk6 = 0x7C15;
        dspsub_textWindowState.unk4 = ctx->page + 1;
        dspsub_textDrawStream = dspsub_stageAreaMsgStreams[g_Stage][g_Area];
        dspsub_textWindowState.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5);
        for (p = dspsub_msgTriggerPos; p->x != -1; p++) {
            dspsub_textDrawCtx.x = p->x;
            dspsub_textDrawY = *(u16 *)&p->y;
            dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
            dspsub_textDrawClut = 0x7A92;
            dspsub_textDrawFont = ((void **)ctx->handlers[0])[(s16)*(u16 *)&p->index];
            dspsub_DrawFrameSprites(1);
        }
        {
            DPosition *p2;
            for (p2 = dspsub_subAreaIconPos; p2->x != -1; p2++) {
                dspsub_textDrawCtx.x = p2->x;
                dspsub_textDrawY = *(u16 *)&p2->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p2->page;
                dspsub_textDrawClut = 0x7A92;
                dspsub_textDrawFont = ((void **)ctx->handlers[0])[(s16)*(u16 *)&p2->index];
                dspsub_DrawFrameSprites(1);
            }
        }
        break;
    case 1:
        dspsub_DrawMenuFrames(ctx);
        {
            DPosition *hp;
            register s32 neg1 asm("v0");

            switch (ctx->cursorCol) {
            case 1:
            case 2:
            case 3:
                hp = dspsub_jpHpPosB;
                break;
            case 0:
            case 7:
                hp = dspsub_jpHpPosA;
                break;
            }
            neg1 = *(u16 *)&ctx->page;
            neg1 += *(u16 *)&hp->page;
            dspsub_textDrawCtx.page = neg1;
            for (; neg1 = -1, hp->x != neg1; hp++) {
                register s32 clut asm("a0");
                register s32 four asm("v0");
                register s32 y asm("v0");

                dspsub_textDrawCtx.x = hp->x;
                y = *(u16 *)&hp->y;
                clut = 0x7A92;
                dspsub_textDrawClut = clut;
                ((DPosition *)&dspsub_textDrawY)->x = y;
                four = 4;
                if (hp->index == four) {
                    dspsub_textDrawClut = clut;
                }
                dspsub_textDrawFont = ((void **)ctx->handlers[0])[hp->index];
                dspsub_DrawFrameSprites(1);
            }
        }
        if (dspsub_eventRowIdx >= 0) {
            dspsub_DrawColumns(ctx);
        }
        pages = (g_InventoryTotal + 15) / 16;
        dspsub_DrawItemIconPage(ctx);
        dspsub_DrawItemNames(ctx);
        if (pages >= 2) {
            DPosition *p;
            dspsub_DrawPageNumbers(ctx, pages);
            p = dspsub_mapMarkerPosA;
            while (p->x != -1) {
                if ((p->index == 22 && ctx->pad14 == 0) ||
                    (p->index == 23 && ctx->pad14 >= pages - 1)) {
                    p++;
                    continue;
                }
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawClut = 0x7C15;
                dspsub_textDrawFont = ((void **)ctx->handlers[4])[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(1);
                p++;
            }
        }
        dspsub_textDrawClut = 0x7912;
        dspsub_textDrawPage = ctx->page;
        {
            void *frame;
            if (ctx->cursorCol >= 6) {
                dspsub_textDrawCtx.x = 32;
                dspsub_textDrawY = 16;
                frame = ((void **)ctx->handlers[1])[1];
            } else {
                dspsub_textDrawCtx.x = 32;
                if (ctx->cursorCol == 3) {
                    dspsub_textDrawY = 24;
                } else {
                    dspsub_textDrawY = 16;
                }
                frame = ((void **)ctx->handlers[1])[ctx->cursorCol];
            }
            dspsub_textDrawFont = frame;
        }
        dspsub_DrawFrameSprites(1);
        {
            DPosition *p;
            dspsub_textDrawClut = 0x7BD3;
            for (p = dspsub_mapMarkerPosB; p->x != -1; p++) {
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawFont = ((void **)ctx->handlers[6])[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(3);
            }
        }
        break;
    case 2:
        dspsub_DrawMenuFrames(ctx);
        {
            DPosition *hp;
            register s32 neg1 asm("v0");

            switch (ctx->cursorCol) {
            case 1:
            case 2:
            case 3:
                hp = dspsub_jpHpPosB;
                break;
            case 0:
            case 7:
                hp = dspsub_jpHpPosA;
                break;
            }
            neg1 = *(u16 *)&ctx->page;
            neg1 += *(u16 *)&hp->page;
            dspsub_textDrawCtx.page = neg1;
            for (; neg1 = -1, hp->x != neg1; hp++) {
                register s32 clut asm("a0");
                register s32 four asm("v0");
                register s32 y asm("v0");

                dspsub_textDrawCtx.x = hp->x;
                y = *(u16 *)&hp->y;
                clut = 0x7A92;
                dspsub_textDrawClut = clut;
                ((DPosition *)&dspsub_textDrawY)->x = y;
                four = 4;
                if (hp->index == four) {
                    dspsub_textDrawClut = clut;
                }
                dspsub_textDrawFont = ((void **)ctx->handlers[0])[hp->index];
                dspsub_DrawFrameSprites(1);
            }
        }
        last = 0;
        for (k = 0, j = 0; k < 256; k++, j++) {
            if (dspsub_itemGridSlots[j] != 255 && g_PauseMenuMode[dspsub_itemGridSlots[j]]) {
                last = j;
            }
        }
        pages = (last + 16) / 16;
        dspsub_DrawCompletedIcons(ctx);
        dspsub_DrawEntryPage(ctx);
        dspsub_CountEntries(ctx);
        if (pages >= 2) {
            DPosition *p;
            dspsub_DrawPageNumbers(ctx, pages);
            p = dspsub_mapMarkerPosA;
            while (p->x != -1) {
                if ((p->index == 22 && ctx->pad14 == 0) ||
                    (p->index == 23 && ctx->pad14 >= pages - 1)) {
                    p++;
                    continue;
                }
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawClut = 0x7C15;
                dspsub_textDrawFont = ((void **)ctx->handlers[4])[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(1);
                p++;
            }
        }
        dspsub_textDrawClut = 0x7912;
        dspsub_textDrawPage = ctx->page;
        {
            void *frame;
            if (ctx->cursorCol >= 6) {
                dspsub_textDrawCtx.x = 32;
                dspsub_textDrawY = 16;
                frame = ((void **)ctx->handlers[1])[1];
            } else {
                dspsub_textDrawCtx.x = 32;
                if (ctx->cursorCol == 3) {
                    dspsub_textDrawY = 24;
                } else {
                    dspsub_textDrawY = 16;
                }
                frame = ((void **)ctx->handlers[1])[ctx->cursorCol];
            }
            dspsub_textDrawFont = frame;
        }
        dspsub_DrawFrameSprites(1);
        {
            DPosition *p;
            dspsub_textDrawClut = 0x7B93;
            for (p = dspsub_mapMarkerPosC; p->x != -1; p++) {
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawFont = ((void **)ctx->handlers[6])[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(3);
            }
        }
        break;
    case 3:
        dspsub_DrawMenuFrames(ctx);
        dspsub_textDrawClut = 0x7912;
        dspsub_textDrawPage = ctx->page;
        {
            void *frame;
            if (ctx->cursorCol >= 6) {
                dspsub_textDrawCtx.x = 32;
                dspsub_textDrawY = 16;
                frame = ((void **)ctx->handlers[1])[1];
            } else {
                dspsub_textDrawCtx.x = 32;
                if (ctx->cursorCol == 3) {
                    dspsub_textDrawY = 24;
                } else {
                    dspsub_textDrawY = 16;
                }
                frame = ((void **)ctx->handlers[1])[ctx->cursorCol];
            }
            dspsub_textDrawFont = frame;
        }
        dspsub_DrawFrameSprites(1);
        if (dspsub_pendingMsgFlag) {
            dspsub_OpenStageMessage(ctx, dspsub_pendingMsgStage, dspsub_pendingMsgArea);
            dspsub_OpenIndexedMessage(ctx, dspsub_pendingMsgStage, dspsub_pendingMsgArea);
        }
        if (ctx->pad0[1]) {
            Gte_CopyBaseCameraMatrix(&sp_ViewCam);
            RotMatrixZ(dspsub_mapCursorY, &sp_ViewCam);
            i = 0;
            RotMatrixX(dspsub_mapCursorX, &sp_ViewCam);
            sp_ViewCam.mat.t[0] = 0;
            sp_ViewCam.mat.t[1] = dspsub_mapViewZoom;
            sp_ViewCam.mat.t[2] = dspsub_mapViewTilt + 1000;
            sp_GteVecIn.x = 0;
            sp_GteVecIn.y = 0;
            sp_GteVecIn.z = 0;
            ApplyMatrixSV(&sp_ViewCam, &sp_GteVecIn, &sp_GteVecOut);
            sp_ViewCam.mat.t[0] += sp_GteVecOut.x;
            sp_ViewCam.mat.t[1] += sp_GteVecOut.y;
            sp_ViewCam.mat.t[2] += sp_GteVecOut.z;
            dspsub_mapCursorObj.x.h.i = 0;
            dspsub_mapCursorObj.y.h.i = -1000;
            dspsub_mapCursorObj.z.h.i = 0;
            Render_DrawModelParityRot((u8 *)&dspsub_mapCursorObj);
            for (; i < 2; i++) {
                Render_DrawScreenSpaceParts((Obj *)dspsub_mapBorderObjs[i]);
            }
            i = 0;
            Render_DrawBillboardParts(&dspsub_mapBgObj);
            offset = 0;
            Render_DrawBillboardParts(&dspsub_mapMarkerObj);
            for (; i < 128; i++, offset += sizeof(dspsub_mapObjs[0])) {
                s32 sine = rsin(dspsub_mapCursorX - 426);
                /* Keep the list base in a0 until the final address addition. */
                register u8 *base __asm__("$4") = (u8 *)dspsub_mapObjs;
                sp_DrawScale = 4096 + (sine - *(s16 *)&dspsub_mapObjDepths[offset]) * 3;
                dspsub_mapObjDrawModes[offset] = 0;
                Render_DrawScaledBillboardParts((Obj *)(offset + base));
            }
            dspsub_DrawMapRoutes();
        }
        break;
    case 6:
        pages = (g_InventoryTotal + 15) / 16;
        dspsub_DrawItemIconPage(ctx);
        dspsub_DrawItemNames(ctx);
        if (pages >= 2) {
            DPosition *p;
            dspsub_DrawPageNumbers(ctx, pages);
            p = dspsub_mapMarkerPosA;
            while (p->x != -1) {
                if ((p->index == 22 && ctx->pad14 == 0) ||
                    (p->index == 23 && ctx->pad14 >= pages - 1)) {
                    p++;
                    continue;
                }
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawClut = 0x7C15;
                dspsub_textDrawFont = ((void **)ctx->handlers[4])[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(1);
                p++;
            }
        }
        dspsub_textDrawClut = 0x7912;
        dspsub_textDrawPage = ctx->page;
        {
            void *frame;
            if (ctx->cursorCol >= 6) {
                dspsub_textDrawCtx.x = 32;
                dspsub_textDrawY = 16;
                frame = ((void **)ctx->handlers[1])[1];
            } else {
                dspsub_textDrawCtx.x = 32;
                if (ctx->cursorCol == 3) {
                    dspsub_textDrawY = 24;
                } else {
                    dspsub_textDrawY = 16;
                }
                frame = ((void **)ctx->handlers[1])[ctx->cursorCol];
            }
            dspsub_textDrawFont = frame;
        }
        dspsub_DrawFrameSprites(1);
        {
            DPosition *p;
            dspsub_textDrawClut = 0x7BD3;
            for (p = dspsub_mapMarkerPosB; p->x != -1; p++) {
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawFont = ((void **)ctx->handlers[6])[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(3);
            }
        }
        break;
    }
#else
    D3Ctx *ctx = (D3Ctx *)g_CardMenuState;
    DPosition *p, *icon;
    DPosition *label;
    s16 *x;
    /* Keep the common left edge in s0 and the palette in s1 for both labels. */
    register s32 left __asm__("$16");
    s32 pages, last, i, j;
    s32 offset;
    register s32 palette __asm__("$17");
    s32 k;

    switch (*(s16 *)&g_CardMenuCmd) {
    case 0:
        *(s16 *)(g_HudState + 0x48) = 1;
        dspsub_DrawMenuFrames(ctx);
#ifdef VERSION_EU
        Hud_DrawHealthSegments(g_HudState, 192, 112, g_HudHealth);
        g_HudGaugeFlashFrame[0] = 0;
        g_HudGaugeFlashFrame1 = 0;
        g_HudGaugeFlashFrame[2] = 0;
        Hud_DrawItemSlot(g_HudState, 0, 14, 94, 1);
        Hud_DrawItemSlot(g_HudState, 1, 14, 110, 1);
        Hud_DrawItemSlot(g_HudState, 2, 14, 126, 1);
#else
        Hud_DrawHealthSegments(g_HudState, 192, 96, g_HudHealth);
        g_HudGaugeFlashFrame[0] = 0;
        g_HudGaugeFlashFrame1 = 0;
        g_HudGaugeFlashFrame[2] = 0;
        Hud_DrawItemSlot(g_HudState, 0, 14, 78, 1);
        Hud_DrawItemSlot(g_HudState, 1, 14, 94, 1);
        Hud_DrawItemSlot(g_HudState, 2, 14, 110, 1);
#endif
        dspsub_DrawSlotPercent(ctx, 0);
        dspsub_DrawSlotPercent(ctx, 1);
        dspsub_DrawSlotPercent(ctx, 2);
        dspsub_DrawMenuEntries(ctx);
        /* The text object overlaps the draw fields. Using the text view
         * for the font and palette lets the loop share their base. */
        for (label = dspsub_labelTextPos; label->x != -1; label++) {
            dspsub_textDrawCtx.x = label->x;
            dspsub_textDrawY = *(u16 *)&label->y;
            dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&label->page;
            dspsub_textWindowState.unk6 = 0x7C15;
            dspsub_textDrawStream = dspsub_msgTriggerPos[(s16)*(u16 *)&label->index];
            dspsub_textWindowState.font = dspsub_defaultFont;
#ifdef VERSION_JP
            dspsub_DrawGlyphStream(5);
#else
            dspsub_DrawGlyphStream(5, 1);
#endif
        }
        x = &dspsub_textDrawCtx.x;
        *x = 232;
#ifdef VERSION_EU
        dspsub_textDrawY = 102;
#else
        dspsub_textDrawY = 86;
#endif
        icon = &dspsub_labelIconPos[g_MushroomEffect];
        dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&icon->page;
        dspsub_textDrawClut = 0x7892;
        dspsub_textDrawFont = ((void **)ctx->handlers[3])[dspsub_labelFontIdx[g_MushroomEffect]];
        dspsub_DrawFrameSprites(1);
        dspsub_textWindowState.x = icon->x;
        dspsub_textDrawY = *(u16 *)&icon->y;
        dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&icon->page;
        palette = 0x7C15;
        dspsub_textDrawClut = palette;
        dspsub_textDrawFont = ((void **)ctx->handlers[4])[(s16)*(u16 *)&icon->index];
        dspsub_DrawFrameSprites(1);
#ifdef VERSION_EU
        dspsub_DrawDigits(g_HudState, 306, 80);
        Hud_DrawCounterDigits(g_HudState, 288, 106);
        *x = 16;
        dspsub_textDrawY = 200;
        dspsub_textWindowState.unk4 = ctx->page + 1;
        dspsub_textWindowState.unk6 = palette;
        if (g_Stage == 9) {
            dspsub_textDrawStream = dspsub_stageMsgByArea[g_Area];
        } else {
            dspsub_textDrawStream = ((void **)dspsub_areaMsgStreams)[g_Stage];
        }
        dspsub_textWindowState.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5, 0);
        dspsub_textWindowState.x = 16;
        dspsub_textWindowState.y = 216;
        dspsub_textWindowState.unk4 = ctx->page + 1;
        dspsub_textWindowState.unk6 = 0x7C15;
        dspsub_textDrawStream = dspsub_stageAreaMsgStreams[g_Stage][g_Area];
        dspsub_textWindowState.font = dspsub_defaultFont;
        dspsub_DrawGlyphStream(5, 0);
#else
#ifndef VERSION_JP
        dspsub_DrawDigits(g_HudState, 306, 64);
#endif
        Hud_DrawCounterDigits(g_HudState, 288, 90);
        left = 16;
        *x = left;
        dspsub_textDrawY = 184;
        dspsub_textWindowState.unk4 = ctx->page;
        dspsub_textWindowState.unk6 = palette;
        dspsub_textDrawStream = dspsub_areaMsgStreams[g_Stage][g_Area];
        dspsub_textWindowState.font = dspsub_defaultFont;
#ifdef VERSION_JP
        dspsub_DrawGlyphStream(5);
#else
        dspsub_DrawGlyphStream(5, 0);
#endif
        *x = left;
        dspsub_textWindowState.y = 200;
        dspsub_textWindowState.unk4 = ctx->page;
        dspsub_textWindowState.unk6 = palette;
        dspsub_textDrawStream = dspsub_stageAreaMsgStreams[g_Stage][g_Area];
        dspsub_textWindowState.font = dspsub_defaultFont;
#ifdef VERSION_JP
        dspsub_DrawGlyphStream(5);
#else
        dspsub_DrawGlyphStream(5, 0);
#endif
#endif
        for (p = dspsub_subAreaIconPos; p->x != -1; p++) {
            dspsub_textDrawCtx.x = p->x;
            dspsub_textDrawY = *(u16 *)&p->y;
            dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
            dspsub_textDrawClut = 0x79D2;
            dspsub_textDrawFont = ((void **)ctx->handlers[0])[(s16)*(u16 *)&p->index];
            dspsub_DrawFrameSprites(1);
        }
        {
            DPosition *p = dspsub_mapMarkerPosC;
            dspsub_textDrawClut = 0x7812;
            for (; p->x != -1; p++) {
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawFont = dspsub_handlerTableView[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(3);
            }
        }
        break;
    case 1:
        dspsub_DrawMenuFrames(ctx);
        if (dspsub_eventRowIdx >= 0) {
            dspsub_DrawColumns(ctx);
        }
#ifdef VERSION_EU
        pages = (g_InventoryTotal + 9) / 10;
#else
        pages = (g_InventoryTotal + 7) / 8;
#endif
        dspsub_DrawItemIconPage(ctx);
        dspsub_DrawItemNames(ctx);
        {
            DPosition *p;
            if (pages >= 2) {
                dspsub_DrawPageNumbers(ctx, pages);
                p = dspsub_mapMarkerPosA;
                while (p->x != -1) {
                    if ((p->index == 22 && ctx->pad14 == 0) ||
                        (p->index == 23 && ctx->pad14 >= pages - 1)) {
                        p++;
                        continue;
                    }
                    dspsub_textDrawCtx.x = p->x;
                    dspsub_textDrawY = *(u16 *)&p->y;
                    dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                    dspsub_textDrawClut = 0x7C15;
                    dspsub_textDrawFont = ((void **)ctx->handlers[4])[(s16)*(u16 *)&p->index];
                    dspsub_DrawFrameSprites(1);
                    p++;
                }
            }
        }
        {
            DPosition *p = dspsub_mapMarkerPosB;
            dspsub_textDrawClut = 0x7812;
            for (; p->x != -1; p++) {
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawFont = dspsub_handlerTableView[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(3);
            }
        }
        break;
    case 2:
        dspsub_DrawMenuFrames(ctx);
        last = 0;
        /* Keep the loop count separate from the last active index. */
        for (k = 0, j = 0; k < 256; k++, j++) {
            if (dspsub_itemGridSlots[j] != 255 && g_PauseMenuMode[dspsub_itemGridSlots[j]]) {
                last = j;
            }
        }
#ifdef VERSION_EU
        pages = (last + 10) / 10;
#else
        pages = (last + 8) / 8;
#endif
        dspsub_DrawCompletedIcons(ctx);
        dspsub_DrawEntryPage(ctx);
        dspsub_CountEntries(ctx);
        {
            DPosition *p;
            if (pages >= 2) {
                dspsub_DrawPageNumbers(ctx, pages);
                p = dspsub_mapMarkerPosA;
                while (p->x != -1) {
                    if ((p->index == 22 && ctx->pad14 == 0) ||
                        (p->index == 23 && ctx->pad14 >= pages - 1)) {
                        p++;
                        continue;
                    }
                    dspsub_textDrawCtx.x = p->x;
                    dspsub_textDrawY = *(u16 *)&p->y;
                    dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                    dspsub_textDrawClut = 0x7C15;
                    dspsub_textDrawFont = ((void **)ctx->handlers[4])[(s16)*(u16 *)&p->index];
                    dspsub_DrawFrameSprites(1);
                    p++;
                }
            }
        }
        {
            DPosition *p = dspsub_mapMarkerPosB;
            dspsub_textDrawClut = 0x7812;
            for (; p->x != -1; p++) {
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawFont = dspsub_handlerTableView[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(3);
            }
        }
        break;
    case 3:
        dspsub_DrawMenuFrames(ctx);
        {
            DPosition *p = dspsub_mapMarkerPosC;
            dspsub_textDrawClut = 0x7812;
            for (; p->x != -1; p++) {
                dspsub_textDrawCtx.x = p->x;
                dspsub_textDrawY = *(u16 *)&p->y;
                dspsub_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
                dspsub_textDrawFont = dspsub_handlerTableView[(s16)*(u16 *)&p->index];
                dspsub_DrawFrameSprites(3);
            }
        }
        if (dspsub_pendingMsgFlag) {
            dspsub_OpenStageMessage(ctx, dspsub_pendingMsgStage, dspsub_pendingMsgArea);
            dspsub_OpenIndexedMessage(ctx, dspsub_pendingMsgStage, dspsub_pendingMsgArea);
        }
        if (ctx->pad0[1]) {
            Gte_CopyBaseCameraMatrix(&sp_ViewCam);
            RotMatrixZ(dspsub_mapCursorY, &sp_ViewCam);
            /* Start the count and byte offset separately to keep their
             * initializations alongside the two setup calls. */
            i = 0;
            RotMatrixX(dspsub_mapCursorX, &sp_ViewCam);
            sp_ViewCam.mat.t[0] = 0;
            sp_ViewCam.mat.t[1] = dspsub_mapViewZoom;
            sp_ViewCam.mat.t[2] = dspsub_mapViewTilt + 1000;
            sp_GteVecIn.x = 0;
            sp_GteVecIn.y = 0;
            sp_GteVecIn.z = 0;
            ApplyMatrixSV(&sp_ViewCam, &sp_GteVecIn, &sp_GteVecOut);
            sp_ViewCam.mat.t[0] += sp_GteVecOut.x;
            sp_ViewCam.mat.t[1] += sp_GteVecOut.y;
            sp_ViewCam.mat.t[2] += sp_GteVecOut.z;
            dspsub_mapCursorObj.x.h.i = 0;
            dspsub_mapCursorObj.y.h.i = -1000;
            dspsub_mapCursorObj.z.h.i = 0;
            offset = 0;
            Render_DrawModelParityRot((u8 *)&dspsub_mapCursorObj);
            Render_DrawBillboardParts(&dspsub_mapBgObj);
            Render_DrawBillboardParts(&dspsub_mapMarkerObj);
            for (; i < 128; i++, offset += sizeof(dspsub_mapObjs[0])) {
                s32 sine = rsin(dspsub_mapCursorX - 426);
                /* Keep the list base in a0 until the final address addition. */
                register u8 *base __asm__("$4") = (u8 *)dspsub_mapObjs;
                sp_DrawScale = 4096 + (sine - *(s16 *)&dspsub_mapObjDepths[offset]) * 3;
                dspsub_mapObjDrawModes[offset] = 0;
                Render_DrawScaledBillboardParts((Obj *)(offset + base));
            }
            dspsub_DrawMapRoutes();
        }
        break;
    }
#endif
}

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
void dspsub_DrawSquare8(s32 pos, s32 depth) {
    DspQuad *p = (DspQuad *)sp_NextPrim;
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
    ot = (u32 *)((depth * 4) + (u32)sp_CurFrameBuffer);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (ot[-5] & 0xFFFFFF);
    sp_NextPrim += sizeof(*p);
    ot[-5] = (ot[-5] & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

typedef struct {
    s16 type;
    s16 p0;
    s16 p1;
    s16 dir;
} DspMapRoute;

typedef struct {
    OptTag tag;
    u8 r, g, b, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} DspPolyF4;

extern DspMapRoute *dspsub_mapRouteEntries[];
extern s16 dspsub_mapDirOffsets[][8];

/* Project unlocked map nodes and route connectors with the GTE and emit squares and flat quads. */
void dspsub_DrawMapRoutes(void) {
    GteSVec v;
    s32 sxy0;
    s32 sxy1;
    s32 otz;
    s32 i;
    DspMapRoute *entry;
    s32 p0;
    s32 p1;
    s32 dir;

    for (i = 0; i < 12; i++) {
        if (g_VisitedAreaMasks[i] != 0) {
            entry = dspsub_mapRouteEntries[i];
            while (entry->type != -1) {
                p1 = entry->p1;
                v.x = dspsub_mapNodeCoords[p1].x;
                v.y = dspsub_mapNodeCoords[p1].y;
                v.z = dspsub_mapNodeCoords[p1].z;
                gte_ldv0(&v);
                gte_rtps();
                gte_stsxy(&sxy0);

                switch (entry->type) {
                case 0:
                    p0 = entry->p0;
                    v.x = dspsub_mapNodeCoords[p0].x;
                    v.y = dspsub_mapNodeCoords[p0].y;
                    v.z = dspsub_mapNodeCoords[p0].z;
                    gte_ldv0(&v);
                    gte_rtps();
                    gte_stsxy(&sxy1);
                    gte_stszotz(&otz);
                    dspsub_DrawSquare8(sxy1, otz - 10);
                    break;
                case 1: {
                    s16 *off;
                    DspPolyF4 *prim;
                    OptTag *ot;

                    p0 = entry->p0;
                    dir = entry->dir;
                    p1 = entry->p1;
                    v.x = dspsub_mapNodeCoords[p0].x;
                    v.y = dspsub_mapNodeCoords[p0].y;
                    v.z = dspsub_mapNodeCoords[p0].z;
                    off = dspsub_mapDirOffsets[dir];
                    gte_ldv0(&v);
                    gte_rtps();
                    gte_stsxy(&sxy1);
                    gte_stszotz(&otz);

                    v.x = dspsub_mapNodeCoords[p1].x;
                    v.y = dspsub_mapNodeCoords[p1].y;
                    v.z = dspsub_mapNodeCoords[p1].z;
                    gte_ldv0(&v);
                    gte_rtps();
                    gte_stsxy(&sxy0);

                    prim = (DspPolyF4 *)sp_NextPrim;
                    prim->tag.len = 5;
                    prim->code = 0x28;
                    prim->r = 255;
                    prim->g = 255;
                    prim->b = 255;
                    prim->x0 = off[0] + sxy1;
                    prim->y0 = off[4] + (sxy1 >> 16);
                    prim->x1 = off[1] + sxy0;
                    prim->y1 = off[5] + (sxy0 >> 16);
                    prim->x2 = off[2] + sxy1;
                    prim->y2 = off[6] + (sxy1 >> 16);
                    prim->x3 = off[3] + sxy0;
                    prim->y3 = off[7] + (sxy0 >> 16);

                    ot = (OptTag *)((otz * 4) + (u32)sp_CurFrameBuffer);
                    prim->tag.addr = ot->addr;
                    ot->addr = (u32)prim;
                    sp_NextPrim += sizeof(*prim);
                    break;
                }
                }
                entry++;
            }
        }
    }
}

extern void *dspsub_indexedMsgByArea[];
extern void **dspsub_indexedMsgTable[];

extern void *dspsub_stageMsgByArea[], *dspsub_stageMsgExtra[];
extern void *dspsub_stageMsgDefault, *dspsub_stageMsgModeC;

/* Select the message for the stage and mode, then open the text window. */
void dspsub_OpenStageMessage(D3Ctx *ctx, s32 index, s32 unused) {
    s32 stage = g_Stage;
    void *message;
    s16 y;

#ifdef VERSION_JP
    dspsub_textWindowState.x = 0x38;
    dspsub_textWindowState.y = 0x18;
    if (stage == 0xE) {
        s32 area = g_Area + 14;
        dspsub_textWindowState.msg = dspsub_stageMsgByArea[area];
    } else {
        dspsub_textWindowState.msg = dspsub_warpStageNames[index];
    }
#else
    dspsub_textWindowState.x = 0x10;
#ifdef VERSION_EU
    dspsub_textWindowState.y = 0xD8;
    if (stage == 0xE) {
        s32 area = g_Area + 14;
        dspsub_textWindowState.msg = ((void **)dspsub_areaMsgStreams)[area];
    } else {
        dspsub_textWindowState.msg = dspsub_stageMsgExtra[index];
    }
#else
    dspsub_textWindowState.y = 0xB8;
    if (stage == 0xE) {
        dspsub_textWindowState.msg = dspsub_stageMsgByArea[g_Area];
    } else {
        dspsub_textWindowState.msg = dspsub_stageMsgExtra[index];
    }
#endif
#endif
    switch (dspsub_textWindowState.mode) {
    case 0x26:
    case 0x27:
    case 0x2E:
        message = dspsub_stageMsgDefault;
        goto set_message;
    case 0xC:
        message = dspsub_stageMsgModeC;
    set_message:
        dspsub_textWindowState.msg = message;
        break;
    }
    y = ctx->page;
#ifdef VERSION_JP
    dspsub_textWindowState.unk6 = 0x7C15;
    dspsub_textWindowState.font = dspsub_defaultFont;
    dspsub_textWindowState.unk4 = y + 1;
    dspsub_DrawGlyphStream(5);
#else
    dspsub_textWindowState.unk6 = 0x7B92;
    dspsub_textWindowState.font = dspsub_defaultFont;
#ifdef VERSION_EU
    dspsub_textWindowState.unk4 = y + 1;
#else
    dspsub_textWindowState.unk4 = y;
#endif
    dspsub_DrawGlyphStream(5, 0);
#endif
}

extern void **dspsub_mapModePtr;

/* Select the indexed message and open its text window. */
void dspsub_OpenIndexedMessage(D3Ctx *ctx, s32 category, s32 index) {
#ifdef VERSION_JP
    s32 stage;
    s16 y;
    u32 mode;

    if (category == 5) {
        dspsub_textWindowState.x = 0x96;
    } else {
        dspsub_textWindowState.x = 0x86;
    }
    stage = g_Stage;
    dspsub_textWindowState.y = 0x18;
    if (stage == 0xE) {
        dspsub_textWindowState.msg = ((void ***)dspsub_indexedMsgByArea)[0][g_Area];
    } else {
        dspsub_textWindowState.msg = dspsub_indexedMsgTable[category][index];
    }
    mode = dspsub_textWindowState.mode;
    if (mode == 0xC) {
        /* Reuse the mode temporary for the alternate table address. */
        mode = (u32)dspsub_mapModePtr;
        dspsub_textWindowState.msg = ((void **)mode)[2];
    }
    y = ctx->page;
    dspsub_textWindowState.unk6 = 0x7C15;
    dspsub_textWindowState.font = dspsub_defaultFont;
    dspsub_textWindowState.unk4 = y + 1;
    dspsub_DrawGlyphStream(5);
#else
    s32 stage = g_Stage;
    s16 y;
    u32 mode;

    dspsub_textWindowState.x = 0x10;
#ifdef VERSION_EU
    dspsub_textWindowState.y = 0xE8;
#else
    dspsub_textWindowState.y = 0xC8;
#endif
    if (stage == 0xE) {
        dspsub_textWindowState.msg = dspsub_indexedMsgByArea[g_Area];
    } else {
        dspsub_textWindowState.msg = dspsub_indexedMsgTable[category][index];
    }
    mode = dspsub_textWindowState.mode;
    if (mode == 0xC) {
        /* Reuse the mode temporary for the alternate table address. */
        mode = (u32)dspsub_mapModePtr;
        dspsub_textWindowState.msg = ((void **)mode)[2];
    }
    y = ctx->page;
    dspsub_textWindowState.unk6 = 0x7B92;
    dspsub_textWindowState.font = dspsub_defaultFont;
#ifdef VERSION_EU
    dspsub_textWindowState.unk4 = y + 1;
#else
    dspsub_textWindowState.unk4 = y;
#endif
    dspsub_DrawGlyphStream(5, 0);
#endif
}
