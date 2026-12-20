#ifndef AGENT_M2_DSPSUB_MENU_H
#define AGENT_M2_DSPSUB_MENU_H

/* The including overlay supplies its own MENU_APPLY_PRESET and
 * MENU_RESTORE_SETTINGS functions and its item list and category tables. */

/* Start the player's item-use state. */
static inline void startItemUse(void) {
    D_800A539C = 1;
    D_800A539D = 48;
    D_800A539E = 0;
}

/* Clear pending settings and apply the selected preset. */
static inline void choosePreset(s32 preset) {
    MENU_APPLY_PRESET();
    MENU_RESTORE_SETTINGS();
    D_8009C3F1[7] = 255;
    D_8009C61B = preset;
    if (D_8009C26E) {
        D_800A5398.unk8 = D_8007D5BC[4][0];
        D_800A545C = D_8007D5BC[4][1];
        D_800A539B = 1;
    } else {
        D_800A545C = D_8007D5BE[preset][0];
        D_800A5398.unk8 = D_8007D5BC[D_8009BCF8][0];
        D_800A5398.unk3 = 0;
    }
}

/* Update the two player fields from the active and selected presets. */
static inline void setItemPreset(s32 preset) {
    if (D_8009C26E || D_8009C36E) {
        D_800A5398.unk8 = D_8007D5BC[4][0];
        D_800A545C = D_8007D5BC[4][1];
    } else {
        if (!preset) {
            /* Keep the base in v1 and the first value in a0. Indexing from
             * column two keeps the base first in the address addition. */
            register u16 (*table)[2] __asm__("$3") = D_8007D5BC;
            register u16 value __asm__("$4") = table[0][0];
            u16 *col = (u16 *)table + 1;
            D_800A5398.unk8 = value;
            D_800A545C = col[D_8009C61B * 2];
        } else {
            D_800A5398.unk8 = D_8007D5BC[preset][0];
            D_800A545C = D_8007D5BE[D_8009C61B][0];
        }
    }
}

/* Set the destination for a travel item. */
static inline void setDestination(s32 area, s32 point) {
    D_8009C0FC = area;
    D_8009C0FE = point;
    D_8009C108 = 0;
    D_8009C618 = 3;
    startItemUse();
    D_800A5398.unk0 = 3;
}

/* Build the item list in the specified category order. */
static inline void orderMenuItems(s32 order, u8 *items, s32 n, u8 *base) {
    s32 j;
    u8 item;
    u8 *p = base + order * 5;
    u8 *end = p + 5;

    do {
        s32 category = *p;
        for (j = 0; j < 286; j += 2) {
            if (MENU_CATEGORIES[j] == category) {
                item = MENU_ITEM_IDS[j];
                if (D_8009C40C[item]) {
                    items[n++] = item;
                }
            }
        }
        p++;
    } while ((s32)p < (s32)end);
}

/* Copy the current item order to the display list. */
static inline void copyMenuItems(void) {
    s32 i;
    u16 *count = &D_8009C60C;
    for (i = 0; i < *count; i++) {
        MENU_LIST[i] = D_8009C50C[i];
    }
}

/* Use the initial sort order once, then cycle through all four orders. */
static inline void cycleItemOrder(void) {
    s32 copy;
    /* Keep the common zero in a3 so both sort paths reuse it.
     * Pin the output and order pointers to keep the table bases
     * in v1 for the initial order and a0 when cycling. */
    register u16 *order __asm__("$3") = &D_8009BCA0.unk96E;
    u16 index = *order;
    register s32 n __asm__("$7") = 0;
    register u8 *items __asm__("$10");
    if (index & 0x8000) {
        register u8 *base __asm__("$3");
        /* Finish clearing the high bit before loading the table. */
        do {
            index &= 0x7FFF;
            *order = index;
        } while (0);
        items = D_8009BCA0.unk86C;
        base = (u8 *)MENU_SORT_ORDER;
        orderMenuItems(index, items, n, base);
        for (copy = 0; copy < D_8009C60C; copy++) {
            MENU_LIST[copy] = D_8009C50C[copy];
        }
    } else {
        register u8 *base __asm__("$4");
        items = D_8009BCA0.unk86C;
        if (++*order > 3) {
            *order = 0;
            n = 0;
        }
        index = *order;
        base = (u8 *)MENU_SORT_ORDER;
        orderMenuItems(index, items, n, base);
        for (copy = 0; copy < D_8009C60C; copy++) {
            MENU_LIST[copy] = D_8009C50C[copy];
        }
    }
}

#endif
