#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_80119808[], D_801198B4[];
void func_801162CC(Obj *obj);
void func_801164FC(Obj *obj);

/* Update the starting frame when the requested animation changes. */
void func_80115EA8(Obj *obj, s16 animation, s16 frame) {
    if (animation != obj->unkD2) {
        obj->unk24 = D_80119808[obj->unk3].anims[animation];
        func_80022A24(obj, frame);
        obj->unkD2 = animation;
    }
}

extern u8 D_8009C348;

/* In the interaction handlers, volatile keeps the timer write after the player
 * reset and the saved facing read before the scratchpad reset. */
/* The local animation index stays in a saved register across the frame call. */
/* Trigger dialogue by variant and restore player control and facing afterward. */
void func_80115F2C(Obj *obj) {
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
            {
                s16 requested = 2;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_80119808[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            *(s16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
            if (!obj->unkBA) {
                obj->unk90 = func_800307AC(3, 23, &pos);
                obj->unk6++;
            } else {
                /* Keep the helper store ahead of the progress check. */
                *(Obj *volatile *)&obj->unk90 = func_800307AC(2, 13, &pos);
                if (!D_8009C348) {
                    D_8009C348 = 1;
                    D_8009C35F++;
                }
                func_80031124(D_8009C35F + 50, 2);
                obj->unk6 = 8;
            }
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (obj->unkD2 != 0) {
                obj->unk24 = D_80119808[obj->unk3].anims[0];
                func_80022A24(obj, 0);
                obj->unkD2 = 0;
            }
            D_800A544A = 0;
            *(volatile s16 *)&obj->unk20 = 4;
            if (!D_8009C173) {
                func_8001E220(0x67, 0, 0);
                obj->unk20 = 200;
            }
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20) {
            obj->unk6 = 9;
        }
        break;
    case 8:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (obj->unkD2 != 0) {
                obj->unk24 = D_80119808[obj->unk3].anims[0];
                func_80022A24(obj, 0);
                obj->unkD2 = 0;
            }
            D_800A544A = 0;
            obj->unk6 = 9;
        }
        break;
    case 9: {
        s16 facing;

        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

/* Run the secondary handler while the substate is zero. */
void func_8011629C(Obj *obj) {
    if (obj->unk5 == 0) {
        func_80115F2C(obj);
    }
}

extern SBoxAttr D_80119800[];

/* Load the subtype configuration and close the object if its progress flag is unset. */
void func_801162CC(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_80119800[obj->unk3].box[0];
    obj->unk6E = D_80119800[obj->unk3].box[1];
    obj->unk70 = D_80119800[obj->unk3].box[2];
    obj->unk72 = D_80119800[obj->unk3].box[3];
    obj->unk1E = D_80119800[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80119800[obj->unk3].idx];
    obj->unk24 = D_80119800[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    state = obj->unk4 + 1;
#ifndef VERSION_JP
    obj->unkF = -4;
#endif
    flags = obj->unk1C | 0x80;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkA = 0;
#ifdef VERSION_JP
    obj->unkF = 0;
#endif
    obj->unk5 = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
    if (D_8009C155 != 0xFF) {
        obj->unk4 = 3;
    }
}

/* Dispatch object initialization, animation, state advance and removal. */
void func_80116444(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_801162CC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk5 == 0) {
            func_80115F2C(obj);
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SpawnRecord *D_8011986C;

/* Spawn the list and close selected children based on progress flags. */
void func_801164FC(Obj *parent) {
    SpawnRecord *list = D_8011986C;
    SpawnRecord *entry;
    Obj *obj;
    s16 i = 0;
    u32 one;
    u8 *flags;

    /* Check the sentinel before GCC reserves the flag base and constant. */
    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    one = 1;
    flags = &D_8009C1A9;

    for (; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk2 = 0x1A;
                obj->unk0 = one;
                obj->unkA = 0x10;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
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
            }
            /* The original checks the new slot even if allocation failed. */
            if (obj->unkBA == one) {
                if (flags[0] != obj->unkBA) {
                    obj->unk4 = 2;
                }
                if (*(u8 *)((u32)flags + 0x19F)) {
                    obj->unk4 = 2;
                }
            }
        }
    }
}

/* Return immediately. */
void func_80116728(void) {
}

/* Set the object's state to 3. */
void func_80116730(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the object, advance its state, or release it. */
void func_8011673C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801164FC(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern SpawnRecord *D_801198A8;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void func_801167D4(Obj *parent) {
    SpawnRecord *list = D_801198A8;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x32;
                obj->unkA = 0x10;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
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
            }
        }
    }
}

extern u8 D_8009C17E, D_8009C180;
extern u8 D_8009C341, D_8009C342;

/* Initialize the task and set two progress flags, or advance its closing state. */
void func_801169AC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801167D4(obj);
        if (D_8009C17E == 0xFF) {
            D_8009C341 = 1;
        } else {
            D_8009C341 = 0;
        }
        if (D_8009C180 == 0xFF) {
            D_8009C342 = 1;
        } else {
            D_8009C342 = 0;
        }
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Update the starting frame when the requested animation changes. */
void func_80116A9C(Obj *obj, s16 animation, s16 frame) {
    if (animation != obj->unkD2) {
        obj->unk24 = D_801198B4[obj->unk3].anims[animation];
        func_80022A24(obj, frame);
        obj->unkD2 = animation;
    }
}

extern u8 D_8009C184;

/* Run messages 0 and 14 with a delay after each completed message. */
void func_80116B20(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_8009BCA7 = 1;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 0, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            D_800A544A = 0;
            *(volatile s16 *)&obj->unk20 = 4;
            if (D_8009C173 != 0xFF) {
                func_8001E31C(0x67, 0);
                obj->unk20 = 200;
            }
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 14, &pos);
            obj->unk6 = 3;
        }
        break;
    case 3:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            D_800A544A = 0;
            *(volatile s16 *)&obj->unk20 = 4;
            if (!D_8009C184) {
                func_8001E220(0x78, 0, 0);
                obj->unk20 = 200;
            }
            obj->unk6 = 8;
        }
        break;
    case 8:
        if (--obj->unk20 > 0) {
            break;
        }
        obj->unk6 = 9;
        break;
    case 9:
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        {
            s16 facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            obj->unk2E = facing;
        }
        {
            s16 requested = 1;
            if (requested != obj->unkD2) {
                obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                func_80022A24(obj, 0);
                obj->unkD2 = requested;
            }
        }
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Run messages 2 and 3, then wait before restoring the interaction. */
void func_80116F88(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 2, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 3, &pos);
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            D_800A544A = 0;
            *(volatile s16 *)&obj->unk20 = 4;
            if (!D_8009C17E) {
                func_8001E220(0x72, 0, 0);
                obj->unk20 = 200;
            }
            obj->unk6 = 8;
        }
        break;
    case 8:
        if (--obj->unk20 > 0) {
            break;
        }
        obj->unk6 = 9;
        break;
    case 9:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        D_800A544A = 0;
        {
            s16 facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            obj->unk2E = facing;
        }
        {
            s16 requested = 1;
            if (requested != obj->unkD2) {
                obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                func_80022A24(obj, 0);
                obj->unkD2 = requested;
            }
        }
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

