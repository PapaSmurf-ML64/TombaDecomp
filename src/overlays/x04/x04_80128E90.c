#include "common.h"

extern SAnimSet D_80130460[];

/* Start the contact event, wait for its helper and restore the player. */
void func_80128E90(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        D_800A5398.state = 5;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->dirFlags = obj->onFlaggedCell & 1;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.eventLock = 1;
        obj->substate2++;
        break;
    case 1:
#ifdef VERSION_JP
        D_8009BCA0.unk6 = 1;
#endif
        pos = *(SPos *)&obj->x;
        /* Store the helper before reading the subtype for the animation. */
        ((volatile Obj *)obj)->parent = func_800307AC(2, 1, &pos);
        obj->anim = D_80130460[((volatile Obj *)obj)->subtype].anims[3];
        func_80022A24(obj, 0);
        obj->substate2++;
        break;
    case 2:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80130460[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            obj->substate2 = 15;
            if (!D_8009C144) {
                obj->substate2 = 3;
                obj->timer = 200;
                func_8001E220(0x38, 0, 0);
            }
        }
        break;
    case 3:
        if (!--obj->timer) {
            obj->substate2 = 15;
        }
        break;
    case 15:
        D_800A5398.state = 1;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->dirFlags = 1;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Move toward the target coordinates and clear the flag after both axes stop. */
void func_801290C4(Obj *obj) {
    if (*(s32 *)&obj->velX != 0) {
        if (obj->velX != 0) {
            if (obj->xRef->h.i < obj->velX2) {
                if (obj->xRef->h.i + obj->velX >= obj->velX2) {
                    obj->xRef->h.i = obj->velX2;
                    obj->velX = 0;
                } else {
                    obj->xRef->h.i += obj->velX;
                }
            } else if (obj->xRef->h.i - obj->velX <= obj->velX2) {
                obj->xRef->h.i = obj->velX2;
                obj->velX = 0;
            } else {
                obj->xRef->h.i -= obj->velX;
            }
        }
        if (obj->velY != 0) {
            if (obj->y.h.i - obj->velY <= obj->velY2) {
                obj->y.h.i = obj->velY2;
                obj->velY = 0;
            } else {
                obj->y.h.i -= obj->velY;
            }
        }
        if (obj->xRef2->h.i < 28) {
            obj->xRef2->h.i += 2;
        }
        if (*(s32 *)&obj->velX == 0) {
            D_8009C291 = 0;
        }
    }
}

/* Dispatch the subtype update, waiting for the trigger in subtype zero. */
void func_801291C0(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        switch (obj->substate) {
        case 0:
            if (obj->onFlaggedCell) {
                obj->substate++;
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
    obj->unk6C = D_80130458[obj->subtype].box[0];
    obj->unk6E = D_80130458[obj->subtype].box[1];
    obj->unk70 = D_80130458[obj->subtype].box[2];
    obj->unk72 = D_80130458[obj->subtype].box[3];
    obj->unk1E = D_80130458[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_80130458[obj->subtype].idx];
    obj->anim = D_80130458[obj->subtype].anims[obj->brightness];
    func_800229FC(obj);
    obj->unkA = 2;
    obj->rot = 0;
    obj->unkD = 0;
    obj->onFlaggedCell = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Initialize the object, update its animation and subtype, then release it. */
void func_801293D4(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_80129278(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->subtype) {
        case 0:
            switch (obj->substate) {
            case 0:
                if (obj->onFlaggedCell) {
                    obj->substate++;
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
        obj->state++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130478[];

/* Select the animation and starting frame from the third table. */
void func_8012951C(Obj *obj, s16 anim, s16 frame) {
    obj->anim = D_80130478[obj->subtype].anims[anim];
    func_80022A24(obj, frame);
}

extern u8 D_8009C295;
extern s16 D_1F800246;

/* Advance the substate or clear the trigger when the scratch count is too high. */
void func_80129570(Obj *obj) {
    if (D_8009C295 == 0 && obj->onFlaggedCell != 0) {
        if (D_1F800246 < 2) {
            obj->substate++;
            obj->substate2 = 0;
        } else {
            obj->onFlaggedCell = 0;
        }
    }
}

/* Move past the trigger, guide the player to x = 160 and run event 0x36. */
void func_801295CC(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        D_800A5398.state = 5;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->dirFlags = obj->onFlaggedCell & 1;
        D_8009BCA0.unk7 = 1;
        obj->substate2++;
        break;
    case 1:
        pos = *(SPos *)&obj->x;
        obj->parent = func_800307AC(2, 0, &pos);
        obj->anim = D_80130478[obj->subtype].anims[3];
        func_80022A24(obj, 0);
        obj->substate2++;
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->active = 4;
            obj->dirFlags = 1;
            obj->velX = 1;
            obj->brightness = 0;
            obj->anim = D_80130478[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 3:
        if (!obj->inView) {
            D_8009BCA0.unk6 = 0;
            D_800A5398.state = 5;
            D_800A5398.substate = 100;
            D_800A5398.substate2 = 0;
            func_800EDDDC(&D_800A5398, 2, 0);
            D_800A53C6 = 1;
            obj->substate2++;
        } else {
            obj->xRef->h.i -= obj->velX;
            if (!obj->brightness && obj->xRef->h.i < 160) {
                obj->brightness = 1;
                D_8009C291 = 1;
            }
        }
        break;
    case 4:
        D_800A5398.xRef->h.i--;
        if (D_800A5398.xRef->h.i < 160) {
            D_800A5398.xRef->h.i = 160;
            func_800EDDDC(&D_800A5398, 0, 0);
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            pos.x = 160;
            pos.y = -68;
            pos.z = 0;
            func_80041754(0x36, 0, (s32)&pos);
            obj->timer = 120;
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->timer <= 0) {
            obj->substate2 = 15;
        }
        break;
    case 15:
        D_800A5398.state = 1;
        D_8009C295 = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unk6 = 0;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Advance animation and handle the trigger or active substate. */
void func_80129920(Obj *obj) {
    func_80022A50(obj);
    switch (obj->substate) {
    case 0:
        if (D_8009C295 == 0 && obj->onFlaggedCell != 0) {
            if (D_1F800246 < 2) {
                obj->substate++;
                obj->substate2 = 0;
            } else {
                obj->onFlaggedCell = 0;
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
    obj->unk6C = D_80130470[obj->subtype].box[0];
    obj->unk6E = D_80130470[obj->subtype].box[1];
    obj->unk70 = D_80130470[obj->subtype].box[2];
    obj->unk72 = D_80130470[obj->subtype].box[3];
    obj->unk1E = D_80130470[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_80130470[obj->subtype].idx];
    obj->anim = D_80130470[obj->subtype].anims[obj->brightness];
    func_800229FC(obj);
    flags = obj->dispatchList;
    obj->unkA = 2;
    state = obj->state;
    obj->rot = 0;
    obj->unkD = 0;
    obj->onFlaggedCell = 0;
    obj->dispatchList = flags | 0x80;
    layer = D_800A53A7;
    obj->state = state + 1;
    obj->depth = layer + 10;
}

/* Run the trigger object's initialization, active update and release. */
void func_80129B68(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_801299F0(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        switch (obj->substate) {
        case 0:
            if (D_8009C295 == 0 && obj->onFlaggedCell != 0) {
                if (D_1F800246 < 2) {
                    obj->substate++;
                    obj->substate2 = 0;
                } else {
                    obj->onFlaggedCell = 0;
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
        obj->state++;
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

    obj->inView = D_800A5398.inView;
    /* Keep the positioning steps in each state so the offsets share registers. */
    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        obj->dirFlags = D_800A5398.dirFlags & 1;
        obj->dispatchList |= 0x80;
        offset = D_80011F38 + D_80012014[*(u16 *)D_800A5398.anim];

        obj->anim = D_80133FEC;
        if (obj->dirFlags & 1) {
            angle = D_800A5398.rot + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = D_800A5398.rot + offset->angle;
            angle &= 255;
        }
        dx = func_8002296C(angle, offset->distance);
        dy = func_8002293C(angle, offset->distance);
        D_800A5398.unk7A = dy;
        obj->xRef->h.i = D_800A5398.xRef->h.i + dx;
        obj->y.h.i = D_800A5398.y.h.i + dy;
        obj->xRef2->h.i = D_800A5398.xRef2->h.i;
        obj->rot = D_800A5398.rot;
        obj->depth = D_800A5398.depth + offset->layer;
        if (D_8009BCA0.unk0) {
            break;
        }
        if (D_800A5398.xRef2->h.i == 360) {
            if (D_800A5398.xRef->h.i < 684) {
                D_800A5398.xRef->h.i = 684;
                {
                    Obj *player = &D_800A5398;

                    if (player->state == 1) {
                        D_8009BCA0.eventLock = 1;
                        player->state = 5;
                        player->substate = 0;
                        player->substate2 = 0;
                        obj->substate2 = 1;
                    }
                }
            } else if (D_800A5398.unkA2 && D_800A5398.xRef->h.i < 1500 &&
                       (u16)(D_800A5398.xRef->h.i - 688) > 64) {
                Obj *player = &D_800A5398;

                if (player->state == 1) {
                    D_8009BCA0.eventLock = 1;
                    player->state = 5;
                    player->substate = 0;
                    player->substate2 = 0;
                    obj->substate2 = 1;
                }
            }
        } else if (D_800A5398.xRef2->h.i == 450) {
            if (D_800A5398.xRef->h.i < 684) {
                D_800A5398.xRef->h.i = 684;
                {
                    Obj *player = &D_800A5398;

                    if (player->state == 1) {
                        D_8009BCA0.eventLock = 1;
                        player->state = 5;
                        player->substate = 0;
                        player->substate2 = 0;
                        obj->substate2 = 1;
                    }
                }
            }
            if (D_800A5398.xRef->h.i > 752) {
                D_800A5398.xRef->h.i = 752;
                {
                    Obj *player = &D_800A5398;

                    if (player->state == 1) {
                        D_8009BCA0.eventLock = 1;
                        player->state = 5;
                        player->substate = 0;
                        player->substate2 = 0;
                        obj->substate2 = 1;
                    }
                }
            }
        } else if (D_800A5398.xRef2->h.i == 540) {
            if (D_800A5398.unkA2 == 1 && D_800A5398.substate != 22) {
                Obj *player = &D_800A5398;

                if (player->state == 1) {
                    D_8009BCA0.eventLock = 1;
                    player->state = 5;
                    player->substate = 0;
                    player->substate2 = 0;
                    obj->substate2 = 1;
                }
            } else {
                Obj *actor = &D_800A5398;

                if (actor->substate == 12 || actor->substate == 13 || actor->substate == 29) {
                    D_800A5398.xRef->h.i = 752;
                    {
                        Obj *player = &D_800A5398;

                        if (player->state == 1) {
                            D_8009BCA0.eventLock = 1;
                            player->state = 5;
                            player->substate = 0;
                            player->substate2 = 0;
                            obj->substate2 = 1;
                        }
                    }
                } else if (D_800A5398.xRef->h.i > 752) {
                    D_800A5398.xRef->h.i = 752;
                    {
                        Obj *player = &D_800A5398;

                        if (player->state == 1) {
                            D_8009BCA0.eventLock = 1;
                            player->state = 5;
                            player->substate = 0;
                            player->substate2 = 0;
                            obj->substate2 = 1;
                        }
                    }
                }
            }
        } else if (D_800A5398.xRef2->h.i == 1260) {
            if (D_800A5398.xRef->h.i > 1096) {
                D_800A5398.xRef->h.i = 1096;
            }
            if (D_800A5398.unkA2 == 1 && D_800A5398.substate != 22) {
                Obj *player = &D_800A5398;

                if (player->state == 1) {
                    D_8009BCA0.eventLock = 1;
                    player->state = 5;
                    player->substate = 0;
                    player->substate2 = 0;
                    obj->substate2 = 1;
                }
            }
        } else if (D_800A5398.xRef2->h.i == 1350) {
            if (D_800A5398.unkA2 == 1 && (u16)(D_800A5398.xRef->h.i - 560) < 200) {
                Obj *player = &D_800A5398;

                if (player->state == 1) {
                    D_8009BCA0.eventLock = 1;
                    player->state = 5;
                    player->substate = 0;
                    player->substate2 = 0;
                    obj->substate2 = 1;
                }
            }
        }
        break;
    case 1:
        {
            s32 frame;

            do {
                frame = *(u16 *)D_800A5398.anim;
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
        obj->anim = D_80133FEC;
        if (obj->dirFlags & 1) {
            angle = D_800A5398.rot + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = D_800A5398.rot + offset->angle;
            angle &= 255;
        }
        dx = func_8002296C(angle, offset->distance);
        dy = func_8002293C(angle, offset->distance);
        obj->xRef->h.i = D_800A5398.xRef->h.i + dx;
        obj->y.h.i = D_800A5398.y.h.i + dy;
        obj->xRef2->h.i = D_800A5398.xRef2->h.i;
        obj->rot = D_800A5398.rot;
        obj->depth = D_800A5398.depth + offset->layer;
        if (D_800A5398.unk69) {
            D_800A5398.active = 3;
#ifdef VERSION_JP
            obj->parent = func_80030734(2, 9, 128, 108);
#else
            obj->parent = func_80030734(2, 10, 128, 108);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s32 frame;

            do {
                frame = *(u16 *)D_800A5398.anim;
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
        obj->anim = D_80133FEC;
        if (obj->dirFlags & 1) {
            angle = D_800A5398.rot + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = D_800A5398.rot + offset->angle;
            angle &= 255;
        }
        dx = func_8002296C(angle, offset->distance);
        dy = func_8002293C(angle, offset->distance);
        obj->xRef->h.i = D_800A5398.xRef->h.i + dx;
        obj->y.h.i = D_800A5398.y.h.i + dy;
        obj->xRef2->h.i = D_800A5398.xRef2->h.i;
        obj->rot = D_800A5398.rot;
        obj->depth = D_800A5398.depth + offset->layer;
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            D_800A5398.inView = 1;
            if (D_800A5398.active == 3) {
                D_800A5398.active = 1;
            }
            D_8009BCA0.eventLock = 0;
            D_8009BCA0.unk6 = 0;
            D_8009BCA0.unk7 = 0;
            D_800A5398.state = 1;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Initialize the follower, update its animation or boundary event, then release it. */
void func_8012A4C0(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk1E = 6;
        obj->unkD = 0;
        obj->model = D_1F8002D4[0];
        obj->anim = D_80133FEC;
        obj->dispatchList |= 0x80;
        func_800229FC(obj);
        obj->state = 2;
        obj->substate = 3;
        obj->substate2 = 0;
        break;
    case 1:
        if (func_80022E44(obj) && !obj->substate) {
            func_80022A50(obj);
        }
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->substate) {
        case 0:
            obj->substate = 1;
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 3:
            func_80129CC0(obj);
            break;
        case 4:
            if (!obj->inView) {
                obj->state = 3;
            }
            break;
        case 2:
            obj->state = 3;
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

        obj->active = 1;
        obj->type = 0x33;
        obj->x.w = D_800A5398.x.w;
        obj->y.w = D_800A5398.y.w;
        obj->z.w = D_800A5398.z.w;
        direction = D_800A5398.dirFlags;
        obj->unk1E = 6;
        obj->subtype = 0;
        obj->variant = 0;
        obj->unkA = 2;
        animation = D_80133FEC;
        obj->rot = 0;
        obj->dirFlags = direction & 1;
        model = D_1F8002C8[3];
        obj->anim = animation;
        obj->model = model;
        func_800229FC(obj);
    }
}
