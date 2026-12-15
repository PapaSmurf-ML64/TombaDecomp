#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_80125048);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_8012567C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_80125EB8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_80126068);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_80126174);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_80126288);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_8012659C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_801267DC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_80127098);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_801273B0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_8012754C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80125048", func_80127B48);

extern SAnimSet D_801350D4[];

/* Select the animation and starting frame for the object subtype. */
void func_80127D18(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_801350D4[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

extern u8 D_8009C257;

/* Move the sprite into position and advance the paired-object event on contact. */
void func_80127D6C(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -512;
        state = obj->unk6;
        obj->unk7E = 2048;
        obj->unk6 = state + 1;
        /* Fall through. */
    }
    case 1:
        if (D_8009C257 == 0) {
            break;
        }
        obj->unk24 = D_801350D4[obj->unk3].anims[1];
        func_800229FC(obj);
        goto advance;
    case 2: {
        Fix32 *position;
        /* GCC 2.7.2 keeps the progress address in v0 on this path. */
        register u8 *progress __asm__("$2");

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        position = obj->unk40;
        if (position->h.i < 500) {
            position->h.i = 500;
        }
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            break;
        }
        if (obj->unk40->h.i <= 500) {
            progress = &D_8009C257;
            obj->unk2E = 0;
            (*progress)++;
        advance:
            obj->unk6++;
        }
        break;
    }
    case 3:
        if (D_8009C257 == 4) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Animate and move the second sprite into position for the paired-object event. */
void func_80127F58(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -512;
        state = obj->unk6;
        obj->unk7E = 2048;
        obj->unk6 = state + 1;
        /* Fall through. */
    }
    case 1:
        func_80022A50(obj);
        if (D_8009C257 == 0) {
            break;
        }
        obj->unk24 = D_801350D4[obj->unk3].anims[1];
        func_800229FC(obj);
        goto advance;
    case 2: {
        Fix32 *position;
        /* GCC 2.7.2 keeps the progress address in v0 on this path. */
        register u8 *progress __asm__("$2");

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        position = obj->unk40;
        if (position->h.i < 536) {
            position->h.i = 536;
        }
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            break;
        }
        if (obj->unk40->h.i <= 536) {
            progress = &D_8009C257;
            (*progress)++;
        advance:
            obj->unk6++;
        }
        break;
    }
    case 3:
        if (D_8009C257 == 4) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    }
}


/* Animate the object as it descends and rebounds on contact. */
void func_80128148(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -0x300;
        state = obj->unk6;
        obj->unk7E = 0x300;
        obj->unk6 = state + 1;
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            u8 state = obj->unk6;

            obj->unk7C = -0x80;
            obj->unk7E = 0;
            obj->unk6 = state + 1;
        }
        break;
    case 2: {
        u16 speed;
        Fix32 *position;
        s16 bottom;

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        speed = obj->unk7E;
        position = obj->unk40;
        bottom = obj->y.h.i;
        obj->unk7E = speed + 0x40;
        if (func_800436CC((u8 *)obj, position->h.i, bottom + 16) != 0) {
            obj->unk7C = -0x300;
            obj->unk7E = 0x400;
            obj->unk6 = 1;
        }
        break;
    }
    }
}

/* Animate the rebound variant with a faster horizontal drift. */
void func_801282F0(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -0x300;
        state = obj->unk6;
        obj->unk7E = 0x300;
        obj->unk6 = state + 1;
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            u8 state = obj->unk6;

            obj->unk7C = -0x100;
            obj->unk7E = 0;
            obj->unk6 = state + 1;
        }
        break;
    case 2: {
        u16 speed;
        Fix32 *position;
        s16 bottom;

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        speed = obj->unk7E;
        position = obj->unk40;
        bottom = obj->y.h.i;
        obj->unk7E = speed + 0x40;
        if (func_800436CC((u8 *)obj, position->h.i, bottom + 16) != 0) {
            obj->unk7C = -0x300;
            obj->unk7E = 0x400;
            obj->unk6 = 1;
        }
        break;
    }
    }
}

void func_80127D6C(Obj *);
void func_80128148(Obj *);

/* Select the update for the current substate. */
void func_80128498(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80127D6C(obj);
        break;
    case 1:
        func_80022A50(obj);
        break;
    case 2:
        func_80128148(obj);
        break;
    }
}

void func_80127F58(Obj *);
void func_801282F0(Obj *);

/* Select the update for the current substate. */
void func_80128514(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80127F58(obj);
        break;
    case 1:
        func_80022A50(obj);
        break;
    case 2:
        func_801282F0(obj);
        break;
    }
}
