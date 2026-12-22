#include "common.h"
#include "agentS_obj.h"
#include "agentW3_info.h"

/* Third source file of the info overlay: its rodata starts a new object at
 * 0x800E750C (jtbl_800E750C). The text boundary is provisional: the file
 * starts after func_800EA7A8, at or before func_800EBAA8. */

extern SAnimSet D_800EDB30[];
extern u8 *D_800EDAE4;
void func_800ED1D4(Obj *obj, u8 type);
void func_800ED298(Obj *obj);
void func_800E80C0(Obj *obj);
void func_800EB978(Obj *obj, s16 x, s16 y, s16 flags);
void func_800227A4(Obj *obj, s32 angle, s32 speed);
void func_800E8BD0(Obj *obj);
extern u16 LoadClut(void *clut, s32 x, s32 y);
extern Obj **D_1F80021C;

/* Resolve a map cell, retrying type 9 at the neighboring sample. */
s32 func_800EBAA8(Obj *obj, s32 x, s32 y, s32 angle) {
    s16 px = x, py = y;
    s16 flags = angle;
    s32 flag;
    s16 line;
    u8 type;
    u16 *width;
    s32 row;
    /* The first cell stays in v1 for the switch. */
    register s32 initial __asm__("v1");

    flag = obj->unk0 & 4;
    if (flag) {
        return flag;
    }
    row = (py - 0x30) >> 3;
#ifdef VERSION_EU
    width = (u16 *)((u8 *)&D_800A39D0 + 0xC);
#else
    width = &D_800A39D0.w;
#endif
    {
        s16 index = (((s16)x + 0x80) >> 3) + row * *width;
        initial = D_800EDAE4[index] & 0x7F;
    }
    type = initial;
    if (!type) {
        return 0;
    }
    if (type == 9) {
        /* Keep the second coordinate and lookup in v0, apart from the saved low bits. */
        register s32 sample __asm__("v0");

        func_800EB978(obj, x, y, angle);
        py = D_1F800074;
        sample = D_1F800070;
        px = sample;
        sample = (s32)((u32)sample << 16) >> 16;
        sample = D_800EDAE4[(s16)(((sample + 0x80) >> 3) + ((py - 0x30) >> 3) * *width)] & 0x7F;
        type = sample;
        if (!sample) {
            return 0;
        }
    }
    px &= 7;
    py &= 7;
    switch (type) {
    case 1:
        line = ~px & 7;
        if (py < line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 2:
        line = ~px & 7;
        if (py > line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 3:
        if (py > px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 4:
        if (py < px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 5:
        obj->x.h.i -= px;
        break;
    case 6:
        obj->y.h.i -= py;
        break;
    case 7:
        obj->x.h.i += 7 - px;
        break;
    case 8:
        obj->y.h.i += 7 - py;
        break;
    }
    return 1;
}

/* Sets unk68 if the map cell at (x, y) has flag 0x80. */
void func_800EBD5C(Obj *obj, s16 x, s16 y) {
    if (!(obj->unk0 & 4)) {
#ifdef VERSION_EU
        s32 row = ((y - 0x30) >> 3) * *(u16 *)((u8 *)&D_800A39D0 + 0xC);
#else
        s32 row = ((y - 0x30) >> 3) * D_800A39D0.w;
#endif
        obj->unk68 = 0;
        if (D_800EDAE4[(s16)(((x + 0x80) >> 3) + row)] & 0x80) {
            obj->unk68 = 1;
        }
    }
}

/* Starts the object's stored animation (unk74, frame unk76) from its set. */
void func_800EBDD8(Obj *obj) {
    obj->unk24 = D_800EDB30[obj->unk3].anims[obj->unk74];
    func_80022A24(obj, obj->unk76);
}

/* Thin wrapper around func_80022A50. */
void func_800EBE28(Obj *obj) {
    func_80022A50(obj);
}

/* Animates, then calls func_800EBAA8 with the object's x, y and 2*unk2E. */
void func_800EBE48(Obj *obj) {
    func_80022A50(obj);
    func_800EBAA8(obj, obj->unk40->h.i, ((s16 *)&obj->y)[1], obj->unk2E * 2);
}

/* Sub-state: clear velocities once, then animate (unless paused) and count
   down the timer, resetting the sub-state when it expires. */
void func_800EBE8C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk6++;
    case 1:
        if (D_8009BCA0.unkA == 0) {
            func_80022A50(obj);
            if (--obj->unk20 == 0) {
                obj->unk6A = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    }
}


/* Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C)
   unless the target direction byte unk69 says to stop, track the map cell,
   and count down the timer.  */
void func_800EBF30(Obj *obj) {
    u8 s = obj->unk6;
    u16 a;

    switch (s) {
    case 0:
        obj->unk6 = s + 1;
    case 1:
        if (D_8009BCA0.unkA == 0) {
            func_80022A50(obj);
            a = obj->unk2E;
            if (obj->unk69 != a + 1) {
                *(s32 *)obj->unk40 += func_800229CC((s16)(a << 6), obj->unk7C) << 8;
                obj->y.w += func_8002299C((s16)(a << 6), obj->unk7C) << 8;
                func_800EBAA8(obj, obj->unk40->h.i, ((s16 *)&obj->y)[1], obj->unk2E * 2);
            } else {
                obj->unk69 = 0;
            }
            if (--obj->unk20 == 0) {
                obj->unk6A = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    }
}


/* Sub-state 0: spawn an effect (func_800307D4) 0x40 above the object; then
   animate until the timer runs out and reset. */
void func_800EC050(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        pos = *(SPos *)&obj->x;
        pos.y -= 0x40;
        obj->unk90 = func_800307D4(obj->unk98, obj->unk9A, &pos, obj->unk20);
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 == 0) {
            D_8009BCA0.unk7 = 0;
            obj->unk6A = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}


/* Waits for the parent (unk90) to reach state 2, then closes it and clears
   the pause/event flags. */
void func_800EC134(Obj *obj) {
    Obj *p;
    u8 s = obj->unk6;
    u8 unused[16];

    switch (s) {
    case 0:
        obj->unk6 = s + 1;
    case 1:
        func_80022A50(obj);
        p = obj->unk90;
        if (p->unk4 == 2) {
            p->unk4 = 3;
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk7 = 0;
            D_800A5398.unkAC = 0;
            if (!(obj->unk74 & 0x80)) {
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
            }
            obj->unk68 = 0;
            obj->unk6A = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C)
   unless the target direction byte unk69 says to stop, track the map cell,
   and count down the timer. (Identical to func_800EBF30.) */
void func_800EC1F4(Obj *obj) {
    u8 s = obj->unk6;
    u16 a;

    switch (s) {
    case 0:
        obj->unk6 = s + 1;
    case 1:
        if (D_8009BCA0.unkA == 0) {
            func_80022A50(obj);
            a = obj->unk2E;
            if (obj->unk69 != a + 1) {
                *(s32 *)obj->unk40 += func_800229CC((s16)(a << 6), obj->unk7C) << 8;
                obj->y.w += func_8002299C((s16)(a << 6), obj->unk7C) << 8;
                func_800EBAA8(obj, obj->unk40->h.i, ((s16 *)&obj->y)[1], obj->unk2E * 2);
            } else {
                obj->unk69 = 0;
            }
            if (--obj->unk20 == 0) {
                obj->unk6A = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    }
}

/* Clears byte 1. */
void func_800EC314(Obj *obj) {
    obj->unk1 = 0;
}

/* Move along the current direction and stop at the selected axis limit. */
void func_800EC31C(Obj *obj) {
    u16 direction;

    switch (obj->unk6) {
    case 0:
        obj->unk7C = 256;
        obj->unk6++;
        /* fall through */
    case 1:
        if (D_8009BCA0.unkA == 0) {
            func_80022A50(obj);
            direction = obj->unk2E;
            if (obj->unk69 != direction + 1) {
                obj->unk40->w += func_800229CC((s16)(direction << 6), obj->unk7C) << 8;
                obj->y.w += func_8002299C((s16)(direction << 6), obj->unk7C) << 8;
                func_800EBAA8(obj, obj->unk40->h.i, obj->y.h.i, obj->unk2E * 2);
            } else {
                obj->unk69 = 0;
            }
            switch (obj->unk2E & 3) {
            case 0:
                if (obj->unk40->h.i > obj->unk84) {
                    obj->unk40->h.i = obj->unk84;
                    obj->unk6A = 0;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                }
                break;
            case 1:
                if (obj->y.h.i < obj->unk88) {
                    obj->y.h.i = obj->unk88;
                    obj->unk6A = 0;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                }
                break;
            case 2:
                if (obj->unk40->h.i < obj->unk84) {
                    obj->unk40->h.i = obj->unk84;
                    obj->unk6A = 0;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                }
                break;
            case 3:
                if (obj->y.h.i > obj->unk88) {
                    obj->y.h.i = obj->unk88;
                    obj->unk6A = 0;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                }
                break;
            }
        }
        break;
    }
}

/* Run the actor's update: in the scene where D_8009C618 is 3, an actor
   lit by unk6B only gets func_80018C04 and becomes visible (unk1);
   elsewhere func_80022E44. */
#define INFO_UPDATE(obj)                    \
    if (D_8009C618 == 3) {                  \
        if ((obj)->unk6B != 0) {            \
            func_80018C04(obj);             \
            (obj)->unk1 = 1;                \
        }                                   \
    } else {                                \
        func_80022E44(obj);                 \
    }

/* NPC task by mode unk5: 0 animate, 1 timed animation, 2 walk
   (func_800EBF30), 3 spawn an effect and wait, 4 wait for the dialogue
   object to close, 5 walk (func_800EC1F4), 6 hide, 9 animate and track
   the map cell. Modes 1, 3 and 4 return to mode 0 when done. */
void func_800EC4EC(Obj *obj) {
    SPos pos;

    switch (obj->unk5) {
    case 0:
        INFO_UPDATE(obj);
        if (obj->unk1 != 0) {
            func_80022A50(obj);
        }
        break;
    case 1:
        INFO_UPDATE(obj);
        if (obj->unk1 == 0) {
            break;
        }
        switch (obj->unk6) {
        case 0:
            obj->unk7C = 0;
            obj->unk7E = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk6++;
        case 1:
            if (D_8009BCA0.unkA == 0) {
                func_80022A50(obj);
                if (--obj->unk20 == 0) {
                    obj->unk6A = 0;
                    goto reset;
                }
            }
            break;
        }
        break;
    case 2:
        INFO_UPDATE(obj);
        if (obj->unk1 != 0) {
            func_800EBF30(obj);
        }
        break;
    case 3:
        INFO_UPDATE(obj);
        if (obj->unk1 == 0) {
            break;
        }
        switch (obj->unk6) {
        case 0:
            pos = *(SPos *)&obj->x;
            pos.y -= 0x40;
            obj->unk90 = func_800307D4(obj->unk98, obj->unk9A, &pos, obj->unk20);
            obj->unk6++;
            break;
        case 1:
            func_80022A50(obj);
            if (--obj->unk20 == 0) {
                D_8009BCA0.unk7 = 0;
                obj->unk6A = 0;
                goto reset;
            }
            break;
        }
        break;
    case 4: {
        u8 s;

        INFO_UPDATE(obj);
        if (obj->unk1 == 0) {
            break;
        }
        s = obj->unk6;
        switch (s) {
        case 0:
            obj->unk6 = s + 1;
        case 1:
            func_80022A50(obj);
            if (obj->unk90->unk4 == 2) {
                obj->unk90->unk4 = 3;
                D_8009BCA0.unkA = 0;
                D_8009BCA0.unk7 = 0;
                D_800A5398.unkAC = 0;
                if (!(obj->unk74 & 0x80)) {
                    D_800A5398.unk5 = 0;
                    D_800A5398.unk6 = 0;
                }
                obj->unk68 = 0;
                obj->unk6A = 0;
            reset:
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
            break;
        }
        break;
    }
    case 5:
        if (D_8009C618 == 3 && obj->unk6B != 0) {
            func_80018C04(obj);
            obj->unk1 = 1;
        }
        func_800EC1F4(obj);
        break;
    case 6:
        obj->unk1 = 0;
        if (D_8009C618 == 3 && D_800A5403 != 1 && obj->unk6B != 0) {
            func_80018C04(obj);
            obj->unk1 = 1;
        }
        break;
    case 9:
        INFO_UPDATE(obj);
        if (obj->unk1 != 0) {
            func_80022A50(obj);
            func_800EBAA8(obj, obj->unk40->h.i, obj->y.h.i, obj->unk2E * 2);
        }
        break;
    }
}

extern SBoxAttr D_800EDB28[];

/* Load the subtype attributes, start its animation and update the object. */
void func_800EC9CC(Obj *obj) {
    s32 frame = obj->unk76;
    u8 state, flags;

    obj->unk6C = D_800EDB28[obj->unk3].box[0];
    obj->unk6E = D_800EDB28[obj->unk3].box[1];
    obj->unk70 = D_800EDB28[obj->unk3].box[2];
    obj->unk72 = D_800EDB28[obj->unk3].box[3];
    obj->unk1E = D_800EDB28[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800EDB28[obj->unk3].idx];
    obj->unk24 = D_800EDB28[obj->unk3].anims[obj->unk74];
    func_80022A24(obj, frame);
    state = obj->unk4 + 1;
    obj->unk8 = 0x7809;
    flags = obj->unk1C | 0x80;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
    func_80022E44(obj);
}

/* Object init from box/type table D_800EDB28 with its first animation. */
void func_800ECB2C(Obj *obj) {
    obj->unk6C = D_800EDB28[obj->unk3].box[0];
    obj->unk6E = D_800EDB28[obj->unk3].box[1];
    obj->unk70 = D_800EDB28[obj->unk3].box[2];
    obj->unk72 = D_800EDB28[obj->unk3].box[3];
    obj->unk1E = D_800EDB28[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800EDB28[obj->unk3].idx];
    obj->unk24 = D_800EDB28[obj->unk3].anims[0];
    func_800229FC(obj);
    obj->unk4++;
}


/* Follow the parent for a single update. */
void func_800ECC64(Obj *obj) {
    Obj *p;

    func_80022E44(obj);
    p = obj->unk90;
    obj->x = p->x;
    if (D_8009BCA0.unk978 != 3) {
        obj->y = p->y;
    }
    obj->z = p->z;
    if (p->unk1C == 0) {
        obj->unk1 = 1;
    } else {
        obj->unk1 = p->unk1;
    }
    obj->unkF = 0x10;
}

extern u8 D_8009C213, D_8009C243;

/* Probably: carried item. Unless D_8009C213 is 5, place the object at the
   player's hands for the facing in D_800A53C6 & 7 (animation 0xD2 or 0xD3,
   facing 0 or 2, offset 4 left or right), one layer in front of the player
   or two behind; release it (state 3) while D_8009C618 is 3 or the first
   time D_8009C243 is 1. */
void func_800ECCF0(Obj *obj) {
    func_80022E44(obj);
    if (D_8009C213 == 5) {
        return;
    }
    switch (D_800A53C6 & 7) {
    case 0:
        obj->unk2E = 0;
        obj->unk24 = D_800EDB30[obj->unk3].anims[0xD2];
        obj->x.h.i = D_800A5398.x.h.i - 4;
        obj->y.h.i = D_800A5398.y.h.i - 0x10;
        obj->unkF = D_800A5398.unkF + 1;
        break;
    case 1:
        obj->unk2E = 0;
        obj->unk24 = D_800EDB30[obj->unk3].anims[0xD3];
        obj->x.h.i = D_800A5398.x.h.i - 4;
        obj->y.h.i = D_800A5398.y.h.i - 0x10;
        obj->unkF = D_800A5398.unkF - 2;
        break;
    case 2:
        obj->unk2E = 0;
        obj->unk24 = D_800EDB30[obj->unk3].anims[0xD3];
        obj->x.h.i = D_800A5398.x.h.i;
        obj->y.h.i = D_800A5398.y.h.i - 0x10;
        obj->unkF = D_800A5398.unkF - 2;
        break;
    case 3:
        obj->unk2E = 2;
        obj->unk24 = D_800EDB30[obj->unk3].anims[0xD3];
        obj->x.h.i = D_800A5398.x.h.i + 4;
        obj->y.h.i = D_800A5398.y.h.i - 0x10;
        obj->unkF = D_800A5398.unkF - 2;
        break;
    case 4:
        obj->unk2E = 2;
        obj->unk24 = D_800EDB30[obj->unk3].anims[0xD2];
        obj->x.h.i = D_800A5398.x.h.i + 4;
        obj->y.h.i = D_800A5398.y.h.i - 0x10;
        obj->unkF = D_800A5398.unkF + 1;
        break;
    case 5:
        obj->unk2E = 2;
        obj->unk24 = D_800EDB30[obj->unk3].anims[0xD3];
        obj->x.h.i = D_800A5398.x.h.i + 4;
        obj->y.h.i = D_800A5398.y.h.i - 0x10;
        obj->unkF = D_800A5398.unkF + 1;
        break;
    case 6:
        obj->unk2E = 0;
        obj->unk24 = D_800EDB30[obj->unk3].anims[0xD3];
        obj->x.h.i = D_800A5398.x.h.i;
        obj->y.h.i = D_800A5398.y.h.i - 0x10;
        obj->unkF = D_800A5398.unkF + 1;
        break;
    case 7:
        obj->unk2E = 0;
        obj->unk24 = D_800EDB30[obj->unk3].anims[0xD3];
        obj->x.h.i = D_800A5398.x.h.i - 4;
        obj->y.h.i = D_800A5398.y.h.i - 0x10;
        obj->unkF = D_800A5398.unkF + 1;
        break;
    }
    func_800229FC(obj);
    /* The pointer-cast store keeps the D_8009C618 load after it. */
    *(s32 *)((u8 *)obj + 0x18) = D_800A5398.z.w;
    obj->unkE = 3;
    if (D_8009C618 == 3) {
        obj->unk4 = 3;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk7 = 0;
    }
    if (D_8009C243 == 1) {
        D_8009C243 = 2;
        obj->unk4 = 3;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk7 = 0;
    }
}

void func_800EC4EC(Obj *obj);
void func_800ECCF0(Obj *obj);

/* Dispatch initialization and updates by subtype and release in state 3. */
void func_800ED068(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (obj->unk3 == 1 || obj->unk3 == 3) {
            func_800ECB2C(obj);
        } else {
            func_800EC9CC(obj);
        }
        break;
    case 1:
        switch (obj->unk3) {
        case 1:
            {
                Obj *p;

                func_80022E44(obj);
                p = obj->unk90;
                obj->x = p->x;
                if (D_8009BCA0.unk978 != 3) {
                    obj->y = p->y;
                }
                obj->z = p->z;
                if (p->unk1C == 0) {
                    obj->unk1 = 1;
                } else {
                    obj->unk1 = p->unk1;
                }
                obj->unkF = 0x10;
            }
            break;
        case 3:
            func_800ECCF0(obj);
            break;
        default:
            func_800EC4EC(obj);
            break;
        }
        break;
    case 2:
        func_80022E44(obj);
        break;
    case 3:
        obj->unk1 = 1;
        func_8001872C(obj);
        break;
    }
}

/* Spawns a type-0x19 child of sub-type `type` linked both ways
   (child->unk90 = obj, obj->unk94 = child). */
void func_800ED1D4(Obj *obj, u8 type) {
    Obj *c = func_80018354();

    if (c != NULL) {
        c->unk0 = 2;
        c->unk2 = 0x19;
        c->unk6C = 1;
        c->unk6E = 2;
        c->unk70 = 1;
        c->unk72 = 2;
        c->x = obj->x;
        c->y = obj->y;
        c->z = obj->z;
        c->unk1E = 0xF;
        c->unk3 = type;
        c->unkD = 0x80;
        c->unkA = 0;
        c->unkF = obj->unkF + 1;
        c->unkE = 1;
        c->unk90 = obj;
        obj->unk94 = c;
        c->unk4 = 0;
        c->unk5 = 0;
        c->unk6 = 0;
    }
}

/* Spawns a type-0x19 (sub-type 3) object at this object's position. */
void func_800ED298(Obj *obj) {
    Obj *c = func_80018354();

    if (c != NULL) {
        c->unk0 = 2;
        c->unk2 = 0x19;
        c->x = obj->x;
        c->y = obj->y;
        c->z = obj->z;
        c->unk3 = 3;
        c->unk4 = 0;
        c->unk5 = 0;
        c->unk6 = 0;
    }
}

extern void *D_800F4640[];
extern s16 D_800EDBB0[];

/* Start the animation and process the object's progress trigger. */
void func_800ED30C(Obj *obj) {
    s32 ready;

    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_800F4640[0];
        func_800229FC(obj);
        obj->unk68 = 0;
        obj->unk6++;
        break;
    case 1:
        if (obj->unk68) {
            switch (D_800EDBB0[obj->unkC]) {
            case 0:
                ready = D_8009C412 != 0;
                break;
            case 1:
                ready = D_8009C430 != 0;
                break;
            case 2:
                ready = D_8009C438 != 0;
                break;
            case 3:
                ready = D_8009C439 != 0;
                break;
            default:
                func_80031124(0, 2);
                ready = 0;
                break;
            }
            if (ready) {
                D_8009C3CC[obj->unkC] = 2;
                func_80029788(7, 1, 1);
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
            D_800A5444 = 0;
            D_800A539D = 0;
            D_800A539E = 0;
        }
        obj->unk68 = 0;
        break;
    }
}

typedef struct {
    s16 enabled, x, y, w, h, unkA;
} InfoRegion;

extern InfoRegion D_800EDB58[];
extern void *D_800F4650;

/* Update the interaction flags from the player position and record contact. */
void func_800ED488(Obj *obj) {
    InfoRegion *region;

    func_80022E44(obj);
    region = &D_800EDB58[obj->unkC];
    obj->unk1 = 0;
    obj->unk6B = 0;
    if (region->enabled) {
        /* Keep the coordinate and its unsigned region offset in separate registers. */
        s16 coord = D_800A53D8[1];
        u16 delta = coord - region->x;

        if (delta < region->w) {
            coord = D_800A53AE;
            delta = coord - region->y;
            if (delta < region->h) {
                obj->unk6B = 1;
                obj->unk1 = 1;
            }
        }
    } else {
        obj->unk6B = obj->unk1 = D_800A5403 != 0;
    }

    switch (obj->unk5) {
    case 0:
        func_800ED30C(obj);
        break;
    case 1: {
        u8 step = obj->unk6;

        switch (step) {
        case 0:
            obj->unk6 = step + 1;
            /* fall through */
        case 1:
            obj->unk24 = D_800F4650;
            func_800229FC(obj);
            obj->unk6++;
            obj->unk68 = 0;
            /* fall through */
        case 2:
            obj->unk94->unk1 = obj->unk1;
            if (obj->unk68) {
                D_8009C3CC[obj->unkC] = 2;
            }
            obj->unk68 = 0;
            break;
        }
        break;
    }
    case 2:
        if (obj->unk6 == 0) {
            obj->unk24 = D_800F4650;
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    }

    if (D_8009C618 == 3) {
        if (D_800A5403 != 1 && D_800A53D8[1] > 40) {
            obj->unk6B = 0x80;
            obj->unk1 = 1;
        } else {
            obj->unk6B = 0;
            obj->unk1 = 0;
        }
    }
}


/* Initialize the interaction from saved progress and update its animation. */
void func_800ED6DC(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk1E = 15;
        model = D_1F8002F8[0];
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 13;
        obj->unkD = 0;
        obj->unk72 = 29;
        obj->unkF = 0;
        obj->unk3C = model;
        animation = D_800F4640[0];
        obj->unk24 = animation;
        func_800229FC(obj);
        obj->unk4 = 1;
        obj->unk5 = D_8009C3CC[obj->unkC];
        obj->unk6 = 0;
        break;
    }
    case 1:
        func_800ED488(obj);
        break;
    case 2:
        if (obj->unk6 == 0) {
            obj->unk24 = D_800F4650;
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}


/* Open the dialogue on contact, wait for it to finish, and restore player control. */
void func_800ED800(Obj *obj) {
    s32 state = obj->unk6;

    obj->unk1 = D_800A5403 != 0;
    switch (state) {
    case 0: {
        s16 started = 0;

        if (obj->unk68) {
            s32 mode = D_800A5401;

            if (mode == 2 && (D_800A53C6 & 7) == mode) {
                *(Obj *volatile *)&obj->unk90 = func_80030734(1, 1, 160, 140);
                D_8009C618 = 2;
                D_8009BCAA = 1;
                D_8009BCA7 = 1;
                D_800A539C = 4;
                D_1F8001C6 = 0;
                D_800A5458 = 0;
                D_800A539D = 6;
                D_800A539E = 0;
                obj->unk6++;
                started = 1;
            }
            if (started == 0) {
                obj->unk6 = 2;
            }
        }
        obj->unk69 = 0;
        obj->unk68 = 0;
        break;
    }
    case 1: {
        Obj *text = obj->unk90;
        u8 textState = text->unk4;

        if (textState >= 2) {
            text->unk4 = textState + 1;
            obj->unk6++;
        }
        break;
    }
    case 2:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        obj->unk68 = 0;
        obj->unk69 = 0;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        D_1F8001C6 = 0;
        D_800A5458 = 0;
        obj->unk6 = 0;
        break;
    }
}

extern void *D_800122FC[];

/* Initialize the object animation and dispatch the timed interaction. */
void func_800ED9B8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        /* Keep the attribute and animation argument in the retail registers. */
        register s32 attribute __asm__("$2") = 0x15;
        register Obj *receiver __asm__("$4") = obj;

        *(volatile s16 *)&obj->unk1E = attribute;
        model = D_1F8002D8;
        obj->unk6C = 4;
        obj->unk6E = 8;
        obj->unk70 = 8;
        obj->unkD = 0;
        obj->unkF = -11;
        animation = D_800122FC[0];
        obj->unk72 = 32;
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(receiver);
        obj->unk68 = 0;
        obj->unk69 = 0;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    case 1:
        func_80022E44(obj);
        func_800ED800(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
