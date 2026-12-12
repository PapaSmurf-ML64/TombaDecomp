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

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115584);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801155A8);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115608);

extern s32 D_1F8000F0;
void func_80115304(Obj *obj);

/* Run the area-zero update or clamp player coordinates to the object's bounds. */
void func_80115620(Obj *obj) {
    Fix32 *x;
    Obj *player;

    if (D_8009BCCA == 0) {
        func_80115304(obj);
    } else {
        ((Fix32 *)obj->unk34)->w = *(s32 *)D_800A53D8;
        player = &D_800A5398;
        x = (Fix32 *)obj->unk34;
        if (x->h.i > *(s16 *)&obj->unk2E) {
            x->w = *(s16 *)&obj->unk2E << 16;
        } else if (x->h.i < *(s16 *)&obj->unk2C) {
            x->w = *(s16 *)&obj->unk2C << 16;
        }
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

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801158DC);

/* Set the state to 1 and resolve the data pointer from the header. */
void func_80115A30(X13DataState *state, const X13DataHeader *header) {
    s32 offset = header->dataOffset;

    state->state = 1;
    state->data = (const u8 *)header + offset;
}

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115A48);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115C70);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115D0C);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_8011602C);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801160A0);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116330);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116814);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116C78);

typedef struct {
    s16 x, y;
    u8 u, v;
} X13SpriteRecord;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} X13Tag;

typedef struct {
    X13Tag tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} X13Sprite;

extern X13SpriteRecord D_80117560[], D_80117574[], D_801175AC[], D_801175F4[];
extern s32 D_8009BCD4;
void func_80116E9C(X13SpriteRecord *record);
void func_80116F60(s32 value, s32 x, s32 y);
void func_80117164(s32 first, s32 second, s32 x, s32 y);

/* Draw four sprite lists and the four rows of numbers beside them. */
void func_80116D04(s32 first, s32 second, s32 third, s32 fourth) {
    X13SpriteRecord *record;

    for (record = D_80117560; record->x != -1; ) {
        func_80116E9C(record++);
    }
    for (record = D_80117574; record->x != -1; ) {
        func_80116E9C(record++);
    }
    for (record = D_801175AC; record->x != -1; ) {
        func_80116E9C(record++);
    }
    for (record = D_801175F4; record->x != -1; ) {
        func_80116E9C(record++);
    }
    func_80116F60(D_8009BCD4, 192, 60);
    func_80117164(first, second, 192, 92);
    func_80116F60(third, 192, 124);
    func_80116F60(fourth, 192, 156);
    if (GetGraphType() != 1) {
        GetGraphType();
    }
    func_8004F24C(14, 5);
}

/* Link an 8 by 16 sprite from the record into ordering-table entry 5. */
void func_80116E9C(X13SpriteRecord *record) {
    X13Sprite *sprite = (X13Sprite *)D_1F800164;

    sprite->tag.len = 4;
    sprite->code = 0x65;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code &= ~2;
    sprite->x = record->x;
    sprite->y = record->y;
    sprite->u = record->u;
    sprite->v = record->v;
    sprite->w = 8;
    sprite->h = 16;
    sprite->clut = 0x7812;
    sprite->tag.addr = ((X13Tag *)D_1F8001E0)[5].addr;
    ((X13Tag *)D_1F8001E0)[5].addr = (u32)sprite;
    D_1F800164 += sizeof(*sprite);
}

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116F60);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116FFC);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_8011700C);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80117164);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801172E8);