extern u8 D_8009C49A, D_8009C41F;

/* Choose dialogue 3 or 4 and wait for the timed event after dialogue 4. */
void func_801172FC(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            if (D_8009C49A && D_8009C41F) {
                pos = *(SPos *)&obj->x;
                obj->unk90 = func_800307AC(3, 4, &pos);
                obj->unk6 = 2;
            } else {
                pos = *(SPos *)&obj->x;
                obj->unk90 = func_800307AC(3, 3, &pos);
                obj->unk6++;
            }
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            goto finish;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk20 = 200;
            func_80029944(0x8E, 1);
            func_80029944(0x13, 1);
            func_8001E31C(0x72, 0);
            obj->unk6 = 8;
        }
        break;
    case 8:
        if (--obj->unk20 > 0) {
            break;
        }
    finish:
        obj->unk6 = 9;
        break;
    case 9:
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        {
            s16 facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            obj->unk2E = facing;
        }
        {
            s16 requested = 1;
            if (requested != obj->unkD2) {
                obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                func_80022A24(obj, 0);
                obj->unkD2 = requested;
            }
        }
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Run message 5 and restore the animation and facing during cleanup. */
void func_8011764C(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 5, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            goto finish;
        }
        break;
    case 8:
        if (--obj->unk20 > 0) {
            break;
        }
    finish:
        obj->unk6 = 9;
        break;
    case 9:
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unkA = 0;
        /* Keep the player reset before the animation check and the facing restore before the state reset. */
        D_800A5398.unkB2 = 0;
        D_1F8001C6 = 0;
        {
            s16 requested = 1;
            if (requested != obj->unkD2) {
                obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                func_80022A24(obj, 0);
                obj->unkD2 = requested;
            }
        }
        *(volatile u16 *)&obj->unk2E = *(u16 *)obj->padBC;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Sequence four messages, changes of facing and two animation waits. */
