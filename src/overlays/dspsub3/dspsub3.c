#include "common.h"

#include "dspsub_ctx.h"

#ifndef VERSION_JP
/* Apply the requested player preset. */
void dspsub3_ApplyPlayerPreset(void) {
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
void dspsub3_RestoreSettings(void) {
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

extern u8 dspsub3_menuCategories[], dspsub3_menuItemIds[], dspsub3_menuItemList[];
extern u8 dspsub3_menuSortOrder[][5];

/* Supply this overlay's item tables and preset functions. */
#define MENU_SORT_ORDER dspsub3_menuSortOrder
#define MENU_CATEGORIES dspsub3_menuCategories
#define MENU_ITEM_IDS dspsub3_menuItemIds
#define MENU_LIST dspsub3_menuItemList
#define MENU_APPLY_PRESET dspsub3_ApplyPlayerPreset
#define MENU_RESTORE_SETTINGS dspsub3_RestoreSettings

/* Apply the selected item's effect and return the menu transition. */
s32 dspsub3_ApplyItemEffect(s32 item) {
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
extern u8 *dspsub3_jpColTableA[];
extern u8 *dspsub3_jpColTableB[];
extern u8 dspsub3_cursorColPos, dspsub3_cursorRowPos;

/* Resolve the warp destination stage and area, accounting for cleared curses. */
void dspsub3_ResolveWarpDest(s32 column, s32 row) {
    u8 *table = dspsub3_jpColTableA[column];

    switch (column) {
    case 1:
        if (g_EvilPigsDefeated & 1) {
            table = dspsub3_jpColTableB[column];
        }
        break;
    case 3:
        if (row == 1) {
            if (g_EvilPigsDefeated & 4) {
                table = dspsub3_jpColTableB[column];
            }
        } else {
            if (g_EvilPigsDefeated & 2) {
                table = dspsub3_jpColTableB[column];
            }
        }
        break;
    case 4:
        if (g_EvilPigsDefeated & 0x10) {
            table = dspsub3_jpColTableB[column];
        }
        break;
    case 5:
        if (g_EvilPigsDefeated & 8) {
            table = dspsub3_jpColTableB[column];
        }
        break;
    case 6:
        if (g_EvilPigsDefeated & 0x20) {
            table = dspsub3_jpColTableB[column];
        }
        break;
    case 7:
        if (g_EvilPigsDefeated & 0x80) {
            table = dspsub3_jpColTableB[column];
        }
        break;
    case 8:
        if (g_EvilPigsDefeated & 0x40) {
            table = dspsub3_jpColTableB[column];
        }
        break;
    }
    table += row * 2;
    dspsub3_cursorColPos = table[0];
    dspsub3_cursorRowPos = table[1];
}
#endif

typedef struct {
    s16 x, y, page, clut;
    void *frame;
    void *unkC;
    void *entry;
    void *font;
} D3Draw;

extern D3Draw dspsub3_textDrawCtx;
/* Use individual draw fields and halfword reads to keep each store before
   the next record field is loaded, including the signed frame index. */
extern s16 dspsub3_textDrawY, dspsub3_textDrawPage, dspsub3_textDrawClut;
extern void *dspsub3_textDrawFont;
extern void *dspsub3_menuLabelEntries[];
extern u8 dspsub3_defaultFont[];
#ifdef VERSION_JP
void dspsub3_DrawGlyphStream(s32);
#else
void dspsub3_DrawGlyphStream(s32, s32);
#endif
void dspsub3_DrawFrameSprites(s32 layer);
#ifndef VERSION_JP
void dspsub3_DrawFrameQuads(s32 layer);
#endif

/* Draw the enabled menu entries in two columns. */
void dspsub3_DrawMenuEntries(D3Ctx *ctx) {
    s32 index;

    if (g_AbilityFlags & 0x40) {
#ifdef VERSION_JP
        dspsub3_textDrawCtx.x = 176;
        dspsub3_textDrawCtx.y = 96;
        dspsub3_textDrawCtx.page = ctx->page + 1;
        dspsub3_textDrawCtx.clut = 0x7C15;
        dspsub3_textDrawCtx.entry = dspsub3_menuLabelEntries[1];
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
        dspsub3_DrawGlyphStream(5);
#else
#ifdef VERSION_EU_SLOT_2
        dspsub3_textDrawCtx.x = 80;
        dspsub3_textDrawCtx.y = 168;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU_SLOT_4)
        dspsub3_textDrawCtx.x = 112;
        dspsub3_textDrawCtx.y = 152;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU)
        dspsub3_textDrawCtx.x = 96;
        dspsub3_textDrawCtx.y = 152;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#else
        dspsub3_textDrawCtx.x = 96;
        dspsub3_textDrawCtx.y = 136;
        dspsub3_textDrawCtx.page = ctx->page;
#endif
        dspsub3_textDrawCtx.clut = 0x7C15;
        dspsub3_textDrawCtx.entry = dspsub3_menuLabelEntries[1];
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
        dspsub3_DrawGlyphStream(5, 1);
#endif
    }
    index = g_EvBeginnersDwarfLang;
    if (index >= 2) {
#ifdef VERSION_JP
        dspsub3_textDrawCtx.x = 176;
        dspsub3_textDrawCtx.y = 111;
        dspsub3_textDrawCtx.page = ctx->page + 1;
        dspsub3_textDrawCtx.clut = 0x7C15;
        if (index == 255) {
            index = 5;
        }
        dspsub3_textDrawCtx.entry = dspsub3_menuLabelEntries[index];
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
        dspsub3_DrawGlyphStream(5);
#else
#ifdef VERSION_EU_SLOT_2
        dspsub3_textDrawCtx.x = 112;
        dspsub3_textDrawCtx.y = 152;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU_SLOT_4)
        dspsub3_textDrawCtx.x = 112;
        dspsub3_textDrawCtx.y = 168;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU)
        dspsub3_textDrawCtx.x = 96;
        dspsub3_textDrawCtx.y = 168;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#else
        dspsub3_textDrawCtx.x = 96;
        dspsub3_textDrawCtx.y = 152;
        dspsub3_textDrawCtx.page = ctx->page;
#endif
        dspsub3_textDrawCtx.clut = 0x7C15;
        if (index == 255) {
            index = 5;
        }
        dspsub3_textDrawCtx.entry = dspsub3_menuLabelEntries[index];
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
        dspsub3_DrawGlyphStream(5, 1);
#endif
    }
    if (g_EvICantSwim == 255) {
#ifdef VERSION_JP
        dspsub3_textDrawCtx.x = 176;
        dspsub3_textDrawCtx.y = 126;
        dspsub3_textDrawCtx.page = ctx->page + 1;
        dspsub3_textDrawCtx.clut = 0x7C15;
        dspsub3_textDrawCtx.entry = dspsub3_menuLabelEntries[6];
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
        dspsub3_DrawGlyphStream(5);
#else
#ifdef VERSION_EU_SLOT_2
        dspsub3_textDrawCtx.x = 232;
        dspsub3_textDrawCtx.y = 168;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU)
        dspsub3_textDrawCtx.x = 240;
        dspsub3_textDrawCtx.y = 152;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#else
        dspsub3_textDrawCtx.x = 240;
        dspsub3_textDrawCtx.y = 136;
        dspsub3_textDrawCtx.page = ctx->page;
#endif
        dspsub3_textDrawCtx.clut = 0x7C15;
        dspsub3_textDrawCtx.entry = dspsub3_menuLabelEntries[6];
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
        dspsub3_DrawGlyphStream(5, 1);
#endif
    }
    if (g_EvWhatsUnderwater == 255) {
#ifdef VERSION_JP
        dspsub3_textDrawCtx.x = 176;
        dspsub3_textDrawCtx.y = 141;
        dspsub3_textDrawCtx.page = ctx->page + 1;
        dspsub3_textDrawCtx.clut = 0x7C15;
        dspsub3_textDrawCtx.entry = dspsub3_menuLabelEntries[7];
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
        dspsub3_DrawGlyphStream(5);
#else
#ifdef VERSION_EU_SLOT_2
        dspsub3_textDrawCtx.x = 232;
        dspsub3_textDrawCtx.y = 152;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#elif defined(VERSION_EU)
        dspsub3_textDrawCtx.x = 240;
        dspsub3_textDrawCtx.y = 168;
        dspsub3_textDrawCtx.page = ctx->page + 1;
#else
        dspsub3_textDrawCtx.x = 240;
        dspsub3_textDrawCtx.y = 152;
        dspsub3_textDrawCtx.page = ctx->page;
#endif
        dspsub3_textDrawCtx.clut = 0x7C15;
        dspsub3_textDrawCtx.entry = dspsub3_menuLabelEntries[7];
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
        dspsub3_DrawGlyphStream(5, 1);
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
} D3Sprite;

