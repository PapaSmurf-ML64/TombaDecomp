#include "common.h"
#include "agentS_obj.h"

void func_8011B814(Obj *obj);

typedef struct {
    s16 offset[2][8][2];
} X02SpawnOffsets;

extern X02SpawnOffsets D_80115344;

/* The standalone routine takes full words. The inline calls use halfwords
 * so the compiler can load the coordinates without sign extension. */
#define X02_SPAWN_OFFSET(group, xCoord, yCoord, zCoord) { \
    X02SpawnOffsets table = D_80115344; \
    Obj *obj = func_800183E4(); \
    if (obj != NULL) { \
        s16 *offset; \
        Fix32 *xPos; \
        obj->unk0 = 1; \
        obj->unk2 = 0x31; \
        obj->unk3 = 1; \
        xPos = obj->unk40; \
        obj->x.h.i = xCoord; \
        obj->y.h.i = yCoord; \
        obj->z.h.i = zCoord; \
        offset = table.offset[(group) & 1][D_1F8001F8 & 7]; \
        xPos->h.i += offset[0]; \
        obj->y.h.i += offset[1]; \
    } \
}

/* Spawn a subtype-one object and offset its position using the frame counter. */
void func_80119268(s32 group, s32 x, s32 y, s32 z) {
    X02_SPAWN_OFFSET(group, x, y, z);
}

static inline void x02SpawnEffect(s32 group, s16 x, s16 y, s16 z) {
    X02_SPAWN_OFFSET(group, x, y, z);
}

#undef X02_SPAWN_OFFSET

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

void func_8011703C(Obj *obj, s16 animation, s16 frame);
void func_8004FB54(s32);
extern u8 D_800A5401, D_8009BCA4, D_8009C352, D_8009C17D, D_8009C123, D_8009C41A;

/* Expanding the three spawns together keeps the offset table on the stack
 * without reserving a register across all three calls. */
#define X02_SPAWN_ORBIT(obj) { \
    s16 x, y; \
    (obj)->x.w = ((obj)->x.w + 4) & 255; \
    x = func_8002296C(255 - (obj)->x.w, 64) + 160; \
    y = -(func_8002293C(255 - (obj)->x.w, 64) + 96); \
    x02SpawnEffect(0, x, y, 300); \
    x = func_8002296C((obj)->x.w, 32) + 160; \
    y = -(func_8002293C((obj)->x.w, 64) + 96); \
    x02SpawnEffect(0, x, y, 300); \
    x = func_8002296C((obj)->x.w, 64) + 160; \
    y = -(func_8002293C((obj)->x.w, 32) + 96); \
    x02SpawnEffect(0, x, y, 300); \
}