void func_801178DC(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 6, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            func_80029788(0x38, 1, 1);
            func_8001E31C(0xB6, 0);
            obj->unk20 = 200;
            obj->unk6 = 2;
        }
        break;
    case 2:
        if (--obj->unk20 <= 0) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 8, &pos);
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            {
                s16 requested = 2;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unk20 = 30;
            obj->unk2E ^= 1;
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            obj->unk6++;
        }
        break;
    case 5:
        if (--obj->unk20 <= 0) {
            obj->unk2E ^= 1;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 9, &pos);
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            obj->unk6++;
        }
        break;
    case 6:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 7, &pos);
            obj->unk6++;
        }
        break;
    case 7:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            {
                s16 requested = 8;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            func_8001E31C(0x74, 0);
            obj->unk6++;
        }
        break;
    case 8:
        if (func_80022A50(obj)) {
            {
                s16 requested = 7;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            obj->unk6++;
        }
        break;
    case 9:
        if (func_80022A50(obj)) {
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            func_80029788(0x22, 1, 1);
            obj->unk20 = 200;
            obj->unk6 = 98;
        }
        break;
    case 98:
        if (--obj->unk20 <= 0) {
            obj->unk6 = 99;
        }
        break;
    case 99:
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        {
            /* Read the animation before clearing the scratchpad halfword. */
            u16 previous = *(u16 *)((u8 *)obj + 0xD2);

            D_1F8001C6 = 0;
            {
                s16 requested = 1;
                if (requested != previous) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
        }
        *(volatile u16 *)&obj->unk2E = *(u16 *)obj->padBC;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Run the interaction and finish it when the helper or timer completes. */
void func_80117FD4(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 10, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            goto finish;
        }
        break;
    case 8:
        if (--obj->unk20 > 0) {
            break;
        }
    finish:
        obj->unk6 = 9;
        break;
    case 9: {
        s16 facing;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

extern u8 D_8009C190;

/* Run the interaction and finish it when the helper or timer completes. */
void func_80118264(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 11, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            *(volatile s16 *)&obj->unk20 = 4;
            if (!D_8009C190) {
                func_8001E220(0x84, 0, 0);
                obj->unk20 = 200;
            }
            obj->unk6 = 8;
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
        }
        break;
    case 8:
        if (--obj->unk20 > 0) {
            break;
        }
        obj->unk6 = 9;
        break;
    case 9: {
        s16 facing;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

/* Run dialogue 12, trigger the timed event and restore facing and control. */
void func_8011852C(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        pos = *(SPos *)&obj->x;
        D_8009BCAA = 1;
        D_8009BCA7 = 1;
        D_8009C618 = 2;
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        /* Save facing before loading the two coordinates. */
        *(s16 *)obj->padBC = *(volatile u16 *)&obj->unk2E;
        obj->unk2E = D_800A53D8[1] < obj->unk40->h.i;
        {
            s16 requested = 4;
            if (requested != obj->unkD2) {
                obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                func_80022A24(obj, 0);
                obj->unkD2 = requested;
            }
        }
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(3, 12, &pos);
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk20 = 200;
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            obj->unk6++;
        }
        break;
    case 2:
        if (--obj->unk20 <= 0) {
            if (D_8009C190 != 0xFF) {
                func_8001E31C(0x84, 0);
            }
            func_80029A84();
            func_80031124(0x15, 3);
            func_80029944(0x99, 1);
            obj->unk20 = 80;
            obj->unk6 = 8;
        }
        break;
    case 8:
        if (--obj->unk20 <= 0) {
            obj->unk6 = 9;
        }
        break;
    case 9: {
        s16 facing;

        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

/* Run the object interaction and restore its saved orientation when it ends. */
void func_80118824(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 13, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            {
                s16 requested = 1;
                if (requested != obj->unkD2) {
                    obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                    func_80022A24(obj, 0);
                    obj->unkD2 = requested;
                }
            }
            obj->unk6 = 9;
        }
        break;
    case 9: {
        s16 facing;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

extern u8 D_8009C358[];

/* Track six event flags and select the message for the first missing one. */
void func_80118A8C(Obj *obj) {
    SPos pos;
    s16 i;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        pos = *(SPos *)&obj->x;
        D_8009BCAA = 1;
        D_8009C618 = 2;
        D_8009BCA7 = 1;
        D_8009BCA0.unk6 = 1;
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        /* Save facing before loading the two coordinates. */
        *(s16 *)obj->padBC = *(volatile u16 *)&obj->unk2E;
        obj->unk2E = D_800A53D8[1] < obj->unk40->h.i;
        {
            s16 requested = 4;
            if (requested != obj->unkD2) {
                obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                func_80022A24(obj, 0);
                obj->unkD2 = requested;
            }
        }
        pos = *(SPos *)&obj->x;
        switch (D_8009BCA9) {
        case 8:
            D_8009C358[0] = 1;
            break;
        case 102:
            D_8009C358[1] = 1;
            break;
        case 103:
            D_8009C358[2] = 1;
            break;
        case 104:
            D_8009C358[3] = 1;
            break;
        case 105:
            D_8009C358[4] = 1;
            break;
        case 106:
            D_8009C358[5] = 1;
            break;
        }
        func_80029944(D_8009BCA9, 1);
        /* The first pass only advances the counter. */
        for (i = 0; i < 6; i++) {
        }
        for (i = 0; i < 6; i++) {
            if (!D_8009C358[i]) {
                break;
            }
        }
#ifdef VERSION_JP
        if (i == 6) {
            obj->unk6 = 96;
        } else {
            obj->unk90 = func_800307AC(3, 15, &pos);
            obj->unk6 = 97;
        }
#else
        if (i == 6) {
            if (D_8009BCA9 == 8) {
                obj->unk20 = 300;
                obj->unk6 = 101;
                func_8001E31C(0xA9, 0);
            } else {
                obj->unk6 = 96;
            }
        } else if (D_8009BCA9 == 8) {
            obj->unk20 = 300;
            obj->unk6 = 100;
            func_8001E31C(0xA9, 0);
        } else {
            obj->unk90 = func_800307AC(3, 15, &pos);
            obj->unk6 = 97;
        }
#endif
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk6 = 99;
        }
        break;
    case 2:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(3, 16, &pos);
        obj->unkD2 = 1;
        obj->unk6 = 9;
        break;
    case 3:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(3, 17, &pos);
        obj->unkD2 = 2;
        obj->unk6 = 9;
        break;
    case 4:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(3, 18, &pos);
        obj->unkD2 = 3;
        obj->unk6 = 9;
        break;
    case 5:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(3, 19, &pos);
        obj->unkD2 = 4;
        obj->unk6 = 9;
        break;
    case 6:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(3, 20, &pos);
        obj->unkD2 = 5;
        obj->unk6 = 9;
        break;
    case 7:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(3, 21, &pos);
        obj->unkD2 = 6;
        obj->unk6 = 9;
        break;
    case 8:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(3, 22, &pos);
        obj->unk2E = D_800A53D8[1] < obj->unk40->h.i;
        {
            s16 requested = 4;
            if (requested != obj->unkD2) {
                obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                func_80022A24(obj, 0);
                obj->unkD2 = requested;
            }
        }
        obj->unk6 = 1;
        break;
    case 9:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 22, &pos);
            obj->unk6 = 1;
        }
        break;
    case 96:
        func_8001E31C(0x78, 0);
        func_80029788(0x73, 1, 1);
#ifdef VERSION_JP
        obj->unk20 = 200;
#else
        obj->unk20 = 300;
#endif
        obj->unk6 = 98;
        break;
    case 97:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            for (i = 0; i < 6; i++) {
                if (!D_8009C358[i]) {
                    break;
                }
            }
            if (i != 6) {
                pos = *(SPos *)&obj->x;
                {
                    s16 requested = 4;
                    if (requested != obj->unkD2) {
                        obj->unk24 = D_801198B4[obj->unk3].anims[requested];
                        func_80022A24(obj, 0);
                        obj->unkD2 = requested;
                    }
                }
                obj->unk20 = 0;
                obj->unk6 = i + 2;
            }
        }
        break;
    case 98:
        if (--obj->unk20 <= 0) {
            obj->unk6 = 99;
        }
        break;
    case 99:
        if (obj->unkD2 != 0) {
            obj->unk24 = D_801198B4[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            obj->unkD2 = 0;
        }
        D_8009BCA8 = 0;
        D_8009BCA0.unk6 = 0;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        {
            s16 facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
        }
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
#ifndef VERSION_JP
    case 100:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 15, &pos);
            obj->unk6 = 97;
        }
        break;
    case 101:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = 96;
        }
        break;
#endif
    }
}


