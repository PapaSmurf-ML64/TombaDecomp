#include "common.h"

typedef struct {
    s16 op, arg;
} X13Command;

extern X13Command *D_8011754C[];
extern s16 D_80117550[], D_80117552[];
extern u16 D_8009C642;
extern s32 D_80119C74, D_80119C78, D_80119C7C, D_80119C80;
#ifdef VERSION_JP
extern char D_800A1588[];
extern int sprintf(char *, const char *, ...);
#else
void func_80116D04(s32, s32, s32, s32);
#endif

/* Dispatch script records, including the progress display and its messages. */
void func_80116330(Obj *obj) {
    u8 state = obj->state;
    X13Command *cmd;
    /* Share a base register for the player and its X coordinate in command 9. */
    void *player;
    s32 i;
    s16 *x;
    u16 pos;
    /* Retain the original frame size. */
    u8 pad[16];

    switch (state) {
    case 0:
        /* Scalar stores keep the script indices ahead of the state change. */
        *(s16 *)&obj->animSelect = 0;
        *(s16 *)&obj->unkB6 = 0;
        obj->active = 2;
        *(u16 *)&obj->timer = 0;
        D_8009C3F0 = 0;
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
        cmd = D_8011754C[obj->animSelect];
        cmd += obj->unkB6;
        player = &D_800A5398;
        switch (cmd->op) {
        case 0:
#ifndef VERSION_JP
            D_1F8001D4->mode = 2;
            D_1F8001D4->exitRequest = 0;
            D_1F8001D4->step = 0;
#endif
            break;
        case 1:
#ifdef VERSION_JP
            ((struct { u8 v; } *)&D_8009C3F0)->v = cmd->arg;
            obj->unkB6++;
            break;
#else
            D_8009C3F0 = cmd->arg;
            /* Share the script increment with the final display state. */
            goto advance;
#endif
        case 2:
            if (!obj->timer) {
                obj->timer = cmd->arg;
            } else if (!--obj->timer) {
                obj->substate = 0;
                obj->unkB6++;
            }
            break;
        case 3:
            switch (obj->substate) {
            case 0:
                if (*(u16 *)&((Obj *)player)->state == 0x6505) {
                    D_8009BCA2 = 1;
                    D_8009BCA7 = 1;
                    obj->timer = 1;
                    obj->substate++;
                }
                break;
            case 1:
                if (!--obj->timer) {
                    D_800A5398.state = 5;
                    D_800A5398.substate = 0x64;
                    D_800A5398.substate2 = 0;
                    D_800A53C6 = 1;
                    func_800EDDDC(player, 0, 0);
                    obj->substate = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 4:
            i = (D_8009C3F0 & 15) * 2;
            obj->parent = func_80030734(2, cmd->arg, D_80117550[i], D_80117552[i]);
            obj->unkB6++;
            break;
        case 5:
            if (obj->parent->state >= 2) {
                obj->parent->state++;
                obj->unkB6++;
            }
            break;
        case 6:
            func_8001E220(cmd->arg, 0, 0);
            obj->unkB6++;
            break;
        case 7:
            func_8001E31C(cmd->arg, 0);
            obj->unkB6++;
            break;
        case 9:
            player = &D_800A53AA;
            pos = *(s16 *)player;
            D_8009BCA0.unk3D = 3;
            *(s16 *)player = pos + 1;
#ifdef VERSION_JP
            obj->unkB6++;
            break;
#else
            goto advance;
#endif
        case 10:
            x = &D_800A53AA;
            (*x)++;
            if (D_8009BCA0.unk3D == 1) {
                D_800A5398.state = 5;
                D_800A5398.substate = 0x40;
                D_800A5398.substate2 = 0;
                D_800A5398.inView = 0;
                obj->unkB6++;
            }
            break;
        case 11:
            D_8009BCA0.unk3D = 4;
            obj->unkB6++;
            break;
        case 12:
            if (!D_8009BCA0.unk3D) {
                obj->unkB6++;
            }
            break;
        case 13:
            D_1F8001CC = 1;
            D_1F8001CD = 20;
            D_1F8001C6 = 2;
            func_80020C00(0);
            func_80017154(1, D_8001F1C0);
            obj->unkB6++;
            break;
        case 14:
            func_8002065C();
            obj->unkB6++;
            break;
        case 15:
            switch (obj->substate) {
            case 0:
                D_800A53C6 = 0;
                func_800EDDDC(player, 1, 0);
                obj->substate++;
                break;
            case 1:
                x = &D_800A53AA;
                if (++*x >= 261) {
                    D_800A53C6 = 1;
                    func_800EDDDC(player, 0, 0);
                    obj->substate = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 16:
            switch (obj->substate) {
            case 0:
                D_800A53C6 = 0;
                func_800EDDDC(player, 1, 0);
                obj->substate++;
                break;
            case 1:
                x = &D_800A53AA;
                if (++*x >= 331) {
                    obj->substate = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 17:
#ifdef VERSION_JP
            switch (obj->substate) {
            case 0:
                D_80119C74 = D_8009BCD0 / 216000 % 1000;
                D_80119C78 = D_8009BCD0 / 3600 % 60;
                D_80119C7C = 0;
                for (i = 0; i < 256; i++) {
                    if (i != 18 && D_8009C10C[i]) {
                        D_80119C7C++;
                    }
                }
                D_80119C80 = 0;
                for (i = 0; i < 256; i++) {
                    if (i != 18 && D_8009C10C[i] == 0xFF) {
                        D_80119C80++;
                    }
                }
                obj->timer = 600;
                obj->substate++;
                /* Fall through. */
            case 1:
                sprintf(D_800A1588, "TIME  %3d:%2d", D_80119C74, D_80119C78);
                func_80023AA4(0x20, 0x40, 0, D_800A1588);
                sprintf(D_800A1588, "AP    %8ld", D_8009BCD4);
                func_80023AA4(0x20, 0x58, 0, D_800A1588);
                sprintf(D_800A1588, "EVENT %3d / %3d", D_80119C80, D_80119C7C);
                func_80023AA4(0x20, 0x70, 0, D_800A1588);
                if (D_1F8001FC & 0x800) {
                    obj->substate++;
                }
                break;
            case 2:
                if (D_8009C1B0 != 0xFF) {
                    obj->parent = func_80030734(3, 0, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 4;
                }
                break;
            case 3:
            case 5:
            case 7:
                if (!--obj->timer || obj->parent->state == 2) {
                    obj->parent->state = 3;
                    obj->substate++;
                }
                break;
            case 4:
                if (D_8009C133 != 0xFF) {
                    obj->parent = func_80030734(3, 1, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 6;
                }
                break;
            case 6:
                if (!D_8009C642) {
                    obj->parent = func_80030734(3, 2, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 8;
                }
                break;
            case 8:
                if (D_8009C173 != 0xFF) {
                    obj->parent = func_80030734(3, 3, 160, 160);
                    obj->timer = 360;
                }
                obj->substate++;
                break;
            case 9:
                if (!--obj->timer || obj->parent->state == 2) {
                    obj->parent->state = 3;
                    D_1F8001D4->mode = 2;
                    D_1F8001D4->exitRequest = 0;
                    D_1F8001D4->step = 0;
                }
                break;
            }
            break;
#else
            switch (obj->substate) {
            case 0:
#ifdef VERSION_EU
                D_80119C74 = D_8009BCD0 / 180000 % 1000;
                D_80119C78 = D_8009BCD0 / 3000 % 60;
#else
                D_80119C74 = D_8009BCD0 / 216000 % 1000;
                D_80119C78 = D_8009BCD0 / 3600 % 60;
#endif
                D_80119C7C = 0;
                for (i = 0; i < 256; i++) {
                    if (i != 18 && D_8009C10C[i]) {
                        D_80119C7C++;
                    }
                }
                D_80119C80 = 0;
                for (i = 0; i < 256; i++) {
                    if (i != 18 && D_8009C10C[i] == 0xFF) {
                        D_80119C80++;
                    }
                }
                obj->substate++;
                /* Fall through. */
            case 1:
                func_80116D04(D_80119C74, D_80119C78, D_80119C7C, D_80119C80);
                if (D_1F8001FC & 0x6008) {
                    if (D_8009C1B0 == 0xFF && D_8009C133 == 0xFF && D_8009C642 && D_8009C173 == 0xFF) {
                        D_8009BCA0.unk3D = 3;
                        obj->substate = 11;
                    } else {
                        obj->timer = 1;
                        obj->substate++;
                    }
                }
                break;
            case 2:
                if (D_8009C1B0 != 0xFF) {
                    obj->parent = func_80030734(3, 0, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 4;
                }
                break;
            case 3:
                if (!--obj->timer || obj->parent->unk7 == 1) {
                    if (D_8009C133 == 0xFF && D_8009C642 && D_8009C173 == 0xFF) {
                        obj->timer = 1;
                        obj->substate = 9;
                    } else {
                        obj->parent->state = 3;
                        obj->substate++;
                    }
                }
                break;
            case 4:
                if (D_8009C133 != 0xFF) {
                    obj->parent = func_80030734(3, 1, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 6;
                }
                break;
            case 5:
                if (!--obj->timer || obj->parent->unk7 == 1) {
                    if (D_8009C642 && D_8009C173 == 0xFF) {
                        obj->timer = 1;
                        obj->substate = 9;
                    } else {
                        obj->parent->state = 3;
                        obj->substate++;
                    }
                }
                break;
            case 6:
                if (!D_8009C642) {
                    obj->parent = func_80030734(3, 2, 160, 160);
                    obj->timer = 360;
                    obj->substate++;
                } else {
                    obj->substate = 8;
                }
                break;
            case 7:
                if (!--obj->timer || obj->parent->unk7 == 1) {
                    if (D_8009C173 != 0xFF) {
                        obj->parent->state = 3;
                        obj->substate++;
                    } else {
                        obj->timer = 1;
                        obj->substate = 9;
                    }
                }
                break;
            case 8:
                if (D_8009C173 != 0xFF) {
                    obj->parent = func_80030734(3, 3, 160, 160);
                    obj->timer = 360;
                } else {
                    obj->timer = 1;
                }
                obj->substate++;
                break;
            case 9:
                if (!--obj->timer || obj->parent->unk7 == 1) {
                    obj->parent->unk7 = 1;
                    D_8009BCA0.unk3D = 3;
                    obj->substate++;
                }
                break;
            case 11:
                func_80116D04(D_80119C74, D_80119C78, D_80119C7C, D_80119C80);
                /* Fall through. */
            case 10:
                if (D_8009BCA0.unk3D == 1) {
                advance:
                    obj->unkB6++;
                }
                break;
            }
            break;
#endif
        }
#ifdef VERSION_JP
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
#endif
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

#ifndef VERSION_JP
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
#ifndef VERSION_EU
    if (GetGraphType() != 1) {
        GetGraphType();
    }
#endif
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
#endif
