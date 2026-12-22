#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_8011BAA0[];

extern void *D_8011EBEC[];

/* Save the sprite's starting position and subtract the camera offsets each frame. */
void func_80115B0C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk2E = 1;
        obj->unkA = 7;
        obj->unkD = 1;
        if (!obj->unk3) {
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 4;
        } else {
            obj->unk8 = GetClut(304, 480);
            obj->unk1E = 6;
        }
        obj->unk24 = D_8011EBEC[obj->unkC];
        obj->unk3C = D_1F8002C8[3];
        func_800229FC(obj);
        break;
    case 1:
        /* A scalar store keeps the camera Y load after the X update. */
        *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
        obj->y.h.i = obj->unk34 - D_1F800186;
        obj->unk1 = 1;
        func_80018C40(obj);
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

typedef struct {
    void **anims;
    s32 unk4;
} X02AnimSet;

extern X02AnimSet D_8011BA04[];
extern void **D_8011BA4C;

/* Select the subtype animation and set the layer for subtype 1. */
void func_80115C78(Obj *obj, s16 animation, s16 frame) {
    /* Separate calls let GCC merge the frame setup with each table lookup. */
    if (obj->unk3 == 1) {
        if ((u16)animation == 4) {
            /* Preserve the layer store before the animation lookup. */
            *(s16 *)((u8 *)obj + 0x1E) = 5;
            obj->unk24 = D_8011BA4C[0];
            func_80022A24(obj, frame);
        } else {
            obj->unk1E = 2;
            obj->unk24 = D_8011BA04[1].anims[animation];
            func_80022A24(obj, frame);
        }
    } else {
        obj->unk24 = D_8011BA04[obj->unk3].anims[animation];
        func_80022A24(obj, frame);
    }
}

typedef struct {
    s16 layer, texture;
    void **anims;
} X02Sprite;

extern X02Sprite D_8011BA00[];

/* Choose the sprite animation from progress flags and track the camera. */
void func_80115D10(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk2E = 1;
        obj->unkA = 7;
        obj->unkD = 1;
        obj->unk8 = GetClut(128, 511);
        obj->unk1E = D_8011BA00[obj->unk3].layer;
        obj->unk3C = D_1F8002C8[D_8011BA00[obj->unk3].texture];
        if (obj->unk3 == 1) {
            if (!D_8009C1A9) {
                /* Preserve the layer store before the animation lookup. */
                *(s16 *)((u8 *)obj + 0x1E) = 5;
                obj->unk24 = D_8011BA4C[0];
                func_80022A24(obj, 0);
            } else if (D_8009C1A9 == 0xFF) {
                obj->unk1E = 2;
                obj->unk24 = D_8011BA04[1].anims[2];
                func_80022A24(obj, 0);
            } else {
                obj->unk1E = 2;
                obj->unk24 = D_8011BA04[1].anims[0];
                func_80022A24(obj, 0);
            }
        } else if (!D_8009C1A9) {
            /* Both subtype switches repeat the layer test for each animation.
             * Sharing a test would merge distinct branches in the original. */
            switch (obj->unk3) {
            case 2:
                if (D_8009C62B & 0x2) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 3:
                if (D_8009C62B & 0x10) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 4:
                if (D_8009C62B & 0x40) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 5:
                if (D_8009C62B & 0x4) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 6:
                if (D_8009C62B & 0x1) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 7:
                if (D_8009C62B & 0x20) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 8:
                if (D_8009C62B & 0x8) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            }
        } else {
            switch (obj->unk3) {
            case 2:
                if (D_8009C343) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 3:
                if (D_8009C344[0]) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 4:
                if (D_8009C344[1]) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 5:
                if (D_8009C344[2]) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 6:
                if (D_8009C344[3]) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 7:
                if (D_8009C344[4]) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            case 8:
                if (D_8009C344[5]) {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[0];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[0];
                        func_80022A24(obj, 0);
                    }
                } else {
                    if (obj->unk3 == 1) {
                        obj->unk1E = 2;
                        obj->unk24 = D_8011BA04[1].anims[2];
                        func_80022A24(obj, 0);
                    } else {
                        obj->unk24 = D_8011BA04[obj->unk3].anims[2];
                        func_80022A24(obj, 0);
                    }
                }
                break;
            }
        }
        obj->unk4++;
        break;
    case 1:
        /* Keep the X update before the camera Y load. */
        *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
        obj->y.h.i = obj->unk34 - D_1F800186;
        obj->unk1 = 1;
        func_80018C40(obj);
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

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