#ifndef VERSION_JP
/* Draw up to eight digits and the translucent sprite parts at their origin. */
void dspsub3_DrawDigits(u8 *ctx, s16 x, s16 y) {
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
        D3Sprite *sprite = (D3Sprite *)sp_NextPrim;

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

typedef struct {
    s16 x, y, page, index;
} D3Position;

extern void *dspsub3_textFrameViews[];
extern D3Position dspsub3_tabPosA[], dspsub3_tabPosB[], dspsub3_tabPosC[], dspsub3_tabPosD[];
extern s16 dspsub3_menuIconFrames[][12];

/* Draw menu frames. The caller must supply mode 0 through 3 or 7.
   The main dispatcher selects this overlay for mode 7. */
void dspsub3_DrawMenuFrames(D3Ctx *ctx) {
    D3Position *p;
    s16 frame;

    switch (ctx->cursorCol) {
    case 0:
    case 1:
    case 2:
        p = dspsub3_tabPosA;
        break;
    case 3:
        p = dspsub3_tabPosC;
        break;
    case 7:
        p = dspsub3_tabPosB;
        break;
    }
    while (p->x != -1) {
#ifdef VERSION_JP
        dspsub3_textDrawCtx.x = p->x;
        dspsub3_textDrawCtx.y = p->y;
        dspsub3_textDrawCtx.page = ctx->page + p->page;
        dspsub3_textDrawCtx.clut = 0x7C15;
        frame = dspsub3_menuIconFrames[ctx->cursorCol][p->index];
        if (frame != -1) {
            dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[4])[frame];
            dspsub3_DrawFrameSprites(1);
            if (p->index == ctx->cursorRow) {
                dspsub3_textDrawCtx.x = p->x - 10;
                dspsub3_textDrawCtx.y = p->y - 5;
                dspsub3_textDrawCtx.page = ctx->page;
                dspsub3_textDrawCtx.clut = 0x79D2;
                dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[0])[5];
                dspsub3_DrawFrameSprites(1);
                if (ctx->cursorCol == 3) {
                    dspsub3_textDrawCtx.x = p->x + 22;
                } else {
                    dspsub3_textDrawCtx.x = p->x + 30;
                }
                dspsub3_textDrawCtx.y = p->y - 5;
                dspsub3_textDrawCtx.page = ctx->page;
                dspsub3_textDrawCtx.clut = 0x7A12;
                dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[0])[6];
                dspsub3_DrawFrameSprites(1);
            }
        }
#else
        dspsub3_textDrawCtx.x = p->x;
        dspsub3_textDrawCtx.y = p->y;
        dspsub3_textDrawCtx.page = ctx->page + p->page;
        frame = dspsub3_menuIconFrames[ctx->cursorCol][p->index];
        if (frame != -1) {
            if (p->index < 4) {
                if (p->index == ctx->cursorRow) {
                    dspsub3_textDrawCtx.clut = 0xF912;
                    dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[0])[7];
                    dspsub3_DrawFrameSprites(2);
                    dspsub3_textDrawCtx.clut = 0x7BD2;
                } else {
                    dspsub3_textDrawCtx.clut = 0x7912;
                }
            } else if (p->index == ctx->cursorRow) {
                dspsub3_textDrawCtx.clut = 0x7F52;
            } else if ((p->index == 4 && ctx->cursorCol == 1) ||
                       (p->index == 5 && ctx->cursorCol == 2) ||
                       (p->index == 6 && ctx->cursorCol == 0) ||
                       (p->index == 7 && ctx->cursorCol == 3) ||
                       (p->index == 4 && ctx->cursorCol == 7)) {
                dspsub3_textDrawCtx.clut = 0x7F92;
            } else {
                dspsub3_textDrawCtx.clut = 0x7852;
            }
            if (p->x == -2) {
                p = dspsub3_tabPosD;
                dspsub3_textDrawCtx.x = p->x;
                dspsub3_textDrawCtx.y = p->y;
                dspsub3_textDrawCtx.page = ctx->page + p->page;
                dspsub3_textDrawCtx.frame = dspsub3_textFrameViews[0];
                dspsub3_DrawFrameQuads(1);
                p++;
                dspsub3_textDrawCtx.x = p->x;
                dspsub3_textDrawCtx.y = p->y;
                dspsub3_textDrawCtx.page = ctx->page + p->page;
                dspsub3_textDrawCtx.frame = dspsub3_textFrameViews[1];
                dspsub3_DrawFrameQuads(1);
            } else {
                dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[0])[frame];
                dspsub3_DrawFrameSprites(1);
            }
        }
#endif
        p++;
    }
}

extern D3Position dspsub3_eventListPos[];
extern u8 dspsub3_itemGridSlots[];

/* Draw icons for completed entries with their individual palettes. */
void dspsub3_DrawCompletedIcons(D3Ctx *ctx) {
    D3Position *p = dspsub3_eventListPos;
    s32 index;
    s16 frame;

    for (; p->x != -1; p++) {
        dspsub3_textDrawCtx.x = p->x;
        dspsub3_textDrawCtx.y = p->y;
        dspsub3_textDrawCtx.page = ctx->page + p->page + 2;
#ifdef VERSION_EU
        index = dspsub3_itemGridSlots[ctx->pad14 * 10 + p->index] - 1;
#elif defined(VERSION_JP)
        index = dspsub3_itemGridSlots[ctx->pad14 * 16 + p->index] - 1;
#else
        index = dspsub3_itemGridSlots[ctx->pad14 * 8 + p->index] - 1;
#endif
        frame = index;
        if (index < 255) {
            switch (index) {
            case 86:
                dspsub3_textDrawClut = 0x7D12;
                break;
            case 87:
                dspsub3_textDrawClut = 0x7D52;
                break;
            case 88:
                dspsub3_textDrawClut = 0x7D92;
                break;
            case 116:
                dspsub3_textDrawClut = 0x7DD2;
                break;
            case 151:
                dspsub3_textDrawClut = 0x7A93;
                break;
            case 157:
                dspsub3_textDrawClut = 0x7AD3;
                break;
            case 159:
                dspsub3_textDrawClut = 0x7B13;
                break;
            case 164:
                dspsub3_textDrawClut = 0x7B53;
                break;
            default:
                dspsub3_textDrawClut = 0;
                break;
            }
            if (frame < 0) {
                frame = 0;
            }
            if (g_EventFlags[frame] == 255) {
                dspsub3_textDrawFont = ((void **)ctx->handlers[7])[frame];
                dspsub3_DrawFrameSprites(1);
            }
        }
    }
}

extern void *dspsub3_textDrawEntry; /* dspsub3_textDrawCtx.entry, stored independently of the font. */
extern void *dspsub3_eventNameTable[], *dspsub3_unknownEventName;

/* Draw a page of entries and highlight the selected row with a green tile. */
void dspsub3_DrawEntryPage(D3Ctx *ctx) {
    D3Position *p = dspsub3_eventListPos;
    STile *tile = SCR;
    STile *prim;
    s16 index;
    void *entry;

    for (; p->x != -1; p++) {
        dspsub3_textDrawCtx.x = p->x + 20;
#ifdef VERSION_JP
        dspsub3_textDrawCtx.y = p->y - 3;
        dspsub3_textDrawCtx.page = ctx->page + p->page;
        index = dspsub3_itemGridSlots[ctx->pad14 * 16 + p->index] - 1;
#elif defined(VERSION_EU)
        dspsub3_textDrawCtx.y = p->y - 8;
        dspsub3_textDrawCtx.page = ctx->page + p->page;
        index = dspsub3_itemGridSlots[ctx->pad14 * 10 + p->index] - 1;
#else
        dspsub3_textDrawCtx.y = p->y - 8;
        dspsub3_textDrawCtx.page = ctx->page;
        index = dspsub3_itemGridSlots[ctx->pad14 * 8 + p->index] - 1;
#endif
        if (!g_EventFlags[index] || g_EventFlags[index] == 255) {
            dspsub3_textDrawCtx.clut = 0x7C15;
        } else {
            dspsub3_textDrawCtx.clut = 0x7C55;
        }
        entry = g_EventFlags[index] ? dspsub3_eventNameTable[index] : dspsub3_unknownEventName;
        dspsub3_textDrawEntry = entry;
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
#ifdef VERSION_JP
        dspsub3_DrawGlyphStream(5);
        if (ctx->selectedIndex == ctx->pad14 * 16 + p->index) {
            tile->len = 3;
            tile->code = 0x60;
            tile->r0 = 0;
            tile->g0 = 255;
            tile->b0 = 0;
            tile->w = 154;
            tile->h = 18;
            tile->code |= 2;
            tile->x0 = dspsub3_textDrawCtx.x - 32;
            tile->y0 = dspsub3_textDrawCtx.y - 6;
            prim = (STile *)sp_NextPrim;
            *prim = *tile;
            prim->addr = ((STile *)(sp_CurFrameBuffer + 24))->addr;
            ((STile *)(sp_CurFrameBuffer + 24))->addr = (u32)prim;
            sp_NextPrim += sizeof(*prim);
        }
#else
        dspsub3_DrawGlyphStream(5, 1);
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
            tile->x0 = dspsub3_textDrawCtx.x - 32;
            tile->y0 = dspsub3_textDrawCtx.y - 1;
            prim = (STile *)sp_NextPrim;
            *prim = *tile;
            prim->addr = ((STile *)(sp_CurFrameBuffer + 24))->addr;
            ((STile *)(sp_CurFrameBuffer + 24))->addr = (u32)prim;
            sp_NextPrim += sizeof(*prim);
        }
#endif
    }
}

