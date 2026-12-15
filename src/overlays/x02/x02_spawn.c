#include "common.h"
#include "agentS_obj.h"

void func_8011B814(Obj *obj);

typedef struct {
    s16 offset[2][8][2];
} X02SpawnOffsets;

extern X02SpawnOffsets D_80115344;

/* Spawn a subtype-one object and offset its position using the frame counter. */
void func_80119268(s32 group, s32 x, s32 y, s32 z) {
    X02SpawnOffsets table = D_80115344;
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        s16 *offset;
        Fix32 *xPos;

        obj->unk0 = 1;
        obj->unk2 = 0x31;
        obj->unk3 = 1;
        xPos = obj->unk40;
        obj->x.h.i = x;
        obj->y.h.i = y;
        obj->z.h.i = z;
        offset = table.offset[group & 1][D_1F8001F8 & 7];
        xPos->h.i += offset[0];
        obj->y.h.i += offset[1];
    }
}

/* Select the substate from progress flags and reset its step. */
void func_801193D0(Obj *obj) {
    if (D_8009C1A9 == 0xFF) {
        obj->unk5 = 3;
    } else if (D_8009C35F == 6) {
        obj->unk5 = 2;
    } else if (!D_8009C1A9 && D_8009C62B == 0x7F) {
        obj->unk5 = 1;
    } else {
        obj->unk5 = 0;
    }
    obj->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02_spawn", func_8011943C);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02_spawn", func_8011B0D0);

void func_8011943C(Obj *obj);
void func_8011B0D0(Obj *obj);

/* Dispatch the progress event or update the player flags inside its X range. */
void func_8011B814(Obj *obj) {
    switch (obj->unk5) {
    case 0: {
        s32 next;

        if (D_8009C1A9 == 0xFF) {
            next = 3;
            goto start;
        } else if (D_8009C35F == 6) {
            next = 2;
            goto start;
        } else if (!D_8009C1A9 && D_8009C62B == 0x7F) {
            next = 1;
        start:
            obj->unk5 = next;
            obj->unk6 = 0;
        } else {
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
    case 1:
        func_8011943C(obj);
        break;
    case 2:
        func_8011B0D0(obj);
        break;
    case 3:
        if ((u32)((u16)D_800A53D8[1] - 146) < 32) {
            D_800A5438 = 1;
            D_800A5440 = 8;
        } else {
            D_800A5438 = 0;
            D_800A5440 = 0;
        }
        break;
    }
}

/* Set the object's state to 3. */
void func_8011B944(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize, update, advance or release the object according to its state. */
void func_8011B950(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80118D6C(obj);
        obj->unk4++;
        break;
    case 1:
        func_8011B814(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