/* Run the progress sequence with orbiting sprites and timed dialogue. */
void func_8011943C(Obj *obj) {
    SPos pos;
    Obj *speaker = D_8009E640[0];
    Obj *actor = D_8009E640[1];
    Obj *falling = D_8009E640[8];
    Obj *sprite = D_8009E640[20];

    switch (obj->unk6) {
    case 0:
        x02SpawnEffect(0, D_800A53D8[1], D_800A53AE, D_800A53DC[1]);
        if (D_8009BCA2) {
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            obj->unk6++;
        }
        break;
    case 1:
        x02SpawnEffect(0, D_800A53D8[1], D_800A53AE, D_800A53DC[1]);
        if (D_800A5401) {
            obj->unk6++;
        }
        break;
    case 2:
        x02SpawnEffect(0, falling->unk40->h.i, falling->y.h.i, falling->unk44->h.i);
        if (++falling->y.h.i > D_800A5398.y.h.i - 32) {
            falling->unk4 = 3;
            func_8001E31C(0x9F, 0);
            obj->unk8 = 350;
            obj->unk6++;
        }
        break;
    case 3:
        if (--obj->unk8 <= 0) {
            func_8001E31C(0x90, 0);
            obj->unk8 = 300;
            obj->unk6++;
        }
        break;
    case 4:
        X02_SPAWN_ORBIT(obj);
        if (--obj->unk8 <= 0) {
            obj->unk6++;
        }
        break;
    case 5:
        X02_SPAWN_ORBIT(obj);
        if (D_8009BCA0.unk3D == 0) {
            D_8009BCA4 = 1;
            func_80115C78(sprite, 0, 0);
            *(s16 *)&obj->unkA = 200;
            obj->unk6++;
        }
        break;
    case 6:
        X02_SPAWN_ORBIT(obj);
        obj->unk8 = (obj->unk8 + 8) & 255;
        func_8004FB54((s16)(func_8002296C(obj->unk8, 64) + 64));
        if (--*(s16 *)&obj->unkA <= 0) {
            obj->unk8 = 128;
            obj->unk6++;
        }
        break;
    case 7:
        X02_SPAWN_ORBIT(obj);
        obj->unk8 -= 16;
        func_8004FB54(obj->unk8);
        if (obj->unk8 <= 0) {
            obj->unk8 = 120;
            func_80115C78(sprite, 1, 0);
            obj->unk6 = 8;
        }
        break;
    case 8:
        if (--obj->unk8 <= 0) {
            obj->unk8 = 60;
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->unk90 = func_800307AC(7, 3, &pos);
            func_8011703C(speaker, 2, 0);
            obj->unk6++;
        }
        break;
    case 9:
        func_80022A50(speaker);
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            func_8011703C(speaker, 1, 0);
            obj->unk8 = 64;
            obj->unk6++;
        }
        break;
    case 10:
        func_80022A50(speaker);
        speaker->unk40->h.i++;
        if (--obj->unk8 <= 0) {
            func_8001E220(0xA0, 0, 0);
            obj->unk8 = 200;
            obj->unk6++;
        }
        break;
    case 11:
        if (--obj->unk8 <= 0 && D_8009BCA0.unk3D == 0) {
            D_8009BCA4 = 1;
            obj->unk8 = 128;
            obj->unk6++;
        }
        break;
    case 12:
        func_8004FB54(obj->unk8);
        D_8009C352 = 1;
        obj->unk6++;
        break;
    case 13:
        obj->unk8 -= 16;
        func_8004FB54(obj->unk8);
        if (obj->unk8 <= 0) {
            obj->unk8 = 120;
            obj->unk6++;
        }
        break;
    case 14:
        if (--obj->unk8 <= 0) {
            pos.x = 160;
            pos.y = -80;
            speaker->unk90 = func_800307AC(9, 0, &pos);
            obj->unk6++;
        }
        break;
    case 15:
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            obj->unk8 = 80;
            obj->unk6++;
        }
        break;
    case 16:
        if (--obj->unk8 <= 0) {
            D_8009C352 = 2;
            obj->unk8 = 300;
            obj->unk6++;
        }
        break;
    case 17:
        if (--obj->unk8 <= 0) {
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            func_80115C78(sprite, 3, 0);
            speaker->unk90 = func_800307AC(7, 4, &pos);
            func_8011703C(speaker, 2, 0);
            obj->unk6++;
        }
        break;
    case 18:
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            func_8011703C(speaker, 1, 0);
            obj->unk8 = 8;
            obj->unk6++;
        }
        break;
    case 19:
        func_80022A50(speaker);
        speaker->unk40->h.i++;
        if (--obj->unk8 <= 0) {
            func_8011703C(speaker, 0, 0);
            D_8009BCA0.unk6 = 1;
            func_8001E220(0x9D, 0, 0);
            obj->unk8 = 200;
            obj->unk6++;
        }
        break;
    case 20:
        if (--obj->unk8 <= 0) {
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->unk90 = func_800307AC(7, 5, &pos);
            func_8011703C(speaker, 2, 0);
            obj->unk6++;
        }
        break;
    case 21:
        func_80022A50(obj);
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            func_8011703C(speaker, 0, 0);
            if (D_8009C17D == 0xFF) {
                /* This path passes the position without initializing it. */
                speaker->unk90 = func_800307AC(7, 6, &pos);
                func_8011703C(speaker, 2, 0);
                obj->unk6 = 25;
            } else if (D_8009C123) {
                pos = *(SPos *)&speaker->x;
                pos.y -= 80;
                speaker->unk90 = func_800307AC(7, 7, &pos);
                func_8011703C(speaker, 2, 0);
                obj->unk6 = 22;
            } else {
                pos = *(SPos *)&speaker->x;
                pos.y -= 80;
                speaker->unk90 = func_800307AC(7, 8, &pos);
                func_8011703C(speaker, 2, 0);
                obj->unk6 = 22;
            }
        }
        break;
    case 22:
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            func_8011703C(speaker, 0, 0);
            actor->unkF = -8;
            actor->unk2E = 1;
            func_8011703C(actor, 3, 0);
            obj->unk8 = actor->unk40->h.i - D_800A53D8[1];
            obj->unk6++;
        }
        break;
    case 23:
        actor->unk40->h.i--;
        func_80022A50(actor);
        if (--obj->unk8 <= 0) {
            if (!D_8009C41A) {
                func_80029788(14, 1, 1);
            }
            actor->unk4 = 3;
            obj->unk8 = 60;
            obj->unk6++;
        }
        break;
    case 24:
        if (--obj->unk8 <= 0) {
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->unk90 = func_800307AC(7, 6, &pos);
            func_8011703C(speaker, 2, 0);
            obj->unk6 = 25;
        }
        break;
    case 25:
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            obj->unk8 = 48;
            obj->unk6 = 99;
        }
        break;
    case 99:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        D_8009BCA0.unk6 = 0;
        D_800A544A = 0;
        {
            /* Read the saved layer before clearing the scratchpad flag. */
            s16 layer = *(volatile s16 *)&obj->unk24;
            D_1F8001C6 = 0;
            *(volatile u8 *)&obj->unkF = layer;
        }
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

