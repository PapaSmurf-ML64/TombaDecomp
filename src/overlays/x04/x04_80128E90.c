#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_80130460[];

/* Start the contact event, wait for its helper and restore the player. */
void func_80128E90(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk2E = obj->unk68 & 1;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        obj->unk6++;
        break;
    case 1:
#ifdef VERSION_JP
        D_8009BCA0.unk6 = 1;
#endif
        pos = *(SPos *)&obj->x;
        /* Store the helper before reading the subtype for the animation. */
        ((volatile Obj *)obj)->unk90 = func_800307AC(2, 1, &pos);
        obj->unk24 = D_80130460[((volatile Obj *)obj)->unk3].anims[3];
        func_80022A24(obj, 0);
        obj->unk6++;
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_80130460[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            obj->unk6 = 15;
            if (!D_8009C144) {
                obj->unk6 = 3;
                obj->unk20 = 200;
                func_8001E220(0x38, 0, 0);
            }
        }
        break;
    case 3:
        if (!--obj->unk20) {
            obj->unk6 = 15;
        }
        break;
    case 15:
        D_800A5398.unk4 = 1;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unkA = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk2E = 1;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Move toward the target coordinates and clear the flag after both axes stop. */
void func_801290C4(Obj *obj) {
    if (*(s32 *)&obj->unk80 != 0) {
        if (obj->unk80 != 0) {
            if (obj->unk40->h.i < obj->unk7C) {
                if (obj->unk40->h.i + obj->unk80 >= obj->unk7C) {
                    obj->unk40->h.i = obj->unk7C;
                    obj->unk80 = 0;
                } else {
                    obj->unk40->h.i += obj->unk80;
                }
            } else if (obj->unk40->h.i - obj->unk80 <= obj->unk7C) {
                obj->unk40->h.i = obj->unk7C;
                obj->unk80 = 0;
            } else {
                obj->unk40->h.i -= obj->unk80;
            }
        }
        if (obj->unk82 != 0) {
            if (obj->y.h.i - obj->unk82 <= obj->unk7E) {
                obj->y.h.i = obj->unk7E;
                obj->unk82 = 0;
            } else {
                obj->y.h.i -= obj->unk82;
            }
        }
        if (obj->unk44->h.i < 28) {
            obj->unk44->h.i += 2;
        }
        if (*(s32 *)&obj->unk80 == 0) {
            D_8009C291 = 0;
        }
    }
}

/* Dispatch the subtype update, waiting for the trigger in subtype zero. */
void func_801291C0(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        switch (obj->unk5) {
        case 0:
            if (obj->unk68) {
                obj->unk5++;
            }
            break;
        case 1:
            func_80128E90(obj);
            break;
        case 3:
            func_80022A50(obj);
            break;
        }
        break;
    case 1:
        func_801290C4(obj);
        break;
    }
}

extern SBoxAttr D_80130458[];

