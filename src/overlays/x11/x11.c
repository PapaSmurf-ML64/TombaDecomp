#include "common.h"
#include "agentS_obj.h"

extern SBoxAttr D_80118F0C[];

/* Run the area callback and select exits from the player coordinates. */
void func_80115310(Obj *obj) {
    u8 state = obj->unk5;

    switch (state) {
    case 0:
        if (D_8009BCA2 != 0) {
            obj->unk5 = state + 1;
        }
        ((Fix32 *)obj->unk38)->h.i = 0;
        func_8002A334(obj);
        break;
    case 1: {
        s32 area;

        D_8007C5D4[obj->unk3](obj);
        area = D_8009BCA0.unk2A;
        if (area == state) {
            goto area1;
        }
        if (area == 2) {
            goto area2;
        }
        break;
    area1:
        /* Read scratchpad X again for the second exit check. */
        if (*(s16 *)0x1F80016A < 20 && D_1F80016E >= -59) {
            goto first_exit;
        }
        if (D_1F80016A >= 291 && D_1F80016E >= -59 && D_1F800172 >= 91) {
            func_80029BD8((u8 *)obj, 1, 1);
        }
        break;
    area2:
        if (D_1F80016A < 103 && D_1F80016E >= -59) {
        first_exit:
            func_80029BD8((u8 *)obj, 1, 0);
        }
        break;
    }
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

extern void *D_8011B5DC[], *D_8011B5E8[];

static inline void set_sprite(Obj *obj, u8 flags, s16 depth, s8 priority, void **anims) {
    obj->unkD = flags;
    obj->unk1E = 4;
    obj->z.h.i = depth;
    obj->unkF = priority;
    obj->unk24 = anims[obj->unkC];
}

/* Configure the sprite by subtype and apply camera offsets except for subtype 1. */
void func_801154CC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4++;
        obj->unk2E = 1;
        obj->unk8 = GetClut(128, 511);
        obj->unkA = 7;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 0:
            set_sprite(obj, 1, 200, 2, D_8011B5DC);
            break;
        case 1:
            set_sprite(obj, 0x81, 100, 10, D_8011B5DC);
            break;
        case 2:
            set_sprite(obj, 1, 100, 50, D_8011B5DC);
            break;
        case 3:
            set_sprite(obj, 1, 100, -10, D_8011B5E8);
            break;
        }
        obj->unk3C = *(s32 *)0x1F8002D4;
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 != state) {
            obj->unk1 = 1;
            /* Store X before reading the Y offset. */
            *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
            obj->y.h.i = obj->unk34 - D_1F800186;
            func_80018C40(obj);
            func_80022A50(obj);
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

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115724);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801159D8);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115C74);

/* Launch the item and update its arc for 60 active frames. */
void func_80115EA8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_8003FDD4(obj);
        obj->unk80 = -128;
        obj->unk82 = 213;
        obj->unk30 = 60 * 65536;
        obj->unk34 = -80 * 65536;
        obj->unk38 = 0;
        obj->unk40->w = obj->unk30;
        obj->y.w = obj->unk34;
        obj->unk44->w = obj->unk38;
        obj->unk7E = -1280;
        obj->unk20 = 60;
        obj->unkA = 0;
        obj->unkF = 0;
        obj->unk0 = 4;
        obj->unk4++;
        break;
    case 1:
        if (func_80022E44(obj)) {
            obj->unk30 += obj->unk80 * 256;
            obj->unk34 += obj->unk82 * 256;
            obj->unk34 += obj->unk7E * 256;
            obj->unk40->w = obj->unk30;
            obj->y.w = obj->unk34;
            obj->unk44->w = obj->unk38;
            if (obj->unk7E < 2048) {
                obj->unk7E += 40;
            }
            if (obj->unk7E > 0) {
                obj->unk0 = 1;
            }
            if (--obj->unk20 == 0) {
                obj->unk4++;
            }
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* NONMATCHING: model base and state reads trade places, 2 of 80 words differ. */
INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116064);

extern void *D_8011B750[];
extern s16 D_800771F0[];

