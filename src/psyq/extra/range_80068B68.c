#include "retail_pad.h"

typedef struct {
    u8 size;
    u8 *data;
} PadEntry;

extern PadState *(*D_80097524)(s32);

extern void func_80069AAC();
extern s32 func_8006A0C0(PadState *pad, u8 *mapping);
extern s32 func_8006A20C(PadState *pad, u8 mode, u8 lock);

/* Query controller type, mode, or capability table fields by selector. */
s32 func_80068B68(s32 port, s32 type, s32 index) {
    PadState *p = D_80097524(port);

    switch (type) {
    case 1:
        return p->type;
    case 2:
        return p->unkE6;
    case 3:
        return p->unkE4;
    case 4:
        if (index < 0)
            return p->unkE3;
        if (index < p->unkE3)
            return ((u16 *)p->buffer)[index];
        return 0;
    case 100:
        return *(s32 *)&p->unk4A[2];
    default:
        return 0;
    }
}

/* Query actuator descriptor count or a specific field of an actuator record. */
s32 func_80068C60(s32 port, s32 index, s32 field) {
    PadState *p = D_80097524(port);
    u8 *row;

    if (index < 0)
        return p->unkE9;
    if (index < p->unkE9) {
        row = p->table + index * 5;
        switch (field) {
        case 1:
            return row[0];
        case 2:
            return row[1];
        case 3:
            return row[2];
        case 4:
            return row[3];
        case 5:
            return row[4];
        }
    }
    return 0;
}

/* Query combination descriptor count, entry length, or entry byte. */
s32 func_80068D34(s32 port, s32 index, s32 sub) {
    PadState *p = D_80097524(port);
    PadEntry *entry;

    if (index < 0)
        return p->count;
    if (index < p->count) {
        entry = &((PadEntry *)p->entries)[index];
        if (sub < 0)
            return entry->size;
        if (sub < entry->size)
            return entry->data[sub];
        return 0;
    }
    return 0;
}

/* Start setting the actuator alignment mapping for a controller port. */
s32 func_80068DDC(s32 port, u8 *mapping) {
    return func_8006A0C0(D_80097524(port), mapping);
}

/* Start changing the main mode and lock flag for a controller port. */
s32 func_80068E14(s32 port, s32 mode, s32 lock) {
    return func_8006A20C(D_80097524(port), mode, lock);
}

/* Set the actuator output buffer and length for a controller port. */
void func_80068E5C(s32 port, u8 *output, s32 size) {
    func_80069AAC(D_80097524(port), output, size);
}
