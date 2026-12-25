#include "common.h"
#include "agentS_obj.h"

typedef struct {
    s16 command;
    s16 argument;
} X06Command;

extern X06Command *D_8011F6C0[];
extern void *D_80121FBC[];
extern u8 D_800771FC[];
#if defined(VERSION_EU) || defined(VERSION_JP)
s32 func_eu0_x06_8011DE20(void);
#define func_8011D6A8 func_eu0_x06_8011DE20
#else
s32 func_8011D6A8(void);
#endif

/* Choose the result script and advance its dialogue and player-control commands. */
void func_8011D890(Obj *obj) {
    X06Command *step;
    void *anim;
    s32 model;
    s32 unused[4]; /* Keep the 56-byte frame. */

    switch (obj->unk4) {
    case 0:
        obj->unkB4 = 6;
        switch (func_8011D6A8()) {
        case 0:
            if (D_8009C40C[0x59]) {
                obj->unkB4 = 5;
            } else {
                obj->unkB4 = 4;
            }
            break;
        case 1:
            if (D_8009C40C[0x58]) {
                obj->unkB4 = 3;
            } else {
                obj->unkB4 = 2;
            }
            break;
        case 2:
            if (D_8009C40C[0x57]) {
                obj->unkB4 = 1;
            } else {
                obj->unkB4 = 0;
            }
            break;
        default:
            if (D_8009C40C[0x57]) {
                obj->unkB4 = 1;
            }
            if (D_8009C40C[0x58]) {
                obj->unkB4 = 3;
            }
            if (D_8009C40C[0x59]) {
                obj->unkB4 = 5;
            }
            break;
        }
        obj->unk0 = 2;
        obj->unk1E = 8;
        obj->unkB6 = 0;
        obj->unkD = 1;
        obj->unk8 = GetClut(144, 480);
        /* Load both resources before storing either pointer. */
        model = D_1F8002C8[3];
        anim = D_80121FBC[0];
        obj->unk3C = model;
        obj->unk24 = anim;
        func_800229FC(obj);
        obj->unkA = 0;
        obj->unkF = 0;
        obj->unk2E = 0;
        obj->unk28 = D_800771FC;
        obj->unk20 = 0;
        obj->unk5 = 0;
        obj->unk4++;
        break;
    case 1:
        step = D_8011F6C0[obj->unkB4];
        step += obj->unkB6;
        switch (step->command) {
        case 0:
            break;
        case 1:
            if (!obj->unk20) {
                obj->unk20 = step->argument;
            } else if (--obj->unk20 == 0) {
                obj->unkB6++;
            }
            break;
        case 2:
            switch (obj->unk5) {
            case 0:
                obj->unk24 = D_80121FBC[1];
                func_800229FC(obj);
                obj->unk2E = 1;
                obj->unk5++;
                /* Fall through. */
            case 1:
                if (D_8009BCA2 == 1) {
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 3:
            switch (obj->unk5) {
            case 0:
                obj->unk24 = D_80121FBC[1];
                func_800229FC(obj);
                obj->unk2E = 1;
                obj->unk5++;
                /* Fall through. */
            case 1:
                if (obj->unk40->h.i < 196) {
                    obj->unk2E = 0;
                }
                if (obj->unk40->h.i > 244) {
                    obj->unk2E = 1;
                }
                func_80022618(obj, obj->unk2E);
                if (D_800A5398.unk40->h.i > 144) {
                    D_800A5398.unk40->h.i = 144;
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 4:
            obj->unk24 = D_80121FBC[2];
            obj->unk2E = 1;
            func_800229FC(obj);
            obj->unk90 = func_80030734(2, step->argument, 220, 126);
            obj->unkB6++;
            break;
        case 5:
            obj->unk24 = D_80121FBC[0];
            obj->unk2E = 1;
            func_800229FC(obj);
            obj->unk90 = func_80030734(2, step->argument, 220, 126);
            obj->unkB6++;
            break;
        case 6:
            if (obj->unk90->unk4 >= 2) {
                obj->unk24 = D_80121FBC[0];
                func_800229FC(obj);
                obj->unk90->unk4++;
                obj->unkB6++;
            }
            break;
        case 7:
            func_80029788(step->argument, 1, 1);
            obj->unkB6++;
            break;
        case 8:
            func_80029A84();
            func_80031124(step->argument, 3);
            obj->unkB6++;
            break;
        case 9:
            func_8001E220(step->argument, 0, 0);
            obj->unkB6++;
            break;
        case 10:
            switch (obj->unk5) {
            case 0:
                if (D_8009C40C[step->argument]) {
                    obj->unkB6++;
                    break;
                }
                switch (step->argument) {
                case 0x57:
                    func_8001E220(0x85, 0, 1);
                    break;
                case 0x58:
                    func_8001E220(0x86, 0, 1);
                    break;
                case 0x59:
                    func_8001E220(0x87, 0, 1);
                    break;
                }
                obj->unk20 = 360;
                obj->unk5++;
                break;
            case 1:
                if (--obj->unk20 == 0) {
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 11:
            func_8001E31C(step->argument, 0);
            obj->unkB6++;
            break;
        case 12:
            switch (obj->unk5) {
            case 0:
                if (D_8009C10C[step->argument] == 0xFF) {
                    obj->unkB6++;
                    break;
                }
                func_8001E31C(step->argument, 0);
                obj->unk20 = 360;
                obj->unk5++;
                break;
            case 1:
                if (--obj->unk20 == 0) {
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 13:
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009BCA0.unk7 = 1;
            obj->unkB6++;
            break;
        case 14:
            D_800A5398.unkB2 = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009BCA0.unk7 = 0;
            obj->unkB6++;
            break;
        case 15:
            if (D_800A5398.unk40->h.i > 104) {
                D_800A5398.unk40->h.i = 104;
            }
            break;
        }
        if (obj->unkB4 != 6 && func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

#ifndef VERSION_JP
extern s16 D_1F80017E;

/* Test camera-relative bounds and submit visible objects by draw type. */
s32 func_8011DF14(Obj *obj) {
    if (!obj->unk0) {
        return 0;
    }
    obj->unk1 = 0;
    if ((u16)(obj->unk44->h.i - D_1F80017E + 400) > 800) {
        return 0;
    }
    if ((u16)(obj->unk40->h.i - D_1F800176 + 200) > 900) {
        return 0;
    }
    if ((u16)(D_1F800186 - obj->y.h.i + 160) > 560) {
        return 0;
    }
    obj->unk1 = 1;
    switch (obj->unk1C & 0x7F) {
    case 1:
        func_80018BC8(obj);
        break;
    case 2:
        func_80018C04(obj);
        break;
    case 3:
        func_80018C40(obj);
        break;
    case 4:
        func_80018C8C(obj);
        break;
    case 5:
        func_80018D04(obj);
        break;
    case 7:
        func_80018D40(obj);
        break;
    case 8:
        func_80018CC8(obj);
        break;
    }
    return 1;
}
#endif

extern void *D_80122360[];

/* Animate the object, then spin through an arc and release it offscreen. */
void func_8011E068(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unkD = 0;
        obj->unk1E = 3;
        obj->unkF = 0xF0;
        obj->unkA = 2;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unk3C = D_1F8002C8[2];
        obj->unk24 = D_80122360[obj->unkC];
        func_800229FC(obj);
        break;
    case 1:
#ifdef VERSION_JP
        func_80022C08(obj, 160);
#else
        func_8011DF14(obj);
#endif
        func_80022A50(obj);
        break;
    case 2:
#ifdef VERSION_JP
        func_80022C08(obj, 160);
#else
        func_8011DF14(obj);
#endif
        switch (obj->unk5) {
        case 0:
            obj->unkB = 1;
            obj->unkF = 4;
            obj->unk0 = 2;
            obj->unk82 = -1024;
            obj->unk28 = D_8007722C;
            obj->unk5++;
            obj->unk24 = D_80122360[3];
            func_800229FC(obj);
            break;
        case 1:
            if (obj->unk82 > 0) {
                obj->unk24 = D_80122360[1];
                func_800229FC(obj);
                obj->unk5++;
            }
            /* Fall through. */
        case 2:
            func_80022A50(obj);
            func_80022618(obj, 1 - obj->unk2E);
            obj->unk82 += 64;
            if (obj->unk82 > 1024) {
                obj->unk82 = 1024;
            }
            obj->y.w += obj->unk82 << 8;
            if (!obj->unk1) {
                obj->unk4++;
            }
            break;
        }
        if (obj->unk2E & 1) {
            obj->unk8C = (obj->unk8C + 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C - 20) & 255;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
