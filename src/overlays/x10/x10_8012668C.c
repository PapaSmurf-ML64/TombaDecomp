#include "common.h"
#include "agentS_obj.h"

extern void *D_80131694[];
extern u8 D_8012E6F4[][4];
/* Scalar views preserve the load order for animations 4 and 35. */
extern u8 D_8012E704, D_8012E705, D_8012E706, D_8012E707;
extern u8 D_8012E780, D_8012E781, D_8012E782, D_8012E783;

/* This overlay stores a halfword animation index across Obj.unkAC and the following byte. */
typedef struct {
    u8 pad[0xAC];
    s16 index;
} X10Anim;

static inline void playAnim(Obj *obj, s32 index) {
    s16 left = D_8012E6F4[index][0];
    s16 width = D_8012E6F4[index][1];
    s16 top = D_8012E6F4[index][2];
    s16 height = D_8012E6F4[index][3];

    ((X10Anim *)obj)->index = index;
    obj->unk6C = left;
    obj->unk6E = width;
    obj->unk70 = top;
    obj->unk72 = height;
    obj->unk24 = D_80131694[index];
    func_800229FC(obj);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_8012668C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_80126E98);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_80127128);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_8012741C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_8012787C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_80127A84);

static inline void setRiseAnimation(Obj *obj) {
    if (obj->unkB4) {
        playAnim(obj, 29);
    } else {
        playAnim(obj, 19);
    }
}

static inline void riseStep(Obj *obj, s32 advance) {
    obj->y.h.i -= 2;
    if (--obj->unk20 == 0) {
        obj->unk0 = 1;
        obj->y.h.i += 8;
        if (obj->unk69 == 1 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 26)) {
            obj->unk69 = 0;
        }
        if (advance) {
            obj->unk5++;
            obj->unk6 = 0;
        } else {
            obj->unk6++;
        }
    }
}

static inline s32 inRiseRange(Obj *obj, s32 radius) {
    u16 offset;

    offset = D_1F800172 - obj->unk44->h.i + 45;
    if (offset > 90) {
        return 0;
    }
    offset = D_1F80016A - obj->unk40->h.i + radius;
    if (offset > radius * 2) {
        return 0;
    }
    return (u16)(D_1F80016E - obj->y.h.i + radius) <= radius * 2;
}

/* Raise the sprite and check for a nearby target every fourth tick. */
void func_80128098(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        func_80022474(obj);
        obj->unk20 = 8;
        obj->unk6++;
        setRiseAnimation(obj);
        break;
    case 1:
        riseStep(obj, 0);
        break;
    case 2:
        func_80022A50(obj);
        if (!((D_1F8001F8 + D_1F800198) & 3)) {
            func_80022474(obj);
            if (inRiseRange(obj, 96)) {
                obj->unk5++;
                obj->unk6 = 0;
            }
        }
        break;
    case 3:
        func_80022474(obj);
        obj->unk6 = 2;
        setRiseAnimation(obj);
        break;
    }
}

/* Raise the sprite for eight frames and test for contact before advancing. */
void func_80128368(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        func_80022474(obj);
        obj->unk20 = 8;
        obj->unk6++;
        setRiseAnimation(obj);
        break;
    case 1:
        riseStep(obj, 1);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_801284E4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_80128AF8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_8012929C);

static inline s16 testFront(Obj *obj) {
    s16 distance = 16;

    if (obj->unk7A & 1) {
        distance = -16;
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + distance, obj->y.h.i, obj->unk7A);
}

static inline s32 landed(Obj *obj) {
    if (obj->unk69 == 1) {
        obj->unk69 = 0;
        return 1;
    }
    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 26)) {
        obj->unk69 = 0;
        return 1;
    }
    return 0;
}

/* Launch the object, slow its slide after landing and restore its active state. */
void func_80129984(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unk3 == 2) {
            obj->unk3 = 1;
            obj->unkB4 = 1;
            obj->unk98 = 0;
        }
        func_8001FFE8(166);
        obj->unk82 = -1024;
        obj->unk28 = D_80077214;
        obj->unk68 = 0;
        obj->unk8C = 0;
        obj->unk9C = 1;
        obj->unk6++;
        playAnim(obj, 6);
        break;
    case 1:
        func_80022A50(obj);
        func_80022618(obj, obj->unk7A);
        testFront(obj);
        obj->unk82 += 64;
        obj->y.w += obj->unk82 << 8;
        if (obj->unk82 > 0) {
            obj->unk69 = 0;
            obj->unk9C = 2;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->unk82 += 64;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 << 8;
        func_80022618(obj, obj->unk7A);
        testFront(obj);
        if (landed(obj)) {
            obj->unk9C = 0;
            obj->unk80 = 384;
            obj->unk6++;
        }
        break;
    case 3:
        func_800226B0(obj);
        landed(obj);
        if (obj->unk7A & 1) {
            obj->unk40->w -= obj->unk80 << 8;
        } else {
            obj->unk40->w += obj->unk80 << 8;
        }
        if (testFront(obj)) {
            obj->unk80 = 0;
        }
        obj->unk80 -= 32;
        if (obj->unk80 < 0) {
            obj->unk80 = 0;
            obj->unk20 = 240;
            obj->unk6++;
            playAnim(obj, 7);
        }
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk6++;
            playAnim(obj, 8);
        }
        break;
    case 5:
        if (func_80022A50(obj)) {
            obj->unk68 = 0;
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

/* Launch the object, accelerate it downward and spin it according to its facing. */
void func_80129E04(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        obj->unk8C = 0;
        ((X10Anim *)obj)->index = 4;
        obj->unk6++;
        obj->unk2E &= 1;
        obj->unk6C = D_8012E704;
        obj->unk6E = D_8012E705;
        obj->unk70 = D_8012E706;
        obj->unk72 = D_8012E707;
        obj->unk24 = D_80131694[4];
        func_800229FC(obj);
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
        obj->unk82 += 64;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 << 8;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 255;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 255;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012668C", func_80129F68);

/* Initialize a falling sprite and spin it until it leaves the active area. */
void func_8012AA08(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 1;
        obj->unkD = 0;
        obj->unkA = 2;
        /* A scalar store keeps GCC from hoisting the model and bounds loads. */
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        ((X10Anim *)obj)->index = 35;
        obj->unk3C = D_1F8002D0;
        obj->unk6C = D_8012E780;
        obj->unk6E = D_8012E781;
        obj->unk70 = D_8012E782;
        obj->unk72 = D_8012E783;
        obj->unk24 = D_80131694[35];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022E44(obj)) {
            switch (obj->unk5) {
            case 0:
                obj->unkB = 1;
                obj->unkF = 4;
                obj->unk82 = -1024;
                obj->unk28 = D_8007722C;
                obj->unk5++;
                break;
            case 1:
                func_80022684(obj);
                obj->unk82 += 64;
                if (obj->unk82 > 1024) {
                    obj->unk82 = 1024;
                }
                obj->y.w += obj->unk82 << 8;
                break;
            }
            if (obj->unk2E & 1) {
                obj->unk8C = (obj->unk8C + 20) & 255;
            } else {
                obj->unk8C = (obj->unk8C - 20) & 255;
            }
        } else {
            obj->unk4 = 3;
        }
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}
