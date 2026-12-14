#include "common.h"

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13_display", func_80116330);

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
void func_80116F60(s32 value, s16 x, s16 y);
void func_80117164(s32 first, s32 second, s16 x, s16 y);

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

void func_80117378(s32, s16, s16);

/* Draw the low eight decimal digits, skipping leading zeros. */
void func_80116F60(s32 value, s16 x, s16 y) {
    s32 digits[8];
    s32 i;
    s32 started;

    digits[0] = value / 10000000 % 10;
    digits[1] = value / 1000000 % 10;
    digits[2] = value / 100000 % 10;
    digits[3] = value / 10000 % 10;
    digits[4] = value / 1000 % 10;
    digits[5] = value / 100 % 10;
    digits[6] = value / 10 % 10;
    digits[7] = value % 10;
    started = 0;
    for (i = 0; i < 8; i++) {
        if (started || digits[i] != 0 || i == 7) {
            func_80117378(digits[i], x, y);
            x += 8;
            started = 1;
        }
    }
}

/* Draw up to three digits, a separator and two zero-padded digits. */
void func_80117164(s32 first, s32 second, s16 x, s16 y) {
    s32 digit1 = first / 100 % 10;
    s32 digit2 = first / 10 % 10;
    s32 digit3 = first % 10;

    if (digit1 != 0) {
        func_80117378(digit1, x, y);
        func_80117378(digit2, x + 8, y);
        func_80117378(digit3, x + 16, y);
        x += 24;
    } else if (digit2 != 0) {
        func_80117378(digit2, x, y);
        func_80117378(digit3, x + 8, y);
        x += 16;
    } else {
        func_80117378(digit3, x, y);
        x += 8;
    }
    func_80117378(10, x, y);
    x += 8;
    /* Reuse the first two digit slots to preserve register allocation. */
    digit1 = second / 10 % 10;
    digit2 = second % 10;
    func_80117378(digit1, x, y);
    x += 8;
    func_80117378(digit2, x, y);
}

extern u16 D_80117454[][2];

/* Draw one glyph at the supplied coordinates using its texture entry. */
void func_80117378(s32 glyph, s16 x, s16 y) {
    X13Sprite *sprite = (X13Sprite *)D_1F800164;

    sprite->tag.len = 4;
    sprite->code = 0x65;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code &= ~2;
    sprite->x = x;
    sprite->y = y;
    sprite->u = D_80117454[glyph][0];
    sprite->v = D_80117454[glyph][1];
    sprite->w = 8;
    sprite->h = 16;
    sprite->clut = 0x7812;
    sprite->tag.addr = ((X13Tag *)D_1F8001E0)[5].addr;
    ((X13Tag *)D_1F8001E0)[5].addr = (u32)sprite;
    D_1F800164 += sizeof(*sprite);
}