/* Count full and nonempty entries, excluding index 18. */
void dspsub3_CountEntries(D3Ctx *ctx) {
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
        s16 tens;
        digits[0] = count / 100 % 10;
        tens = count / 10 % 10;
        digits[2] = count % 10;
        digits[1] = tens;
        d = digits;
        i = 0;
        row = (void *)&dspsub3_textDrawCtx.y;
        for (; i < 3; i++) {
            dspsub3_textDrawCtx.x = 8 + i * 10;
            row->y = y;
            dspsub3_textDrawPage = ctx->page;
            row->clut = 0x7C15;
            dspsub3_textDrawFont = ((void **)ctx->handlers[5])[*d++];
            dspsub3_DrawFrameSprites(1);
        }
    }
#ifdef VERSION_JP
    dspsub3_textDrawCtx.x = 38;
    dspsub3_textDrawY = 48;
#else
    dspsub3_textDrawCtx.x = 32;
    dspsub3_textDrawY = 200;
#endif
    /* Read the raw halfword after writing the separator position. */
    dspsub3_textDrawPage = *(u16 *)&ctx->page;
    dspsub3_textDrawClut = 0x7C15;
    dspsub3_textDrawFont = (*(void ***)&ctx->handlers[4])[24];
    dspsub3_DrawFrameSprites(1);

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
        s16 tens;
        digits[0] = count / 100 % 10;
        tens = count / 10 % 10;
        digits[2] = count % 10;
        digits[1] = tens;
        d = digits;
        i = 0;
        row = (void *)&dspsub3_textDrawCtx.y;
        for (; i < 3; i++) {
#ifdef VERSION_JP
            dspsub3_textDrawCtx.x = 48 + i * 10;
#else
            dspsub3_textDrawCtx.x = 40 + i * 10;
#endif
            row->y = y;
            dspsub3_textDrawPage = ctx->page;
            row->clut = 0x7C15;
            dspsub3_textDrawFont = ((void **)ctx->handlers[5])[*d++];
            dspsub3_DrawFrameSprites(1);
        }
    }
}

extern D3Position dspsub3_itemListPos[];
extern u8 dspsub3_itemNameIndices[], dspsub3_itemIconCluts[];
void dspsub3_DrawItemIcon(s32 item, s32 selected, s32 marked, s32 row);

/* Draw the current page of item icons and mark active items. */
void dspsub3_DrawItemIconPage(D3Ctx *ctx) {
    D3Position *p = dspsub3_itemListPos;
    s16 index;
    s32 selected, marked;

    for (; p->x != -1; p++) {
        dspsub3_textDrawCtx.x = p->x;
        dspsub3_textDrawCtx.y = p->y;
        dspsub3_textDrawCtx.frame = g_MenuItemIconFrame;
        dspsub3_textDrawCtx.page = ctx->page + 2;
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
            switch (dspsub3_menuItemList[index]) {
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
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 && g_GameState.equippedWeapon == 0) {
                    marked = 1;
                }
                break;
            case 33:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 && g_GameState.equippedWeapon == 8) {
                    marked = 1;
                }
                break;
            case 34:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 && g_GameState.equippedWeapon == 9) {
                    marked = 1;
                }
                break;
            case 21:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 && g_GameState.equippedWeapon == 5) {
                    marked = 1;
                }
                break;
            case 22:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 && g_GameState.equippedWeapon == 6) {
                    marked = 1;
                }
                break;
            case 23:
                if (g_GameState.playerOutfit != 1 && g_GameState.playerOutfit != 2 && g_GameState.equippedWeapon == 7) {
                    marked = 1;
                }
                break;
            }
            dspsub3_DrawItemIcon(dspsub3_menuItemList[index], selected, marked, ctx->cursorRow);
        }
    }
}

extern void *dspsub3_itemNameTable[];

/* Draw item names and append counts for entries whose high flag is set. */
void dspsub3_DrawItemNames(D3Ctx *ctx) {
    /* Keep a single record pointer for the sentinel, position and index. */
    register D3Position *p __asm__("s3") = dspsub3_itemListPos;
    s32 index, count;

    for (; p->x != -1; p++) {
        dspsub3_textDrawCtx.x = p->x + 24;
#ifdef VERSION_JP
        dspsub3_textDrawCtx.y = p->y + 5;
        dspsub3_textDrawCtx.page = ctx->page + 1;
        index = ctx->pad14 * 16 + p->index;
#elif defined(VERSION_EU)
        dspsub3_textDrawCtx.y = p->y;
        dspsub3_textDrawCtx.page = ctx->page + 1;
        index = ctx->pad14 * 10 + p->index;
#else
        dspsub3_textDrawCtx.y = p->y;
        dspsub3_textDrawCtx.page = ctx->page;
        index = ctx->pad14 * 8 + p->index;
#endif
        if (index < g_InventoryTotal) {
            dspsub3_textDrawCtx.entry = dspsub3_itemNameTable[dspsub3_itemNameIndices[dspsub3_menuItemList[index]]];
            dspsub3_textDrawCtx.font = dspsub3_defaultFont;
            if (index == ctx->selectedIndex) {
                dspsub3_textDrawCtx.clut = 0x7C15;
            } else {
                dspsub3_textDrawCtx.clut = (((dspsub3_itemIconCluts[dspsub3_menuItemList[index]] & 0x7F) + 496) << 6) | 0x15;
            }
#ifdef VERSION_JP
            dspsub3_DrawGlyphStream(5);
            count = g_InventoryCounts[dspsub3_menuItemList[index]];
            if (dspsub3_itemIconCluts[dspsub3_menuItemList[index]] & 0x80) {
                dspsub3_textDrawCtx.x += 88;
                dspsub3_textDrawCtx.y += 10;
#else
            dspsub3_DrawGlyphStream(5, 1);
            count = g_InventoryCounts[dspsub3_menuItemList[index]];
            if (dspsub3_itemIconCluts[dspsub3_menuItemList[index]] & 0x80) {
                dspsub3_textDrawCtx.x += 176;
                dspsub3_textDrawCtx.y += 16;
#endif
                dspsub3_textDrawCtx.page = ctx->page;
                dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[10];
                dspsub3_DrawFrameSprites(1);
#ifdef VERSION_JP
                if (count >= 10) {
                    dspsub3_textDrawCtx.x += 10;
                    dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[count / 10 % 10];
                    dspsub3_DrawFrameSprites(1);
                }
#else
                dspsub3_textDrawCtx.x += 10;
                if (count >= 10) {
                    dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[count / 10 % 10];
                    dspsub3_DrawFrameSprites(1);
                }
#endif
                dspsub3_textDrawCtx.x += 10;
                dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[count % 10];
                dspsub3_DrawFrameSprites(1);
            }
        }
    }
}

extern D3Position dspsub3_pageIconList[], dspsub3_pageIconPosB[];

/* Draw the current and total page numbers among the fixed menu icons. */
void dspsub3_DrawPageNumbers(D3Ctx *ctx, s32 total) {
    D3Position *pos;
    s32 digit;

    for (pos = dspsub3_pageIconList; pos->x != -1; pos++) {
        dspsub3_textDrawCtx.x = pos->x;
        dspsub3_textDrawCtx.y = pos->y;
        dspsub3_textDrawCtx.page = ctx->page + pos->page;
        dspsub3_textDrawCtx.clut = 0x7C15;
        switch (pos->index) {
        case -1:
            digit = (ctx->pad14 + 1) / 10;
            if (digit == 0) {
                continue;
            }
            dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[digit];
            dspsub3_DrawFrameSprites(1);
            break;
        case -2:
            digit = (ctx->pad14 + 1) % 10;
            dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[digit];
            dspsub3_DrawFrameSprites(1);
            break;
        case -3:
            digit = total / 10;
            if (digit == 0) {
                continue;
            }
            dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[digit];
            dspsub3_DrawFrameSprites(1);
            break;
        case -4:
            digit = total % 10;
            dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[digit];
            dspsub3_DrawFrameSprites(1);
            break;
        default:
            dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[4])[pos->index];
            dspsub3_DrawFrameSprites(1);
            break;
        }
    }
}

