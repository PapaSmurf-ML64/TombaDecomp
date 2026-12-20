#include "common.h"

extern u32 D_8007FB08, D_8007FB8C;
extern u32 D_8007FB0C[16], D_8007FB4C[16], D_8007FB90[32];
extern volatile u32 *D_8007FC10, *D_8007FC14, *D_8007FC18;
extern volatile u32 *D_8007FC1C, *D_8007FC20, *D_8007FC24;
extern volatile u32 *D_8007FC40, *D_8007FC44, *D_8007FC48;
extern char D_80015A2C[], D_80015A48[], D_80015A58[];
extern char D_80015A68[], D_80015A90[], D_80015AC8[];

void MDEC_reset(s32 mode);
void MDEC_in(u32 *buffer, u32 words);
void MDEC_out(void *buffer, u32 words);
s32 MDEC_in_sync(void);
s32 MDEC_out_sync(void);
u32 MDEC_status(void);
s32 timeout(char *message);

/* Reset the decoder and initialize callbacks on a full reset. */
void DecDCTReset(s32 mode) {
    if (mode == 0) {
        ResetCallback();
    }
    MDEC_reset(mode);
}

/* Copy the two quantization tables and the scale table into the environment. */
u32 *DecDCTGetEnv(u32 *env) {
    u32 *src;
    u32 *dst;
    s32 i;

    dst = env;
    src = D_8007FB0C;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = env + 16;
    src = D_8007FB4C;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = env + 32;
    src = D_8007FB90;
    for (i = 31; i != -1; i--) {
        *dst++ = *src++;
    }
    return env;
}

/* Replace both quantization tables and upload the decoder tables. */
u32 *DecDCTPutEnv(u32 *env) {
    u32 *src;
    u32 *dst;
    s32 i;

    dst = D_8007FB0C;
    src = env;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = D_8007FB4C;
    src = env + 16;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    MDEC_in(&D_8007FB08, 32);
    MDEC_in(&D_8007FB8C, 32);
    return env;
}

/* Read the word count from the command header. */
s32 DecDCTBufSize(u32 *buffer) {
    return *buffer & 0xFFFF;
}

/* Set the output format flags before sending a compressed block. */
void DecDCTin(void *buffer, s32 mode) {
    u32 *command = buffer;

    if (mode & 1) {
        *command &= ~0x08000000;
    } else {
        *command |= 0x08000000;
    }
    if (mode & 2) {
        *command |= 0x02000000;
    } else {
        *command &= ~0x02000000;
    }
    MDEC_in(command, *command & 0xFFFF);
}

/* Transfer decoded words to the destination buffer. */
void DecDCTout(void *buffer, s32 words) {
    MDEC_out(buffer, words);
}

/* Wait for input completion or poll the busy flag. */
s32 DecDCTinSync(s32 mode) {
    s32 result;

    if (mode == 0) {
        result = MDEC_in_sync();
    } else {
        result = (MDEC_status() >> 29) & 1;
    }
    return result;
}

/* Wait for output completion or poll the output status bit. */
s32 DecDCToutSync(s32 mode) {
    s32 result;

    if (mode == 0) {
        result = MDEC_out_sync();
    } else {
        result = (MDEC_status() >> 24) & 1;
    }
    return result;
}

/* Install the input DMA callback. */
void DecDCTinCallback(DataCallback callback) {
    DMACallback(0, callback);
}

/* Install the output DMA callback. */
void DecDCToutCallback(DataCallback callback) {
    DMACallback(1, callback);
}

/* Reset the decoder and DMA channels, optionally reloading the tables. */
void MDEC_reset(s32 mode) {
    switch (mode) {
    case 0:
        *D_8007FC44 = 0x80000000;
        *D_8007FC18 = 0;
        *D_8007FC24 = 0;
        *D_8007FC44 = 0x60000000;
        MDEC_in(&D_8007FB08, 32);
        MDEC_in(&D_8007FB8C, 32);
        break;
    case 1:
        *D_8007FC44 = 0x80000000;
        *D_8007FC18 = 0;
        *D_8007FC24 = 0;
        (void)*D_8007FC24;
        *D_8007FC44 = 0x60000000;
        break;
    default:
        printf(D_80015A2C, mode);
        break;
    }
}

/* Write the decoder command and send the following data by DMA. */
void MDEC_in(u32 *buffer, u32 words) {
    MDEC_in_sync();
    *D_8007FC48 |= 0x88;
    *D_8007FC10 = (u32)(buffer + 1);
    *D_8007FC14 = ((words >> 5) << 16) | 32;
    *D_8007FC40 = *buffer;
    *D_8007FC18 = 0x01000201;
}

/* Start decoder output DMA in blocks of 32 words. */
void MDEC_out(void *buffer, u32 words) {
    MDEC_out_sync();
    *D_8007FC48 |= 0x88;
    *D_8007FC24 = 0;
    *D_8007FC1C = (u32)buffer;
    *D_8007FC20 = ((words >> 5) << 16) | 32;
    *D_8007FC24 = 0x01000200;
}

/* Wait for the decoder to finish processing the input. */
s32 MDEC_in_sync(void) {
    volatile s32 count = 0x100000;

    while (*D_8007FC44 & 0x20000000) {
        if (--count == -1) {
            timeout(D_80015A48);
            return -1;
        }
    }
    return 0;
}

/* Wait for the output DMA channel to become idle. */
s32 MDEC_out_sync(void) {
    volatile s32 count = 0x100000;

    while (*D_8007FC24 & 0x01000000) {
        if (--count == -1) {
            timeout(D_80015A58);
            return -1;
        }
    }
    return 0;
}

/* Read the decoder status register. */
u32 MDEC_status(void) {
    return *D_8007FC44;
}

/* Report a stalled transfer and reset the decoder and both DMA channels. */
s32 timeout(char *message) {
    u32 status;

    printf(D_80015AC8, message);
    status = *D_8007FC44;
    printf(D_80015A68, (*D_8007FC18 >> 24) & 1, (*D_8007FC24 >> 24) & 1,
           *D_8007FC10, *D_8007FC1C);
    printf(D_80015A90, ~status >> 31, (status >> 30) & 1, (status >> 29) & 1,
           (status >> 28) & 1, (status >> 27) & 1, (status >> 25) & 1, (status >> 23) & 1);
    *D_8007FC44 = 0x80000000;
    *D_8007FC18 = 0;
    *D_8007FC24 = 0;
    (void)*D_8007FC24;
    *D_8007FC44 = 0x60000000;
    return 0;
}
