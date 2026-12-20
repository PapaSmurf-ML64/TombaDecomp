#include "common.h"

extern volatile u32 *D_80097C58, *D_80097C5C;
extern volatile u32 *D_80097C4C, *D_80097C50, *D_80097C54;
extern u8 D_80097C88[];
extern u32 D_80097C9C, D_80097CA0;
extern s32 D_80097C68, D_80097C6C, D_80097C74, D_80097C98;
extern char D_80016328[], D_80016338[], D_80016348[], D_8001635C[];

void _spu_FwaitFs(void);
void _spu_FsetDelayR(void);
void _spu_FsetDelayW(void);
void _spu_writeByIO(void *data, u32 size);

/* Initialize the SPU and, on a cold start, reset all 24 voices. */
s32 _spu_init(s32 mode) {
    u32 polls;
    s32 i;

    *D_80097C58 |= 0xB0000;
    D_80097C64 = 0;
    D_80097C68 = 0;
    D_80097C60 = 0;
    D_80097C48[0x180 / 2] = 0;
    D_80097C48[0x182 / 2] = 0;
    D_80097C48[0x1AA / 2] = 0;
    _spu_FwaitFs();
    D_80097C48[0x180 / 2] = 0;
    D_80097C48[0x182 / 2] = 0;
    polls = 0;
    while (D_80097C48[0x1AE / 2] & 0x7FF) {
        if (++polls > 0xF00) {
            printf(D_80016328, D_80016338);
            break;
        }
    }
    D_80097C6C = 2;
    D_80097C70 = 3;
    D_80097C74 = 8;
    D_80097C78 = 7;
    D_80097C48[0x1AC / 2] = 4;
    D_80097C48[0x184 / 2] = 0;
    D_80097C48[0x186 / 2] = 0;
    D_80097C48[0x18C / 2] = 0xFFFF;
    D_80097C48[0x18E / 2] = 0xFFFF;
    D_80097C48[0x198 / 2] = 0;
    D_80097C48[0x19A / 2] = 0;
    for (i = 0; i < 10; i++)
        D_8009C948[i] = 0;
    if (!mode) {
        D_80097C60 = 0x200;
        D_80097C48[0x190 / 2] = 0;
        D_80097C48[0x192 / 2] = 0;
        D_80097C48[0x194 / 2] = 0;
        D_80097C48[0x196 / 2] = 0;
        D_80097C48[0x1B0 / 2] = 0;
        D_80097C48[0x1B2 / 2] = 0;
        D_80097C48[0x1B4 / 2] = 0;
        D_80097C48[0x1B6 / 2] = 0;
        _spu_writeByIO(D_80097C88, 16);
        for (i = 0; i < 24; i++) {
            D_80097C48[i * 8 + 0] = 0;
            D_80097C48[i * 8 + 1] = 0;
            D_80097C48[i * 8 + 2] = 0x3FFF;
            D_80097C48[i * 8 + 3] = 0x200;
            D_80097C48[i * 8 + 4] = 0;
            D_80097C48[i * 8 + 5] = 0;
        }
        D_80097C48[0x188 / 2] = 0xFFFF;
        D_80097C48[0x18A / 2] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        D_80097C48[0x18C / 2] = 0xFFFF;
        D_80097C48[0x18E / 2] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }
    D_80097C7C = 1;
    D_80097C48[0x1AA / 2] = 0xC000;
    D_80097C80 = 0;
    D_80097C84 = 0;
    return 0;
}

/* Transfer halfwords to sound RAM in batches of up to 64 bytes. */
void _spu_writeByIO(void *data, u32 size) {
    u16 *src = data;
    u16 status, control;
    s32 chunk, i;
    u32 polls;

    status = D_80097C48[0x1AE / 2] & 0x7FF;
    D_80097C48[0x1A6 / 2] = D_80097C60;
    _spu_FwaitFs();
    while (size) {
        chunk = size > 64 ? 64 : size;
        for (i = 0; i < chunk; i += 2)
            D_80097C48[0x1A8 / 2] = *src++;
        control = D_80097C48[0x1AA / 2];
        control = (control & ~0x30) | 0x10;
        D_80097C48[0x1AA / 2] = control;
        _spu_FwaitFs();
        polls = 0;
        while (D_80097C48[0x1AE / 2] & 0x400) {
            if (++polls > 0xF00) {
                printf(D_80016328, D_80016348);
                break;
            }
        }
        _spu_FwaitFs();
        _spu_FwaitFs();
        size -= chunk;
    }
    control = D_80097C48[0x1AA / 2];
    control &= ~0x30;
    D_80097C48[0x1AA / 2] = control;
    polls = 0;
    while ((D_80097C48[0x1AE / 2] & 0x7FF) != status) {
        if (++polls > 0xF00) {
            printf(D_80016328, D_8001635C);
            break;
        }
    }
}

/* End the DMA transfer and notify the callback or event listener. */
void _spu_FiDMA(void) {
    u32 polls;

    if (!D_80097C98) {
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }
    D_80097C48[0x1AA / 2] &= ~0x30;
    polls = 0;
    while (D_80097C48[0x1AA / 2] & 0x30) {
        if (++polls > 0xF00)
            break;
    }
    if (D_80097C80)
        D_80097C80();
    else
        DeliverEvent(0xF0000009, 0x20);
}

