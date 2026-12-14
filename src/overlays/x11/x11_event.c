#include "common.h"
#include "agentS_obj.h"

extern SBoxAttr D_80118F0C[];

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11_event", func_801163DC);

/* NONMATCHING: event and player flag addressing shifts the later stores, 92 of 161 words differ. */
INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11_event", func_801168B0);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11_event", func_80116B2C);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11_event", func_80116F84);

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

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11_event", func_801175F4);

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

/* Play messages 4 and 5, then wait 360 updates before releasing the player. */
void func_80118094(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            x11StartDialogue(obj, &pos);
            obj->unk90 = func_800307AC(2, 4, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 5, &pos);
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
            func_8001E220(0x4F, 0, 0);
            obj->unk20 = 360;
            obj->unk6++;
        }
        break;
    case 3:
        if (--obj->unk20 == 0) {
            obj->unk6++;
        }
        break;
    case 4:
        x11EndDialogue(obj);
        break;
    }
}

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

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11_event", func_80118764);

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