extern u8 D_8009BCA6, D_8009C277;

/* Run the timed transition and activate two linked objects at full scale. */
void func_80116804(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->unk40)->w;
        y = *(volatile s32 *)&obj->y.w;
        D_1F800190 = y;
        D_1F80018C = x;
        obj->unk20 = 60;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk74 += 128;
        if (obj->unk74 > 4096) {
            child = obj->unk94;
            obj->unk74 = 4096;
            obj->unk20 = 30;
            obj->unk0 = 1;
            obj->unk6++;
            child->unk6A = 1;
            child = child->unk94;
            child->unk6A = 1;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk5++;
            obj->unk6 = 0;
            D_800A38BB = 6;
            D_8009C277 = 1;
        }
        break;
    }
}

/* Keep the scene flag and reset writes in the original order. */
extern volatile u8 D_8009BCDD;
extern u8 D_8009BCA4;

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
#ifndef VERSION_JP
            D_1F8003D1 = 1;
#endif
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

extern u8 D_8009C435;
extern u16 D_8011BA50[];
extern s16 D_8011BA90[];

/* Initialize the transition objects and update either the parent or a scaled child. */
void func_80116C44(Obj *obj) {
    s16 rect[4];
    Obj *parent;
    s32 initial, scale, x, y;

    switch (obj->unk4) {
    case 0:
        if (!D_8009C435 || (D_8009C62B & 1)) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unkA = 19;
        obj->unk6A = 0;
        obj->unk0 = 2;
        if (!obj->unkC) {
            rect[0] = 128;
            rect[1] = 508;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, D_8011BA50);
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 24;
            obj->unk72 = 50;
        } else {
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 14;
            obj->unk72 = 54;
        }
        obj->unk84 = 0;
        initial = D_8011BA90[obj->unkC];
        /* Keep both writes before the progress flag read. */
        *(volatile s32 *)&obj->unk8C = 0;
        *(volatile s32 *)&obj->unk88 = initial;
        if (!D_8009C277) {
            obj->unk5 = 0;
            scale = 2048;
        } else {
            if (!obj->unkC) {
                obj->unk5 = 2;
                obj->unk0 = 1;
            } else {
                obj->unk5 = 1;
                obj->unk0 = 2;
            }
            scale = 4096;
        }
        obj->unk74 = scale;
        obj->unk76 = scale;
        obj->unk78 = scale;
        break;
    case 1:
        if (obj->unkC) {
            parent = obj->unk90;
            if (!parent->unk1) {
                break;
            }
            /* Reload the stored scale for both position offsets. */
            *(volatile s16 *)&obj->unk74 = parent->unk74;
            obj->unk76 = parent->unk76;
            obj->unk78 = parent->unk78;
            x = ((Fix32 *)&obj->unk30)->h.i * obj->unk74;
            y = ((Fix32 *)&obj->unk34)->h.i * obj->unk74;
            obj->unk40->w = parent->unk40->w + (x << 4);
            obj->y.w = parent->y.w + (y << 4);
            obj->unk1 = 1;
            func_80018C8C(obj);
            switch (obj->unk5) {
            case 0:
                if (obj->unk6A) {
                    obj->unk5++;
                }
                break;
            case 1:
                if (obj->unkC == 2) {
                    if ((obj->unk88 -= 32) < -1592) {
                        obj->unk88 = -1592;
                        obj->unk5++;
                    }
                } else if ((obj->unk88 += 32) > 1592) {
                    obj->unk88 = 1592;
                    obj->unk5++;
                }
                break;
            case 2:
                obj->unk0 = 1;
                break;
            }
        } else {
            func_80022E44(obj);
            switch (obj->unk5) {
            case 0: {
                s32 inRange;
                if (!D_8009BCA2 || (u16)(obj->unk40->h.i - D_1F800176) > 300) {
                    inRange = 0;
                } else {
                    inRange = (u16)(D_1F800186 - (obj->y.h.i + 16)) <= 200;
                }
                if (inRange) {
                    obj->unk5++;
                }
                break;
            }
            case 1:
                func_80116804(obj);
                break;
            case 2:
                func_80116994(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Change the starting frame when the requested animation changes. */
void func_8011703C(Obj *obj, s16 animation, s16 frame) {
    /* Keep the animation check after the player state stores. */
    if (animation != *(volatile u16 *)&obj->unkD2) {
        obj->unk24 = D_8011BAA0[obj->unk3].anims[animation];
        func_80022A24(obj, frame);
        obj->unkD2 = animation;
    }
}

extern u8 D_8009C1AC;

/* Choose the interaction by progress and trigger event 0xA0 when enabled. */
void func_801170C0(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            /* Keep the animation check after the player state stores. */
            if (0 != *(volatile u16 *)&obj->unkD2) {
                obj->unk24 = D_8011BAA0[obj->unk3].anims[0];
                func_80022A24(obj, 0);
                obj->unkD2 = 0;
            }
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                /* Keep the facing write before the progress check. */
                *(volatile u16 *)&obj->unk2E = facing & 1;
            }
            if (D_8009C1A9 == 0xFF) {
                obj->unk90 = func_800307AC(7, 11, &pos);
            } else {
                obj->unk90 = func_800307AC(7, 6, &pos);
            }
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            /* Keep the animation check after the player state stores. */
            if (0 != *(volatile u16 *)&obj->unkD2) {
                obj->unk24 = D_8011BAA0[obj->unk3].anims[0];
                func_80022A24(obj, 0);
                obj->unkD2 = 0;
            }
            D_800A544A = 0;
            /* Keep the timer write after clearing D_800A544A. */
            *(volatile s16 *)&obj->unk20 = 4;
            if (!D_8009C1AC) {
                func_8001E220(0xA0, 0, 0);
                obj->unk20 = 200;
            }
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20) {
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        D_800A544A = 0;
        {
            s16 facing = *(s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile u16 *)&obj->unk2E = facing;
        }
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Spawn a random interaction and restore player control when it finishes. */
void func_80117378(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            /* Keep the animation check after the player state stores. */
            if (0 != *(volatile u16 *)&obj->unkD2) {
                obj->unk24 = D_8011BAA0[obj->unk3].anims[0];
                func_80022A24(obj, 0);
                obj->unkD2 = 0;
            }
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            switch (func_80022570() & 3) {
            case 0:
            case 1:
                obj->unk90 = func_800307AC(3, 0, &pos);
                break;
            case 2:
                obj->unk90 = func_800307AC(3, 1, &pos);
                break;
            case 3:
                obj->unk90 = func_800307AC(3, 2, &pos);
                break;
            }
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            /* Keep the animation check after the player state stores. */
            if (0 != *(volatile u16 *)&obj->unkD2) {
                obj->unk24 = D_8011BAA0[obj->unk3].anims[0];
                func_80022A24(obj, 0);
                obj->unkD2 = 0;
            }
            D_800A544A = 0;
            /* Keep the timer write after clearing D_800A544A. */
            *(volatile s16 *)&obj->unk20 = 4;
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        D_800A544A = 0;
        {
            s16 facing = *(s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile u16 *)&obj->unk2E = facing;
        }
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}