/* Set up a block DMA read from sound RAM. */
void _spu_r_(void *dest, u16 address, u32 blocks) {
    D_80097C48[0x1A6 / 2] = address;
    _spu_FwaitFs();
    _spu_FwaitFs();
    D_80097C48[0x1AA / 2] |= 0x30;
    _spu_FwaitFs();
    _spu_FwaitFs();
    _spu_FsetDelayR();
    *D_80097C4C = (u32)dest;
    *D_80097C50 = (blocks << 16) | 16;
    D_80097C98 = 1;
    *D_80097C54 = 0x1000200;
}

/* Set the transfer address, select direction or launch the DMA request. */
s32 _spu_t(s32 command, ...) {
    /* On this ABI each trailing argument occupies one word after command. */
    u32 *args = (u32 *)(&command + 1);
    u32 argument, polls, dma;
    u16 control;

    switch (command) {
    case 2:
        argument = *args++;
        D_80097C60 = argument >> D_80097C70;
        D_80097C48[0x1A6 / 2] = D_80097C60;
        break;
    case 1:
        D_80097C98 = 0;
        polls = 0;
        while (D_80097C48[0x1A6 / 2] != D_80097C60) {
            if (++polls > 0xF00)
                return -2;
        }
        control = D_80097C48[0x1AA / 2];
        control = (control & ~0x30) | 0x20;
        D_80097C48[0x1AA / 2] = control;
        break;
    case 0:
        D_80097C98 = 1;
        polls = 0;
        while (D_80097C48[0x1A6 / 2] != D_80097C60) {
            if (++polls > 0xF00)
                return -2;
        }
        control = D_80097C48[0x1AA / 2];
        control |= 0x30;
        D_80097C48[0x1AA / 2] = control;
        break;
    case 3:
        control = D_80097C98 == 1 ? 0x30 : 0x20;
        polls = 0;
        while ((D_80097C48[0x1AA / 2] & 0x30) != control) {
            if (++polls > 0xF00)
                return -2;
        }
        /* Advance to the length in each arm so GCC schedules the increment
           with the delay selection and reuses one local for both arguments. */
        if (D_80097C98 == 1) {
            args++;
            _spu_FsetDelayR();
        } else {
            args++;
            _spu_FsetDelayW();
        }
        argument = args[-1];
        D_80097C9C = argument;
        argument = *args;
        D_80097CA0 = argument / 64 + ((argument % 64) != 0);
        *D_80097C4C = D_80097C9C;
        *D_80097C50 = (D_80097CA0 << 16) | 16;
        dma = 0x1000201;
        if (D_80097C98 == 1)
            dma = 0x1000200;
        *D_80097C54 = dma;
        break;
    }
    return 0;
}

/* Use DMA or programmed I/O to write sound RAM. */
u32 _spu_write(void *data, u32 size) {
    if (!D_80097C64) {
        _spu_t(2, (u32)D_80097C60 << D_80097C70);
        _spu_t(1);
        _spu_t(3, data, size);
    } else {
        _spu_writeByIO(data, size);
    }
    return size;
}

/* Start a DMA read at the current transfer address. */
u32 _spu_read(void *data, u32 size) {
    _spu_t(2, (u32)D_80097C60 << D_80097C70);
    _spu_t(0);
    _spu_t(3, data, size);
    return size;
}

/* Write a register, optionally converting a byte address to SPU units. */
void _spu_FsetRXX(s32 reg, u32 value, s32 shift) {
    if (shift == 0)
        D_80097C48[reg] = value;
    else
        D_80097C48[reg] = value >> D_80097C70;
}

/* Align a transfer address and optionally update the selected register. */
u32 _spu_FsetRXXa(s32 reg, u32 address) {
    u16 units;

    if (D_80097C6C && address % D_80097C74) {
        address += D_80097C74;
        address &= ~D_80097C78;
    }
    units = address >> D_80097C70;
    switch (reg) {
    case -1:
        return units;
    case -2:
        return address;
    default:
        D_80097C48[reg] = units;
    }
    return address;
}

/* Return a register in raw units or as a byte address. */
u32 _spu_FgetRXXa(s32 reg, s32 mode) {
    u16 value = D_80097C48[reg];

    if (mode == -1)
        return value;
    return (u32)value << D_80097C70;
}

/* Set the SPU DMA channel priority. */
void _spu_FsetPCR(s32 high) {
    *D_80097C58 &= ~0x70000;
    if (high)
        *D_80097C58 |= 0x30000;
    else
        *D_80097C58 |= 0x50000;
}

/* Select the SPU bus delay for writes. */
void _spu_FsetDelayW(void) {
    *D_80097C5C = (*D_80097C5C & 0xF0FFFFFF) | 0x20000000;
}

/* Select the SPU bus delay for reads. */
void _spu_FsetDelayR(void) {
    *D_80097C5C = (*D_80097C5C & 0xF0FFFFFF) | 0x22000000;
}

/* Delay between SPU accesses. Volatile keeps the loop's timed memory operations. */
void _spu_FwaitFs(void) {
    volatile s32 i;
    volatile u32 value = 13;

    for (i = 0; i < 240; i++)
        value *= 3;
}
