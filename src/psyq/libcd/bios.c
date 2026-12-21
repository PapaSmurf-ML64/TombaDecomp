#include "common.h"

extern s32 D_80095FF8, D_80096000, D_80096004, D_80096294;
extern u8 D_80096008[];
extern volatile u8 *D_800962B0, *D_800962B4, *D_800962B8, *D_800962BC;
extern volatile u32 *D_800962C0;
extern u16 *D_800962C4;
extern volatile u8 D_800962C8[], D_800962C9, D_800962CA;
extern u8 D_8009B2A8[], D_8009B2B0[], D_8009B2B8[];
extern s32 getintr(void);
void CD_flush(void);
void callback(void);

extern u8 D_80016160[];
extern char D_8001616C[], D_800962CC[];
extern char D_80016070[], D_80016080[], D_8001609C[], D_800160A8[];
extern char D_800160C4[], D_800160D8[], D_800160F8[], D_80016100[];
extern char D_8001610C[], D_80016114[], D_80016124[], D_80016178[];
extern char *D_80096010[], *D_80096090[];
extern s32 D_800960B0[], D_800961B0[];
extern s32 D_80096130[][32];
extern s32 D_8009B2C0, D_8009B2C4;
extern char *D_8009B2C8;
extern volatile u32 *D_800962E4, *D_800962E8, *D_800962EC, *D_800962F0, *D_800962F4;

static inline void set_alarm(char *name) {
    D_8009B2C0 = VSync(-1) + 960;
    D_8009B2C4 = 0;
    D_8009B2C8 = name;
}

/* Bind D_8009B2C8 to $a1 so GCC 2.7.2 schedules its load ahead of the format
 * address and keeps D_800962C8[0] in $a0 rather than $a3. */
#define CHECK_ALARM(out)                                                                       \
    if (VSync(-1) > D_8009B2C0 || D_8009B2C4++ > 0x3C0000) {                                   \
        register char *name __asm__("a1");                                                     \
        puts(D_80016070);                                                                      \
        name = D_8009B2C8;                                                                     \
        printf(D_80016080, name, D_80096010[D_8009600D], D_80096090[D_800962C8[0]],            \
               D_80096090[D_800962C8[1]]);                                                     \
        CD_flush();                                                                            \
        (out) = -1;                                                                            \
    } else {                                                                                   \
        (out) = 0;                                                                             \
    }

static inline void copy_result(u8 *dst, u8 *src) {
    s32 i;

    if (dst) {
        for (i = 7; i != -1; i--) {
            *dst++ = *src++;
        }
    }
}

