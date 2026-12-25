#include "common.h"

void func_80135528(Obj *obj);

extern Pair16 D_80077208[];
extern void *D_8013A4A4[], *D_8013A4E4, *D_8013A4E8[];

/* Run two vertical motion cycles, wait, then reverse direction. */
void func_801350F4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk6B = 0;
        obj->unk28 = D_80077208;
        obj->unk82 = 128;
        obj->unk88 = 0;
        obj->unk5++;
        obj->unk24 = D_8013A4E4;
        func_800229FC(obj);
        break;
    case 1:
    case 4:
        if (obj->unk5 == 4 && !obj->unk6B) {
            if (func_80022A50(obj)) {
                obj->unk24 = D_8013A4E4;
                func_800229FC(obj);
                obj->unk6B = 1;
            }
        } else {
            func_80022A50(obj);
        }
        func_80022618(obj, obj->unk2E);
        obj->unk88 = (obj->unk88 + 1) & 0xFF;
        obj->y.w -= (D_8007DB88[obj->unk88] * obj->unk82) >> 4;
        if (obj->unk88 > 32) {
            obj->unk20 = 0;
            obj->unk22 = 0;
            obj->unk5++;
        }
        break;
    case 2:
    case 5:
        func_80022A50(obj);
        func_80022618(obj, obj->unk2E);
        if (D_1F8001F8 & 1) {
            obj->unk88--;
        } else {
            obj->unk88++;
        }
        obj->unk88 &= 0xFF;
        obj->y.w -= (D_8007DB88[obj->unk88] * obj->unk82) >> 4;
        if (++obj->unk20 >= 24) obj->unk5++;
        break;
    case 3:
    case 6:
        func_80022A50(obj);
        func_80022618(obj, obj->unk2E);
        obj->unk88 = (obj->unk88 + 1) & 0xFF;
        obj->y.w -= (D_8007DB88[obj->unk88] * obj->unk82) >> 4;
        if (obj->unk88 >= 128) {
            obj->unk88 = 0;
            obj->unk20 = 16;
            obj->y.h.i = obj->unk34;
            obj->unk24 = D_8013A4E8[0];
            func_800229FC(obj);
            obj->unk5++;
        }
        break;
    case 7:
        func_80022A50(obj);
        if (--obj->unk20 == -1) obj->unk5++;
        break;
    case 8:
        obj->unk5 = 0;
        obj->unk2E = 1 - obj->unk2E;
        break;
    }
}

void func_80134E50(Obj *obj);

/* Check progress, initialize the sprite and update it by subtype. */
void func_801353D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C114 != 0xFF) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unk0 = 2;
        obj->unk6C = 24;
        obj->unk6E = 48;
        obj->unk70 = 24;
        obj->unk72 = 48;
        obj->unk3C = D_1F8002D4[0];
        obj->unkD = 0;
        if (!obj->unk3) {
            obj->unk1E = 8;
            obj->unk24 = D_8013A4A4[0];
        } else {
            obj->unk1E = 11;
            obj->unk34 = obj->y.h.i;
            obj->unk24 = D_8013A4E4;
        }
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (!obj->unk3) {
            func_80022A50(obj);
            func_80134E50(obj);
        } else {
            func_801350F4(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern u8 D_8009C227;

/* Set up three linked area objects unless progress has disabled the event. */
void func_80135528(Obj *obj) {
    Obj *first, *second, *model;
    Obj **links = (Obj **)((u8 *)obj + 0x1C);

#ifndef VERSION_JP
    /* Access D_8009BCEC via the game state so GCC reuses its address. */
    *(u32 *)((u8 *)&D_8009BCA0 + 0x4C) |= 8;
#endif
    if (D_8009C114 == 0xFF) {
        obj->unk4 = 3;
        return;
    }
    if (D_8009C227) return;
    D_800A5403 = 0;
    D_800A5398.unk6A = 0;

    first = func_800183E4();
    if (first) {
        first->unk0 = 1;
        first->unk2 = 0x17;
        first->x.w = 2600 << 16;
        first->y.w = -(320 << 16);
        first->z.w = 678 << 16;
        first->unkF = -7;
        first->unkA = 0;
        first->unk2E = 0;
        first->unk1D = 5;
        first->unk4 = 0;
        first->unk5 = 0;
        first->unk6 = 0;
    }
    second = func_80018474();
    if (second) {
        second->unk0 = 1;
        second->unk2 = 0x18;
        second->x.w = 2630 << 16;
        second->y.w = -(268 << 16);
        second->z.w = 308 << 16;
        second->unkF = -7;
        second->unkA = 0;
        second->unk2E = 0;
        second->unk1D = 5;
        second->unk4 = 0;
        second->unk5 = 0;
        second->unk6 = 0;
    }
    model = func_80018474();
    if (model) {
        /* Preserve the two scratchpad reads for the offsets and data base. */
        u8 *volatile *base = &D_1F800334;
        s32 *offsets = (s32 *)*base;
        s32 displacement = offsets[1];
        u8 *data = *base + displacement;

        model->unkA4 = 1;
        model->unk0 = 1;
        model->unk2 = 0x17;
        model->x.w = 2538 << 16;
        model->y.w = -(289 << 16);
        model->z.w = 693 << 16;
        model->unkA = 17;
        model->unkF = -7;
        model->unk3 = 0;
        model->unkC = 0;
        model->unk2E = 0;
        model->unk1D = 5;
        model->unk4 = 0;
        model->unk5 = 0;
        model->unk6 = 0;
        *(u8 **)((u8 *)model + 0xA0) = data;
    }
    links[0] = first;
    links[1] = second;
    links[2] = model;
    obj->unk4 = 1;
}
