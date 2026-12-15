#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012D124);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012D6C8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012DA00);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012DE7C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012E28C);

extern void *D_80139A4C[];

static inline void x03_Fall(Obj *obj) {
    obj->unk82 += 32;
    if (obj->unk82 > 768) obj->unk82 = 768;
    obj->y.w += obj->unk82 << 8;
    if (obj->unk69 == 1 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
        obj->unk69 = 0;
    }
}

/* Start the falling animation and update the player mode on the second step. */
void func_8012E584(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        func_80029734(1, 6);
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        obj->unk82 = 0;
        *(s16 *)&obj->unkAC = 29;
        obj->unk6++;
        obj->unk24 = D_80139A4C[29];
        func_800229FC(obj);
        break;
    case 1:
        obj->unk6++;
        x03_Fall(obj);
        break;
    case 2:
        obj->unk6++;
        D_800A5398.unk6 = 2;
        D_800A5444 = 3;
        /* fall through */
    case 3:
        x03_Fall(obj);
        break;
    case 4:
        obj->unk6++;
        break;
    case 5:
        break;
    }
}

/* Start the subtype animation, then accelerate and spin by facing direction. */
void func_8012E700(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk8C = 0;
        obj->unk2E = obj->unk7A & 1;
        if (obj->unk5 == 0) {
            obj->unk82 = 0;
        } else {
            obj->unk82 = -1024;
        }
        obj->unk28 = D_8007722C;
        obj->unk6++;
        if (obj->unk3 == 0) {
            *(s16 *)&obj->unkAC = 28;
        } else {
            *(s16 *)&obj->unkAC = 11;
        }
        obj->unk24 = D_80139A4C[*(s16 *)&obj->unkAC];
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk5 == 2) func_80022618(obj, 1 - obj->unk2E);
        obj->unk82 += 32;
        if (obj->unk82 > 1024) obj->unk82 = 1024;
        obj->y.w += obj->unk82 << 8;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 0xFF;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 0xFF;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012E874);

extern u32 D_1F8002DC[];
extern s8 D_801351F0[], D_80135200[];

/* Move a sprite relative to its parent using angular offsets and a subtype speed. */
void func_8012ECF0(Obj *obj) {
    Obj *parent;
    s8 *offset;
    s32 x, y, dx, dy;
    u8 subtype;
    s32 mode = obj->unk4;
    u8 state;

    switch (mode) {
    case 0:
        obj->unk6E = 16;
        obj->unk72 = 16;
        state = obj->unk4;
        mode = 8;
        obj->unk6C = mode;
        obj->unk70 = mode;
        obj->unk2E = 1;
        obj->unk1E = 1;
        subtype = obj->unk3;
        obj->unk4 = state + 1;
        obj->unk3C = D_1F8002DC[0];
        obj->unkF = -10;
        obj->unkD = 0x80;
        obj->unkA = 0;
        obj->unk30 = 0;
        obj->unk34 = 0;
        if (subtype == 0) {
            obj->unk80 = 128;
            *(s16 *)&obj->unkAC = 25;
        } else {
            obj->unk0 = 1;
            obj->unk80 = 1152;
            *(s16 *)&obj->unkAC = 18;
        }
        obj->unk24 = D_80139A4C[*(s16 *)&obj->unkAC];
        func_800229FC(obj);
        break;
    case 1:
        parent = obj->unk90;
        if (parent->unk2E) {
            offset = &D_80135200[(obj->unk8C >> 4) & 14];
        } else {
            offset = &D_801351F0[(obj->unk8C >> 4) & 14];
        }
        dx = (obj->unk80 * D_8007DB88[obj->unk8C & 0xF0]) >> 4;
        dy = (obj->unk80 * D_8007D988[obj->unk8C & 0xF0]) >> 4;
        x = offset[0] << 16;
        y = offset[1] << 16;
        obj->unk30 += dx;
        obj->unk34 += dy;
        obj->x.w = parent->x.w + obj->unk30 + x;
        obj->y.w = parent->y.w + obj->unk34 + y;
        if (func_80022A50(obj)) obj->unk4++;
        func_80022E44(obj);
        break;
    case 2:
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern void *D_80139AB8[];

/* Initialize the sprite, advance its animation, or release it. */
void func_8012EF14(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;

        obj->unk4 = state + 1;
        obj->unk1E = 1;
        model = D_1F8002DC[0];
        obj->unkF = -11;
        obj->unkD = 0x80;
        *(u16 *)&obj->unkAC = 27;
        obj->unk3C = model;
        obj->unk24 = D_80139AB8[0];
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022A50(obj)) {
            obj->unk4++;
        }
        func_80022E44(obj);
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}