/* Draw the slot icon and its completion percentage through the tens place. */
void dspsub3_DrawSlotPercent(D3Ctx *ctx, s32 slot) {
    D3Position *pos = &dspsub3_pageIconPosB[slot];
    s32 percent;
    s16 offset;

    dspsub3_textDrawCtx.x = pos->x;
    dspsub3_textDrawCtx.y = pos->y;
    dspsub3_textDrawCtx.page = ctx->page + pos->page;
    dspsub3_textDrawCtx.clut = 0x7C15;
    dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[4])[pos->index];
    dspsub3_DrawFrameSprites(1);
    percent = (60 - g_GemExp[slot]) * 100 / 60;
    offset = 0;
    if (percent == 100) {
#ifdef VERSION_JP
        dspsub3_textDrawCtx.x = pos->x + 30;
#else
        dspsub3_textDrawCtx.x = pos->x + 38;
#endif
        dspsub3_textDrawCtx.y = pos->y;
        dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[1];
        dspsub3_DrawFrameSprites(1);
        offset = 8;
    }
#ifdef VERSION_JP
    if (percent >= 10) {
        dspsub3_textDrawCtx.x = pos->x + (s16)(offset + 30);
        dspsub3_textDrawCtx.y = pos->y;
        dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[percent / 10 % 10];
        dspsub3_DrawFrameSprites(1);
    }
    dspsub3_textDrawCtx.x = pos->x + (s16)(offset + 40);
    dspsub3_textDrawCtx.y = pos->y;
    dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[percent % 10];
    dspsub3_DrawFrameSprites(1);
#else
    dspsub3_textDrawCtx.x = pos->x + (s16)(offset + 38);
    dspsub3_textDrawCtx.y = pos->y;
    dspsub3_textDrawCtx.frame = ((void **)ctx->handlers[5])[percent / 10 % 10];
    dspsub3_DrawFrameSprites(1);
#endif
}

