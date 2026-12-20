#ifndef RETAIL_PAD_H
#define RETAIL_PAD_H

#include "common.h"

/* Each controller port and each of its attached slots uses 240 bytes. */

struct PadState {
    u8 *buffer, *table, *entries;
    PadState *children, *parent;
    void (*send)(PadState *);
    s32 (*receive)(PadState *);
    u8 unk1C[4];
    u8 *mapping;
    u8 argument, unk25[3];
    u8 *output, *args, *result;
    union {
        u32 word;
        struct {
            u8 outputSize, argCount, command, lastCommand;
        } fields;
    } request;
    u8 unk38, unk39[3];
    u8 *response, *tx;
    u8 rxIndex, txIndex, stage, index, unk48, status;
    u8 unk4A[7];
    u8 mode, lock, sameMode, unk54[3], enabled[6];
    u8 alignment[6];
    u8 storage[128];
    u8 unkE3, unkE4, unkE5;
    u16 unkE6;
    u8 type, unkE9, count, unkEB;
    s32 size;
};

#endif
