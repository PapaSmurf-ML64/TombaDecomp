#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_8011BAA0[];
extern void *D_8011EEEC[];
extern u8 D_8009C352;
extern void func_8001891C(s32 *obj);
void func_80118D6C(Obj *obj);
void func_8011B814(Obj *obj);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801156A8);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801158DC);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011592C);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80115B0C);

/* Return immediately. */
void func_80115C70(void) {
}

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80115C78);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80115D0C);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801160A0);

extern u8 D_8009BCA2, D_8009BCA7, D_8009BCA8;
extern s16 *D_800A53DC;
extern u16 D_800A5404, D_800A5408;
extern s16 D_800A5406, D_800A540A;

/* Check player overlap while the event is active and the player can interact. */
s32 func_801166F0(Obj *obj) {
    if (!D_8009BCA2) {
        return 0;
    }
    if ((D_8009BCA7 | D_8009BCA8) != 0 || D_800A5398.unk0 == 2) {
        return 0;
    }
    if ((u16)(D_800A53DC[1] - obj->unk44->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((D_800A53D8[1] - obj->unk40->h.i) + (obj->unk6C + D_800A5404)) <= obj->unk6E + D_800A5406) {
        return (u16)((D_800A53AE - obj->y.h.i) + (D_800A5408 + obj->unk70)) <= D_800A540A + obj->unk72;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80116804);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80116814);

extern u8 D_8009BCA6, D_8009BCAA, D_800A38BB, D_800A539C, D_800A5399, D_800A539D;
/* Keep the scene flag and reset writes in the original order. */
extern volatile u8 D_8009BCDD;
extern u8 D_8009BCA4, D_1F8003D1;
extern volatile u8 D_8009D6DD, D_8009D6DE, D_8009D6DF, D_8009E3ED, D_8009E3EE, D_8009E3EF;
extern u16 D_8009C0FC, D_8009C0FE, D_8009C108;
extern s32 D_800A38D0, D_1F800190, D_1F80018C;

/* Start the area transition on player contact and advance its timed phases. */
void func_80116994(Obj *obj) {

    switch (obj->unk6) {
    case 0:
        if (obj->unk1 && func_801166F0(obj)) {
            s32 x;
            s32 y;

            obj->unk6++;
            D_800A5398.unk0 = 2;
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            D_8009BCAA = 1;
            D_800A38BB = 3;
            D_800A38D0 = 0;
            x = (*(Fix32 *volatile *)&obj->unk40)->w;
            y = *(volatile s32 *)&obj->y.w;
            D_1F800190 = y;
            obj->unk20 = 10;
            D_1F80018C = x;
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            u8 next;

            D_800A5398.unk0 = 5;
            D_800A539C = 5;
            D_8009BCA6 = 0;
            D_800A5399 = 0;
            D_800A539D = 64;
            next = obj->unk6;
            obj->unk20 = 20;
            obj->unk6 = next + 1;
            D_8009C0FC = 14;
            D_8009C0FE = 4;
            D_8009C108 = 0;
        }
        break;
    case 2: {
        s16 timer = obj->unk20;
        s16 scale;
        s16 secondScale;

        if (timer == 0) {
            D_8009BCDD = 3;
            D_8009BCA4 = 1;
            D_1F8003D1 = 1;
            obj->unk6++;
        } else {
            obj->unk20 = timer - 1;
        }
        if ((obj->unk74 += 128) > 0x4000) {
            u8 next = obj->unk6;

            obj->unk74 = 0x4000;
            obj->unk6 = next + 1;
        }
        scale = obj->unk74;
        secondScale = *(volatile s16 *)&obj->unk74;
        *(volatile s16 *)&obj->unk76 = scale;
        obj->unk78 = secondScale;
        break;
    }
    case 3: {
        s16 scale;
        s16 secondScale;

        if ((obj->unk74 += 128) > 0x4000) {
            obj->unk74 = 0x4000;
        }
        scale = obj->unk74;
        secondScale = *(volatile s16 *)&obj->unk74;
        *(volatile s16 *)&obj->unk76 = scale;
        *(volatile s16 *)&obj->unk78 = secondScale;
        if (D_8009BCDD == 1) {
            volatile STask *task = D_1F8001D4;

            task->unk4C = 7;
            task->unk4E = 0;
            D_8009D6DD = 0xFF;
            D_8009D6DE = 0xFF;
            D_8009D6DF = 0xFF;
            D_8009E3ED = 0xFF;
            D_8009E3EE = 0xFF;
            D_8009E3EF = 0xFF;
        }
        break;
    }
    }
}

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80116C44);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80116C78);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80116FFC);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011700C);

/* Change the starting frame when the requested animation changes. */
void func_8011703C(Obj *obj, s16 animation, s16 frame) {
    if (animation != obj->unkD2) {
        obj->unk24 = D_8011BAA0[obj->unk3].anims[animation];
        func_80022A24(obj, frame);
        obj->unkD2 = animation;
    }
}

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801170C0);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801172E8);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80117378);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80117390);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801173FC);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801175FC);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011767C);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801176BC);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80117790);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80117884);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801178B8);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801179D4);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80117C4C);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80117C60);

/* Start the subtype animation, then wait for the event to advance the state. */
static inline void update_progress_animation(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_8011EEEC[obj->unk3];
        func_800229FC(obj);
        obj->unk6++;
        break;
    case 1:
        if (D_8009C352 == 2) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        break;
    }
}

void func_80118340(Obj *obj) {
    update_progress_animation(obj);
}

extern Obj *D_8009E694[];
void func_80115C78(Obj *, s32, s32);

/* Wait for the timer, then move vertically and signal the linked object. */
static inline void update_progress_motion(Obj *obj) {
    Obj *linked = D_8009E694[obj->unk3];

    switch (obj->unk6) {
    case 0:
        if (--obj->unk20 <= 0) {
            obj->unk7E = 0;
            obj->unk6++;
        }
        break;
    case 1: {
        s16 velocity = obj->unk7E;

        obj->y.w += velocity * 256;
        if ((obj->unk7E -= 0x10) == -0x80) {
            func_80115C78(linked, 1, 0);
        }
        if (obj->unk7E < -0x600) {
            obj->unk7E = -0x600;
        }
        if (obj->unk1 == 0) {
            obj->unk4 = 3;
        }
        break;
    }
    }
}

void func_801183D8(Obj *obj) {
    update_progress_motion(obj);
}

/* Advance the object through the event flags, animation, and vertical motion. */
void func_801184C8(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C352 == 1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        update_progress_animation(obj);
        break;
    case 2:
        update_progress_motion(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80118680);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801187FC);

extern u32 D_8009BCF4;
extern u8 D_8009C133, D_8009C34C;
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

extern s16 D_1F8001C6;
extern u16 D_800A544A;
void func_8001E31C(s32, s32);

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

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80118D6C);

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

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_801193D0);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80119404);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011943C);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_80119798);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011A4B4);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011A650);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011A7C0);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011AAF4);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011B0D0);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011B1CC);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011B814);

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011B91C);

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
