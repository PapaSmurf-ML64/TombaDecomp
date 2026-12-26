/* Shared item switch for dspsub_ApplyItemEffect and dspsub3_ApplyItemEffect. */
    Obj *obj;
    u8 *model;
    s32 offset;
    /* Reload the model pointer twice. Keep its address in v1 and use
     * a1 for the count or the health pointer in the healing cases. */
    register u8 *volatile *modelPtr __asm__("$3");
    register s32 count __asm__("$5");
    u8 *base;
    register s16 *health __asm__("$5");

    /* The first three cases retain the common item-use test. */
    switch (item) {
    case ITEM_BUCKET: {
        u8 *flag = &g_BucketEquipped;
        if (*flag) {
            *flag = 0;
        } else {
            *flag = 1;
        }
        Sound_PlayGetChannel(25);
        if (item != ITEM_SEASHELL_NECKLACE) {
            g_PlayerState = 1;
            g_PlayerSubstate = 48;
            g_PlayerSubstate2 = 0;
        }
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 2;
    }
    case ITEM_TEAR_JAR: {
        u8 *flag = &g_TearJarEquipped;
        if (*flag) {
            *flag = 0;
        } else {
            *flag = 1;
        }
        Sound_PlayGetChannel(25);
        if (item != ITEM_SEASHELL_NECKLACE) {
            g_PlayerState = 1;
            g_PlayerSubstate = 48;
            g_PlayerSubstate2 = 0;
        }
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 2;
    }
    case ITEM_FUNKY_PARASOL: {
        u8 *flag;
        Sound_PlayGetChannel(25);
        if (item != ITEM_SEASHELL_NECKLACE) {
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
    case ITEM_MYSTERIOUS_MUSHROOM: {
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
    case ITEM_ORDINARY_MUSHROOM: {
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
    case ITEM_DASHING_PANTS: {
        MENU_APPLY_PRESET();
        MENU_RESTORE_SETTINGS();
        g_SacredFishSaved[7] = 255;
        g_EquippedPants = 2;
        if (g_MouseFormActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
            g_PlayerSubtype = 1;
        } else {
            g_PlayerClut2 = g_PantsClutTable[2][0];
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
            g_Player.subtype = 0;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_FLASH_PANTS: {
        MENU_APPLY_PRESET();
        MENU_RESTORE_SETTINGS();
        g_SacredFishSaved[7] = 255;
        g_EquippedPants = 3;
        if (g_MouseFormActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
            g_PlayerSubtype = 1;
        } else {
            g_PlayerClut2 = g_PantsClutTable[3][0];
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
            g_Player.subtype = 0;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_JUMPING_PANTS: {
        u8 active;
        /* Keep the reused 1 in a0 and the flag load after the clear. */
        register s32 selected __asm__("$4");
        MENU_APPLY_PRESET();
        MENU_RESTORE_SETTINGS();
        do {
            g_SacredFishSaved[7] = 255;
        } while (0);
        active = g_MouseFormActive;
        selected = 1;
        g_EquippedPants = selected;
        if (active) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
            g_PlayerSubtype = selected;
        } else {
            g_PlayerClut2 = g_PantsClutTable[1][0];
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
            g_Player.subtype = 0;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_NORMAL_PANTS: {
        MENU_APPLY_PRESET();
        MENU_RESTORE_SETTINGS();
        g_SacredFishSaved[7] = 255;
        g_EquippedPants = 0;
        if (g_MouseFormActive) {
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
            g_PlayerSubtype = 1;
        } else {
            g_PlayerClut2 = g_PantsClutTable[0][0];
            g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
            g_Player.subtype = 0;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_PSYCHIC_FISH: {
        u8 *flag = &g_PsychicFishActive;
        if (!*flag) {
            if (g_SacredFishSaved[7] == 255) {
                g_GameState.savedPants = g_EquippedPants;
            }
            MENU_RESTORE_SETTINGS();
            g_Player.clut = g_PlayerClutTable[4][0];
            g_PlayerClut2 = g_PlayerClutTable[4][1];
            g_PlayerSubtype = 2;
            *flag = 1;
            Sound_PlayGetChannel(25);
            return 1;
        }
        MENU_APPLY_PRESET();
        g_SacredFishSaved[7] = 255;
        Sound_PlayGetChannel(25);
        return 4;
    }
    case ITEM_SACRED_FISH: {
        u8 *flag = &g_SacredFishActive;
        if (!*flag) {
            if (g_SacredFishSaved[7] == 255) {
                g_GameState.savedPants = g_EquippedPants;
            }
            g_SacredFishSaved[0] = g_GameState.gemExp[0];
            g_SacredFishSaved[1] = g_GameState.gemLevels[0];
            g_SacredFishSaved[2] = g_GameState.gemExp[1];
            g_SacredFishSaved[3] = g_BlueGemLevel;
            g_SacredFishSaved[4] = g_GameState.gemExp[2];
            g_SacredFishSaved[5] = g_GreenGemLevel;
            g_SacredFishSaved[6] = g_AbilityFlags;
            MENU_APPLY_PRESET();
            /* Single-pass blocks separate the stores and preset loads.
             * Reuse v0 and v1 for the new pair after updating the flags. */
            do {
                g_GemLevels[0] = 9;
                g_BlueGemLevel = 9;
                g_GreenGemLevel = 9;
                g_EquippedPants = 3;
            } while (0);
            {
                register u32 flags __asm__("$2") = g_AbilityFlags;
                register s32 max __asm__("$3") = 60;
                g_GemExp[0] = max;
                g_GemExp[1] = max;
                g_GemExp[2] = max;
                do {
                    max = g_PlayerOutfit;
                    flags |= 0x40;
                    max <<= 2;
                    g_AbilityFlags = flags;
                } while (0);
                do {
                    max = *(u16 *)((u8 *)g_PlayerClutTable + max);
                    flags = g_PlayerClutTable[3][1];
                    g_PlayerClut2 = flags;
                } while (0);
                *flag = 1;
                g_Player.clut = max;
            }
            Sound_PlayGetChannel(25);
            return 1;
        }
        MENU_RESTORE_SETTINGS();
        g_SacredFishSaved[7] = 255;
        *flag = 0;
        Sound_PlayGetChannel(25);
        return 5;
    }
    case ITEM_JEWEL_OF_FIRE: {
        u8 *active = &g_PlayerOutfit;
        if (*active == 1) {
            *active = 0;
            if (g_MouseFormActive || g_PsychicFishActive) {
                g_Player.clut = g_PlayerClutTable[4][0];
                g_PlayerClut2 = g_PlayerClutTable[4][1];
            } else {
                /* Keep the base in v1 and the first value in a0. Indexing from
                 * column two keeps the base first in the address addition. */
                register u16 (*table)[2] __asm__("$3") = g_PlayerClutTable;
                register u16 value __asm__("$4") = table[0][0];
                u16 *col = (u16 *)table + 1;
                g_Player.clut = value;
                g_PlayerClut2 = col[g_EquippedPants * 2];
            }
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
        g_GemExp[3] = 60;
        g_HudGaugeFlashTime[0] = 6;
        {
            u8 *flag = &g_PlayerJewelAura;
            *flag |= 1;
        }
        g_HudGaugeCharge[0] = 0;
        g_HudGaugeCharge[1] = 0;
        g_HudGaugeCharge[2] = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_PlayerJewelItem = item;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_JEWEL_OF_WATER: {
        /* Keep duration in v0 and the reused enable value in v1. */
        register s32 enabled __asm__("$3");
        register s32 duration __asm__("$2");
        u8 *active = &g_PlayerOutfit;
        if (*active == 2) {
            *active = 0;
            if (g_MouseFormActive || g_PsychicFishActive) {
                g_Player.clut = g_PlayerClutTable[4][0];
                g_PlayerClut2 = g_PlayerClutTable[4][1];
            } else {
                /* Keep the base in v1 and the first value in a0. Indexing from
                 * column two keeps the base first in the address addition. */
                register u16 (*table)[2] __asm__("$3") = g_PlayerClutTable;
                register u16 value __asm__("$4") = table[0][0];
                u16 *col = (u16 *)table + 1;
                g_Player.clut = value;
                g_PlayerClut2 = col[g_EquippedPants * 2];
            }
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
        duration = 60;
        enabled = 1;
        g_GemExp[3] = duration;
        g_HudGaugeFlashTime[2] = 6;
        g_PlayerJewelAura = enabled;
        g_HudGaugeCharge[0] = 0;
        g_HudGaugeCharge[1] = 0;
        g_HudGaugeCharge[2] = 0;
        g_PlayerState = enabled;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_PlayerJewelItem = item;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_JEWEL_OF_WIND: {
        /* Keep duration in v0 and the reused enable value in v1. */
        register s32 enabled __asm__("$3");
        register s32 duration __asm__("$2");
        u8 *active = &g_PlayerOutfit;
        if (*active == 3) {
            *active = 0;
            if (g_MouseFormActive || g_PsychicFishActive) {
                g_Player.clut = g_PlayerClutTable[4][0];
                g_PlayerClut2 = g_PlayerClutTable[4][1];
            } else {
                /* Keep the base in v1 and the first value in a0. Indexing from
                 * column two keeps the base first in the address addition. */
                register u16 (*table)[2] __asm__("$3") = g_PlayerClutTable;
                register u16 value __asm__("$4") = table[0][0];
                u16 *col = (u16 *)table + 1;
                g_Player.clut = value;
                g_PlayerClut2 = col[g_EquippedPants * 2];
            }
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
        duration = 60;
        enabled = 1;
        g_GemExp[3] = duration;
        g_HudGaugeFlashTime[1] = 6;
        g_PlayerJewelAura = enabled;
        g_HudGaugeCharge[0] = 0;
        g_HudGaugeCharge[1] = 0;
        g_HudGaugeCharge[2] = 0;
        g_PlayerState = enabled;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_PlayerJewelItem = item;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_BLACKJACK: {
        g_EquippedWeapon = 0;
        Archive_LoadEntry(0);
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_GRAPPLE: {
        g_EquippedWeapon = 8;
        Archive_LoadEntry(1);
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_GRAPPLEJACK: {
        g_EquippedWeapon = 9;
        Archive_LoadEntry(2);
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_WOOD_BOOMERANG: {
        g_EquippedWeapon = 5;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_STONE_BOOMERANG: {
        g_EquippedWeapon = 6;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_IRON_BOOMERANG: {
        g_EquippedWeapon = 7;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case ITEM_100_YEAR_OLD_BELL: {
        g_NextStage = 0;
        g_NextArea = 3;
        g_NextEntry = 0;
        g_PlayerControlMode = 3;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_Player.active = 3;
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 1;
    }
    case ITEM_1000_YEAR_OLD_BELL: {
        g_NextStage = 4;
        g_NextArea = 15;
        g_NextEntry = 0;
        g_PlayerControlMode = 3;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_Player.active = 3;
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 1;
    }
    case ITEM_10000_YEAR_OLD_BELL: {
        g_NextStage = 10;
        g_NextArea = 8;
        g_NextEntry = 0;
        g_PlayerControlMode = 3;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_Player.active = 3;
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 1;
    }
    case ITEM_MILLION_YEAR_OLD_BELL: {
        g_NextStage = 2;
        g_NextArea = 4;
        g_NextEntry = 0;
        g_PlayerControlMode = 3;
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
        g_Player.active = 3;
        g_ItemUseActive = 1;
        g_ActiveItemId = item;
        return 1;
    }
    case ITEM_TELESCOPE: {
        obj = Actor_AllocProp();
        if (obj) {
            modelPtr = &sp_ModelFile;
            count = 1;
            model = *modelPtr;
            base = *modelPtr;
            offset = *(s32 *)(model + 0x24);
            obj->dispatchList = 4;
            obj->type = OBJ_ITEM_STAGE_DISPATCH_C;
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
    case ITEM_BLUE_CANDY: {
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
    case ITEM_YANS_LUNCH_BOX: {
        g_FlagYanLunchBoxActive = 0;
        g_PlayerHealth = g_MaxHealth;
        g_PlayerPrevHealth = g_PlayerHealth;
        g_HudHealth = g_PlayerHealth;
        Inventory_Remove(item, 1);
        return 1;
    }
    case ITEM_LUNCH_BOX: {
        if (g_Stage == 19) {
            break;
        }
        /* fall through */
    }
    case ITEM_GREEN_CANDY: {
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
    case ITEM_LARGE_LUNCH_BOX: {
        if (g_Stage == 19) {
            break;
        }
        /* fall through */
    }
    case ITEM_BLACK_CANDY: {
        g_PlayerHealth = g_MaxHealth;
        g_PlayerPrevHealth = g_PlayerHealth;
        g_HudHealth = g_PlayerHealth;
        Inventory_Remove(item, 1);
        return 1;
    }
    case ITEM_FLOWER_SEEDS: {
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
        case ITEM_HEALING_HERBS:
            g_FlagHealingHerbsUsed = 1;
            Inventory_Remove(156, 1);
            break;
        case ITEM_KNOWLEDGE_FRUIT:
            g_FlagKnowledgeFruitUsed = 1;
            Inventory_Remove(157, 1);
            break;
        case ITEM_SEAWEED:
            g_FlagSeaweedUsed = 1;
            Inventory_Remove(158, 1);
            break;
        case ITEM_BOMB:
            if (g_Stage == 17) {
                Inventory_Remove(60, 1);
            }
            break;
        case ITEM_BLUE_POWDER:
            Inventory_Remove(117, 1);
            break;
        }
        break;
    }
    }
    if (item != ITEM_SEASHELL_NECKLACE) {
        g_PlayerState = 1;
        g_PlayerSubstate = 48;
        g_PlayerSubstate2 = 0;
    }
    g_ItemUseActive = 1;
    g_ActiveItemId = item;
    return 1;