/* Move vertically through two cycles, moving horizontally on the first, then turn. */
void func_801161A4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unk28 = D_800771F0;
        obj->unk88 = 0;
        obj->unk82 = 96;
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8011B750[0];
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        func_80022618(obj, obj->unk2E);
        goto move;
    case 2:
        func_80022A50(obj);
    move:
        obj->y.w -= (D_8007DB88[(u8)obj->unk88] * obj->unk82) >> 4;
        obj->unk88 = (obj->unk88 + 1) & 0xFF;
        if (obj->unk88 == 0) {
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk2E = 1 - obj->unk2E;
        obj->unk6 = 1;
        break;
    }
}

extern s32 D_1F8002F0[];

/* Set up the object's dimensions and animation, update it, or release it. */
void func_801162F8(Obj *obj) {
    s32 model;
    void *anim;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unkD = 1;
        obj->unk8 = 0x7952;
        obj->unk1E = 9;
        model = D_1F8002F0[0];
        anim = D_8011B750[0];
        obj->unk3C = model;
        obj->unk24 = anim;
        *(s16 *)&obj->unkAC = 0;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_801161A4(obj);
        break;
    case 2:
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801163DC);

/* NONMATCHING: event and player flag addressing shifts the later stores, 92 of 161 words differ. */
INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801168B0);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116B2C);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116F84);

/* Save the object's facing and start its interaction animation. */
static inline void x11StartDialogue(Obj *obj, SPos *pos) {
    D_8009BCAA = 1;
    D_8009C618 = 2;
    D_800A5398.unk4 = 5;
    D_800A5398.unk5 = 0;
    D_800A5398.unk6 = 0;
    {
        u8 facing = obj->unk68;
        *(s16 *)obj->padBC = obj->unk2E;
        obj->unk2E = facing & 1;
    }
    *pos = *(SPos *)&obj->x;
    obj->unk24 = D_80118F0C[obj->unk3].anims[2];
    func_800229FC(obj);
}

/* Return to the idle animation when the message closes. */
static inline void x11WaitDialogue(Obj *obj) {
    if (obj->unk90->unk4 == 2) {
        obj->unk90->unk4 = 3;
        obj->unk24 = D_80118F0C[obj->unk3].anims[0];
        func_800229FC(obj);
        obj->unk6++;
    }
}

/* Restore facing and return control to the player. */
static inline void x11EndDialogue(Obj *obj) {
    s16 facing;
    D_8009BCAA = 0;
    D_800A5398.unkB2 = 0;
    /* Keep the facing load and store on opposite sides of the scratchpad clear. */
    facing = *(volatile s16 *)obj->padBC;
    D_1F8001C6 = 0;
    *(volatile s16 *)&obj->unk2E = facing;
    D_800A5398.unk4 = 1;
    D_800A5398.unk5 = 0;
    D_800A5398.unk6 = 0;
    obj->unk68 = 0;
    obj->unk5 = 0;
    obj->unk6 = 0;
}

/* Run the interaction for messages 1 and 2. */
void func_801171EC(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            *(s16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
            obj->unk90 = func_800307AC(2, 1, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            /* The original passes the local position without initializing it here. */
            obj->unk90 = func_800307AC(2, 2, &pos);
            obj->unk6++;
        }
        break;
    case 2:
        x11WaitDialogue(obj);
        break;
    case 3:
        x11EndDialogue(obj);
        break;
    }
}

