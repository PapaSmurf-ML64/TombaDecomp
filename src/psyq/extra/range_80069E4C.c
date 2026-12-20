#include "retail_pad.h"

/* A cursor field keeps the same address through the copy loop. */
extern struct { u8 *data; } D_8009B300;

typedef struct {
    u8 size;
    u8 *data;
} PadEntry;

/* Collect words, five-byte records and variable-length data from controller responses. */
s32 func_80069E4C(PadState *pad) {
    u8 *row;
    PadEntry *entry;
    u8 *src;
    s32 length;

    switch (pad->stage) {
    case 2:
        ((u16 *)pad->buffer)[pad->index] = pad->response[5] + (pad->response[4] << 8);
        if (++pad->index < pad->unkE3)
            return 0;
        pad->index = 0;
        break;
    case 3:
        row = pad->table + pad->index * 5;
        row[0] = pad->response[4];
        row[1] = pad->response[5] & 127;
        row[2] = pad->response[6];
        row[3] = pad->response[7];
        {
            s32 flags = pad->response[5];
            row[4] = flags >> 7;
        }
        if (++pad->index < pad->unkE9)
            return 0;
        pad->index = 0;
        pad->unk48 = 0;
        break;
    case 4:
        entry = &((PadEntry *)pad->entries)[pad->index];
        if (pad->unk48 == 0) {
            entry->size = pad->unk48 = pad->response[4];
            src = &pad->response[5];
            length = 3;
            if (pad->index == 0)
                D_8009B300.data = entry->data = pad->entries + pad->count * 8;
            else
                D_8009B300.data = entry->data = entry[-1].data + ((entry[-1].size + 3) & ~3);
        } else {
            src = &pad->response[2];
            length = 6;
        }
        while (--length != -1 && pad->unk48) {
            u8 *dst = D_8009B300.data;
            *dst = *src++;
            D_8009B300.data = dst + 1;
            pad->unk48--;
        }
        /* Both incomplete paths return through the same branch. */
        if (pad->unk48) {
waiting:
            return 0;
        }
        if (++pad->index >= pad->count) {
            pad->status = 6;
            pad->stage = 0xFE;
            return 0;
        }
        pad->unk48 = 0;
        goto waiting;
    }
    return 1;
}
