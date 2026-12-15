#include "common.h"

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_80119FA8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011A0E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011A424);

extern void *D_8013A478;

/* Initialize the sprite in two steps, then update or release it. */
void func_8011A530(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 substate = obj->unk5;

        switch (substate) {
        case 0: {
            u32 model = D_1F8002E8;
            void *animation = D_8013A478;
            u8 next = ((volatile Obj *)obj)->unk5;

            obj->unk1E = 1;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unk68 = 0;
            obj->unkF = 5;
            obj->unk2E = 0;
            obj->unk3C = model;
            obj->unk24 = animation;
            obj->unk5 = next + 1;
            break;
        }
        case 1:
            obj->unk4 = state + 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            break;
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011A638);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011A800);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011A92C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011AA30);

extern void *D_8013A4B0[];

/* Initialize the sprite when its event flag permits, update it, or release it. */
void func_8011AB40(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C114 != 0xFF) {
            obj->unk4 = 3;
        } else {
            u32 model;
            u8 variant;

            obj->unk4 = state + 1;
            obj->unk1E = 8;
            model = D_1F8002D4[0];
            variant = obj->unkC;
            obj->unkD = 0;
            obj->unk3C = model;
            obj->unk24 = D_8013A4B0[variant];
        }
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011AC10);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011B2B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011BB54);

extern u16 (*D_80137EB4[])[8];
extern void (*D_80137EC0[])(Obj *), (*D_80137ECC[])(Obj *), (*D_80137EDC[])(Obj *);

/* Initialize the configured object and dispatch its update by subtype and variant. */
void func_8011C360(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile u16 *config = D_80137EB4[obj->unk3][obj->unkC];
        u8 next;
        u16 velocity;

        obj->unk6C = *config++;
        obj->unk6E = *config++;
        obj->unk70 = *config++;
        obj->unk7C = *config;
        obj->unk72 = *config++;
        obj->unkA5 = *config++;
        obj->unkA6 = *config++;
        obj->unk2C = *config;
        /* Keep the state read ahead of the last configuration halfword. */
        next = *(volatile u8 *)&obj->unk4;
        velocity = config[1];
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk2E = 128;
        obj->unk20 = 0;
        obj->unk69 = 0;
        obj->unk4 = next + 1;
        obj->unk7E = velocity;
        break;
    }
    case 1: {
        s32 subtype;
        void (*update)(Obj *);

        if (!func_80022E44(obj)) {
            break;
        }
        subtype = obj->unk3;
        if (subtype == state) {
            goto subtypeOne;
        }
        if (subtype >= 2) {
            goto upperSubtype;
        }
        if (subtype == 0) {
            goto subtypeZero;
        }
        break;
    upperSubtype:
        if (subtype == 2) {
            goto subtypeTwo;
        }
        break;
    subtypeZero:
        update = D_80137EC0[obj->unkC];
        goto dispatch;
    subtypeOne:
        update = D_80137ECC[obj->unkC];
        goto dispatch;
    subtypeTwo:
        update = D_80137EDC[obj->unkC];
    dispatch:
        update(obj);
        break;
    }
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Move the flags value one step toward 0x80. */
void func_8011C554(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x80) {
        u16 next;

        if (value <= 0x80) {
            next = value + 1;
        } else {
            next = value - 1;
        }
        obj->unk2E = next;
    }
}

/* Increase the flags value unless it is already 0x8F. */
void func_8011C580(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x8F) {
        obj->unk2E = value + 1;
    }
}

/* Move the flags value one step toward 0x87. */
void func_8011C5A0(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x87) {
        u16 next;

        if (value < 0x87) {
            next = value + 1;
        } else {
            next = value - 1;
        }
        obj->unk2E = next;
    }
}

/* Move the flags value one step toward 0x83. */
void func_8011C5CC(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x83) {
        u16 next;

        if (value < 0x83) {
            next = value + 1;
        } else {
            next = value - 1;
        }
        obj->unk2E = next;
    }
}

/* Increase the flags value by two, capped at 0x8F. */
void func_8011C5F8(Obj *obj) {
    if ((obj->unk2E += 2) > 0x8F) {
        obj->unk2E = 0x8F;
    }
}

