#include "common.h"
#include "agentS_obj.h"

Obj *func_8011A268(Obj *parent, s32 index);

/* Map the object's subtype to a child offset entry. */
void func_8011A1E4(Obj *obj) {
    switch (obj->unk3) {
    case 1: func_8011A268(obj, 0); break;
    case 2: func_8011A268(obj, 1); break;
    case 5: func_8011A268(obj, 2); break;
    case 6: func_8011A268(obj, 3); break;
    case 7: func_8011A268(obj, 4); break;
    case 8: func_8011A268(obj, 5); break;
    case 9: func_8011A268(obj, 6); break;
    }
}

typedef struct {
    u8 subtype;
    s8 x;
    s8 y;
    s8 z;
} X09SpawnOffset;

extern X09SpawnOffset D_8012A560[];

/* Spawn a child at the signed offset selected by the table index. */
Obj *func_8011A268(Obj *parent, s32 index) {
    Obj *child = func_80018354();
    u8 subtype;

    if (child == NULL) {
        return NULL;
    }
    child->unk0 = 1;
    child->unk1D = 0;
    child->unk2 = 10;
    subtype = D_8012A560[index].subtype;
    child->unkC = 0;
    child->unkA = 0;
    child->unk2E = 1;
    child->unkF = 0;
    child->unk3 = subtype;
    child->unk30 = D_8012A560[index].x;
    child->unk34 = D_8012A560[index].y;
    child->unk38 = D_8012A560[index].z;
    child->x.w = child->unk30 * 65536 + parent->x.w;
    child->y.w = child->unk34 * 65536 + parent->y.w;
    child->z.w = child->unk38 * 65536 + parent->z.w;
    child->unk90 = parent;
    child->unk94 = NULL;
    return child;
}

extern s8 D_80012014[];
#ifdef VERSION_JP
extern u8 D_jp_80011B68[][4];
#define D_80011FBC D_jp_80011B68
#else
extern u8 D_80011FBC[][4];
#endif
extern void *D_8012D3D0;

