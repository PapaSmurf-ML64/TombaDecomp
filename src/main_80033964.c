#include "common.h"
#include "agentC_script.h"
#include "agentC_obj.h"

extern void func_8011AA0C(u8 *);
extern void func_8011EE60(u8 *);

extern s16 D_8007D424[], D_8007D430[], D_8007D43C[], D_8007D448[];
extern s16 D_8007D454[][4], D_8007D456[][4];
extern void *D_8013DAB0, *D_8013829C;

/* Set up the object, open its dialogue on contact and advance the player state. */
void func_80033964(Obj *obj) {
    Obj *window;
    s16 id, label;
    u8 *points;
    s16 *playerX;
    s32 model;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 19:
            *(s32 *)((u8 *)obj + 0xA0) = 0;
            break;
        case 34:
            if (D_8009C114 || D_800A53AA < 640) {
                obj->unk4 = 3;
                return;
            }
            break;
        case 18:
            obj->unk4 = 3;
            return;
        case 99:
            /* Byte offsets keep the four vertex writes in point order. */
            points = (u8 *)obj;
            *(s16 *)(points + 0xB4) = -16;
            *(s16 *)(points + 0xB6) = -24;
            *(s16 *)(points + 0xB8) = 0;
            *(s16 *)(points + 0xBC) = 24;
            *(s16 *)(points + 0xBE) = -24;
            *(s16 *)(points + 0xC0) = 0;
            *(s16 *)(points + 0xC4) = -16;
            *(s16 *)(points + 0xC6) = 24;
            *(s16 *)(points + 0xC8) = 0;
            *(s16 *)(points + 0xCC) = 24;
            *(s16 *)(points + 0xCE) = 24;
            *(s16 *)(points + 0xD0) = 0;
            if (D_8009BCC8 == 1 || D_8009BCC8 == 7) {
                obj->unkD = 1;
                obj->unk8 = GetClut(208, 485);
                obj->unk24 = D_8013DAB0;
                obj->unk1E = 7;
            } else {
                obj->unkD = 0;
                obj->unk24 = D_8013829C;
                obj->unk1E = 8;
            }
            model = D_1F8002D4[0];
            obj->unk0 = 2;
            obj->unkE = 0;
            obj->unk3C = model;
            break;
        }
        obj->unk6C = 4;
        obj->unk6E = 8;
        obj->unk70 = 40;
        obj->unk72 = 40;
        obj->unk4++;
        obj->unk69 = 0;
        obj->unk5 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        if (obj->unk2E == 1) {
            obj->unk88 = -0x400;
#ifndef VERSION_JP
        } else if (obj->unk2E == 2) {
            obj->unk88 = 0x800;
            obj->unk0 = 2;
        } else if (obj->unk2E == 3) {
            obj->unk88 = 0x400;
            obj->unk0 = 2;
#endif
        }
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (obj->unk69 == 1) {
                if (D_800A5458 & 1) {
                    switch (obj->unk3) {
                    case 19:
                        if (D_8009C255 == 2) {
                            obj->unk3 = 20;
                        }
                        break;
                    case 20:
                        if (D_8009C13E == 0xFF) {
                            obj->unk3 = 35;
                        }
                        break;
                    }
                    id = D_8007D454[obj->unk3][0];
#ifdef VERSION_JP
                    label = D_8007D456[obj->unk3][0];
                    switch (obj->unk3) {
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                        label += D_8009E744;
                        break;
                    }
#else
                    switch (obj->unk3) {
                    case 2:
                        label = D_8007D424[D_8009E744];
                        break;
                    case 3:
                        label = D_8007D430[D_8009E744];
                        break;
                    case 4:
                        label = D_8007D43C[D_8009E744];
                        break;
                    case 6:
                        label = D_8007D448[D_8009E744];
                        break;
                    default:
                        label = D_8007D456[obj->unk3][0];
                        break;
                    }
#endif
                    obj->unk90 = func_80030734(id, label, 160, 140);
                    obj->unk5++;
                }
                obj->unk69 = 0;
            }
            break;
        case 1:
            window = obj->unk90;
            if (window->unk4 >= 2) {
                window->unk4++;
                D_8009BCAA = 0;
                D_8009BCA7 = 0;
                D_800A539C = 1;
                D_800A539D = 0;
                D_800A539E = 0;
                D_1F8001C6 = 0;
                D_800A5458 = 0;
                obj->unk5 = 0;
                if (obj->unk3 == 17) {
                    func_8001E220(37, 0, 0);
                }
                if (obj->unk3 == 19 && !D_8009C13A) {
                    func_8001E220(46, 0, 0);
                    D_8009C255 = 1;
                }
                if (obj->unk3 == 20 && !D_8009C13D) {
                    func_8001E220(49, 0, 0);
                }
            } else if (obj->unk3 == 1 && (D_8009BCEC & 1) && D_8009BC98[0] == 1) {
                obj->unk5++;
            }
            break;
        case 2:
            window = obj->unk90;
            if (*(u16 *)&window->unk4 == 0x101) {
                window->unk5 = 0;
                obj->unk5++;
            }
            break;
        case 3:
            window = obj->unk90;
            if (window->unk4 >= 2) {
                window->unk4++;
                D_800A5458 = 0;
                obj->unk5++;
            }
            break;
        case 4:
            if (D_8009BC98[0] >= 2) {
                obj->unk5 = 0;
            }
            break;
        }
        if (obj->unk3 == 34) {
            playerX = &D_800A53AA;
            if (*playerX < 1000) {
                *playerX = 1000;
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

extern void func_80120054(void);
extern void func_80119BCC(void);
extern void func_80115724(void);

/* Per-stage hook: call the overlay routine for stage 0, 6 or 11. */
void func_80033F50(void) {
    u16 stage = D_8009BCC8;
    if (stage == 0) {
        func_80120054();
    } else if (stage == 6) {
        func_80119BCC();
    } else if (stage == 11) {
        func_80115724();
    }
}

/* Dispatch on obj[3]: 0 -> func_8011AA0C, else func_8011EE60 (overlay code). */
void func_80033FB0(u8 *obj) {
    if (obj[3] == 0) {
        func_8011AA0C(obj);
    } else {
        func_8011EE60(obj);
    }
}


/* Create a type 32 object and apply the progress override to its initial state. */
void func_80033FF0(s32 kind, s16 x, s16 y, s16 z) {
    Obj *obj = func_80018474();
    /* Keep the copied ID separate from the original parameter after allocation. */
    register s16 id __asm__("$17") = kind;
    u16 facing;

    if (obj) {
        obj->unk0 = 1;
        obj->unk2 = 0x20;
        facing = D_800A53C6;
        obj->x.w = x << 16;
        obj->y.w = y << 16;
        obj->z.w = z << 16;
        obj->unk3 = id;
        obj->unkD = 0;
        obj->unk2E = facing & 1;
        if ((s16)kind == 0) {
            obj->unk5 = 1;
        } else {
            obj->unk5 = id;
            D_8009C25F = 1;
        }
        obj->unk6 = 0;
        if (D_8009BCEC & 0x100) {
            /* Sign-extend in v0 without overwriting the saved copy in s1. */
            register s32 check __asm__("$2") = id;
            if (check == 1) {
                func_80031124(15, 2);
            }
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
    }
}