static inline void poll_callback(void) {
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

/* Read and acknowledge the pending CD interrupt, update state buffers, and return event flags. */
s32 getintr(void) {
    volatile u8 intr;
    u8 result[8];
    s32 i;
    s32 j;
    s32 err;

    *D_800962B0 = 1;
    intr = *D_800962BC & 7;
    if (intr == 0) {
        return 0;
    }
    err = 0;
    while (intr != (*D_800962BC & 7)) {
        intr = *D_800962BC & 7;
    }
    for (i = 0; i < 8 && (*D_800962B0 & 0x20); i++) {
        result[i] = *D_800962B4;
    }
    for (j = i; j < 8; j++) {
        result[j] = 0;
    }
    *D_800962B0 = 1;
    *D_800962BC = 7;
    *D_800962B8 = 7;

    if (intr != 3 || D_800961B0[D_8009600D] != 0) {
        if ((*(u32 *)&D_80095FFC & 0x10) == 0 && (result[0] & 0x10)) {
            D_80096004++;
        }
        *(u32 *)&D_80095FFC = *(volatile u8 *)&result[0];
        D_80096000 = result[1];
        err = *(u32 *)&D_80095FFC & 0x1D;
    }
    if (intr == 5 && D_80095FF8 > 0) {
        printf(D_8001609C);
        if (D_80095FF8 > 0) {
            printf(D_800160A8, D_80096010[D_8009600D], *(u32 *)&D_80095FFC, D_80096000);
        }
    }
    switch (intr) {
    case 3:
        if (err) {
            D_800962C8[0] = 5;
            copy_result(D_8009B2A8, result);
            return 2;
        }
        if (D_800960B0[D_8009600D]) {
            D_800962C8[0] = 3;
            copy_result(D_8009B2A8, result);
            return 1;
        }
        D_800962C8[0] = 2;
        copy_result(D_8009B2A8, result);
        return 2;
    case 2:
        D_800962C8[0] = err ? 5 : 2;
        copy_result(D_8009B2A8, result);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        D_800962C9 = err ? 5 : 1;
        copy_result(D_8009B2B0, result);
        *D_800962B0 = 0;
        *D_800962BC = 0;
        return 4;
    case 4:
        D_800962C9 = D_800962CA = 4;
        copy_result(D_8009B2B8, result);
        copy_result(D_8009B2B0, result);
        return 4;
    case 5:
        D_800962C8[0] = D_800962C9 = 5;
        copy_result(D_8009B2A8, result);
        copy_result(D_8009B2B0, result);
        return 6;
    default:
        puts(D_800160C4);
        printf(D_800160D8, intr);
        return 0;
    }
}

/* Wait for the current CD command to complete, or poll its status when mode is nonzero. */
s32 CD_sync(s32 mode, void *result) {
    s32 status;

    set_alarm(D_800160F8);
    do {
        s32 timed_out;

        CHECK_ALARM(timed_out);
        if (timed_out) {
            return -1;
        }
        if (CheckCallback()) {
            poll_callback();
        }
        status = D_800962C8[0];
        if (status == 2 || status == 5) {
            D_800962C8[0] = 2;
            copy_result(result, D_8009B2A8);
            return status;
        }
    } while (mode == 0);
    return 0;
}

/* Wait for a CD data-ready or data-end interrupt, or poll when mode is nonzero. */
s32 CD_ready(s32 mode, void *result) {
    s32 status;

    set_alarm(D_80016100);
    do {
        s32 timed_out;

        CHECK_ALARM(timed_out);
        if (timed_out) {
            return -1;
        }
        if (CheckCallback()) {
            poll_callback();
        }
        if ((status = D_800962C8[2]) != 0) {
            D_800962C8[2] = 0;
            copy_result(result, D_8009B2B8);
            return status;
        }
        if ((status = D_800962C8[1]) != 0) {
            D_800962C8[1] = 0;
            copy_result(result, D_8009B2B0);
            return status;
        }
    } while (mode == 0);
    return 0;
}

/* Issue a CD command with optional parameters and wait for acknowledge unless mode is nonzero. */
s32 CD_cw(u8 command, void *param, void *result, s32 mode) {
    s32 i;
    u8 *p;

    if (D_80095FF8 >= 2) {
        printf(D_8001610C, D_80096010[command]);
    }
    if (D_80096130[2][command] != 0 && param == NULL) {
        if (D_80095FF8 > 0) {
            printf(D_80016114, D_80096010[command]);
        }
        return -2;
    }
    CD_sync(0, NULL);
    if (command == 2) {
        p = param;
        for (i = 0; i < 4; i++) {
            D_80096008[i] = p[i];
        }
    }
    if (command == 14) {
        D_8009600C = *(u8 *)param;
    }
    D_800962C8[0] = 0;
    if (D_80096130[0][command]) {
        D_800962C9 = 0;
    }
    *D_800962B0 = 0;
    for (i = 0; i < D_80096130[2][command]; i++) {
        *D_800962B8 = ((u8 *)param)[i];
    }
    D_8009600D = command;
    *D_800962B4 = command;
    if (mode) {
        return 0;
    }
    set_alarm(D_80016124);
    while (D_800962C8[0] == 0) {
        s32 timed_out;

        CHECK_ALARM(timed_out);
        if (timed_out) {
            return -1;
        }
        if (CheckCallback()) {
            poll_callback();
        }
    }
    copy_result(result, D_8009B2A8);
    return D_800962C8[0] == 5 ? -1 : 0;
}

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

/* Wait for the CD DMA transfer to finish, or poll its status when mode is nonzero. */
s32 CD_datasync(s32 mode) {
    set_alarm(D_80016178);
    while (1) {
        s32 timed_out;

        CHECK_ALARM(timed_out);
        if (timed_out) {
            return -1;
        }
        if (*D_800962F4 & 0x1000000) {
            if (mode) {
                return 1;
            }
        } else {
            return 0;
        }
    }
}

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
