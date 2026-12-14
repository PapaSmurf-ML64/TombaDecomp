#include "common.h"

typedef struct {
    u8 unk00[3];
    u8 state;
    const u8 *data;
} X13DataState;

typedef struct {
    s32 unk00;
    s32 dataOffset;
} X13DataHeader;

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115304);

void func_80115304(Obj *obj);

/* Copy and clamp player X, then return the player for the Y update. */
static inline Obj *clamp_player_x(Obj *obj) {
    Fix32 *x;
    Obj *player;

    ((Fix32 *)obj->unk34)->w = *(s32 *)D_800A53D8;
    player = &D_800A5398;
    x = (Fix32 *)obj->unk34;
    if (x->h.i > *(s16 *)&obj->unk2E) {
        x->w = *(s16 *)&obj->unk2E << 16;
    } else if (x->h.i < *(s16 *)&obj->unk2C) {
        x->w = *(s16 *)&obj->unk2C << 16;
    }
    return player;
}

/* Clamp both copied coordinates to the object's bounds. */
void func_80115584(Obj *obj) {
    Obj *player = clamp_player_x(obj);

    /* Volatile stores keep the scratchpad address in one register here. */
    *(volatile s32 *)&D_1F8000F0 = player->y.w;
    if (((Fix32 *)&D_1F8000F0)->h.i > *(s16 *)((u8 *)obj + 0x32)) {
        *(volatile s32 *)&D_1F8000F0 = *(s16 *)((u8 *)obj + 0x32) << 16;
    } else if (((Fix32 *)&D_1F8000F0)->h.i < (s16)obj->unk30) {
        *(volatile s32 *)&D_1F8000F0 = (s16)obj->unk30 << 16;
    }
}

/* Run the area-zero update or clamp player coordinates to the object's bounds. */
void func_80115620(Obj *obj) {
    if (D_8009BCCA == 0) {
        func_80115304(obj);
    } else {
        Obj *player = clamp_player_x(obj);

        /* A scalar bound load keeps it after the scratchpad copy. */
        D_1F8000F0 = player->y.w;
        if (((Fix32 *)&D_1F8000F0)->h.i > *(s16 *)((u8 *)obj + 0x32)) {
            D_1F8000F0 = *(s16 *)((u8 *)obj + 0x32) << 16;
        } else if (((Fix32 *)&D_1F8000F0)->h.i < (s16)obj->unk30) {
            D_1F8000F0 = (s16)obj->unk30 << 16;
        }
    }
}

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801156E8);

/* Set the state to 1 and resolve the data pointer from the header. */
void func_80115A30(X13DataState *state, const X13DataHeader *header) {
    s32 offset = header->dataOffset;

    state->state = 1;
    state->data = (const u8 *)header + offset;
}

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115A48);

/* NONMATCHING: subtype 1 setup constants use a different register, 6/193 words differ. */
INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_8011602C);
