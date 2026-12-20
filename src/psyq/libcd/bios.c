#include "common.h"

extern s32 D_80096000, D_80096294;
extern volatile u8 *D_800962B0, *D_800962B4, *D_800962B8, *D_800962BC;
extern volatile u32 *D_800962C0;
extern u16 *D_800962C4;
extern volatile u8 D_800962C8[], D_800962C9, D_800962CA;
extern u8 D_8009B2A8[], D_8009B2B0[];
extern s32 getintr(void);
void callback(void);

extern u8 D_80016160[];
extern char D_8001616C[], D_800962CC[];
extern volatile u32 *D_800962E4, *D_800962E8, *D_800962EC, *D_800962F0, *D_800962F4;

INCLUDE_ASM("asm/nonmatchings/psyq/libcd/bios", getintr);

INCLUDE_ASM("asm/nonmatchings/psyq/libcd/bios", CD_sync);

INCLUDE_ASM("asm/nonmatchings/psyq/libcd/bios", CD_ready);

INCLUDE_ASM("asm/nonmatchings/psyq/libcd/bios", CD_cw);

/* Program the four CD audio mixer levels and apply the new settings. */
s32 CD_vol(void *mix) {
    u8 *levels = mix;

    *D_800962B0 = 2;
    *D_800962B8 = levels[0];
    *D_800962BC = levels[1];
    *D_800962B0 = 3;
    *D_800962B4 = levels[2];
    *D_800962B8 = levels[3];
    *D_800962BC = 0x20;
    return 0;
}

/* Acknowledge pending interrupts and reset the drive response state. */
void CD_flush(void) {
    *D_800962B0 = 1;
    while (*D_800962BC & 7) {
        *D_800962B0 = 1;
        *D_800962BC = 7;
        *D_800962B8 = 7;
    }
    D_800962C9 = D_800962CA = 0;
    D_800962C8[0] = 2;
    *D_800962B0 = 0;
    *D_800962BC = 0;
    *D_800962C0 = 0x1325;
}

/* Initialize CD audio volume and direct each input to its own channel. */
s32 CD_initvol(void) {
    u8 levels[4];

    if (!D_800962C4[0x1B8 / 2] && !D_800962C4[0x1BA / 2]) {
        D_800962C4[0x180 / 2] = 0x3FFF;
        D_800962C4[0x182 / 2] = 0x3FFF;
    }
    D_800962C4[0x1B0 / 2] = 0x3FFF;
    D_800962C4[0x1B2 / 2] = 0x3FFF;
    D_800962C4[0x1AA / 2] = 0xC001;
    levels[0] = levels[2] = 128;
    levels[1] = levels[3] = 0;
    *D_800962B0 = 2;
    *D_800962B8 = levels[0];
    *D_800962BC = levels[1];
    *D_800962B0 = 3;
    *D_800962B4 = levels[2];
    *D_800962B8 = levels[3];
    *D_800962BC = 0x20;
    return 0;
}

/* Reset callback state and install the CD interrupt handler. */
void CD_initintr(void) {
    D_80095FF0 = 0;
    D_80095FEC = 0;
    D_80096000 = 0;
    *(u32 *)&D_80095FFC = 0;
    ResetCallback();
    InterruptCallback(2, callback);
}

/* Reset the drive and wait for initialization and demute to complete. */
s32 CD_init(void) {
    puts(D_80016160);
    printf(D_8001616C, D_800962CC);

    D_8009600D = 0;
    D_8009600C = 0;
    D_80095FF0 = 0;
    D_80095FEC = 0;
    D_80096000 = 0;
    *(u32 *)&D_80095FFC = 0;
    ResetCallback();
    InterruptCallback(2, callback);

    *D_800962B0 = 1;
    while (*D_800962BC & 7) {
        *D_800962B0 = 1;
        *D_800962BC = 7;
        *D_800962B8 = 7;
    }
    D_800962C9 = D_800962CA = 0;
    D_800962C8[0] = 2;
    *D_800962B0 = 0;
    *D_800962BC = 0;
    *D_800962C0 = 0x1325;

    CD_cw(1, NULL, NULL, 0);
    if (*(u32 *)&D_80095FFC & 0x10)
        CD_cw(1, NULL, NULL, 0);
    if (CD_cw(10, NULL, NULL, 0))
        return -1;
    if (CD_cw(12, NULL, NULL, 0))
        return -1;
    return CD_sync(0, NULL) == 2 ? 0 : -1;
}

INCLUDE_ASM("asm/nonmatchings/psyq/libcd/bios", CD_datasync);

/* Transfer a sector into the supplied buffer and wait for DMA completion. */
s32 CD_getsector(void *dest, s32 words) {
    *D_800962B0 = 0;
    *D_800962BC = 0x80;
    *D_800962E4 = 0x20943;
    *D_800962C0 = 0x1323;
    *D_800962E8 |= 0x8000;
    *D_800962EC = (u32)dest;
    *D_800962F0 = words | 0x10000;
    while (!(*D_800962B0 & 0x40))
        ;
    *D_800962F4 = 0x11000000;
    while (*D_800962F4 & 0x1000000)
        ;
    *D_800962C0 = 0x1325;
    return 0;
}

/* Set the parameter count for the test command. */
void CD_set_test_parmnum(s32 count) {
    D_80096294 = count;
}

/* Dispatch drive notifications and restore the CD register bank. */
void callback(void) {
    u8 bank = *D_800962B0 & 3;
    s32 flags;

    while ((flags = getintr()) != 0) {
        if ((flags & 4) && D_80095FF0)
            D_80095FF0(D_800962C8[1], D_8009B2B0);
        if ((flags & 2) && D_80095FEC)
            D_80095FEC(D_800962C8[0], D_8009B2A8);
    }
    *D_800962B0 = bank;
}