/* Initialize the object from its subtype and brightness-selected animation. */
void func_80129278(Obj *obj) {
    obj->unk6C = D_80130458[obj->unk3].box[0];
    obj->unk6E = D_80130458[obj->unk3].box[1];
    obj->unk70 = D_80130458[obj->unk3].box[2];
    obj->unk72 = D_80130458[obj->unk3].box[3];
    obj->unk1E = D_80130458[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130458[obj->unk3].idx];
    obj->unk24 = D_80130458[obj->unk3].anims[obj->unk6B];
    func_800229FC(obj);
    obj->unkA = 2;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize the object, update its animation and subtype, then release it. */
void func_801293D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80129278(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk3) {
        case 0:
            switch (obj->unk5) {
            case 0:
                if (obj->unk68) {
                    obj->unk5++;
                }
                break;
            case 1:
                func_80128E90(obj);
                break;
            case 3:
                func_80022A50(obj);
                break;
            }
            break;
        case 1:
            func_801290C4(obj);
            break;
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

extern SAnimSet D_80130478[];

/* Select the animation and starting frame from the third table. */
void func_8012951C(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_80130478[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

extern u8 D_8009C295;
extern s16 D_1F800246;

/* Advance the substate or clear the trigger when the scratch count is too high. */
void func_80129570(Obj *obj) {
    if (D_8009C295 == 0 && obj->unk68 != 0) {
        if (D_1F800246 < 2) {
            obj->unk5++;
            obj->unk6 = 0;
        } else {
            obj->unk68 = 0;
        }
    }
}

/* Move past the trigger, guide the player to x = 160 and run event 0x36. */
void func_801295CC(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk2E = obj->unk68 & 1;
        D_8009BCA0.unk7 = 1;
        obj->unk6++;
        break;
    case 1:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(2, 0, &pos);
        obj->unk24 = D_80130478[obj->unk3].anims[3];
        func_80022A24(obj, 0);
        obj->unk6++;
        break;
    case 2:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk0 = 4;
            obj->unk2E = 1;
            obj->unk80 = 1;
            obj->unk6B = 0;
            obj->unk24 = D_80130478[obj->unk3].anims[2];
            func_80022A24(obj, 0);
            obj->unk6++;
        }
        break;
    case 3:
        if (!obj->unk1) {
            D_8009BCA0.unk6 = 0;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 100;
            D_800A5398.unk6 = 0;
            func_800EDDDC(&D_800A5398, 2, 0);
            D_800A53C6 = 1;
            obj->unk6++;
        } else {
            obj->unk40->h.i -= obj->unk80;
            if (!obj->unk6B && obj->unk40->h.i < 160) {
                obj->unk6B = 1;
                D_8009C291 = 1;
            }
        }
        break;
    case 4:
        D_800A5398.unk40->h.i--;
        if (D_800A5398.unk40->h.i < 160) {
            D_800A5398.unk40->h.i = 160;
            func_800EDDDC(&D_800A5398, 0, 0);
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            pos.x = 160;
            pos.y = -68;
            pos.z = 0;
            func_80041754(0x36, 0, (s32)&pos);
            obj->unk20 = 120;
            obj->unk6++;
        }
        break;
    case 5:
        if (--obj->unk20 <= 0) {
            obj->unk6 = 15;
        }
        break;
    case 15:
        D_800A5398.unk4 = 1;
        D_8009C295 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unk6 = 0;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Advance animation and handle the trigger or active substate. */
void func_80129920(Obj *obj) {
    func_80022A50(obj);
    switch (obj->unk5) {
    case 0:
        if (D_8009C295 == 0 && obj->unk68 != 0) {
            if (D_1F800246 < 2) {
                obj->unk5++;
                obj->unk6 = 0;
            } else {
                obj->unk68 = 0;
            }
        }
        break;
    case 1:
        func_801295CC(obj);
        break;
    case 3:
        func_80022A50(obj);
        break;
    }
}

extern SBoxAttr D_80130470[];

/* Initialize the object when the progress flag is clear. */
void func_801299F0(Obj *obj) {
    u8 flags, state, layer;

    if (D_8009C295 != 0) {
        return;
    }
    obj->unk6C = D_80130470[obj->unk3].box[0];
    obj->unk6E = D_80130470[obj->unk3].box[1];
    obj->unk70 = D_80130470[obj->unk3].box[2];
    obj->unk72 = D_80130470[obj->unk3].box[3];
    obj->unk1E = D_80130470[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130470[obj->unk3].idx];
    obj->unk24 = D_80130470[obj->unk3].anims[obj->unk6B];
    func_800229FC(obj);
    flags = obj->unk1C;
    obj->unkA = 2;
    state = obj->unk4;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C = flags | 0x80;
    layer = D_800A53A7;
    obj->unk4 = state + 1;
    obj->unkF = layer + 10;
}

/* Run the trigger object's initialization, active update and release. */
void func_80129B68(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801299F0(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        switch (obj->unk5) {
        case 0:
            if (D_8009C295 == 0 && obj->unk68 != 0) {
                if (D_1F800246 < 2) {
                    obj->unk5++;
                    obj->unk6 = 0;
                } else {
                    obj->unk68 = 0;
                }
            }
            break;
        case 1:
            func_801295CC(obj);
            break;
        case 3:
            func_80022A50(obj);
            break;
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

extern void *D_80133FEC;

/* Follow the player, constrain movement at the area boundaries and run event 10. */
void func_80129CC0(Obj *obj) {
    /* Share the table and index but keep each frame load local. */
    s32 index;
    PlayerFrameOffset *base;
    PlayerFrameOffset *offset;
    s16 angle, dx, dy;

    obj->unk1 = D_800A5398.unk1;
    /* Keep the positioning steps in each state so the offsets share registers. */
    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unk2E = D_800A5398.unk2E & 1;
        obj->unk1C |= 0x80;
        offset = D_80011F38 + D_80012014[*(u16 *)D_800A5398.unk24];

        obj->unk24 = D_80133FEC;
        if (obj->unk2E & 1) {
            angle = D_800A5398.unk8C + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = D_800A5398.unk8C + offset->angle;
            angle &= 255;
        }
        dx = func_8002296C(angle, offset->distance);
        dy = func_8002293C(angle, offset->distance);
        D_800A5398.unk7A = dy;
        obj->unk40->h.i = D_800A5398.unk40->h.i + dx;
        obj->y.h.i = D_800A5398.y.h.i + dy;
        obj->unk44->h.i = D_800A5398.unk44->h.i;
        obj->unk8C = D_800A5398.unk8C;
        obj->unkF = D_800A5398.unkF + offset->layer;
        if (D_8009BCA0.unk0) {
            break;
        }
        if (D_800A5398.unk44->h.i == 360) {
            if (D_800A5398.unk40->h.i < 684) {
                D_800A5398.unk40->h.i = 684;
                {
                    Obj *player = &D_800A5398;

                    if (player->unk4 == 1) {
                        D_8009BCA0.unkA = 1;
                        player->unk4 = 5;
                        player->unk5 = 0;
                        player->unk6 = 0;
                        obj->unk6 = 1;
                    }
                }
            } else if (D_800A5398.unkA2 && D_800A5398.unk40->h.i < 1500 &&
                       (u16)(D_800A5398.unk40->h.i - 688) > 64) {
                Obj *player = &D_800A5398;

                if (player->unk4 == 1) {
                    D_8009BCA0.unkA = 1;
                    player->unk4 = 5;
                    player->unk5 = 0;
                    player->unk6 = 0;
                    obj->unk6 = 1;
                }
            }
        } else if (D_800A5398.unk44->h.i == 450) {
            if (D_800A5398.unk40->h.i < 684) {
                D_800A5398.unk40->h.i = 684;
                {
                    Obj *player = &D_800A5398;

                    if (player->unk4 == 1) {
                        D_8009BCA0.unkA = 1;
                        player->unk4 = 5;
                        player->unk5 = 0;
                        player->unk6 = 0;
                        obj->unk6 = 1;
                    }
                }
            }
            if (D_800A5398.unk40->h.i > 752) {
                D_800A5398.unk40->h.i = 752;
                {
                    Obj *player = &D_800A5398;

                    if (player->unk4 == 1) {
                        D_8009BCA0.unkA = 1;
                        player->unk4 = 5;
                        player->unk5 = 0;
                        player->unk6 = 0;
                        obj->unk6 = 1;
                    }
                }
            }
        } else if (D_800A5398.unk44->h.i == 540) {
            if (D_800A5398.unkA2 == 1 && D_800A5398.unk5 != 22) {
                Obj *player = &D_800A5398;

                if (player->unk4 == 1) {
                    D_8009BCA0.unkA = 1;
                    player->unk4 = 5;
                    player->unk5 = 0;
                    player->unk6 = 0;
                    obj->unk6 = 1;
                }
            } else {
                Obj *actor = &D_800A5398;

                if (actor->unk5 == 12 || actor->unk5 == 13 || actor->unk5 == 29) {
                    D_800A5398.unk40->h.i = 752;
                    {
                        Obj *player = &D_800A5398;

                        if (player->unk4 == 1) {
                            D_8009BCA0.unkA = 1;
                            player->unk4 = 5;
                            player->unk5 = 0;
                            player->unk6 = 0;
                            obj->unk6 = 1;
                        }
                    }
                } else if (D_800A5398.unk40->h.i > 752) {
                    D_800A5398.unk40->h.i = 752;
                    {
                        Obj *player = &D_800A5398;

                        if (player->unk4 == 1) {
                            D_8009BCA0.unkA = 1;
                            player->unk4 = 5;
                            player->unk5 = 0;
                            player->unk6 = 0;
                            obj->unk6 = 1;
                        }
                    }
                }
            }
        } else if (D_800A5398.unk44->h.i == 1260) {
            if (D_800A5398.unk40->h.i > 1096) {
                D_800A5398.unk40->h.i = 1096;
            }
            if (D_800A5398.unkA2 == 1 && D_800A5398.unk5 != 22) {
                Obj *player = &D_800A5398;

                if (player->unk4 == 1) {
                    D_8009BCA0.unkA = 1;
                    player->unk4 = 5;
                    player->unk5 = 0;
                    player->unk6 = 0;
                    obj->unk6 = 1;
                }
            }
        } else if (D_800A5398.unk44->h.i == 1350) {
            if (D_800A5398.unkA2 == 1 && (u16)(D_800A5398.unk40->h.i - 560) < 200) {
                Obj *player = &D_800A5398;

                if (player->unk4 == 1) {
                    D_8009BCA0.unkA = 1;
                    player->unk4 = 5;
                    player->unk5 = 0;
                    player->unk6 = 0;
                    obj->unk6 = 1;
                }
            }
        }
        break;
    case 1:
        {
            s32 frame;

            do {
                frame = *(u16 *)D_800A5398.unk24;
            } while (0);
            do {
                base = D_80011F38;
            } while (0);
            index = D_80012014[frame];
            index *= sizeof(PlayerFrameOffset);
            offset = (PlayerFrameOffset *)((u8 *)base + index);
        }
        if (offset->frame < 2 && !(func_80022570() & 3)) {
            offset->frame = func_80022570() & 1;
        }
        obj->unk24 = D_80133FEC;
        if (obj->unk2E & 1) {
            angle = D_800A5398.unk8C + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = D_800A5398.unk8C + offset->angle;
            angle &= 255;
        }
        dx = func_8002296C(angle, offset->distance);
        dy = func_8002293C(angle, offset->distance);
        obj->unk40->h.i = D_800A5398.unk40->h.i + dx;
        obj->y.h.i = D_800A5398.y.h.i + dy;
        obj->unk44->h.i = D_800A5398.unk44->h.i;
        obj->unk8C = D_800A5398.unk8C;
        obj->unkF = D_800A5398.unkF + offset->layer;
        if (D_800A5398.unk69) {
            D_800A5398.unk0 = 3;
#ifdef VERSION_JP
            obj->unk90 = func_80030734(2, 9, 128, 108);
#else
            obj->unk90 = func_80030734(2, 10, 128, 108);
#endif
            obj->unk6++;
        }
        break;
    case 2:
        {
            s32 frame;

            do {
                frame = *(u16 *)D_800A5398.unk24;
            } while (0);
            do {
                base = D_80011F38;
            } while (0);
            index = D_80012014[frame];
            index *= sizeof(PlayerFrameOffset);
            offset = (PlayerFrameOffset *)((u8 *)base + index);
        }
        if (offset->frame < 2 && !(func_80022570() & 3)) {
            offset->frame = func_80022570() & 1;
        }
        obj->unk24 = D_80133FEC;
        if (obj->unk2E & 1) {
            angle = D_800A5398.unk8C + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = D_800A5398.unk8C + offset->angle;
            angle &= 255;
        }
        dx = func_8002296C(angle, offset->distance);
        dy = func_8002293C(angle, offset->distance);
        obj->unk40->h.i = D_800A5398.unk40->h.i + dx;
        obj->y.h.i = D_800A5398.y.h.i + dy;
        obj->unk44->h.i = D_800A5398.unk44->h.i;
        obj->unk8C = D_800A5398.unk8C;
        obj->unkF = D_800A5398.unkF + offset->layer;
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_800A5398.unk1 = 1;
            if (D_800A5398.unk0 == 3) {
                D_800A5398.unk0 = 1;
            }
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk6 = 0;
            D_8009BCA0.unk7 = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Initialize the follower, update its animation or boundary event, then release it. */
void func_8012A4C0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk1E = 6;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_80133FEC;
        obj->unk1C |= 0x80;
        func_800229FC(obj);
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unk6 = 0;
        break;
    case 1:
        if (func_80022E44(obj) && !obj->unk5) {
            func_80022A50(obj);
        }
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
        case 3:
            func_80129CC0(obj);
            break;
        case 4:
            if (!obj->unk1) {
                obj->unk4 = 3;
            }
            break;
        case 2:
            obj->unk4 = 3;
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Spawn the sprite at the player's position with the player's facing. */
void func_8012A638(Obj *parent) {
    Obj *obj = func_80018354();

    if (obj != NULL) {
        u16 direction;
        void *animation;
        s32 model;

        obj->unk0 = 1;
        obj->unk2 = 0x33;
        obj->x.w = D_800A5398.x.w;
        obj->y.w = D_800A5398.y.w;
        obj->z.w = D_800A5398.z.w;
        direction = D_800A5398.unk2E;
        obj->unk1E = 6;
        obj->unk3 = 0;
        obj->unkC = 0;
        obj->unkA = 2;
        animation = D_80133FEC;
        obj->unk8C = 0;
        obj->unk2E = direction & 1;
        model = D_1F8002C8[3];
        obj->unk24 = animation;
        obj->unk3C = model;
        func_800229FC(obj);
    }
}
