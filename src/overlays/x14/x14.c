#include "common.h"

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80115524);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011570C);

void func_8011570C(Obj *obj);

/* Run the object update. */
void func_80115BF0(Obj *obj) {
    func_8011570C(obj);
}

extern s32 func_8002B06C(u8 *);
extern void func_8002A9FC(u8 *);
extern void func_8002ABC0(u8 *);

/* Run the four movement update routines for the object. */
void func_80115C10(u8 *obj) {
    func_8002AF44(obj);
    func_8002B06C(obj);
    func_8002A9FC(obj);
    func_8002ABC0(obj);
}

extern u16 D_801249FC[][16];
extern u16 D_80124A3C[][16];
extern u16 D_80124A7C[][16];
extern u16 D_80124ABC[][16];

/* Upload one 16-color palette to the selected VRAM row. */
void func_80115C50(s16 slot, s16 index) {
    TileRect rect;

    switch (slot) {
    case 0:
        rect.x = 304;
        rect.y = 480;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, D_801249FC[index]);
        break;
    case 1:
        rect.x = 304;
        rect.y = 481;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, D_80124A3C[index]);
        break;
    case 2:
        rect.x = 304;
        rect.y = 482;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, D_80124A7C[index]);
        break;
    case 3:
        rect.x = 304;
        rect.y = 486;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, D_80124ABC[index]);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80115D60);

/* Spawn a child carrying the parent state and position. */
void func_80115F60(Obj *parent) {
    Obj *child = func_800183E4();

    if (child != 0) {
        s8 layer;

        child->unk0 = 1;
        child->unk2 = 0x15;
        child->unkC = parent->unk5;
        layer = parent->unkF;
        child->unk90 = parent;
        child->unkF = layer - 1;
        child->x.h.i = parent->x.h.i;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
        *(u16 *)&child->unkAC = *(u16 *)&parent->unkAC;
    }
}

/* Spawn a child at the parent position with its substate and a lower draw priority. */
void func_80115FEC(Obj *parent) {
    Obj *child = func_800183E4();

    if (child != 0) {
        s8 layer;

        child->unk0 = 1;
        child->unk2 = 0x60;
        child->unkC = parent->unk5;
        layer = parent->unkF;
        child->unk90 = parent;
        child->unkF = layer - 2;
        child->x.h.i = parent->x.h.i;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011606C);

extern u16 D_80124EB4[];
extern s8 *D_80124F44[];
extern u8 D_80129558[];

/* Initialize the sprite, then animate it at its parent's table-selected offset. */
void func_80116210(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile u16 *area = &D_8009BCCA;
        u16 palette;
        u8 currentState;
        u32 model;

        *(volatile s16 *)&obj->unk1E = 1;
        *(volatile u8 *)&obj->unkD = 0x81;
        palette = D_80124EB4[*area];
        *(volatile u16 *)&obj->unk2E = 0;
        obj->unk24 = D_80129558;
        *(volatile s16 *)&obj->unk8 = (palette << 6) | 11;
        /* Keep the offset table lookup ahead of the state and model loads. */
        *(Obj *volatile *)&obj->unk94 = (Obj *)D_80124F44[*area];
        currentState = obj->unk4;
        model = *(u32 *)0x1F8002DC;
        obj->unk4 = currentState + 1;
        obj->unk3C = model;
        func_800229FC(obj);
        obj->unk20 = 9;
        break;
    }
    case 1:
        switch (obj->unk5) {
        case 0:
            if (--obj->unk20 == -1) {
                obj->unk5++;
            }
            break;
        case 1: {
            Obj *parent = obj->unk90;
            s8 *offset = (s8 *)obj->unk94 + (parent->unkB8 & 0xE);

            obj->x.h.i = parent->x.h.i + offset[0];
            {
                s32 dy = *(volatile s8 *)(offset + 1);
                u16 parentY = parent->y.h.i;

                obj->y.h.i = dy + parentY;
            }
            if (func_80022A50(obj)) {
                obj->unk4++;
            }
            func_80022E44(obj);
            break;
        }
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* NONMATCHING notes: GCC fills the allocation branch delay slot, shifting the following stores (22/30 words differ). */
INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801163EC);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116464);

extern void *D_801293B8;

/* Move the sprite horizontally until the timer expires, pausing during events. */
void func_8011662C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkF = 0;
        obj->unkA = 0;
        obj->unkD = 128;
        obj->unk3C = D_1F8002C8[5];
        obj->unk20 = 40;
        obj->unk80 = 256;
        if (obj->unk2E) {
            obj->unk80 = -256;
        }
        {
            void *animation = D_801293B8;

            *(s16 *)&obj->unkAC = 0;
            obj->unk24 = animation;
        }
        func_800229FC(obj);
        break;
    case 1:
        if (!D_8009BCAA) {
            obj->x.w += obj->unk80 << 8;
            func_80022A50(obj);
            if (--obj->unk20 == -1) {
                obj->unk4++;
            }
        }
        func_80022E44(obj);
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}

/* NONMATCHING notes: GCC fills the allocation branch delay slot and shifts the remaining stores (20/26 words differ). */
INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116778);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801167E0);

extern void *D_80129340;
extern u8 D_8009BCDD;
void func_8004FB54(s32);

/* Initialize the sprite and update its animation and triggered substate. */
void func_801168F0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk1E = 16;
        obj->unkD = 0;
        model = D_1F8002D4[0];
        animation = D_80129340;
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        {
            s32 subtype = obj->unk3;
            s32 substate;

            if (subtype != state) {
                break;
            }
            substate = obj->unk5;
            if (substate == subtype) {
                goto active;
            }
            if (substate >= 2 || substate != 0) {
                break;
            }
            if (D_8009BCDD == 0) {
                D_8009BCA0.unk4 = 2;
                obj->unk2E = 0x60;
                func_8004FB54(0x60);
                obj->unk5++;
            }
            break;
        active:
            func_8004FB54((s16)obj->unk2E);
            if (D_8009BCDD == 3) {
                obj->unk5--;
            }
            break;
        }
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801293C0;

/* Set up the scaled sprite, activate it, or release it. */
void func_80116A60(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk64 = 0x6000;
        obj->unk1E = 13;
        obj->unkD = 0x80;
        model = D_1F8002D4[0];
        animation = D_801293C0;
        obj->unk3C = model;
        obj->unk24 = animation;
        break;
    }
    case 1:
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801293D0[];

/* Set up the subtype animation, update it, or release the sprite. */
void func_80116B14(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype = obj->unk3;

        obj->unk4 = state + 1;
        obj->unk1E = 12;
        obj->unk7C = 0x80;
        if (subtype == 0) {
            obj->unkA5 = 0;
            obj->unkA6 = 0x40;
        } else {
            *(s8 *)&obj->unkA5 = -80;
            obj->unkA6 = 0;
        }
        subtype = ((volatile Obj *)obj)->unk3;
        obj->unk8C = 0;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_801293D0[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116C1C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116DF8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116FA0);