/* Attach to the player at the offset of its current animation frame; release on the listed events. */
void func_8011A36C(Obj *obj) {
    u8 *entry;
    s16 angle; /* Also counts the matching events in substate 0. */
    s16 dx;

    obj->unk1 = D_800A5398.unk1;
    switch (obj->unk6) {
    case 0:
        angle = 0;
        if (D_8009BCA8) {
            switch (D_8009BCA9) {
            case 5:
            case 7:
#ifndef VERSION_JP
            case 0xE:
#endif
            case 0x7C:
            case 0x97:
            case 0x98:
                angle++;
                break;
            }
        }
        if (angle) {
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        entry = D_80011FBC[D_80012014[*(u16 *)D_800A5398.unk24]];
        if (D_8009C360 == 0) {
            obj->unk4 = 3;
            break;
        }
        obj->unk24 = D_8012D3D0;
        if (obj->unk2E & 1) {
            s16 back = (u32)D_800A5398.unk8C + 128 - (s8)entry[2];

            angle = (u8)back;
        } else {
            s16 forward = (s8)entry[2] + (u32)D_800A5398.unk8C;

            angle = (u8)forward;
        }
        dx = func_8002296C(angle, (s8)entry[3]);
        angle = func_8002293C(angle, (s8)entry[3]);
        obj->unk1 = D_800A5398.unk1;
        obj->unk2E = D_800A5398.unk2E & 1;
        obj->unk40->h.i = D_800A5398.unk40->h.i + dx;
        obj->y.h.i = D_800A5398.y.h.i + angle;
        obj->unk44->h.i = D_800A5398.unk44->h.i;
        obj->unk8C = D_800A5398.unk8C;
        obj->unkF = D_800A5398.unkF + entry[1];
        obj->unk1C |= 0x80;
        func_800229FC(obj);
        break;
    case 1:
        entry = D_80011FBC[D_80012014[*(u16 *)D_800A5398.unk24]];
        if (obj->unk2E & 1) {
            s16 back = (u32)D_800A5398.unk8C + 128 - (s8)entry[2];

            angle = (u8)back;
        } else {
            s16 forward = (s8)entry[2] + (u32)D_800A5398.unk8C;

            angle = (u8)forward;
        }
        obj->unk40->h.i = D_800A5398.unk40->h.i + func_8002296C(angle, (s8)entry[3]);
        obj->y.h.i = D_800A5398.y.h.i + func_8002293C(angle, (s8)entry[3]);
        obj->unk44->h.i = D_800A5398.unk44->h.i;
        obj->unk8C = D_800A5398.unk8C;
        obj->unkF = D_800A5398.unkF + entry[1];
        func_8001FFE8(9);
        obj->unk4 = 3;
        func_80029944(12, 1);
        func_80029788(13, 1, 1);
        func_8001E31C(0x28, 1);
        obj->unk6 = 3;
        break;
    }
}

/* Copy the player position and set the velocity for a 20-tick move. */
void func_8011A6F8(Obj *obj) {
    s32 unused[4]; /* Preserve the original stack frame. */
    s32 dx, dy;
    s32 ticks; /* Keep the second division in a register. */

    if (obj->unk6 == 0) {
        obj->unk1 = D_800A5398.unk1;
        obj->unk2E = D_800A5398.unk2E & 1;
        obj->unk24 = D_8012D3D0;
        obj->unk40->h.i = D_800A5398.unk40->h.i;
        obj->y.h.i = D_800A5398.y.h.i;
        obj->unk44->h.i = D_800A5398.unk44->h.i;
        /* The original reloads the timer for the first division. */
        *(volatile s16 *)&obj->unk20 = 20;
        dy = (-0x6C00 - (obj->y.h.i * 256)) / obj->unk20;
        obj->unk8C = 0;
        obj->unk30 = 32;
        obj->unk34 = -960;
        dx = 0x79B00 - (obj->unk40->h.i * 256);
        ticks = 20;
        dx /= ticks;
        obj->unk1C |= 0x80;
        obj->unk7E = dy;
        obj->unk7C = dx;
        obj->unkF = D_800A5398.unkF - 1;
        obj->unk6++;
    }
}

/* Follow the player or start moving away while active. */
void func_8011A858(Obj *obj) {
    if (obj->unk1) {
        switch (obj->unk5) {
        case 0:
            break;
        case 1:
            func_8011A36C(obj);
            break;
        case 2:
            {
                s32 unused[4]; /* Preserve the original stack frame. */
                s32 dx, dy;
                s32 ticks; /* Keep the second division in a register. */

                if (obj->unk6 == 0) {
                    obj->unk1 = D_800A5398.unk1;
                    obj->unk2E = D_800A5398.unk2E & 1;
                    obj->unk24 = D_8012D3D0;
                    obj->unk40->h.i = D_800A5398.unk40->h.i;
                    obj->y.h.i = D_800A5398.y.h.i;
                    obj->unk44->h.i = D_800A5398.unk44->h.i;
                    /* The original reloads the timer for the first division. */
                    *(volatile s16 *)&obj->unk20 = 20;
                    dy = (-0x6C00 - (obj->y.h.i * 256)) / obj->unk20;
                    obj->unk8C = 0;
                    obj->unk30 = 32;
                    obj->unk34 = -960;
                    dx = 0x79B00 - (obj->unk40->h.i * 256);
                    ticks = 20;
                    dx /= ticks;
                    obj->unk1C |= 0x80;
                    obj->unk7E = dy;
                    obj->unk7C = dx;
                    obj->unkF = D_800A5398.unkF - 1;
                    obj->unk6++;
                }
            }
            break;
        }
    }
}

extern u16 D_8012A584[], D_8012A586[], D_8012A588[], D_8012A58A[], D_8012A58C[];
extern s16 D_8012A58E[];
extern void **D_8012A590[];

/* Initialize a subtype sprite and run its active and release states. */
void func_8011AA0C(Obj *obj) {
    s32 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk6C = D_8012A584[obj->unk3 * 8];
        obj->unk6E = D_8012A586[obj->unk3 * 8];
        obj->unk70 = D_8012A588[obj->unk3 * 8];
        obj->unk72 = D_8012A58A[obj->unk3 * 8];
        obj->unk1E = D_8012A58C[obj->unk3 * 8];
        obj->unk3C = D_1F8002C8[D_8012A58E[obj->unk3 * 8]];
        obj->unk24 = *D_8012A590[obj->unk3 * 4];
        obj->unk8C = 0;
        obj->unkD = 0;
        obj->unk1C |= 0x80;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 1;
        break;
    case 1:
        func_80022E44(obj);
        func_8011A858(obj);
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk5 = 1;
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 2:
            obj->unk5 = 5;
            obj->unk6 = 0;
            break;
        case 3:
            obj->unk4 = 3;
            break;
        }
        break;
    case 3:
        D_8009C360 = 0;
        func_800187D4(obj);
        break;
    }
}

extern void *D_8012CF18[], *D_8012CF20[];

/* Animate a rotating sprite or place it on a circle around its parent. */
void func_8011AC30(Obj *obj) {
    Obj *parent;
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4++;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk1E = 6;
        obj->unkA = 2;
        obj->unkD = 1;
        obj->unk69 = 0;
        obj->unk8 = GetClut(128, 511);
        switch (obj->unk3 & 1) {
        case 0:
            obj->unk24 = D_8012CF18[obj->unkC];
            obj->unk0 = 2;
            break;
        case 1:
            obj->unk24 = D_8012CF20[obj->unkC];
            obj->unk6C = 32;
            obj->unk6E = 64;
            obj->unk70 = 0;
            obj->unk72 = 32;
            obj->unk0 = 1;
            break;
        }
        obj->unk3C = D_1F8002C8[3];
        func_800229FC(obj);
        break;
    case 1:
        switch (obj->unk3 & 1) {
        case 0:
            obj->unk7C += 2;
            obj->unk80 = func_8002299C((u8)obj->unk7C, 4096);
            obj->unk8C = (obj->unk80 >> 8) & 0xFFF;
            break;
        case 1:
            parent = obj->unk90;
            obj->unk40->h.i = parent->unk40->h.i - func_8002299C((u8)parent->unk8C, 76);
            obj->y.h.i = parent->y.h.i + func_800229CC((u8)parent->unk8C, 76);
            obj->unk8C = parent->unk8C;
            break;
        }
        func_80022A50(obj);
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