/* Run the interaction for message 12. */
void func_8011740C(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            x11StartDialogue(obj, &pos);
            obj->unk90 = func_800307AC(2, 12, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        x11WaitDialogue(obj);
        break;
    case 2:
        x11EndDialogue(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801175F4);

/* Run the interaction for message 15. */
void func_801178B8(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            x11StartDialogue(obj, &pos);
            obj->unk90 = func_800307AC(2, 15, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        x11WaitDialogue(obj);
        break;
    case 2:
        x11EndDialogue(obj);
        break;
    }
}

/* Run the interaction for message 16. */
void func_80117AA0(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0: {
        u8 *pending = &D_8009BCA8;

        if (*pending) {
            if (D_8009BCA9 == 60) {
                obj->unk5 = 5;
                obj->unk6 = 0;
                *pending = 0;
            }
        } else if (obj->unk68) {
            x11StartDialogue(obj, &pos);
            obj->unk90 = func_800307AC(2, 16, &pos);
            obj->unk6++;
        }
        break;
    }
    case 1:
        x11WaitDialogue(obj);
        break;
    case 2:
        x11EndDialogue(obj);
        break;
    }
}

/* Run the interaction for message 17. */
void func_80117CC4(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            x11StartDialogue(obj, &pos);
            obj->unk90 = func_800307AC(2, 17, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        x11WaitDialogue(obj);
        break;
    case 2:
        x11EndDialogue(obj);
        break;
    }
}

/* Run the interaction for message 18. */
void func_80117EAC(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            x11StartDialogue(obj, &pos);
            obj->unk90 = func_800307AC(2, 18, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        x11WaitDialogue(obj);
        break;
    case 2:
        x11EndDialogue(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80118094);

/* Run the interaction for message 5. */
void func_80118300(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            x11StartDialogue(obj, &pos);
            obj->unk90 = func_800307AC(2, 5, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        x11WaitDialogue(obj);
        break;
    case 2:
        x11EndDialogue(obj);
        break;
    }
}

extern u8 D_8009C347;

/* Start the interaction, count the first contact and restore facing on cleanup. */
void func_801184E8(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009C618 = 2;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
            *(u16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
            /* Keep the pointer store before the flag check. */
            *(Obj *volatile *)&obj->unk90 = func_800307AC(3, 21, &pos);
            if (!D_8009C347) {
                D_8009C347 = 1;
                D_8009C35F++;
            }
            func_80031124(D_8009C35F + 0x32, 2);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
            D_800A5398.unkB2 = 0;
            obj->unk20 = 4;
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 != 0) {
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_8009BCA0.unkA = 0;
        D_800A5398.unkB2 = 0;
        obj->unk2E = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80118764);

/* Initialize bounds, animation and subtype-specific palette, then advance the state. */
void func_80118A48(Obj *obj) {
    s32 subtype;

    obj->unk6C = D_80118F0C[obj->unk3].box[0];
    obj->unk6E = D_80118F0C[obj->unk3].box[1];
    obj->unk70 = D_80118F0C[obj->unk3].box[2];
    obj->unk72 = D_80118F0C[obj->unk3].box[3];
    obj->unk1E = D_80118F0C[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80118F0C[obj->unk3].idx];
    obj->unk24 = D_80118F0C[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unkD = 1;
    obj->unk8C = 0;
    subtype = obj->unk3;
    switch (subtype) {
    case 1:
        obj->unk8 = GetClut(192, 482);
        break;
    /* Separate case 2 to preserve the palette call setup. */
    case 2:
        obj->unk8 = GetClut(192, 480);
        break;
    case 0:
    case 3:
        obj->unk8 = GetClut(192, 480);
        break;
    }
    obj->unkF = -10;
    obj->unkA = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

void func_80118764(Obj *obj);

/* Initialize the object, update it while active, or advance to release. */
void func_80118C0C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80118A48(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80118764(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Return immediately. */
void func_80118CB4(void) {
}

extern SpawnRecord *D_80118FC8;

/* Spawn the area's objects and check progress flags for the fourth entry. */
void func_80118CBC(Obj *parent) {
    SpawnRecord *list = D_80118FC8;
    SpawnRecord *entry;
    Obj *obj;
    s16 i = 0;
    u32 type;
    u8 *flags;

    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    type = 3;
    flags = &D_8009C1A9;
    for (; entry->flags != 0xFF; entry = &list[++i]) {
        obj = func_80018354();
        if (obj) {
            obj->unk0 = type;
            obj->unk2 = 0x32;
            obj->unkA = 0;
            obj->unk2E = entry->facing;
            obj->unk3 = entry->subtype;
            obj->unkC = entry->unk1A;
            obj->x.h.i = entry->x;
            obj->y.h.i = entry->y;
            obj->z.h.i = entry->z;
            obj->unkB4 = entry->variant;
            obj->unkB8 = entry->unk10;
            obj->unkBA = entry->unk0E;
            obj->unk74 = entry->unk06;
            obj->unk76 = entry->unk08;
            obj->unk78 = entry->unk0A;
            obj->unk7A = entry->unk0C;
            obj->unk90 = parent;
            if (i == type) {
                if (flags[0] != 1) {
                    obj->unk4 = 2;
                }
                if (*(u8 *)((u32)flags + 0x19E)) {
                    obj->unk4 = 2;
                }
            }
        }
    }
}

/* Return immediately. */
void func_80118E60(void) {
}

/* Set the object's state to 3. */
void func_80118E68(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the task, advance its closing state, or free it. */
void func_80118E74(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80118CBC(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C(obj);
        break;
    }
}