/* Increase the flags value by two, capped at 0x87. */
void func_8011C624(Obj *obj) {
    if ((obj->unk2E += 2) > 0x87) {
        obj->unk2E = 0x87;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011C650);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011C9C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011CD28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011D080);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011D1D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011D2B0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011D378);

/* NONMATCHING notes: GCC combines the shifts for the horizontal extent (18/49 words differ). */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011D43C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011D500);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011D65C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011DB88);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011DFB8);

/* NONMATCHING notes: The repeated model table loads and offset use different registers (7/46 words differ). */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011E520);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011E5D8);

extern volatile u8 D_800A53A7;

/* Set subtype-zero bounds and align the sprite with the player. */
void func_8011E850(Obj *obj) {
    /* Reuse v0 for initialization constants and the player layer. */
    register s32 value __asm__("$2");

    if (obj->unk3 != 0) {
        return;
    }
    value = 0x58;
    obj->unk6C = value;
    value = 0x60;
    obj->unk6E = value;
    value = 4;
    obj->unk70 = value;
    value = 8;
    obj->unk72 = value;
    value = 0x11;
    obj->unkA = value;
    value = D_800A53A7;
    *(volatile s32 *)&obj->unk84 = 0;
    *(volatile s32 *)&obj->unk88 = 0;
    *(volatile s32 *)&obj->unk8C = 0;
    obj->unkF = value + 1;
    obj->unk44->h.i = D_800A53DC[1];
    obj->unk4++;
}

/* Start a 128-tick rotation and descent when the player enters substate 5. */
void func_8011E8D0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_800A5398.unk5 == 5) {
            obj->unk20 = 128;
            obj->unk5++;
        }
        break;
    case 1:
        obj->unk8C += 32;
        obj->y.h.i += 2;
        if (--obj->unk20 == 0) {
            obj->unk4 = 2;
            obj->unk5 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011E958);

extern void *D_8013A494, *D_8013A498;
extern u8 D_800A5401;

/* Animate the paired objects and advance the event once the player is ready. */
void func_8011EAEC(Obj *obj) {
    s16 offset;

    switch (obj->unk6) {
    case 0: {
        Obj *child;
        s16 start;
        s16 end;
        Fix32 *position;

        obj->unk69 = 0;
        obj->unk24 = D_8013A494;
        func_800229FC(obj);
        child = *(Obj *volatile *)&obj->unk90;
        start = *(volatile s16 *)&obj->y.h.i;
        end = *(volatile s16 *)&obj->y.h.i;
        position = *(Fix32 *volatile *)&obj->unk40;
        obj->unk88 = 256;
        obj->unk7C = start;
        obj->unk7E = end;
        child->unk40->h.i = position->h.i - 6;
        obj->unk6++;
        /* Fall through. */
    }
    case 1:
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        func_80022A50(obj->unk90);
        func_80022A50(obj);
        if (*(u16 *)&D_800A5398.unk4 == 5 && D_800A5401 && D_800A5403) {
            obj->unk6 = 2;
            obj->unk20 = 40;
        }
        break;
    case 2:
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        func_80022A50(obj);
        func_80022A50(obj->unk90);
        if (obj->unk69) {
            /* Retain the child pointer until the animation call. */
            register Obj *child __asm__("$6") = obj->unk90;

            child->unk24 = D_8013A498;
            func_800229FC(child);
            D_800A5403 = 0;
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 3: {
        /* Keep the position sum in v0 for the store before the bounds check. */
        register s16 y __asm__("$2");
        s16 next;
        s16 limit;

        func_80022A50(obj);
        if ((obj->unk88 += 4) > 512) {
            obj->unk88 = 512;
        }
        offset = func_8002293C((u8)obj->unk88, 4);
        if (offset < 0) {
            offset = -offset;
        }
        y = *(volatile s16 *)&obj->unk7C + offset;
        next = *(volatile s16 *)&obj->unk7C + 1;
        obj->unk7C = next;
        *(volatile s16 *)&obj->y.h.i = y;
        limit = obj->unk7E;
        if (next < limit) {
            y = *(volatile s16 *)&obj->y.h.i;
            obj->unk7C = limit;
            obj->unk6 = 2;
            obj->unk7E = y + 16;
        }
        break;
    }
    }
}
