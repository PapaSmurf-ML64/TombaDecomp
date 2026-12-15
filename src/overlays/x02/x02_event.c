#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02_event", func_801187FC);

extern u32 D_8009BCF4;
extern u8 D_8009C34C;
extern void func_80041754(s16, s16, s32);

static inline void spawn_progress_object(void) {
    SPos pos;

    if ((u32)D_8009BCA0.unk34 >= D_8009BCF4 && D_8009C133 && !D_8009C34C) {
        pos.x = 0xB0;
        pos.y = -0x38;
        pos.z = 0;
        func_80041754(0x5F, 0, (s32)&pos);
    }
}

/* Spawn object 0x5F when the progress and event flags allow it. */
void func_80118A60(void) {
    spawn_progress_object();
}


/* Lock player control for the progress event, then restore it after the timer. */
void func_80118AD8(Obj *obj) {
    u8 unused[12]; /* Preserve the original stack frame. */

    switch (obj->unk6) {
    case 0: {
        u8 progress;

        if (!D_8009BCA2) {
            break;
        }
        progress = D_8009C133;
        if (!progress || progress == 0xFF || (u32)D_8009BCA0.unk34 < D_8009BCF4) {
            break;
        }
        D_8009BCA7 = 1;
        D_8009BCA0.unkA = 1;
        D_8009C618 = 2;
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk6++;
        break;
    }
    case 1:
        obj->unk8 = 200;
        func_8001E31C(0x27, 0);
        obj->unk6++;
        break;
    case 2:
        if (--obj->unk8 <= 0) {
            u16 layer;

            D_8009BCA7 = 0;
            D_8009BCA0.unkA = 0;
            D_800A544A = 0;
            layer = *(u16 *)((u8 *)obj + 0x24);
            D_1F8001C6 = 0;
            obj->unkF = layer;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Set the object's state to 3. */
void func_80118C58(Obj *obj) {
    obj->unk4 = 3;
}

/* Manage the progress object through spawning, updating, and removal. */
void func_80118C64(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        spawn_progress_object();
        obj->unk4++;
        break;
    case 1:
        func_80118AD8(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02_event", func_80118D6C);