/* Choose an interaction from progress flags on contact or consume a pending event. */
void func_80119388(Obj *obj) {
    if (obj->unk68) {
        if (D_8009C190 == 0xFF) {
            obj->unk5 = 9;
        } else if (D_8009C180 == 0xFF) {
            if (D_8009C342) {
                obj->unk5 = 7;
            } else {
                obj->unk5 = 6;
            }
        } else if (!D_8009C184) {
            obj->unk5 = 1;
        } else if (!D_8009C17E) {
            obj->unk5 = 2;
        } else if (D_8009C17E != 0xFF) {
            obj->unk5 = 3;
        } else if (D_8009C341) {
            obj->unk5 = 5;
        } else {
            obj->unk5 = 4;
        }
        obj->unk6 = 0;
#ifdef VERSION_JP
    } else if (D_8009BCA8) {
        switch (D_8009BCA9) {
        case 0x99:
            if (D_8009C180 == 0xFF && D_8009C342 && D_8009C190 != 0xFF) {
                obj->unk5 = 8;
                obj->unk6 = 0;
            }
            break;
        case 8:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
            if (D_8009C173 && D_8009C184 != 0xFF) {
                obj->unk5 = 10;
                obj->unk6 = 0;
            }
            break;
        }
        D_8009BCA8 = 0;
    }
#else
    } else if (D_8009BCA0.unk8) {
        D_8009BCA0.unk8 = 0;
        switch (D_8009BCA0.unk9) {
        case 0x99:
            if (D_8009C180 == 0xFF && D_8009C342 && D_8009C190 != 0xFF) {
                obj->unk5 = 8;
                obj->unk6 = 0;
            }
            break;
        case 8:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
            if (D_8009C173 && D_8009C184 != 0xFF) {
                obj->unk5 = 10;
                obj->unk6 = 0;
            }
            break;
        }
    }