#undef X02_SPAWN_ORBIT

/* Sequence four messages, two actor jumps and the player's exit movement. */
void func_8011B0D0(Obj *obj) {
    SPos pos;
    Obj *speaker = D_8009E640[0];
    Obj *actor = D_8009E640[1];
    Obj *first = D_8009E640[20];
    Obj *second = D_8009E640[21];

    switch (obj->unk6) {
    case 0:
        if (D_8009BCA2) {
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A53C6 = 1;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk6++;
        }
        break;
    case 1:
        obj->unk8 = 60;
        pos = *(SPos *)&speaker->x;
        pos.y -= 80;
        speaker->unk90 = func_800307AC(7, 9, &pos);
        func_8011703C(speaker, 2, 0);
        obj->unk6++;
        break;
    case 2:
        func_80022A50(speaker);
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            func_8011703C(speaker, 1, 0);
            obj->unk8 = 60;
            obj->unk6++;
        }
        break;
    case 3:
        if (--obj->unk8 <= 0) {
            actor->unk2E = 1;
            actor->unk40->h.i = D_800A53D8[1];
            actor->y.h.i = D_800A5398.y.h.i;
            actor->unk7C = (40 - actor->unk40->h.i) * 4;
            actor->unk7E = (-70 - actor->y.h.i) * 4;
            actor->unk82 = -512;
            func_8011703C(actor, 4, 0);
            obj->unk8 = 64;
            obj->unk6++;
        }
        break;
    case 4:
        actor->unk40->w += actor->unk7C * 256;
        actor->y.w += actor->unk7E * 256;
        actor->y.w += actor->unk82 * 256;
        actor->unk82 += 16;
        if (--obj->unk8 <= 0) {
            actor->unkF = 4;
            func_8011703C(actor, 0, 0);
            func_80115C78(second, 3, 0);
            /* Keep the timer ahead of the progress flag. */
            *(volatile s16 *)&obj->unk8 = 60;
            D_8009C343 = 1;
            obj->unk6++;
        }
        break;
    case 5:
        if (actor->y.h.i < -62) {
            actor->y.h.i++;
        }
        if (--obj->unk8 <= 0) {
            func_8001E31C(0x9D, 0);
            obj->unk8 = 200;
            obj->unk6++;
        }
        break;
    case 6:
        if (--obj->unk8 <= 0) {
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->unk90 = func_800307AC(7, 10, &pos);
            func_8011703C(speaker, 2, 0);
            obj->unk6++;
        }
        break;
    case 7:
        func_80022A50(speaker);
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->unk90 = func_800307AC(3, 3, &pos);
            obj->unk6++;
        }
        break;
    case 8:
        func_80022A50(speaker);
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->unk90 = func_800307AC(3, 4, &pos);
            obj->unk6++;
        }
        break;
    case 9:
        func_80022A50(speaker);
        if (speaker->unk90->unk4 == 2) {
            speaker->unk90->unk4 = 3;
            func_80115C78(first, 1, 0);
            obj->unk8 = 120;
            obj->unk6 = 11;
        }
        break;
    case 11:
        if (--obj->unk8 <= 0) {
            D_800A5398.unk4 = 5;
            D_800A539D = 100;
            D_800A539E = 0;
            func_800EDDDC(&D_800A5398, 1, 0);
            obj->unk8 = D_800A53D8[1] - 160;
            obj->unk6 = 20;
        }
        break;
    case 20:
        D_800A53D8[1]--;
        if (--obj->unk8 <= 0) {
            func_800EDDDC(&D_800A5398, 43, 0);
            D_1F8001C6 = 0;
            obj->unk8 = 80;
            obj->unk6++;
        }
        break;
    case 21:
        D_800A53DC[1] += 8;
        if (--obj->unk8 <= 0) {
            actor->unk7C = (160 - actor->unk40->h.i) * 4;
            actor->unk7E = (-70 - actor->y.h.i) * 4;
            actor->unk82 = -512;
            actor->unk2E = 0;
            func_8011703C(actor, 4, 0);
            obj->unk8 = 64;
            obj->unk6++;
        }
        break;
    case 22:
        D_800A53DC[1] += 8;
        actor->unk40->w += actor->unk7C * 256;
        actor->y.w += actor->unk7E * 256;
        actor->y.w += actor->unk82 * 256;
        actor->unk82 += 16;
        if (--obj->unk8 <= 0) {
            actor->unk4 = 3;
            obj->unk6++;
        }
        break;
    case 23:
        D_800A53DC[1]++;
        break;
    case 99:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        D_8009BCA0.unk6 = 0;
        D_800A544A = 0;
        {
            /* Read the saved layer before clearing the scratchpad flag. */
            s16 layer = *(volatile s16 *)&obj->unk24;
            D_1F8001C6 = 0;
            *(volatile u8 *)&obj->unkF = layer;
        }
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}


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
