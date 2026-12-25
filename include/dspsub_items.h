/* Shared item switch for func_800E7D58 and func_800E7CB0. */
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
    case 10: {
        u8 *flag = &D_8009C25F;
        if (*flag) {
            *flag = 0;
        } else {
            *flag = 1;
        }
        Sound_PlayGetChannel(25);
        if (item != 148) {
            D_800A539C = 1;
            D_800A539D = 48;
            D_800A539E = 0;
        }
        D_8009BCA8 = 1;
        D_8009BCA9 = item;
        return 2;
    }
    case 12: {
        u8 *flag = &D_8009C360;
        if (*flag) {
            *flag = 0;
        } else {
            *flag = 1;
        }
        Sound_PlayGetChannel(25);
        if (item != 148) {
            D_800A539C = 1;
            D_800A539D = 48;
            D_800A539E = 0;
        }
        D_8009BCA8 = 1;
        D_8009BCA9 = item;
        return 2;
    }
    case 20: {
        u8 *flag;
        Sound_PlayGetChannel(25);
        if (item != 148) {
            D_800A539C = 1;
            D_800A539D = 48;
            D_800A539E = 0;
        }
        flag = &D_8009C260;
        D_8009BCA8 = 1;
        D_8009BCA9 = item;
        if (*flag) {
            *flag = 0;
            D_800A5461 = 0;
            return 3;
        }
        *flag = 1;
        D_800A5461 = 1;
        return 1;
    }
    case 130: {
        u8 *flag = &D_8009C619;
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
        u8 *flag = &D_8009C619;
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
        MENU_APPLY_PRESET();
        MENU_RESTORE_SETTINGS();
        D_8009C3F1[7] = 255;
        D_8009C61B = 2;
        if (D_8009C26E) {
            g_Player.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
            D_800A539B = 1;
        } else {
            D_800A545C = D_8007D5BE[2][0];
            g_Player.unk8 = D_8007D5BC[D_8009BCF8][0];
            g_Player.subtype = 0;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 28: {
        MENU_APPLY_PRESET();
        MENU_RESTORE_SETTINGS();
        D_8009C3F1[7] = 255;
        D_8009C61B = 3;
        if (D_8009C26E) {
            g_Player.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
            D_800A539B = 1;
        } else {
            D_800A545C = D_8007D5BE[3][0];
            g_Player.unk8 = D_8007D5BC[D_8009BCF8][0];
            g_Player.subtype = 0;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 29: {
        u8 active;
        /* Keep the reused 1 in a0 and the flag load after the clear. */
        register s32 selected __asm__("$4");
        MENU_APPLY_PRESET();
        MENU_RESTORE_SETTINGS();
        do {
            D_8009C3F1[7] = 255;
        } while (0);
        active = D_8009C26E;
        selected = 1;
        D_8009C61B = selected;
        if (active) {
            g_Player.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
            D_800A539B = selected;
        } else {
            D_800A545C = D_8007D5BE[1][0];
            g_Player.unk8 = D_8007D5BC[D_8009BCF8][0];
            g_Player.subtype = 0;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 32: {
        MENU_APPLY_PRESET();
        MENU_RESTORE_SETTINGS();
        D_8009C3F1[7] = 255;
        D_8009C61B = 0;
        if (D_8009C26E) {
            g_Player.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
            D_800A539B = 1;
        } else {
            D_800A545C = D_8007D5BE[0][0];
            g_Player.unk8 = D_8007D5BC[D_8009BCF8][0];
            g_Player.subtype = 0;
        }
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 96: {
        u8 *flag = &D_8009C36E;
        if (!*flag) {
            if (D_8009C3F1[7] == 255) {
                g_GameState.unk758 = D_8009C61B;
            }
            MENU_RESTORE_SETTINGS();
            g_Player.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
            D_800A539B = 2;
            *flag = 1;
            Sound_PlayGetChannel(25);
            return 1;
        }
        MENU_APPLY_PRESET();
        D_8009C3F1[7] = 255;
        Sound_PlayGetChannel(25);
        return 4;
    }
    case 132: {
        u8 *flag = &D_8009C363;
        if (!*flag) {
            if (D_8009C3F1[7] == 255) {
                g_GameState.unk758 = D_8009C61B;
            }
            D_8009C3F1[0] = g_GameState.unk464[0];
            D_8009C3F1[1] = g_GameState.unk460[0];
            D_8009C3F1[2] = g_GameState.unk464[1];
            D_8009C3F1[3] = D_8009C101;
            D_8009C3F1[4] = g_GameState.unk464[2];
            D_8009C3F1[5] = D_8009C102;
            D_8009C3F1[6] = D_8009BCEC;
            MENU_APPLY_PRESET();
            /* Single-pass blocks separate the stores and preset loads.
             * Reuse v0 and v1 for the new pair after updating the flags. */
            do {
                D_8009C100[0] = 9;
                D_8009C101 = 9;
                D_8009C102 = 9;
                D_8009C61B = 3;
            } while (0);
            {
                register u32 flags __asm__("$2") = D_8009BCEC;
                register s32 max __asm__("$3") = 60;
                D_8009C104[0] = max;
                D_8009C104[1] = max;
                D_8009C104[2] = max;
                do {
                    max = D_8009BCF8;
                    flags |= 0x40;
                    max <<= 2;
                    D_8009BCEC = flags;
                } while (0);
                do {
                    max = *(u16 *)((u8 *)D_8007D5BC + max);
                    flags = D_8007D5BC[3][1];
                    D_800A545C = flags;
                } while (0);
                *flag = 1;
                g_Player.unk8 = max;
            }
            Sound_PlayGetChannel(25);
            return 1;
        }
        MENU_RESTORE_SETTINGS();
        D_8009C3F1[7] = 255;
        *flag = 0;
        Sound_PlayGetChannel(25);
        return 5;
    }
    case 98: {
        u8 *active = &D_8009BCF8;
        if (*active == 1) {
            *active = 0;
            if (D_8009C26E || D_8009C36E) {
                g_Player.unk8 = D_8007D5BC[4][0];
                D_800A545C = D_8007D5BC[4][1];
            } else {
                /* Keep the base in v1 and the first value in a0. Indexing from
                 * column two keeps the base first in the address addition. */
                register u16 (*table)[2] __asm__("$3") = D_8007D5BC;
                register u16 value __asm__("$4") = table[0][0];
                u16 *col = (u16 *)table + 1;
                g_Player.unk8 = value;
                D_800A545C = col[D_8009C61B * 2];
            }
            D_800A5464 = 0;
            D_800B07CC[0] = 0;
            return 2;
        }
        *active = 1;
        if (D_8009C26E || D_8009C36E) {
            g_Player.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
        } else {
            g_Player.unk8 = D_8007D5BC[1][0];
            D_800A545C = D_8007D5BE[D_8009C61B][0];
        }
        D_8009C104[3] = 60;
        D_800B07D0[0] = 6;
        {
            u8 *flag = &D_800A5464;
            *flag |= 1;
        }
        D_800B07CC[0] = 0;
        D_800B07CC[1] = 0;
        D_800B07CC[2] = 0;
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        D_800A546B = item;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 99: {
        /* Keep duration in v0 and the reused enable value in v1. */
        register s32 enabled __asm__("$3");
        register s32 duration __asm__("$2");
        u8 *active = &D_8009BCF8;
        if (*active == 2) {
            *active = 0;
            if (D_8009C26E || D_8009C36E) {
                g_Player.unk8 = D_8007D5BC[4][0];
                D_800A545C = D_8007D5BC[4][1];
            } else {
                /* Keep the base in v1 and the first value in a0. Indexing from
                 * column two keeps the base first in the address addition. */
                register u16 (*table)[2] __asm__("$3") = D_8007D5BC;
                register u16 value __asm__("$4") = table[0][0];
                u16 *col = (u16 *)table + 1;
                g_Player.unk8 = value;
                D_800A545C = col[D_8009C61B * 2];
            }
            D_800A5464 = 0;
            D_800B07CC[2] = 0;
            return 2;
        }
        *active = 2;
        if (D_8009C26E || D_8009C36E) {
            g_Player.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
        } else {
            g_Player.unk8 = D_8007D5BC[2][0];
            D_800A545C = D_8007D5BE[D_8009C61B][0];
        }
        duration = 60;
        enabled = 1;
        D_8009C104[3] = duration;
        D_800B07D0[2] = 6;
        D_800A5464 = enabled;
        D_800B07CC[0] = 0;
        D_800B07CC[1] = 0;
        D_800B07CC[2] = 0;
        D_800A539C = enabled;
        D_800A539D = 48;
        D_800A539E = 0;
        D_800A546B = item;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 100: {
        /* Keep duration in v0 and the reused enable value in v1. */
        register s32 enabled __asm__("$3");
        register s32 duration __asm__("$2");
        u8 *active = &D_8009BCF8;
        if (*active == 3) {
            *active = 0;
            if (D_8009C26E || D_8009C36E) {
                g_Player.unk8 = D_8007D5BC[4][0];
                D_800A545C = D_8007D5BC[4][1];
            } else {
                /* Keep the base in v1 and the first value in a0. Indexing from
                 * column two keeps the base first in the address addition. */
                register u16 (*table)[2] __asm__("$3") = D_8007D5BC;
                register u16 value __asm__("$4") = table[0][0];
                u16 *col = (u16 *)table + 1;
                g_Player.unk8 = value;
                D_800A545C = col[D_8009C61B * 2];
            }
            D_800A5464 = 0;
            D_800B07CC[1] = 0;
            return 2;
        }
        *active = 3;
        if (D_8009C26E || D_8009C36E) {
            g_Player.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
        } else {
            g_Player.unk8 = D_8007D5BC[3][0];
            D_800A545C = D_8007D5BE[D_8009C61B][0];
        }
        duration = 60;
        enabled = 1;
        D_8009C104[3] = duration;
        D_800B07D0[1] = 6;
        D_800A5464 = enabled;
        D_800B07CC[0] = 0;
        D_800B07CC[1] = 0;
        D_800B07CC[2] = 0;
        D_800A539C = enabled;
        D_800A539D = 48;
        D_800A539E = 0;
        D_800A546B = item;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 27: {
        D_8009C61A = 0;
        Archive_LoadEntry(0);
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 33: {
        D_8009C61A = 8;
        Archive_LoadEntry(1);
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 34: {
        D_8009C61A = 9;
        Archive_LoadEntry(2);
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 21: {
        D_8009C61A = 5;
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 22: {
        D_8009C61A = 6;
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 23: {
        D_8009C61A = 7;
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        Sound_PlayGetChannel(25);
        return 1;
    }
    case 5: {
        D_8009C0FC = 0;
        D_8009C0FE = 3;
        D_8009C108 = 0;
        D_8009C618 = 3;
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        g_Player.active = 3;
        D_8009BCA8 = 1;
        D_8009BCA9 = item;
        return 1;
    }
    case 124: {
        D_8009C0FC = 4;
        D_8009C0FE = 15;
        D_8009C108 = 0;
        D_8009C618 = 3;
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        g_Player.active = 3;
        D_8009BCA8 = 1;
        D_8009BCA9 = item;
        return 1;
    }
    case 151: {
        D_8009C0FC = 10;
        D_8009C0FE = 8;
        D_8009C108 = 0;
        D_8009C618 = 3;
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        g_Player.active = 3;
        D_8009BCA8 = 1;
        D_8009BCA9 = item;
        return 1;
    }
    case 152: {
        D_8009C0FC = 2;
        D_8009C0FE = 4;
        D_8009C108 = 0;
        D_8009C618 = 3;
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
        g_Player.active = 3;
        D_8009BCA8 = 1;
        D_8009BCA9 = item;
        return 1;
    }
    case 11: {
        obj = Actor_AllocType4();
        if (obj) {
            modelPtr = &sp_ModelFile;
            count = 1;
            model = *modelPtr;
            base = *modelPtr;
            offset = *(s32 *)(model + 0x24);
            obj->dispatchList = 4;
            obj->type = 18;
            obj->subtype = 1;
            obj->unkA4 = 0;
            obj->brightness = 0;
            obj->active = 2;
            obj->variant = 0;
            obj->dirFlags = 0;
            obj->unkA = 17;
            obj->depth = 0;
            *(u8 **)&obj->pad9F[1] = base + offset;
            Inventory_Remove(11, count);
            D_8009C122 = 2;
        }
        return 1;
    }
    case 111: {
        health = &g_PlayerHealth;
        *health += 4;
        if (*health > D_8009BCD9) {
            *health = D_8009BCD9;
        }
        D_800A5432 = *health;
        D_8009BCD8 = *health;
        Inventory_Remove(item, 1);
        return 1;
    }
    case 154: {
        D_8009C27B = 0;
        g_PlayerHealth = D_8009BCD9;
        D_800A5432 = g_PlayerHealth;
        D_8009BCD8 = g_PlayerHealth;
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
        if (*health > D_8009BCD9) {
            *health = D_8009BCD9;
        }
        D_800A5432 = *health;
        D_8009BCD8 = *health;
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
        g_PlayerHealth = D_8009BCD9;
        D_800A5432 = g_PlayerHealth;
        D_8009BCD8 = g_PlayerHealth;
        Inventory_Remove(item, 1);
        return 1;
    }
    case 63: {
        D_8009BCF4 = D_8009BCD4 + 100000;
        Audio_InvalidateAndRestart(15, 1);
        Inventory_Remove(63, 1);
        D_8009C262 = 1;
        return 1;
    }
    default: {
        if (item == 3 && !g_Stage) {
            D_8009BCA7 = 1;
        }
        switch (item) {
        case 156:
            D_8009C26F = 1;
            Inventory_Remove(156, 1);
            break;
        case 157:
            D_8009C270 = 1;
            Inventory_Remove(157, 1);
            break;
        case 158:
            D_8009C271 = 1;
            Inventory_Remove(158, 1);
            break;
        case 60:
            if (g_Stage == 17) {
                Inventory_Remove(60, 1);
            }
            break;
        case 117:
            Inventory_Remove(117, 1);
            break;
        }
        break;
    }
    }
    if (item != 148) {
        D_800A539C = 1;
        D_800A539D = 48;
        D_800A539E = 0;
    }
    D_8009BCA8 = 1;
    D_8009BCA9 = item;
    return 1;