#endif
}

extern SBoxAttr D_801198AC[];

/* Initialize subtype collision bounds, animation and layer. */
void func_80119504(Obj *obj) {
    u8 flags, state;

    obj->unk6C = D_801198AC[obj->unk3].box[0];
    obj->unk6E = D_801198AC[obj->unk3].box[1];
    obj->unk70 = D_801198AC[obj->unk3].box[2];
    obj->unk72 = D_801198AC[obj->unk3].box[3];
    obj->unk1E = D_801198AC[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_801198AC[obj->unk3].idx];
    obj->unk24 = D_801198AC[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    flags = obj->unk1C | 0x80;
    obj->unkD = 1;
    obj->unk8 = 0x780C;
    state = obj->unk4;
    obj->unkA = 2;
    obj->unk8C = 0;
    obj->unk68 = 0;
    obj->unk1C = flags;
    obj->unkF = D_800A53A7 + 1;
    obj->unk4 = state + 1;
}

/* Initialize the object and dispatch the active interaction by substate. */
void func_8011967C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80119504(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            func_80119388(obj);
            break;
        case 1:
            func_80116B20(obj);
            break;
        case 2:
            func_80116F88(obj);
            break;
        case 3:
            func_801172FC(obj);
            break;
        case 4:
            func_8011764C(obj);
            break;
        case 5:
            func_801178DC(obj);
            break;
        case 6:
            func_80117FD4(obj);
            break;
        case 7:
            func_80118264(obj);
            break;
        case 8:
            func_8011852C(obj);
            break;
        case 9:
            func_80118824(obj);
            break;
        case 10:
            func_80118A8C(obj);
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
