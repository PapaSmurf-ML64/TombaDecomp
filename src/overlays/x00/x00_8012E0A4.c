#include "common.h"

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012E0A4);

static inline void update_child_parts(Obj *obj, void (*update)(Obj *), void (*update_part)(Obj *)) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        update(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            update_part(part);
            part->unk6 = obj->unk6;
        }
    }
}

void func_8012E56C(Obj *);
void func_8012E6B0(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012E4F8(Obj *obj) {
    update_child_parts(obj, func_8012E56C, func_8012E6B0);
}

/* Slow and reverse the rotation, then accelerate in the opposite direction. */
void func_8012E56C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk80 = 128;
        obj->unk7C = 4;
        obj->unk8C = 0;
        obj->unk7E = 0;
        obj->unk20 = 1 - obj->unk6B;
        obj->unk6++;
        break;
    case 1:
        obj->unk80 -= obj->unk7C;
        if (obj->unk20) obj->unk7E -= obj->unk80;
        else obj->unk7E += obj->unk80;
        obj->unk8C = (u16)obj->unk7E >> 8;
        if (obj->unk80 <= 0) {
            obj->unk80 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk80 += obj->unk7C;
        if (obj->unk20) obj->unk7E += obj->unk80;
        else obj->unk7E -= obj->unk80;
        obj->unk8C = (u16)obj->unk7E >> 8;
        if (obj->unk80 >= 128) {
            obj->unk80 = 128;
            obj->unk6--;
            obj->unk20 = 1 - obj->unk20;
        }
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void func_8012E6B0(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_8012E738(Obj *);
void func_8012EBA8(Obj *);
void func_8012ED24(Obj *);

/* Update the subtype-zero object and its two distinct child parts. */
void func_8012E6C4(Obj *obj) {
    if (obj->unk3 == 0) {
        Obj *part;

        func_8012E738(obj);
        part = obj->unk94;
        func_8012EBA8(part);
        part->unk6 = obj->unk6;
        part = part->unk94;
        func_8012ED24(part);
        part->unk6 = obj->unk6;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012E738);

static inline void x00_TurnPart(Obj *obj) {
    switch (obj->unk2E) {
    case 1:
        obj->unk8C = (obj->unk8C + 8) & 255;
        break;
    case 3:
        obj->unk8C = (obj->unk8C - 8) & 255;
        break;
    }
}

/* Follow the parent, rotate the first part and expand its bounds at rest. */
void func_8012EBA8(Obj *obj) {
    obj->y.w = obj->unk90->y.w;
    switch (obj->unk6) {
    case 0:
        obj->unk8C = *(u8 *)&obj->unk90->unk8C;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk22;
        obj->unk6A = 1;
        obj->unk70 = 10;
        obj->unk72 = 10;
        break;
    case 1:
        obj->unk6A = 1;
        obj->unk70 = 10;
        obj->unk72 = 10;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk22;
        obj->unk2E = obj->unk90->unk2E;
        if (obj->unk20 < 10) obj->unk8C = (obj->unk8C + 6) & 255;
        x00_TurnPart(obj);
        break;
    case 2:
        if (obj->unk8C) {
            if ((u32)(obj->unk8C - 6) > 244) obj->unk8C = 0;
            else obj->unk8C = (obj->unk8C - 6) & 255;
        }
        break;
    case 3:
        if (obj->unk90->unk6 == 4) obj->unk6A = 0;
        break;
    case 4:
        obj->unk8C = 0;
        obj->unk70 = 32;
        obj->unk72 = 32;
        break;
    }
}

/* Rotate the second part and play a sound when it returns to zero. */
void func_8012ED24(Obj *obj) {
    obj->y.w = obj->unk90->y.w;
    switch (obj->unk6) {
    case 0:
        obj->unk8C = *(u8 *)&obj->unk90->unk8C;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk20;
        break;
    case 1:
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk20;
        obj->unk2E = obj->unk90->unk2E;
        if (obj->unk20 < 10) obj->unk8C = (obj->unk8C - 6) & 255;
        x00_TurnPart(obj);
        break;
    case 2:
        if (obj->unk8C) {
            if ((u32)(obj->unk8C - 6) > 244) obj->unk8C = 0;
            else obj->unk8C = (obj->unk8C + 6) & 255;
            if (!obj->unk8C) func_8001FFE8(44);
        }
        break;
    case 3:
        break;
    case 4:
        obj->unk8C = 0;
        break;
    }
}

void func_8012EEF4(Obj *);
void func_8012F1C8(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012EE80(Obj *obj) {
    update_child_parts(obj, func_8012EEF4, func_8012F1C8);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012EEF4);

/* Copy the parent’s low rotation byte into the object. */
void func_8012F1C8(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_8012F250(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012F1DC(Obj *obj) {
    update_child_parts(obj, func_8012F250, func_8012F250);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012F250);

void func_8012F658(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012F5E4(Obj *obj) {
    update_child_parts(obj, func_8012F658, func_8012F658);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012F658);

/* Clear a VRAM slot and upload the selected texture and palette. */
void func_8012FA34(s16 index, s32 slot) {
    TileRect rect;

    rect.x = 448 + slot * 32;
    rect.y = 160;
    rect.w = 32;
    rect.h = 96;
    ClearImage(&rect, 0, 0, 0);
    func_8003A614(D_1F800350, index, D_800D7188, 0xA001C0);
    func_80017498(D_800D7188, (s16)(449 + slot * 32), 160, 224, 496);
}

extern void *D_8013A078;
extern u16 D_80138584[];

static inline void x00_ChooseAction(Obj *obj) {
    s32 dx;
    s32 dy;
    u16 action = D_80138584[func_80022570() & 15];

    obj->unk7 = 0;
    obj->unk6 = action;
    if (obj->unk44->h.i == D_800A53DC[1]) {
        dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
        dx = (u16)D_800A53D8[1] - (u16)obj->unk40->h.i;
        if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
            obj->unk6 = 4;
            obj->unk7 = 0;
        }
    }
}

/* Choose the next action when the animation timer expires. */
void func_8012FAE4(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        *(volatile s16 *)&obj->unk20 = 112;
        *(volatile u16 *)&obj->unkB4 = 0;
        *(u16 *)&obj->unkAC = 0;
        obj->unk24 = D_8013A078;
        func_800229FC(obj);
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (--obj->unk20 == 0) x00_ChooseAction(obj);
        break;
    }
    func_80022A50(obj);
}

extern void *D_8013A090, *D_8013A094;

static inline void x00_RepeatAnimation(Obj *obj, s32 action) {
    switch (obj->unk7) {
    case 0:
        obj->unk20 = 138;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        if (--obj->unk22 == 0) {
            if (action == 6) {
                *(u16 *)&obj->unkAC = 6;
                obj->unk24 = D_8013A090;
            } else {
                *(u16 *)&obj->unkAC = 7;
                obj->unk24 = D_8013A094;
            }
            func_800229FC(obj);
            if (action == 7 && *(u16 *)((u8 *)obj + 0xCA)) func_8001FFE8(19);
            obj->unk22 = 46;
        }
        if (--obj->unk20 == 0) x00_ChooseAction(obj);
        break;
    }
    func_80022A50(obj);
}

/* Repeat animation six three times before choosing an action. */
void func_8012FC1C(Obj *obj) {
    x00_RepeatAnimation(obj, 6);
}

/* Repeat animation seven with an optional sound at each restart. */
void func_8012FD7C(Obj *obj) {
    x00_RepeatAnimation(obj, 7);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012FEF4);

/* NONMATCHING notes: The inline player-range check returns in a different register and omits a copy after the random rolls (9/123 words differ). */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_80130B28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_80130D14);

extern void *D_8013A088, *D_8013A08C;

/* Initialize the bounds or reset the animation for the current action. */
void func_801313EC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6C = 20;
        obj->unk6E = 40;
        obj->unk70 = 0;
        obj->unk72 = 20;
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        func_80029734(0, 6);
        obj->unk6++;
        break;
    case 3:
        *(u16 *)&obj->unkAC = 4;
        obj->unk24 = D_8013A088;
        func_800229FC(obj);
        break;
    case 2:
    case 4:
    case 7:
        *(u16 *)&obj->unkAC = 5;
        obj->unk24 = D_8013A08C;
        func_800229FC(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_801314B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_80131BF8);

/* Return immediately. */
void func_80131EF4(void) {
}

typedef struct {
    s16 x, y, z, pad;
} X00Vertex;

#define VERTICES(o) ((X00Vertex *)&(o)->unkB4)

/* Block-local links keep the timer calculation in its original register. */
static inline void x00_ShiftVertices(Obj *obj, s32 withChild) {
    switch (obj->unk5) {
    case 0:
        if (obj->unk69) {
            obj->unk6B = obj->unk69;
            obj->unk20 = 0;
            obj->unk5++;
        }
        break;
    case 1:
        if (!obj->unk69) {
            obj->unk5++;
        } else if (obj->unk20 < 32) {
            Obj *child, *parent;

            obj->unk20 += 4;
            if (withChild) child = obj->unk94;
            parent = obj->unk90;
            if (obj->unk69 == 2) {
                VERTICES(parent)[2].y++;
                VERTICES(obj)[0].y++;
                VERTICES(obj)[2].y++;
                if (withChild) {
                    VERTICES(child)[0].y++;
                    VERTICES(child)[2].y++;
                }
            } else if (obj->unk69 == 3) {
                VERTICES(parent)[3].y++;
                VERTICES(obj)[1].y++;
                VERTICES(obj)[3].y++;
                if (withChild) {
                    VERTICES(child)[1].y++;
                    VERTICES(child)[3].y++;
                }
            }
        }
        break;
    case 2:
        obj->unk5++;
        break;
    case 3:
        if (obj->unk20) {
            Obj *child, *parent;

            if (--obj->unk20 & 3) break;
            if (withChild) child = obj->unk94;
            parent = obj->unk90;
            if (obj->unk6B == 2) {
                VERTICES(parent)[2].y--;
                VERTICES(obj)[0].y--;
                VERTICES(obj)[2].y--;
                if (withChild) {
                    VERTICES(child)[0].y--;
                    VERTICES(child)[2].y--;
                }
            } else if (obj->unk6B == 3) {
                VERTICES(parent)[3].y--;
                VERTICES(obj)[1].y--;
                VERTICES(obj)[3].y--;
                if (withChild) {
                    VERTICES(child)[1].y--;
                    VERTICES(child)[3].y--;
                }
            }
        } else {
            obj->unk5 = 0;
        }
        break;
    }
}

/* Shift the linked vertices on contact and restore them over time. */
void func_80131EFC(Obj *obj) {
    x00_ShiftVertices(obj, 1);
}

/* Shift vertices like the linked part, omitting the child. */
void func_80132114(Obj *obj) {
    x00_ShiftVertices(obj, 0);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_801322C4);