/* Draw the frame parts as sprites, applying the requested palette. */
void dspsub3_DrawFrameSprites(s32 layer) {
    D3Sprite *q = (D3Sprite *)SCR;
    D3Sprite *prim;
    s32 *remaining = (s32 *)(q + 1);
    u16 index = *(u16 *)dspsub3_textDrawCtx.frame;
    s16 *header = (s16 *)sp_UiSpriteModels[0] + index * 2;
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
        if (dspsub3_textDrawCtx.clut & 0x80) {
#else
        if (dspsub3_textDrawCtx.clut & 0x8000) {
#endif
            q->code |= 2;
        } else {
            q->code &= ~2;
        }
        q->x = dspsub3_textDrawCtx.x + (s8)part[14];
        q->y = dspsub3_textDrawCtx.y + (s8)part[15];
        q->u = part[0];
        q->v = part[1];
        q->w = part[10];
        q->h = part[11];
#ifdef VERSION_JP
        if (dspsub3_textDrawCtx.clut & 0x7F) {
#else
        if (dspsub3_textDrawCtx.clut & 0x7FFF) {
#endif
            q->clut = dspsub3_textDrawCtx.clut;
        } else {
            q->clut = *(u16 *)(part + 2);
        }
        prim = (D3Sprite *)sp_NextPrim;
        *prim = *q;
        prim->addr = ((STile *)(sp_CurFrameBuffer + layer * 4 + 16))->addr;
        ((STile *)(sp_CurFrameBuffer + layer * 4 + 16))->addr = (u32)prim;
        sp_NextPrim += sizeof(*prim);
        part += 16;
    } while (--*remaining);
    Gfx_AddDrawMode(dspsub3_textDrawCtx.page, layer + 4);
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
} D3Quad;

/* Draw the frame parts as textured quads, applying the requested palette. */
void dspsub3_DrawFrameQuads(s32 layer) {
    D3Quad *q = (D3Quad *)SCR;
    D3Quad *prim;
    s32 *remaining = (s32 *)(q + 1);
    u16 index = *(u16 *)dspsub3_textDrawCtx.frame;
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
        if (dspsub3_textDrawCtx.clut & 0x80) {
            q->code |= 2;
        } else {
            q->code &= ~2;
        }
        q->x0 = dspsub3_textDrawCtx.x + (s8)part[14];
        q->y0 = dspsub3_textDrawCtx.y + (s8)part[15];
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
        q->page = dspsub3_textDrawCtx.page;
        if (dspsub3_textDrawCtx.clut & 0x7F) {
            q->clut = dspsub3_textDrawCtx.clut;
        } else {
            q->clut = *(u16 *)(part + 2);
        }
        prim = (D3Quad *)sp_NextPrim;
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
} D3ItemTest;

extern u8 dspsub3_itemIconClutOffsets[], dspsub3_itemTestIndex[];
extern D3ItemTest *dspsub3_itemTestLists[];
extern s32 (*dspsub3_itemTestFuncs[])(s32, s32, s32);

/* Draw an item icon, optional marker and the selection highlight. */
void dspsub3_DrawItemIcon(s32 item, s32 selected, s32 marked, s32 row) {
    D3Sprite *sprite = (D3Sprite *)SCR;
    STile *tile = (STile *)(sprite + 1);
    u16 *index = (u16 *)(tile + 1);
    D3Sprite *prim;
    STile *highlight;
    register u8 *part asm("a1");
    D3ItemTest *start, *test;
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
    sprite->x = dspsub3_textDrawCtx.x;
    sprite->y = dspsub3_textDrawCtx.y;
    sprite->u = item % 15 * 16 + 8;
    sprite->v = item / 15 * 16 + 8;
    sprite->clut = ((dspsub3_itemIconClutOffsets[item] + 480) << 6) | 0x13;
    prim = (D3Sprite *)sp_NextPrim;
    *prim = *sprite;
    prim->addr = ((STile *)(sp_CurFrameBuffer + 20))->addr;
    ((STile *)(sp_CurFrameBuffer + 20))->addr = (u32)prim;
    sp_NextPrim += sizeof(*prim);
    Gfx_AddDrawMode(dspsub3_textDrawCtx.page, 5);
    if (marked) {
        /* Keep the frame store between bank reads and reuse the bank register for part. */
        register u16 frame asm("a0") = *(volatile u16 *)dspsub3_textDrawFont;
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
        sprite->x = dspsub3_textDrawCtx.x + (s8)part[14] - 4;
        sprite->y = dspsub3_textDrawCtx.y + (s8)part[15] + 8;
        sprite->u = part[0];
        sprite->v = part[1];
        sprite->w = part[10];
        sprite->h = part[11];
        sprite->clut = 0x78D7;
        prim = (D3Sprite *)sp_NextPrim;
        *prim = *sprite;
        prim->addr = ((STile *)(sp_CurFrameBuffer + 20))->addr;
        ((STile *)(sp_CurFrameBuffer + 20))->addr = (u32)prim;
        sp_NextPrim += sizeof(*prim);
        dspsub3_textDrawCtx.page = 21;
        Gfx_AddDrawMode(21, 5);
    }
    if (selected) {
        tile->len = 3;
        tile->code = 0x60;
        tile->r0 = 0;
        tile->g0 = 255;
        tile->b0 = 0;
        if (!row) {
            test = start = dspsub3_itemTestLists[dspsub3_itemTestIndex[item]];
            for (;;) {
                active = dspsub3_itemTestFuncs[test->test](test->value, test->arg1, test->arg2);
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
        tile->x0 = dspsub3_textDrawCtx.x - 1;
        tile->y0 = dspsub3_textDrawCtx.y - 1;
        highlight = (STile *)sp_NextPrim;
        *highlight = *tile;
        highlight->addr = ((STile *)(sp_CurFrameBuffer + 24))->addr;
        ((STile *)(sp_CurFrameBuffer + 24))->addr = (u32)highlight;
        sp_NextPrim += sizeof(*highlight);
    }
}

typedef struct {
    u8 u, v, w, h, offset;
} D3Glyph;

/* Draw a glyph stream, optionally advancing to a new line on command. */
#ifdef VERSION_JP
void dspsub3_DrawGlyphStream(s32 layer) {
#else
void dspsub3_DrawGlyphStream(s32 layer, s32 lines) {
#endif
    DrawEnvBuf env;
    D3Glyph glyph;
    D3Sprite *sprite = (D3Sprite *)SCR;
    D3Sprite *prim;
    s16 *stream;
    s16 x, y;
    D3Glyph *font;
    s16 cmd;

    GetDrawEnv(&env);
    Gfx_AddDrawMode((u16)env.tpage, layer);
    stream = dspsub3_textDrawCtx.entry;
    x = dspsub3_textDrawCtx.x;
    y = dspsub3_textDrawCtx.y;
    font = dspsub3_textDrawCtx.font;
    while ((cmd = *stream++) != -1) {
        switch (cmd) {
        case -6:
            stream += 3;
            break;
        case -3:
#ifdef VERSION_JP
            x = dspsub3_textDrawCtx.x;
            y += 8;
#else
            if (lines) {
                x = dspsub3_textDrawCtx.x;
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
                /* Repeat the X assignment to preserve the coordinate registers. */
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
            sprite->clut = dspsub3_textDrawCtx.clut;
            prim = (D3Sprite *)sp_NextPrim;
            *prim = *sprite;
            prim->addr = ((STile *)(sp_CurFrameBuffer + layer * 4))->addr;
            ((STile *)(sp_CurFrameBuffer + layer * 4))->addr = (u32)prim;
            sp_NextPrim += sizeof(*prim);
            break;
        }
    }
    Gfx_AddDrawMode(dspsub3_textDrawCtx.page, layer);
}

extern s16 dspsub3_eventRowIdx, dspsub3_eventRowCount, dspsub3_eventSubRowIdx, dspsub3_eventSubRowCount;
extern s16 dspsub3_eventCategoryIds[], dspsub3_warpSubAreaIds[];
extern void *dspsub3_warpStageNames[], **dspsub3_warpAreaNames[];

typedef struct {
    u8 pad0[8];
    s16 x, y, w, h, unk10;
} D3Window;

/* Draw the active columns with a green tile behind each selected row. */
void dspsub3_DrawColumns(D3Ctx *ctx) {
    /* Preserve the unused stack space before the window. */
    u8 unused[0x60];
    D3Window w;
    STile *tile = (STile *)((u8 *)SCR + 20);
    STile *prim;
    s32 i;
    s16 y;
    D3Window *win;

    for (i = 0; i < dspsub3_eventRowCount; i++) {
        y = i * 16 + 120;
#ifdef VERSION_EU
        dspsub3_textDrawCtx.x = 12;
        dspsub3_textDrawCtx.y = y - dspsub3_eventRowCount * 8 + 6;
#elif defined(VERSION_JP)
        dspsub3_textDrawCtx.x = 44;
        dspsub3_textDrawCtx.y = y - dspsub3_eventRowCount * 8 + 12;
#else
        dspsub3_textDrawCtx.x = 28;
        dspsub3_textDrawCtx.y = y - dspsub3_eventRowCount * 8 + 6;
#endif
        dspsub3_textDrawCtx.page = 2;
        dspsub3_textDrawCtx.clut = 0x7C15;
        dspsub3_textDrawCtx.entry = dspsub3_warpStageNames[dspsub3_eventCategoryIds[i]];
        dspsub3_textDrawCtx.font = dspsub3_defaultFont;
#ifdef VERSION_JP
        dspsub3_DrawGlyphStream(1);
#else
        dspsub3_DrawGlyphStream(1, 1);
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
    y = dspsub3_eventRowIdx * 16 + 120;
    tile->y0 = y - dspsub3_eventRowCount * 8 + 6;
    prim = (STile *)sp_NextPrim;
    *prim = *tile;
    prim->addr = ((STile *)(sp_CurFrameBuffer + 8))->addr;
    ((STile *)(sp_CurFrameBuffer + 8))->addr = (u32)prim;
    sp_NextPrim += sizeof(*prim);
    win = &w;
    w.unk10 = -1;
#ifdef VERSION_EU
    w.x = 8;
    w.y = 120 - dspsub3_eventRowCount * 8;
    w.w = 152;
#elif defined(VERSION_JP)
    w.x = 40;
    w.y = 120 - dspsub3_eventRowCount * 8;
    w.w = 120;
#else
    w.x = 24;
    w.y = 120 - dspsub3_eventRowCount * 8;
    w.w = 136;
#endif
    w.h = dspsub3_eventRowCount * 16 + 12;
    Gfx_DrawWindow(win, 0, 20);

    if (dspsub3_eventSubRowIdx >= 0) {
        for (i = 0; i < dspsub3_eventSubRowCount; i++) {
            y = i * 16 + 120;
            dspsub3_textDrawCtx.x = 164;
#ifdef VERSION_JP
            dspsub3_textDrawCtx.y = y - dspsub3_eventSubRowCount * 8 + 12;
#else
            dspsub3_textDrawCtx.y = y - dspsub3_eventSubRowCount * 8 + 6;
#endif
            dspsub3_textDrawCtx.page = 2;
            dspsub3_textDrawCtx.clut = 0x7C15;
            dspsub3_textDrawCtx.entry = dspsub3_warpAreaNames[dspsub3_eventCategoryIds[dspsub3_eventRowIdx]][dspsub3_warpSubAreaIds[i]];
            dspsub3_textDrawCtx.font = dspsub3_defaultFont;
#ifdef VERSION_JP
            dspsub3_DrawGlyphStream(1);
#else
            dspsub3_DrawGlyphStream(1, 1);
#endif
        }
        tile->len = 3;
        tile->code = 0x60;
        tile->r0 = 0;
        tile->g0 = 255;
        tile->b0 = 0;
        tile->code &= ~2;
        tile->x0 = 164;
        y = dspsub3_eventSubRowIdx * 16 + 120;
        tile->y0 = y - dspsub3_eventSubRowCount * 8 + 6;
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
        win->y = 120 - dspsub3_eventSubRowCount * 8;
#ifdef VERSION_EU
        win->w = 152;
#elif defined(VERSION_JP)
        win->w = 120;
#else
        win->w = 136;
#endif
        win->h = dspsub3_eventSubRowCount * 16 + 12;
        Gfx_DrawWindow(win, 0, 20);
    }
}

typedef struct { s16 x, y, w, h; } D3Rect;
extern u8 dspsub3_menuFontTex[];
extern u8 dspsub3_subMenuHandler0[];
#ifdef VERSION_JP
extern void *dspsub3_jpMenuTableA[];
extern void *dspsub3_jpHandlerList3[];
extern void *dspsub3_jpHandlerList4[];
#endif
extern void *dspsub3_handlerTableView[];
extern void *dspsub3_menuHandlers0[];
extern void *dspsub3_menuHandlers2[];
extern void *dspsub3_menuHandlers1[];
extern u8 dspsub3_menuHandlers5[];
extern u8 dspsub3_menuHandlers6[];
extern u8 dspsub3_menuHandlers7[];

/* Load the menu image, install the data tables and reset the cursor context. */
void dspsub3_MenuInit(D3Ctx *ctx) {
    D3Rect r;

    r.x = 0x120;
    r.y = 0x1E0;
    r.w = 48;
    r.h = 31;
    LoadImage(&r, dspsub3_menuFontTex);
    sp_SubMenuCallback0 = dspsub3_subMenuHandler0;
#ifdef VERSION_JP
    *(void **)((u8 *)ctx + 0x20) = dspsub3_jpMenuTableA;
    ctx->handlers[0] = dspsub3_menuHandlers0;
    ctx->handlers[1] = dspsub3_menuHandlers1;
    ctx->handlers[2] = dspsub3_menuHandlers2;
    ctx->handlers[3] = dspsub3_jpHandlerList3;
    ctx->handlers[4] = dspsub3_jpHandlerList4;
#else
    ctx->handlers[0] = dspsub3_menuHandlers0;
    ctx->handlers[1] = dspsub3_menuHandlers1;
    ctx->handlers[2] = dspsub3_menuHandlers2;
    /* These views of the contiguous pointer tables repeat dspsub3_menuHandlers2 and
       dspsub3_menuHandlers1 without GCC reusing their earlier address loads. */
    ctx->handlers[3] = &dspsub3_textFrameViews[2];
    ctx->handlers[4] = &dspsub3_handlerTableView[18];
#endif
    ctx->handlers[5] = dspsub3_menuHandlers5;
    ctx->handlers[6] = dspsub3_menuHandlers6;
    ctx->handlers[7] = dspsub3_menuHandlers7;
    ctx->page = 1;
    ctx->selectedIndex = -1;
}


/* Cursor up from the bottom row (3) to row 2; returns 1 if it moved. */
s32 dspsub3_CursorUpFromBottom(D3Ctx *c) {
    s16 row = c->cursorRow;

    if (row < 4) {
        if (row < 3) {
            return 0;
        }
        c->cursorRow = 2;
        return 1;
    }
    return 0;
}

/* Move the cursor between rows and return whether the input changed it. */
s32 dspsub3_CursorInput(D3Ctx *c) {
#ifdef VERSION_JP
    /* Preserve the 0x28 stack frame of the JP version. */
    u8 pad[1];
    u16 buttons = sp_PadPressed;
    s32 row;
    s32 adjusted;

    if (buttons & 0x8000) {
        if (c->cursorRow >= 4) {
            row = c->cursorRow -= 8;
check_row:
            if (row < 4) {
                if (row < 3) {
                    adjusted = 0;
                    goto play;
                }
                goto set2;
            }
            goto adj0;
        }
        return 1;
    } else if (buttons & 0x2000) {
        if (c->cursorRow < 4) {
            c->cursorRow += 8;
            if (c->cursorRow >= 8) {
                c->cursorRow = 11;
            }
            row = c->cursorRow;
            goto check_row;
        }
        return 1;
    } else if (buttons & 0x1000) {
        if ((c->cursorRow >= 1 && c->cursorRow < 4) || (c->cursorRow >= 5 && c->cursorRow < 8)) {
            row = --c->cursorRow;
            goto check_row;
        }
        return 1;
    } else if (buttons & 0x4000) {
        if ((c->cursorRow >= 0 && c->cursorRow < 3) || (c->cursorRow >= 4 && c->cursorRow < 7)) {
            row = ++c->cursorRow;
            if (row < 4) {
                if (row < 3) {
                    goto adj0;
                }
set2:
                c->cursorRow = 2;
                adjusted = 1;
                goto play;
            }
adj0:
            adjusted = 0;
play:
            if (!adjusted) {
                Sound_PlayGetChannel(8);
            }
        }
        return 1;
    }
    return 0;
#else
    s16 row = c->cursorRow;

    if (row < 4) {
        u16 buttons = sp_PadPressed;

        if (buttons & 0x10) {
            Sound_PlayGetChannel(8);
            row = --c->cursorRow;
            if (row < 0) {
                c->cursorRow = 8;
            } else if (row < 4) {
                if (row < 3) {
                    return 1;
                }
                c->cursorRow = 2;
            }
            return 1;
        } else if (buttons & 0x40) {
            s32 adjusted;

            if ((u32)row >= 3 && (u16)(row - 4) >= 3) {
                return 1;
            }
            row = c->cursorRow = row + 1;
            if (row < 4) {
                if (row >= 3) {
                    c->cursorRow = 2;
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
    } else if (sp_PadPressed & 0x40) {
        c->cursorRow = 0;
    play_sound:
        Sound_PlayGetChannel(8);
    moved:
        return 1;
    }
    return 0;
#endif
}


/* Handle directional input in the global paged list (8 entries US, 10 EU). */
s32 dspsub3_GlobalListNavigate(D3Ctx *c) {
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
        /* The scalar store keeps the count load after this update. */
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
            /* The scalar store keeps the count load after this update. */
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

/* Handle directional input within a paged list (8 entries US, 10 EU). */
s32 dspsub3_PagedListNavigate(D3Ctx *c, s32 count) {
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
            Sound_PlayGetChannel(8);
            c->selectedIndex -= 10;
        }
        if ((s16)(c->selectedIndex / 10) != c->pad14) {
            c->pad14 = c->selectedIndex / 10;
        }
        return 1;
    } else if (buttons & 0x20) {
        c->selectedIndex += 10;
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
                Sound_PlayGetChannel(8);
                c->selectedIndex -= 8;
            }
#ifdef VERSION_JP
        } else if (buttons & 0x2000) {
#else
        } else if (buttons & 0x20) {
#endif
            c->selectedIndex += 8;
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
} D3Text;

extern u8 dspsub3_textObjSubstate; /* obj.unk4 */
void dspsub3_TextUpdate(D3Text *o, s32 bank);

/* Separate symbols preserve independent stores into the menu text object. */
extern u8 dspsub3_textObjState; /* obj.unk0 */
extern u8 (*dspsub3_warpTablePairs[])[2];
extern s16 dspsub3_warpGroupListA[], dspsub3_warpGroupListB[], dspsub3_warpGroupListC[];
extern s32 dspsub3_selectedItemId;
extern u8 dspsub3_cursorColPos, dspsub3_cursorRowPos;
void *dspsub3_ReserveMenuTextList(s32 group, s32 message, s32 bank);

/* Navigate the item menu, use an item or display its description. */
s32 dspsub3_InventoryUpdate(D3Ctx *ctx) {
    s32 pages, i, count, active, message;
    s32 pageCount;
    s16 selection;
    u16 *length;
    D3ItemTest *start, *test;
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
                dspsub3_menuItemList[i] = g_MenuItemList[i];
            }
        }
        ctx->pad0[1]++;
        /* fall through */
    case 1:
        if (dspsub3_CursorInput(ctx)) {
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
                Sound_PlayGetChannel(8);
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x8) {
#else
        } else if (sp_PadPressed & 0x800) {
#endif
            if (ctx->pad14 < pages - 1) {
                ctx->pad14++;
                Sound_PlayGetChannel(8);
            }
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x40) {
#else
        } else if (sp_PadPressed & 0x2000) {
#endif
            Sound_Play(27, 28);
            return 1;
#ifdef VERSION_JP
        } else if (sp_PadPressed & 0x830) {
#else
        } else if (sp_PadPressed & 0x5008) {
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
            case 8:
            case 9:
            case 10:
            case 11:
                Sound_Play(10, 10);
                return 1;
            }
            Sound_Play(10, 10);
        }
        break;
    case 2: {
        if (dspsub3_GlobalListNavigate(ctx)) {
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
        } else if (sp_PadPressed & 0x830) {
#else
        } else if (sp_PadPressed & 0x5008) {
#endif
            if (ctx->cursorRow == 0) {
                dspsub3_selectedItemId = dspsub3_menuItemList[ctx->selectedIndex];
                test = start = dspsub3_itemTestLists[dspsub3_itemTestIndex[dspsub3_selectedItemId]];
                for (;;) {
                    active = dspsub3_itemTestFuncs[test->test](test->value, test->arg1, test->arg2);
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
                    if (dspsub3_selectedItemId == 7 || dspsub3_selectedItemId == 14) {
                        dspsub3_eventRowIdx = 0;
                        count = 0;
                        for (i = 0; i < 9; i++) {
                            if (g_VisitedAreaMasks[i]) {
                                dspsub3_eventCategoryIds[count++] = i;
                            }
                        }
                        dspsub3_eventRowCount = count;
                        dspsub3_eventSubRowIdx = -1;
                        Sound_Play(10, 10);
                        ctx->pad0[2] = 0;
                        ctx->pad0[1]++;
                    } else {
                        switch (dspsub3_ApplyItemEffect(dspsub3_selectedItemId)) {
                        case 1:
#ifdef VERSION_EU
                            if (dspsub3_selectedItemId == 20 || dspsub3_selectedItemId == 21 ||
                                dspsub3_selectedItemId == 22 || dspsub3_selectedItemId == 23 ||
                                dspsub3_selectedItemId == 27 || dspsub3_selectedItemId == 33 ||
                                dspsub3_selectedItemId == 34 || dspsub3_selectedItemId == 32 ||
                                dspsub3_selectedItemId == 28 || dspsub3_selectedItemId == 29 ||
                                dspsub3_selectedItemId == 24) {
                                Text_AllocObject(dspsub3_selectedItemId, 4);
                            } else {
                                Text_AllocObject(dspsub3_selectedItemId, 1);
                            }
#else
                            Text_AllocObject(dspsub3_selectedItemId, 1);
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
                    s32 item = dspsub3_selectedItemId;
                    for (list = dspsub3_warpGroupListA; *list != -1; list++) {
                        if (item == *list) {
                            message = 0;
                            goto showMessage;
                        }
                    }
                    for (list = dspsub3_warpGroupListB; *list != -1; list++) {
                        if (item == *list) {
                            message = 1;
                            goto showMessage;
                        }
                    }
#ifndef VERSION_JP
                    for (list = dspsub3_warpGroupListC; *list != -1; list++) {
                        if (item == *list) {
                            message = 2;
                            if (g_InvBunkFlower < 5) {
                                message = 3;
                            }
                            goto showMessage;
                        }
                    }
#endif
                    message = 2;
showMessage:
                    dspsub3_ReserveMenuTextList(0, message, 2);
                    dspsub3_textObjSubstate = 0;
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
            dspsub3_eventSubRowIdx = -1;
            ctx->pad0[2]++;
            /* fall through */
        case 1:
#ifdef VERSION_JP
            if (sp_PadPressed & 0x1000) {
#else
            if (sp_PadPressed & 0x10) {
#endif
                if (dspsub3_eventRowIdx > 0) {
                    dspsub3_eventRowIdx--;
                    Sound_PlayGetChannel(8);
                }
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x4000) {
#else
            } else if (sp_PadPressed & 0x40) {
#endif
                if (dspsub3_eventRowIdx < dspsub3_eventRowCount - 1) {
                    dspsub3_eventRowIdx++;
                    Sound_PlayGetChannel(8);
                }
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x40) {
#else
            } else if (sp_PadPressed & 0x2000) {
#endif
                dspsub3_eventRowIdx = -1;
                Sound_Play(27, 28);
                ctx->pad0[1]--;
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x830) {
#else
            } else if (sp_PadPressed & 0x5008) {
#endif
                count = 0;
                mask = g_VisitedAreaMasks[dspsub3_eventCategoryIds[dspsub3_eventRowIdx]];
                for (i = 0; i < 9; i++, mask >>= 1) {
                    if (mask & 1) {
                        dspsub3_warpSubAreaIds[count++] = i;
                    }
                }
                dspsub3_eventSubRowCount = count;
                dspsub3_eventSubRowIdx = 0;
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
                if (dspsub3_eventSubRowIdx > 0) {
                    dspsub3_eventSubRowIdx--;
                    Sound_PlayGetChannel(8);
                }
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x4000) {
#else
            } else if (sp_PadPressed & 0x40) {
#endif
                if (dspsub3_eventSubRowIdx < dspsub3_eventSubRowCount - 1) {
                    dspsub3_eventSubRowIdx++;
                    Sound_PlayGetChannel(8);
                }
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x40) {
#else
            } else if (sp_PadPressed & 0x2000) {
#endif
                dspsub3_eventSubRowIdx = -1;
                Sound_Play(27, 28);
                ctx->pad0[2]--;
#ifdef VERSION_JP
            } else if (sp_PadPressed & 0x830) {
                dspsub3_ResolveWarpDest(dspsub3_eventCategoryIds[dspsub3_eventRowIdx], dspsub3_warpSubAreaIds[dspsub3_eventSubRowIdx]);
                g_NextStage = dspsub3_cursorColPos;
                g_NextArea = dspsub3_cursorRowPos;
                g_NextEntry = 0;
                g_PlayerState = 1;
                g_PlayerSubstate = 48;
                g_PlayerSubstate2 = 0;
                g_ItemUseActive = 1;
                g_ActiveItemId = dspsub3_selectedItemId;
#else
            } else if (sp_PadPressed & 0x5008) {
                /* Preserve the column in a0 and the row in v0 during lookup. */
                register s32 column __asm__("$4") = dspsub3_eventCategoryIds[dspsub3_eventRowIdx];
                register s32 row __asm__("$2") = dspsub3_warpSubAreaIds[dspsub3_eventSubRowIdx];
                destination = dspsub3_warpTablePairs[column][row];
                dspsub3_cursorColPos = destination[0];
                dspsub3_cursorRowPos = destination[1];
                g_NextStage = dspsub3_cursorColPos;
                g_NextArea = dspsub3_cursorRowPos;
                g_NextEntry = 0;
                g_PlayerControlMode = 3;
                g_PlayerState = 1;
                g_PlayerSubstate = 48;
                g_PlayerSubstate2 = 0;
                g_Player.active = 3;
                g_ItemUseActive = 1;
                g_ActiveItemId = dspsub3_selectedItemId;
#endif
                if (dspsub3_selectedItemId == 14) {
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
                dspsub3_eventRowIdx = -1;
                Sound_Play(10, 10);
                return 1;
            }
            break;
        }
        break;
    case 4:
        length = &g_GameState.inventoryTotal;
        if (dspsub3_PagedListNavigate(ctx, *length)) {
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
        } else if (sp_PadPressed & 0x830) {
#else
        } else if (sp_PadPressed & 0x5008) {
#endif
            dspsub3_ReserveMenuTextList(1, dspsub3_menuItemList[ctx->selectedIndex], 2);
            dspsub3_textObjSubstate = 0;
            Sound_Play(10, 10);
            ctx->pad0[1]++;
        }
        break;
    case 5:
        dspsub3_TextUpdate((D3Text *)&dspsub3_textObjState, 2);
        if (dspsub3_textObjSubstate == 2) {
            ctx->pad0[1] = 4;
        }
        break;
    case 6:
        dspsub3_TextUpdate((D3Text *)&dspsub3_textObjState, 2);
        if (dspsub3_textObjSubstate == 2) {
            ctx->pad0[1] = 2;
        }
        break;
    }
    return 0;
}

/* Separate symbols preserve independent stores into the menu text object. */
extern u8 dspsub3_textObjType; /* obj.unk2 */
extern u8 dspsub3_textObjDrawMode; /* obj.unkA */
extern u8 dspsub3_textObjVariant; /* obj.unkC */
extern u8 dspsub3_textObjDepth; /* obj.unkF */
extern s32 dspsub3_textObjX; /* obj.x.w */
extern s32 dspsub3_textObjY; /* obj.y.w */
extern s32 dspsub3_textObjZ; /* obj.z.w */
extern u16 dspsub3_textObjTpage; /* obj.unk1E */
extern u16 dspsub3_textObjTimer; /* obj.unk20 */
extern u16 dspsub3_textObjTimer2; /* obj.unk22 */
extern u16 dspsub3_textObjAnimTimer; /* obj.unk2C */
extern u8 *dspsub3_textCommands; /* text.commands */
extern u16 dspsub3_textDelay; /* text.delay */
extern u16 dspsub3_textPrevChar; /* text.unkB6 */
extern u16 dspsub3_textCharCount; /* text.unkB8 */
extern s16 dspsub3_textOffsetX; /* text.dx */
extern s16 dspsub3_textOffsetY; /* text.dy */
extern u16 dspsub3_textBoxX; /* text.x */
extern u16 dspsub3_textBoxY; /* text.y */
extern u16 dspsub3_textBoxW; /* text.width */
extern u16 dspsub3_textBoxH; /* text.height */
extern u16 dspsub3_textSelectedIdx; /* text.unkC6 */
extern u16 dspsub3_textMsgIndex; /* text.index */
extern u16 dspsub3_textListIdx; /* text.list */
extern u16 dspsub3_textPageFlag; /* text.unkCC */
extern u16 dspsub3_textCursorX; /* text.cursorX */
extern u16 dspsub3_textCursorY; /* text.cursorY */
extern u16 dspsub3_textLastIndex; /* text.unkD2 */

/* Reserve a menu text list and resolve the first command in the selected bank. */
void *dspsub3_ReserveMenuTextList(s32 group, s32 message, s32 bank) {
    s32 i, available;
    /* Keep the command offset and its lookup in one register. */
    register u32 offset __asm__("v0");
    u8 *base;
    u8 *object;
    s32 groupOffset;

    i = 0;
    object = &dspsub3_textObjState;
    for (; (available = i < 4); i++) {
        if (g_TextListHeaders[i].count == -1) {
            *object = 1;
            dspsub3_textObjType = 0x1A;
            dspsub3_textObjDrawMode = 10;
            dspsub3_textObjVariant = group;
            dspsub3_textObjTpage = 20;
            dspsub3_textObjDepth = 50;
            dspsub3_textObjAnimTimer = 0;
            dspsub3_textObjX = 160 << 16;
            dspsub3_textObjY = 120 << 16;
            dspsub3_textObjZ = 0;
            dspsub3_textDelay = 4;
            dspsub3_textBoxW = 256;
            dspsub3_textBoxH = 48;
            dspsub3_textPrevChar = 0xFFFF;
            dspsub3_textCharCount = 0;
            dspsub3_textOffsetX = -128;
            dspsub3_textOffsetY = -48;
            dspsub3_textBoxX = 32;
            dspsub3_textBoxY = 72;
            dspsub3_textSelectedIdx = 0xFFFF;
            dspsub3_textListIdx = i;
            dspsub3_textPageFlag = 1;
            dspsub3_textCursorX = 8;
#ifdef VERSION_JP
            dspsub3_textCursorY = 8;
#else
            dspsub3_textCursorY = 6;
#endif
            dspsub3_textLastIndex = 0xFFFF;
            dspsub3_textObjTimer = 1;
            dspsub3_textObjTimer2 = 0;
            g_TextListHeaders[i].count = 0;
            /* The command lookup reloads the bank after writing the index. */
            base = (u8 *)*(volatile s32 *)&sp_TextResTable[bank];
            groupOffset = group * 2 + 16;
            dspsub3_textMsgIndex = *(u16 *)(base + groupOffset) + message;
            offset = dspsub3_textMsgIndex * 2;
            base = (u8 *)*(volatile s32 *)&sp_TextResTable[bank];
            base += *(u16 *)(base + 8);
            offset = *(u16 *)(base + offset);
            base += offset;
            dspsub3_textCommands = base;
            return (void *)object;
        }
    }
    /* The loop test is false when all four lists are in use. */
    return (void *)available;
}

/* Process timed menu text commands and draw the active list. */
void dspsub3_TextUpdate(D3Text *o, s32 bank) {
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
            Text_DrawList(&dspsub3_textObjState);
        }
        break;
    case 2:
    case 3:
        break;
    }
}

extern s32 dspsub3_padRepeatDir, dspsub3_padRepeatTimer;

/* Initialize menu graphics, handle held directions and update the menu.
   Other states pass the incoming result through unchanged. */
s32 dspsub3_MenuUpdate(s32 result) {
    u8 *state = g_CardMenuState;
    D3Ctx *ctx = (D3Ctx *)g_CardMenuState;
    D3Rect r;
    s32 direction;

    switch (*state) {
    case 0:
        r.x = 0x120;
        r.y = 0x1E0;
        r.w = 48;
        r.h = 31;
        LoadImage(&r, dspsub3_menuFontTex);
        sp_SubMenuCallback0 = dspsub3_subMenuHandler0;
#ifdef VERSION_JP
        *(void **)((u8 *)ctx + 0x20) = dspsub3_jpMenuTableA;
        ctx->handlers[0] = dspsub3_menuHandlers0;
        ctx->handlers[1] = dspsub3_menuHandlers1;
        ctx->handlers[2] = dspsub3_menuHandlers2;
        ctx->handlers[3] = dspsub3_jpHandlerList3;
        ctx->handlers[4] = dspsub3_jpHandlerList4;
#else
        ctx->handlers[0] = dspsub3_menuHandlers0;
        ctx->handlers[1] = dspsub3_menuHandlers1;
        ctx->handlers[2] = dspsub3_menuHandlers2;
        /* Use the same overlapping table views as dspsub3_MenuInit. */
        ctx->handlers[3] = &dspsub3_textFrameViews[2];
        ctx->handlers[4] = &dspsub3_handlerTableView[18];
#endif
        ctx->handlers[5] = dspsub3_menuHandlers5;
        ctx->handlers[6] = dspsub3_menuHandlers6;
        ctx->handlers[7] = dspsub3_menuHandlers7;
        ctx->page = 1;
        /* Preserve the two cursor resets around the menu defaults. */
        *(volatile s16 *)&ctx->selectedIndex = -1;
        dspsub3_eventRowIdx = -1;
        ctx->cursorRow = 0;
        ctx->selectedIndex = -1;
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
        if (direction != dspsub3_padRepeatDir) {
            dspsub3_padRepeatDir = direction;
            dspsub3_padRepeatTimer = 32;
        } else if (--dspsub3_padRepeatTimer == 0) {
            dspsub3_padRepeatTimer = 4;
            sp_PadPressed |= direction;
        }
        result = dspsub3_InventoryUpdate((D3Ctx *)state);
        break;
    }
    return result;
}

extern D3Position dspsub3_mapMarkerPosA[], dspsub3_mapMarkerPosB[];
#ifdef VERSION_JP
extern D3Position dspsub3_jpPosA[], dspsub3_jpPosB[];
#endif

/* Draw the menu, available page arrows and fixed background icons. */
void dspsub3_DrawScreen(void) {
    D3Ctx *ctx = (D3Ctx *)g_CardMenuState;
    D3Position *p;
    s32 pages;

    dspsub3_DrawMenuFrames(ctx);
#ifdef VERSION_JP
    switch (*(s16 *)&g_CardMenuCmd) {
    case 1:
    case 2:
    case 3:
        p = dspsub3_jpPosB;
        break;
    case 0:
    case 7:
        p = dspsub3_jpPosA;
        break;
    }
    {
        /* Keep loop constants unhoisted and preserve the struct-alias store order. */
        register s32 neg1 asm("v0");

        neg1 = *(u16 *)&ctx->page;
        neg1 += *(u16 *)&p->page;
        dspsub3_textDrawCtx.page = neg1;
        for (; neg1 = -1, p->x != neg1; p++) {
            register s32 clut asm("a0");
            register s32 four asm("v0");
            register s32 y asm("v0");

            dspsub3_textDrawCtx.x = p->x;
            y = *(u16 *)&p->y;
            clut = 0x7A92;
            dspsub3_textDrawClut = clut;
            ((D3Position *)&dspsub3_textDrawY)->x = y;
            four = 4;
            if (p->index == four) {
                dspsub3_textDrawClut = clut;
            }
            dspsub3_textDrawFont = ((void **)ctx->handlers[0])[p->index];
            dspsub3_DrawFrameSprites(1);
        }
    }
#endif
    if (dspsub3_eventRowIdx >= 0) {
        dspsub3_DrawColumns(ctx);
    }
#ifdef VERSION_EU
    pages = (g_InventoryTotal + 9) / 10;
#elif defined(VERSION_JP)
    pages = (g_InventoryTotal + 15) / 16;
#else
    pages = (g_InventoryTotal + 7) / 8;
#endif
    dspsub3_DrawItemIconPage(ctx);
    dspsub3_DrawItemNames(ctx);
    if (pages >= 2) {
        dspsub3_DrawPageNumbers(ctx, pages);
        p = dspsub3_mapMarkerPosA;
        while (p->x != -1) {
            if ((p->index == 22 && ctx->pad14 == 0) ||
                (p->index == 23 && ctx->pad14 >= pages - 1)) {
                p++;
                continue;
            }
            dspsub3_textDrawCtx.x = p->x;
            dspsub3_textDrawY = *(u16 *)&p->y;
            dspsub3_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
            dspsub3_textDrawClut = 0x7C15;
            dspsub3_textDrawFont = ((void **)ctx->handlers[4])[(s16)*(u16 *)&p->index];
            dspsub3_DrawFrameSprites(1);
            p++;
        }
    }
#ifdef VERSION_JP
    dspsub3_textDrawClut = 0x7912;
    dspsub3_textDrawPage = ctx->page;
    {
        void *frame;

        if (ctx->cursorCol >= 6) {
            dspsub3_textDrawCtx.x = 32;
            dspsub3_textDrawY = 16;
            frame = ((void **)ctx->handlers[1])[1];
        } else {
            dspsub3_textDrawCtx.x = 32;
            if (ctx->cursorCol == 3) {
                dspsub3_textDrawY = 24;
            } else {
                dspsub3_textDrawY = 16;
            }
            frame = ((void **)ctx->handlers[1])[ctx->cursorCol];
        }
        dspsub3_textDrawFont = frame;
    }
    dspsub3_DrawFrameSprites(1);
    dspsub3_textDrawClut = 0x7BD3;
    for (p = dspsub3_mapMarkerPosB; p->x != -1; p++) {
        dspsub3_textDrawCtx.x = p->x;
        dspsub3_textDrawY = *(u16 *)&p->y;
        dspsub3_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
        dspsub3_textDrawFont = ((void **)ctx->handlers[6])[(s16)*(u16 *)&p->index];
        dspsub3_DrawFrameSprites(3);
    }
#else
    dspsub3_textDrawClut = 0x7812;
    for (p = dspsub3_mapMarkerPosB; p->x != -1; p++) {
        dspsub3_textDrawCtx.x = p->x;
        dspsub3_textDrawY = *(u16 *)&p->y;
        dspsub3_textDrawPage = *(u16 *)&ctx->page + *(u16 *)&p->page;
        dspsub3_textDrawFont = dspsub3_handlerTableView[(s16)*(u16 *)&p->index];
        dspsub3_DrawFrameSprites(3);
    }
#endif
}
