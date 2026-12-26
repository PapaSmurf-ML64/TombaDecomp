/* Cycle the item sort order and rebuild the display list. */
{
    s32 copy;
    /* Keep the common zero in a3 so both sort paths reuse it.
     * Pin the output and order pointers to keep the table bases
     * in v1 for the initial order and a0 when cycling. */
    register u16 *order __asm__("$3") = &g_GameState.inventoryDirtyFlags;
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
        items = g_GameState.menuItemList;
        base = (u8 *)MENU_SORT_ORDER;
        {
            s32 j;
            u8 item;
            u8 *p = base + index * 5;
            u8 *end = p + 5;

            do {
                s32 category = *p;
                u8 *out;
                j = 0;
                out = (u8 *)(n + (s32)items);
                for (; j < 286; j += 2) {
                    if (MENU_CATEGORIES[j] == category) {
                        item = MENU_ITEM_IDS[j];
                        if (g_InventoryCounts[item]) {
                            *out++ = item;
                            n++;
                        }
                    }
                }
                p++;
            } while ((s32)p < (s32)end);
        }
        for (copy = 0; copy < g_InventoryTotal; copy++) {
            MENU_LIST[copy] = g_MenuItemList[copy];
        }
    } else {
        register u8 *base __asm__("$4");
        items = g_GameState.menuItemList;
        if (++*order > 3) {
            *order = 0;
            n = 0;
        }
        index = *order;
        base = (u8 *)MENU_SORT_ORDER;
        {
            s32 j;
            u8 item;
            /* Keep the second category cursor in v1 as the table base changes. */
            register u8 *p __asm__("v1") = base + index * 5;
            u8 *end = p + 5;

            do {
                s32 category = *p;
                u8 *out;
                j = 0;
                out = (u8 *)(n + (s32)items);
                for (; j < 286; j += 2) {
                    if (MENU_CATEGORIES[j] == category) {
                        item = MENU_ITEM_IDS[j];
                        if (g_InventoryCounts[item]) {
                            *out++ = item;
                            n++;
                        }
                    }
                }
                p++;
            } while ((s32)p < (s32)end);
        }
        for (copy = 0; copy < g_InventoryTotal; copy++) {
            MENU_LIST[copy] = g_MenuItemList[copy];
        }
    }
}
