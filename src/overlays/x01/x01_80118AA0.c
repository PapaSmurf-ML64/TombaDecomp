#include "common.h"

/* Try spawning on alternate ticks and report 90 attempts. */
s32 x01_TrySpawnOnAltTicks(Obj *parent) {
    if ((D_1F8001F8 + D_1F800198) & 1) {
        {
            Obj *obj;
            u16 random;
            s32 angle;
            s32 radius;

            obj = Actor_AllocEffect();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = OBJ_EFFECT_RANDOM_BURST;
                obj->subtype = 1;
                obj->variant = 0;
                random = Rand();
                obj->xRef->w = parent->xRef->w;
                obj->y.w = parent->y.w;
                obj->xRef2->w = parent->xRef2->w;
                radius = ((random & 1) << 11) + 0x800;
                angle = random & 0xF0;
                obj->xRef->w += (D_8007DB88[angle] * radius) >> 4;
                obj->y.w += (g_SinTable[angle] * radius) >> 4;
            }
        }
        return ++parent->timer >= 90;
    }
    return 0;
}

extern void *D_8013D8C0;

/* Advance the event through animation, a task change and the final delay. */
void x01_AdvanceEventAnimTaskChange(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->unk1E = 7;
        obj->unkD = 0;
        obj->model = D_1F8002D4[0];
        obj->anim = D_8013D8C0;
        obj->depth = -12;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (D_8009C3E9 == 2) {
                obj->substate++;
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->timer = 0;
                obj->substate++;
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            if (x01_TrySpawnOnAltTicks(obj)) {
                D_8009C3E9 = 3;
                obj->substate++;
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 3:
            Obj_DispatchIfVisible(obj);
            obj->substate++;
            D_8009BCA7 = 1;
            g_GameState.unk3D = 3;
            break;
        case 4:
            if (g_GameState.unk3D == 1) {
                D_1F8001CC = 1;
                D_1F8001CD = 9;
                D_1F8001C6 = 2;
                Seq_PrepareStage(0);
                Thread_Open(1, Movie_Thread);
                obj->substate++;
            }
            break;
        case 5:
            D_8009C3E9 = 4;
            g_GameState.unk3D = 4;
            Seq_StartStageDefault();
            obj->substate++;
            break;
        case 6:
            Audio_StartUncachedEntry(164, 0, 0);
            obj->timer = 480;
            obj->substate++;
            break;
        case 7:
            if (--obj->timer == -1) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Try spawning on alternate ticks and report 120 attempts. */
s32 x01_TrySpawnOnAltTicks2(Obj *parent) {
    if ((D_1F8001F8 + D_1F800198) & 1) {
        {
            Obj *obj;
            u16 random;
            s32 angle;
            s32 radius;

            obj = Actor_AllocEffect();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = OBJ_EFFECT_RANDOM_BURST;
                obj->subtype = 1;
                obj->variant = 0;
                random = Rand();
                obj->xRef->w = parent->xRef->w;
                obj->y.w = parent->y.w;
                obj->xRef2->w = parent->xRef2->w;
                radius = ((random & 1) << 11) + 0x800;
                angle = random & 0xF0;
                obj->xRef->w += (D_8007DB88[angle] * radius) >> 4;
                obj->y.w += (g_SinTable[angle] * radius) >> 4;
            }
        }
        return ++parent->timer >= 120;
    }
    return 0;
}

extern void *D_8013D8B8;

/* Move from the camera toward x = 2910 while spinning and spawning objects. */
void x01_MoveCamTowardX2910(Obj *obj) {
    /* A field access makes GCC reload the camera after the velocity store. */
    struct CameraX { s16 x; } *camera;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->unk1E = 10;
        obj->unkD = 0;
        /* Scalar writes keep the model and animation reads in order. */
        *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
        *(void **)((u8 *)obj + 0x24) = D_8013D8B8;
        obj->unk30 = obj->xRef->h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk38 = obj->xRef2->h.i;
        obj->unkA = 2;
        obj->rot = 0;
        obj->depth = -10;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (D_8009BCA8 && D_8009BCA9 == 13) {
                /* Keep the camera reads interleaved with the coordinate writes. */
                *(s16 *)((u8 *)obj->xRef + 2) = sp_CameraX;
                *(s16 *)((u8 *)obj + 0x16) = D_1F80016E - 32;
                obj->xRef2->h.i = D_1F800172;
                obj->substate++;
            }
            break;
        case 1:
            Obj_DispatchIfVisible(obj);
            obj->timer = 60;
            obj->velY = 384;
            obj->substate++;
            camera = (struct CameraX *)&sp_CameraX;
            obj->velX = (s32)((2910U - camera->x) << 8) / 32;
            if (camera->x < 2910) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = 1;
            }
            obj->unk88 = 0;
            break;
        case 2:
            Obj_DispatchIfVisible(obj);
            if (obj->unk88 <= 64) {
                obj->xRef->w += obj->velX * 256;
                obj->y.w -= (D_8007DB88[obj->unk88 & 255] * obj->velY) >> 4;
                obj->unk88 += 2;
            }
            if (obj->dirFlags) {
                obj->rot += 4;
            } else {
                obj->rot -= 4;
            }
            x01_TrySpawnOnAltTicks2(obj);
            if (--obj->timer == -1) {
                obj->substate++;
            }
            break;
        case 3:
            D_8009C3E9 = 1;
            Inventory_Remove(13, 1);
            obj->state = 3;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern u8 D_800771FC[];
extern void *D_8013D88C, *D_8013D894, *D_8013D89C;
extern void *D_8013D8A0[], *D_8013D8A8, *D_8013D8B0;

/* Set up six animation variants and bob the fourth one vertically. */
void x01_SetUpSixAnimVariants(Obj *obj) {
    u8 state = obj->state;
    u8 phase;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->unk1E = 11;
        obj->model = D_1F8002D4[0];
        switch (obj->variant) {
        case 0:
            obj->unkD = 0;
            obj->anim = D_8013D88C;
            break;
        case 1:
            obj->unkD = 0;
            obj->anim = D_8013D894;
            break;
        case 2:
            obj->unkD = 0;
            obj->anim = D_8013D89C;
            break;
        case 3:
            obj->unkD = 0;
            obj->anim = D_8013D8A0[obj->subtype];
            Anim_ReloadCountdown(obj);
            break;
        case 4:
            obj->unkD = 128;
            obj->anim = D_8013D8A8;
            break;
        case 5:
            if (D_8009C1C0) {
                obj->state = 3;
                break;
            }
            obj->xRef->h.i = 1720;
            obj->y.h.i = -40;
            obj->unkD = 128;
            obj->anim = D_8013D8B0;
            Anim_ReloadCountdown(obj);
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->variant) {
        case 0:
        case 1:
        case 2:
        case 4:
            break;
        case 3:
            phase = obj->substate2;
            switch (phase) {
            case 0:
                obj->substate2 = phase + 1;
                obj->dirFlags = Rand() & 1;
                obj->unk28 = D_800771FC;
                obj->velY = 128;
                obj->unk88 = Rand() & 240;
                obj->timer = 4;
                break;
            case 1:
                Obj_MoveXByFacingTable(obj);
                obj->y.w += (g_SinTable[obj->unk88 & 255] * obj->velY) >> 4;
                obj->unk88 = (obj->unk88 + 2) & 255;
                if (!obj->unk88 && !--obj->timer) {
                    obj->dirFlags = 1 - obj->dirFlags;
                    obj->timer = 4;
                }
                break;
            }
            Anim_Tick(obj);
            break;
        case 5:
            if (D_8009C1C0 == 255) {
                obj->state = 3;
            } else {
                Anim_Tick(obj);
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *D_8013D934[];

extern void *D_8013D924;
extern u8 D_8013B7B4[];
void x01_UpdatePrimaryObjLinkedPart(Obj *obj);

/* Initialize the linked parts and select their motion from contact flags. */
void x01_InitLinkedPartsSelectMotion(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->unk1E = 8;
        obj->unkD = 0;
#ifndef VERSION_JP
        obj->unkE = obj->depth;
#endif
        obj->model = D_1F8002D4[0];
        obj->state++;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->health = 0;
        obj->unk30 = obj->xRef->w;
        obj->unk34 = obj->y.w;
        obj->animIndex = 0;
        obj->animStartFrame = D_8013B7B4[obj->variant];
        obj->unk9A = 0;
        switch (obj->subtype) {
        case 0:
            obj->anim = D_8013D924;
            obj->unk6C = 12;
            obj->unk6E = 24;
            obj->unk70 = 14;
            obj->onFlaggedCell = 0;
            obj->unk69 = 0;
            obj->scriptControl = 0;
            obj->unk72 = 26;
            break;
        case 1:
#ifdef VERSION_JP
            obj->depth = 6;
            obj->active = 2;
#else
            obj->active = 2;
            obj->depth = obj->unkE + 6;
#endif
            obj->unk70 = 0;
            obj->unk6C = 4;
            obj->unk6E = 4;
            break;
        case 2:
            obj->depth = 2;
            obj->active = 2;
            obj->anim = D_8013D934[0];
            obj->unk6C = 4;
            obj->unk6E = 4;
            obj->unk70 = 0;
            {
                GteSVec *v = (GteSVec *)&obj->animSelect;
                Obj *parent;
                s16 dx, dy;

                parent = obj->parent;
                dy = parent->y.h.i - obj->y.h.i;
                dx = parent->xRef->h.i - obj->xRef->h.i;
                if (D_1F8001C8 & 1) {
                    v[0].y = 0;
                    v[0].x = 0;
                    v[1].y = 0;
                    v[1].x = 0;
                    v[2].y = dy;
                    v[2].x = 0;
                    v[3].y = dy;
                    v[3].x = 0;
                    v[0].z = dx - obj->unk6C;
                    v[1].z = dx + obj->unk6E;
                    v[2].z = dx - obj->unk6C;
                    v[3].z = dx + obj->unk6E;
                } else {
                    v[0].y = 0;
                    v[0].z = 0;
                    v[1].y = 0;
                    v[1].z = 0;
                    v[2].y = dy;
                    v[2].z = 0;
                    v[3].y = dy;
                    v[3].z = 0;
                    v[0].x = dx - obj->unk6C;
                    v[1].x = dx + obj->unk6E;
                    v[2].x = dx - obj->unk6C;
                    v[3].x = dx + obj->unk6E;
                }
            }
            break;
        }
        break;
    case 1:
        if (D_8009BCAA || obj->subtype == 2) {
            Obj_DispatchIfVisibleX(obj, 64);
            break;
        }
        if (!obj->substate) {
            if (!Obj_DispatchIfVisibleX(obj, 64)) {
                goto clearContact;
            }
            if (obj->scriptControl == 1) {
                obj->substate = 1;
                obj->substate2 = 0;
            } else if (obj->onFlaggedCell == 1) {
                if (((u16)obj->dirFlags >> 1) == 2) {
                    obj->substate = 3;
                } else {
                    obj->substate = 2;
                }
                obj->substate2 = 0;
            } else if (obj->unk69 == 4) {
                obj->substate = 3;
                obj->substate2 = 0;
            } else if (obj->unk69 == 1) {
                obj->substate = 4;
                obj->substate2 = 0;
            }
        } else {
            Obj_DispatchIfVisibleX(obj, 64);
        }
        x01_UpdatePrimaryObjLinkedPart(obj);
clearContact:
        obj->onFlaggedCell = 0;
        obj->unk69 = 0;
        obj->unk9A = 0;
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern void (*D_8013B784[])(Obj *);
extern void (*D_8013B798[])(Obj *);

/* Update the primary object and its linked part, then draw the part if needed. */
void x01_UpdatePrimaryObjLinkedPart(Obj *obj) {
    if (obj->subtype == 0) {
        D_8013B784[obj->substate](obj);
        D_8013B798[obj->substate](obj->child);
        obj->child->substate2 = obj->substate2;
        if (obj->child->inView == 0) {
            obj->child->inView = 1;
            ObjList4_Push(obj->child);
        }
    }
}

/* Restore the starting position and initialize the strip on the linked part. */
void x01_RestoreStartingPosInitStrip(Obj *obj) {
    if (!obj->substate2) {
        obj->y.w = obj->unk34;
        obj->xRef->w = obj->unk30;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->animIndex = 0;
        if (obj->subtype) {
            {
                GteSVec *v = (GteSVec *)&obj->animSelect;
                Obj *parent;
                s16 dx, dy;

                obj->anim = D_8013D934[0];
                parent = obj->parent;
                dy = parent->y.h.i - obj->y.h.i;
                dx = parent->xRef->h.i - obj->xRef->h.i;
                if (D_1F8001C8 & 1) {
                    v[0].y = 0;
                    v[0].x = 0;
                    v[1].y = 0;
                    v[1].x = 0;
                    v[2].y = dy;
                    v[2].x = 0;
                    v[3].y = dy;
                    v[3].x = 0;
                    v[0].z = dx - obj->unk6C;
                    v[1].z = dx + obj->unk6E;
                    v[2].z = dx - obj->unk6C;
                    v[3].z = dx + obj->unk6E;
                } else {
                    v[0].y = 0;
                    v[0].z = 0;
                    v[1].y = 0;
                    v[1].z = 0;
                    v[2].y = dy;
                    v[2].z = 0;
                    v[3].y = dy;
                    v[3].z = 0;
                    v[0].x = dx - obj->unk6C;
                    v[1].x = dx + obj->unk6E;
                    v[2].x = dx - obj->unk6C;
                    v[3].x = dx + obj->unk6E;
                }
            }
        }
        obj->substate2++;
    }
}

/* Oscillate around the saved x position and halve the swing at each full cycle. */
s32 x01_OscXPosHalveSwing(Obj *obj) {
    /* Multiplication by -1 keeps both acceleration loads signed. */
    obj->xRef->w = obj->unk30 + g_SinTable[(obj->unk84 >> 8) & 255] * (s8)obj->unkA6 * 16;
    obj->unk84 += obj->velX;
    obj->velX += obj->velX2;
    if (obj->velX == obj->animIndex) {
        if (--obj->timer == -1) {
            obj->animIndex = 0;
            obj->velX = 0;
            obj->velX2 = 0;
            obj->unk84 = 0;
            return 1;
        }
        obj->velX2 = obj->velX2 * -1;
        obj->velX /= 2;
        obj->animIndex /= 2;
        obj->velX2 /= 2;
    } else if (obj->velX == -obj->animIndex) {
        obj->velX2 = obj->velX2 * -1;
    }
    return 0;
}

extern u8 D_8013B7AC[];
void x01_SpawnFallingBlinkEffect(s32 x, s32 y, s32 z);
Obj *x01_SpawnNumberedStageActor(s16 flags, s16 value, s16 number, s16 x, s16 y, s16 z);

/* Oscillate, spawn the selected object on the return stroke, then settle. */
void x01_OscSpawnObjOnReturn(Obj *obj) {
    Obj *part;
    u32 angle;

    switch (obj->substate2) {
    case 0:
        obj->y.w = obj->unk34;
        obj->xRef->w = obj->unk30;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->animIndex = 0;
        obj->velY = 0x340;
        /* Use scalar stores to keep each flag load after the position reset. */
        if (!obj->animIndex) {
            *(s32 *)((u8 *)obj + 0x14) = obj->unk34;
            *(s32 *)((u8 *)obj + 0x84) = 0;
            if (!D_800A5414) {
                obj->dirFlags = 4;
            } else {
                if ((obj->dirFlags >> 1) & 1) {
                    obj->animIndex = 512;
                    obj->velX = 512;
                    obj->velX2 = -16;
                } else {
                    obj->animIndex = -512;
                    obj->velX = -512;
                    obj->velX2 = 16;
                }
                obj->unkA6 = 32;
                obj->timer = 2;
            }
        }
        obj->brightness = 0;
        obj->substate2++;
        if (!g_Area) {
            Sound_PlayGetChannel(66);
        } else {
            Sound_PlayGetChannel(71);
        }
        break;
    case 1:
        if (!obj->scriptControl) {
            obj->substate2++;
            break;
        }
        if ((obj->dirFlags >> 1) != 2 && x01_OscXPosHalveSwing(obj)) {
            obj->dirFlags = 4;
        }
        angle = (obj->unk88 >> 8) & 255;
        if (angle > 128) {
            obj->y.w += D_8007DB88[angle] * (obj->velY - 256) >> 4;
        } else {
            obj->y.w += D_8007DB88[angle] * obj->velY >> 4;
        }
        obj->unk88 += 0x280;
        angle = (u32)obj->unk88 >> 8;
        if (!(angle & 255)) {
            *(s32 *)((u8 *)obj + 0x14) = obj->unk34;
            if (!g_Area) {
                Sound_PlayGetChannel(67);
            } else {
                Sound_PlayGetChannel(72);
            }
        }
        break;
    case 2:
        obj->unk88 = 0;
        obj->velY = (obj->unk34 - obj->child->y.w) / 15 >> 8;
        obj->velX2 = ((obj->unk30 - obj->xRef->w) >> 8) / 64;
        obj->animIndex = 0;
        obj->active = 2;
        obj->substate2++;
        break;
    case 3:
        obj->y.w -= D_8007DB88[(obj->unk88 >> 8) & 255] * obj->velY >> 4;
        if (obj->scriptControl) {
            obj->y.w -= D_8007DB88[(obj->unk88 >> 8) & 255] * obj->velY >> 4;
        }
        obj->xRef->w += obj->velX2 << 8;
        obj->unk88 += 512;
        if (((obj->unk88 >> 8) & 255) > obj->animStartFrame) {
            switch (obj->variant) {
            case 1:
                if (!obj->health) {
                    part = Stage_SpawnFlaggedEntry(D_8013B7AC);
                    if (!part) {
                        obj->health = 1;
                        break;
                    }
                    part->active = 5;
                    part->depth = 3;
                    part->dirFlags = 0;
                    part->xRef->w = obj->xRef->w;
                    part->y.w = obj->y.w;
                    part->xRef2->w = obj->xRef2->w;
                    obj->health = 1;
                    x01_SpawnFallingBlinkEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i);
                    obj->brightness = 1;
                    if (!g_Area) {
                        Sound_PlayGetChannel(68);
                    } else {
                        Sound_PlayGetChannel(73);
                    }
                }
                break;
            case 0:
                break;
            case 3:
            case 4:
                if (!obj->health) {
                    obj->parent = x01_SpawnNumberedStageActor(0, 0, obj->variant, obj->x.h.i, obj->y.h.i, obj->z.h.i);
                    obj->health = 1;
                    if (obj->parent) {
                        x01_SpawnFallingBlinkEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i);
                        obj->brightness = 1;
                        if (!g_Area) {
                            Sound_PlayGetChannel(68);
                        } else {
                            Sound_PlayGetChannel(73);
                        }
                    }
                }
                break;
            }
        }
        if (((obj->unk88 >> 8) & 255) > 64) {
            if (!obj->brightness) {
                x01_SpawnFallingBlinkEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i);
                obj->brightness = 1;
                if (!g_Area) {
                    Sound_PlayGetChannel(68);
                } else {
                    Sound_PlayGetChannel(73);
                }
            }
            obj->active = 1;
            obj->velX = 0;
            obj->velX2 = 0;
            obj->animIndex = 0;
            obj->unk84 = 0;
            obj->xRef->w = obj->unk30;
            if (obj->y.w >= obj->unk34) {
                obj->substate2++;
                obj->y.w = obj->unk34;
                obj->xRef->w = obj->unk30;
                obj->velX = 0;
                obj->velY = 0;
                obj->velX2 = 0;
                obj->velY2 = 0;
                obj->unk84 = 0;
                obj->unk88 = 0;
                obj->animIndex = 0;
                obj->velY = 512;
            }
        }
        break;
    case 4:
        obj->unk88 += 1024;
        if ((obj->unk88 >> 8) & 128) {
            obj->substate2++;
        } else {
            obj->y.w -= D_8007DB88[(obj->unk88 >> 8) & 255] * obj->velY >> 4;
            if (obj->unk69) {
                obj->unk69 = 0;
            }
            if (obj->scriptControl) {
                obj->substate2 = 0;
            }
        }
        break;
    case 5:
        obj->y.w = obj->unk34;
        obj->xRef->w = obj->unk30;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->animIndex = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->onFlaggedCell = 0;
        break;
    }
}

/* Choose the strip width and animation from the parent angle and movement phase. */
void x01_ChooseStripWidthAnimParent(Obj *obj) {
    s32 angle;

    switch (obj->substate2) {
    case 0:
        *(s16 *)&obj->unkAC = 0;
        obj->substate2++;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent;
            s16 dx, dy;

            parent = obj->parent;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->xRef->h.i - obj->xRef->h.i;
            if (D_1F8001C8 & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->unk6C;
                v[1].z = dx + obj->unk6E;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->unk6C;
                v[1].x = dx + obj->unk6E;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 1:
        obj->unk88 = obj->parent->unk88;
        angle = (obj->unk88 >> 8) & 255;
        if (angle < 96) {
            obj->unk6C = 3;
            obj->unk6E = 3;
        } else if (angle < 160) {
            obj->unk6C = 4;
            obj->unk6E = 3;
        } else {
            obj->unk6C = 4;
            obj->unk6E = 4;
        }
        /* fall through */
    case 2:
        *(s16 *)&obj->unkAC = 0;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 3:
        obj->unk6C = 4;
        obj->unk6E = 4;
        *(s16 *)&obj->unkAC = 3;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 4:
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 5:
        *(s16 *)&obj->unkAC = 0;
        break;
    }
    obj->anim = D_8013D934[*(s16 *)&obj->unkAC];
}

/* Swing around the saved position and damp the motion each cycle. */
void x01_SwingDampAroundSavedPos(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->y.w = obj->unk34;
        obj->xRef->w = obj->unk30;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->animIndex = 0;
        if (obj->unk9A) {
            if ((obj->dirFlags >> 1) & 1) {
                obj->animIndex = 768;
                obj->velX = 768;
                obj->velX2 = -24;
            } else {
                obj->animIndex = -768;
                obj->velX = -768;
                obj->velX2 = 24;
            }
            obj->timer = 3;
        } else {
            if ((obj->dirFlags >> 1) & 1) {
                obj->animIndex = 512;
                obj->velX = 512;
                obj->velX2 = -16;
            } else {
                obj->animIndex = -512;
                obj->velX = -512;
                obj->velX2 = 16;
            }
            obj->timer = 2;
        }
        obj->unkA6 = 64;
        obj->onFlaggedCell = 0;
        obj->substate2++;
        break;
    case 1:
        obj->xRef->w = obj->unk30 + g_SinTable[(obj->unk84 >> 8) & 255] * (s8)obj->unkA6 * 16;
        obj->y.w = obj->unk34 - (s8)obj->unkA6 * 65536 +
                   D_8007DB88[(obj->unk84 >> 8) & 255] * (s8)obj->unkA6 * 16;
        obj->unk84 += obj->velX;
        obj->velX += obj->velX2;
        if (obj->velX == obj->animIndex) {
            if (--obj->timer == -1) {
                obj->substate2++;
                break;
            }
            obj->velX2 *= -1;
            obj->velX /= 2;
            obj->animIndex /= 2;
            obj->velX2 /= 2;
        } else if (obj->velX == -obj->animIndex) {
            obj->velX2 *= -1;
        }
        if (obj->scriptControl) {
            obj->substate = 1;
            obj->substate2 = 1;
            obj->velY = 832;
            obj->unk88 = 0;
            obj->unkA6 = 32;
            obj->brightness = 0;
            if (!g_GameState.area) {
                Sound_PlayGetChannel(66);
            } else {
                Sound_PlayGetChannel(71);
            }
        }
        if (obj->onFlaggedCell) {
            obj->substate2 = 0;
        }
        break;
    case 2:
        obj->substate = 0;
        obj->substate2 = 0;
        obj->y.w = obj->unk34;
        obj->xRef->w = obj->unk30;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->animIndex = 0;
        break;
    }
}

/* Initialize the strip once, then update its far end. */
void x01_InitStripUpdateFarEnd(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent;
            s16 dx, dy;

            obj->anim = D_8013D934[0];
            parent = obj->parent;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->xRef->h.i - obj->xRef->h.i;
            if (D_1F8001C8 & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->unk6C;
                v[1].z = dx + obj->unk6E;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->unk6C;
                v[1].x = dx + obj->unk6E;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 1:
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 2:
        break;
    }
}

/* Move through a vertical arc and return to the saved position. */
void x01_MoveVertArcReturnPos(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        obj->y.w = obj->unk34;
        obj->xRef->w = obj->unk30;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->animIndex = 0;
        obj->velY = 512;
        break;
    case 1:
        obj->unk88 += 4;
        if (obj->unk88 & 128) {
            obj->substate2++;
        } else {
            obj->y.w -= (D_8007DB88[obj->unk88 & 255] * obj->velY) >> 4;
        }
        break;
    case 2:
        obj->substate = 0;
        obj->substate2 = 0;
        obj->y.w = obj->unk34;
        obj->xRef->w = obj->unk30;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->animIndex = 0;
        break;
    }
}

/* Update the strip and select its animation from the current state. */
void x01_UpdateStripSelectAnimState(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        *(s16 *)&obj->unkAC = 3;
        obj->substate2++;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent;
            s16 dx, dy;

            parent = obj->parent;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->xRef->h.i - obj->xRef->h.i;
            if (D_1F8001C8 & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->unk6C;
                v[1].z = dx + obj->unk6E;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->unk6C;
                v[1].x = dx + obj->unk6E;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 1:
        *(s16 *)&obj->unkAC = 3;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 2:
        *(s16 *)&obj->unkAC = 0;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    }
    obj->anim = D_8013D934[*(s16 *)&obj->unkAC];
}

/* Apply one cycle of vertical motion, stopping early on contact. */
void x01_ApplyOneCycleVertMotion(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->y.w = obj->unk34;
        obj->xRef->w = obj->unk30;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->animIndex = 0;
        obj->velY = 512;
        obj->velY2 = -128;
        obj->timer = 0;
        obj->substate2++;
        break;
    case 1:
        if (obj->timer > 0) {
            obj->substate2 = 2;
            break;
        }
        obj->unk88 += 4;
        if (!(obj->unk88 & 255)) {
            obj->velY += obj->velY2;
            obj->y.w = obj->unk34;
            obj->timer++;
        }
        obj->y.w += (D_8007DB88[obj->unk88 & 255] * obj->velY) >> 4;
        if (obj->scriptControl == 1) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->y.w = obj->unk34;
        obj->xRef->w = obj->unk30;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->animIndex = 0;
        obj->timer = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Clear the animation index when starting this strip. */
void x01_ClearAnimIdxStartingStrip(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        *(s16 *)&obj->unkAC = 0;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent;
            s16 dx, dy;

            obj->anim = D_8013D934[0];
            parent = obj->parent;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->xRef->h.i - obj->xRef->h.i;
            if (D_1F8001C8 & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->unk6C;
                v[1].z = dx + obj->unk6E;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->unk6C;
                v[1].x = dx + obj->unk6E;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 1:
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 2:
        break;
    }
}

/* Rotate the linked pair near the camera and reset once both parts leave view. */
void x01_RotLinkedPairNearCam(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        switch (g_Area) {
        case 0:
        case 1:
            obj->substate2++;
            break;
        case 2:
            obj->unk88 = 2048;
            obj->substate2 = 4;
            break;
        }
        break;
    case 1:
        if (D_1F80016E >= -320 && (u32)((u16)sp_CameraX - 2851) < 149) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->unk88 = (obj->unk88 + 8) & 0xFFF;
        if (obj->unk88 >= 1536) {
            obj->substate2++;
        }
        break;
    case 3:
        if (!obj->inView && !obj->child->inView) {
            obj->unk88 = 0;
            obj->substate2 = 1;
        }
        break;
    case 4:
        break;
    }
}

/* Rotate each subtype according to area, progress and parent state. */
void x01_RotSubtypeAreaProgParent(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->rot = 0;
#ifndef VERSION_JP
        if (!obj->subtype) {
            obj->brightness = obj->depth;
        }
#endif
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->subtype) {
        case 0:
            switch (obj->substate2) {
            case 0:
                if (!D_8009C11D) {
                    obj->substate2 = 3;
                } else if (D_1F80016E >= -320 && (u16)(obj->xRef->h.i - sp_CameraX + 64) < 128) {
                    obj->substate2++;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 16) & 0xFFF;
                if (obj->unk88 <= 0xC00) {
                    obj->substate2++;
                }
                break;
            case 2:
                if (!obj->inView) {
                    obj->unk88 = 0;
                    obj->substate2 = 0;
                }
                break;
            }
#ifndef VERSION_JP
            obj->depth = obj->brightness - 4;
#endif
            break;
        case 1:
            x01_RotLinkedPairNearCam(obj);
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                switch (g_Area) {
                case 0:
                case 1:
                    obj->substate2++;
                    break;
                case 2:
                    obj->unk88 = 0x800;
                    obj->substate2 = 4;
                    break;
                }
                break;
            case 1:
                obj->substate2 = obj->parent->substate2;
                break;
            case 2:
                obj->unk88 = (obj->unk88 - 8) & 0xFFF;
                if (obj->unk88 <= 0xA00) {
                    obj->substate2++;
                }
                break;
            case 3:
                if (!obj->inView && !obj->parent->inView) {
                    obj->unk88 = 0;
                    obj->substate2 = 1;
                }
                break;
            case 4:
                break;
            }
            break;
        case 3:
            switch (obj->substate2) {
            case 0:
                if (D_8009C0FE != 2 && D_8009C10A) {
                    obj->substate2++;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 24) & 0xFFF;
                if (obj->unk88 <= 0xA00) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
            break;
        case 4:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 24) & 0xFFF;
                if (obj->unk88 >= 0x600) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
            break;
        case 5:
            switch (obj->substate2) {
            case 0:
                if (D_8009C0FE != 4 && D_8009C10A) {
                    obj->substate2++;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 24) & 0xFFF;
                if (obj->unk88 >= 0x600) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
            break;
        case 6:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 24) & 0xFFF;
                if (obj->unk88 <= 0xA00) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern u16 D_8013B7BC, D_8013B7BE, D_8013B7C0, D_8013B7C2;


/* Initialize collision bounds and update the sprite while its progress flags permit. */
void x01_InitCollBoundsUpdateSprite(u8 *obj) {
    u8 state = obj[4];
    s16 left;
    s16 top;
    u16 height;

    switch (state) {
    case 0:
        left = -D_8013B7BC;
        *(s16 *)(obj + 0x6C) = left;
        *(s16 *)(obj + 0x6E) = left + D_8013B7BE;
        top = -D_8013B7C0;
        *(s16 *)(obj + 0x70) = top;
        height = D_8013B7C2;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        *(s16 *)(obj + 0x72) = top + height;
        if (D_8009C1B0 != 0) {
            goto close;
        }
        obj[4] = 1;
        break;
    case 1:
        if (D_8009C3E9 >= 4) {
        close:
            obj[4] = 3;
        } else {
#ifdef VERSION_JP
            Obj_DispatchIfVisibleMargin((Obj *)obj, 0x5C);
#else
            Obj_DispatchIfVisibleMargin((Obj *)obj, 0x92);
#endif
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        Actor_FreeProp((Obj *)obj);
        break;
    }
}

/* Set subtype bounds, update the object, or release it. */
void x01_SetSubtypeBoundsUpdateObj(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u8 subtype = obj->subtype;

        obj->state = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->rot = 0;
        if (subtype == 0) {
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 68;
            obj->unk72 = 96;
        } else {
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 0;
            obj->unk72 = 80;
        }
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Accelerate the rotation on contact and update the offset position. */
void x01_AccelRotOnContactUpdate(Obj *obj) {
    s32 offset;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->unk6C = 10;
        obj->unk70 = 10;
        obj->unk6E = 20;
        obj->unk72 = 20;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            obj->substate++;
            obj->animSelect = 0;
            obj->rot = 0;
            obj->unk69 = 0;
            /* fall through */
        case 1:
            if (Obj_DispatchIfVisibleX(obj, 96)) {
                if (obj->unk69) {
                    if (!obj->animSelect) {
                        Sound_PlayGetChannel(75);
                    }
                    if (obj->rot > -112) {
                        obj->rot -= obj->animSelect >> 8;
                        obj->animSelect += 16;
                    }
                }
#ifdef VERSION_JP
                offset = Math_CosScale2(((obj->rot >> 4) + 64) & 255, 410);
#else
                offset = Math_CosScale2(((obj->rot >> 4) + 64) & 255, 410) + 16;
#endif
                obj->unk30 = obj->xRef->h.i + offset;
                /* Store Y before reading the player depth. */
                *(s32 *)((u8 *)obj + 0x34) = obj->y.h.i + Math_SinTableScale(((obj->rot >> 4) + 64) & 255, 410);
                obj->unk38 = D_800A53DC[1];
            }
            if (D_800A53D8[1] < 1340) {
                obj->substate++;
            }
            break;
        case 2:
            if (Obj_DispatchIfVisibleX(obj, 36)) {
                obj->substate = 0;
            }
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

typedef struct SwingPoint {
    s16 x, y, z;
    s16 centerX, centerY, centerZ;
    s16 radius;
    s16 count, span;
    s16 tilt;
    s16 unk14, amplitude;
    s16 minAngle, angle, maxAngle;
    s16 speed, unk20;
} SwingPoint;

extern SwingPoint D_800A37D8[], D_800A37FA[];

typedef struct SwingSample {
    s16 step, count, index, activeIndex, pivot;
    s16 x, y, z;
} SwingSample;

extern s16 D_800A37F2[][17];
extern SwingPoint D_8013B7D0[];
/* The split names individual fields in the array of 34-byte swing points. */
extern s16 D_800A37E6[][17], D_800A37E4[][17], D_800A37E2[][17];
extern s16 D_800A37DC[][17], D_800A37E0[][17], D_800A37DA[][17];
extern s16 D_800A37DE[][17], D_800A37F6[][17], D_800A384C;
extern SwingSample D_800A5820;
/* Keep the active index store ahead of the child lookup. */
extern struct { s16 index; } D_800A5826;
extern u8 D_8013B7C8[];

void x01_ComputePosArcTwoSwing(SwingSample *sample);
void x01_AdvancePtAngleRemainsLimit(Obj *obj);

/* Build a linked path across the swing points and carry the player on contact. */
void x01_BuildLinkedPathSwingPts(Obj *obj) {
    Obj *part;
    Obj *prev;
    Obj *extra;
    SwingSample *sample;
    s32 i, j;
    s16 dy;
    SVec2 start, end;

    switch (obj->state) {
    case 0:
        for (i = 0; i < 6; i++) {
            D_800A37D8[i] = D_8013B7D0[i];
        }
        sample = &D_800A5820;
        obj->unkA5 = 16;
        obj->unkA6 = 8;
        if (!obj->parent) {
            prev = obj;
            for (j = 0; j < 6; j++) {
                D_800A37DC[j][0] = D_800A37E2[j][0];
                D_800A37DA[j][0] = D_800A37E0[j][0] - Math_CosScale((u8)D_800A37F2[j][0], D_800A37E4[j][0]);
                D_800A37D8[j].x = D_800A37DE[j][0] + Math_SinScale((u8)D_800A37F2[j][0], D_800A37E4[j][0]);
                for (i = 0; i < D_800A37E6[j][0]; i++) {
                    if (i == 0 && j == 0) {
                        obj->unkA = 17;
                        obj->variant = 0;
                        obj->depth = 0;
                        obj->active = 2;
                        sample->step = 0;
                        sample->count = D_800A37D8[0].count;
                        sample->index = 0;
                        sample->activeIndex = -1;
                        sample->pivot = 0;
                        x01_ComputePosArcTwoSwing(sample);
                        obj->x.w = (D_800A37D8[0].z + sample->z) << 16;
                        obj->y.w = (D_800A37D8[0].y + sample->y) << 16;
                        obj->z.w = (D_800A37D8[0].x + sample->x) << 16;
                        obj->animSelect = D_800A37D8[0].y + sample->y;
                        obj->unkB6 = D_800A37D8[0].y + sample->y;
                        obj->unkB8 = 0;
                        obj->unkBA = 0;
                        *(u16 *)&obj->unkC2 = 0xFFFF;
                    } else {
                        part = Actor_AllocProp();
                        if (part) {
                            s32 data = *(s32 *)((u8 *)obj + 0xA0);
                            part->dispatchList = 4;
                            part->active = 1;
                            part->type = OBJ_PROP_X01_SWING_PATH;
                            part->unkA4 = 0;
                            part->brightness = 0;
                            part->subtype = j;
                            part->variant = i;
                            part->dirFlags = 0;
                            part->unkA = 17;
                            part->depth = 0;
                            *(s32 *)((u8 *)part + 0xA0) = data;
                            sample->step = i;
                            sample->count = D_800A37E6[j][0];
                            sample->index = j;
                            sample->activeIndex = -1;
                            sample->pivot = 0;
                            x01_ComputePosArcTwoSwing(sample);
                            part->x.w = (D_800A37DC[j][0] + sample->z) << 16;
                            part->y.w = (D_800A37DA[j][0] + sample->y) << 16;
                            part->z.w = (D_800A37D8[j].x + sample->x) << 16;
                            part->parent = prev;
                            prev->child = part;
                            prev = part;
                            part->animSelect = D_800A37DA[j][0] + sample->y;
                            part->unkB6 = D_800A37DA[j][0] + sample->y;
                            part->unkB8 = 0;
                            part->unkBA = 0;
                            *(s16 *)part->padBC = part->x.h.i;
                            *(s16 *)&part->unkBE = part->y.h.i;
                            *(s16 *)((u8 *)part + 0xC0) = part->z.h.i;
                        }
                        /* The original assumes the last allocation succeeded here. */
                        if (j == 3 && i == D_800A384C - 1) {
                            extra = Stage_SpawnFlaggedEntry(D_8013B7C8);
                            if (extra) {
                                extra->active = 1;
                                extra->x.w = part->x.w;
                                extra->y.w = part->y.w;
                                extra->z.w = part->z.w;
                                extra->parent = part;
                            }
                        }
                    }
                }
            }
            part->child = NULL;
        }
        obj->state++;
        break;
    case 1:
        sample = &D_800A5820;
        if (!obj->parent) {
            D_800A5826.index = -1;
            for (part = obj->child; part; part = part->child) {
                if ((part->unk69 || (part->subtype >= 4 && D_800A53D8[1] >= 1456)) &&
                    part->variant >= 3 && D_800A37E6[part->subtype][0] - part->variant >= 4) {
                    sample->activeIndex = part->subtype;
                    if (sample->activeIndex != *(u16 *)&obj->unkC2) {
                        s32 k;
                        for (k = 5 * sizeof(SwingPoint); k >= 0; k -= sizeof(SwingPoint)) {
                            *(s16 *)((u8 *)D_800A37F6 + k) = 1;
                        }
                    }
                    sample->pivot = part->variant;
                    x01_AdvancePtAngleRemainsLimit(part);
                    break;
                }
            }
            *(u16 *)&obj->unkC2 = sample->activeIndex;
        }
#ifdef VERSION_JP
        if (Obj_DispatchIfVisible(obj)) {
#else
        Obj_DispatchIfVisibleX(obj, 160);
        if (obj->inView) {
            if (!Obj_IsVisible(obj)) {
                obj->inView = 0;
            }
            if (obj->inView) {
#endif
                sample->step = obj->variant;
                sample->count = D_800A37E6[obj->subtype][0];
                sample->index = obj->subtype;
                x01_ComputePosArcTwoSwing(sample);
                obj->unkB6 = D_800A37DA[obj->subtype][0] + sample->y;
                if (obj->animSelect != obj->unkB6) {
                    obj->animSelect += (obj->unkB6 - obj->animSelect) >> 2;
                }
                obj->xRef->w = (D_800A37D8[obj->subtype].x + sample->x) << 16;
                obj->y.w = obj->animSelect << 16;
                /* Reuse the loop counter to keep the X delta across the sound call. */
                i = (u16)obj->xRef->h.i - *(u16 *)obj->padBC;
                dy = obj->y.h.i - *(s16 *)&obj->unkBE;
                *(s16 *)obj->padBC = obj->xRef->h.i;
                *(s16 *)&obj->unkBE = obj->y.h.i;
                if (sample->activeIndex != -1 && obj->subtype == sample->activeIndex) {
                    if (obj->unk69) {
                        if (!*(u16 *)&obj->unkB8) {
                            (*(u16 *)&obj->unkB8)++;
                            if (!obj->unkBA) {
                                Sound_PlayGetChannel(77);
                            } else {
                                Sound_PlayGetChannel(78);
                            }
                            obj->unkBA ^= 1;
                        }
                        if (!D_800A5434) {
                            /* The X store must precede the Y load. */
                            *(s16 *)((u8 *)D_800A53D8 + 2) += i;
                            g_PlayerY += dy;
                        }
                        obj->unk69 = 0;
                    } else {
                        obj->unkB8 = 0;
                    }
                }
                start.x = obj->xRef->h.i;
                start.y = obj->y.h.i;
                part = obj->child;
                if (part) {
                    end.x = part->xRef->h.i;
                    end.y = part->y.h.i;
                } else {
                    end.x = obj->xRef->h.i + 16;
                    end.y = obj->y.h.i;
                }
                obj->rot = Math_AngleBetween(start, end) << 4;
                obj->unk30 = end.x;
                obj->unk34 = end.y;
                obj->unk6C = 0;
                obj->unk70 = start.y - end.y;
                if (obj->unk70 < 0) {
                    obj->unk70 = 0;
                }
                obj->unk6E = end.x - start.x;
                obj->unk72 = end.y - start.y + 12;
                if (obj->unk72 < 12) {
                    obj->unk72 = obj->unk70 + 12;
                }
            }
#ifndef VERSION_JP
        }
#endif
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Compute a position along the arc between two swing points. */
void x01_ComputePosArcTwoSwing(SwingSample *sample) {
    SwingPoint *point = &D_800A37D8[sample->index];
    s32 step = sample->step;
    s32 scale = (sample->count - step) * point->unk20 / sample->count;
    s16 xDelta = sample->step * point->span / sample->count;
    s16 yDelta = sample->step * point->span * (100 - scale) / 100 / sample->count;
    s16 dy = (D_800A37D8 + 1)[sample->index].y - point->y;
    s16 dx = (D_800A37D8 + 1)[sample->index].x - point->x;
    s16 angle = (2048 - point->span) / 2;
    s16 offset;
    s16 phase;
    s16 xAngle = angle + xDelta;
    s16 yAngle = angle + yDelta;

    dx = (dx << 12) / rcos(angle);
    sample->x = (rcos(angle) - rcos(xAngle)) * (dx / 2) / 4096;
    offset = -((rsin(angle) - rsin(yAngle)) * (dx / 2) / 4096);
    if (sample->activeIndex == sample->index) {
        if (sample->step < sample->pivot) {
            phase = (sample->step - sample->pivot) * 64 / sample->pivot;
        } else {
            phase = (sample->step - sample->pivot) * 64 / (sample->count - sample->pivot);
        }
        offset += Math_CosScale2(phase & 255, point->amplitude);
    }
    sample->y = sample->step * dy / sample->count + offset * point->tilt / 100;
    sample->z = 0;
}

/* Negate the selected table angle and wrap it to 12 bits. */
s32 x01_NegateTableAngle(s32 index) {
    return -D_800A37F2[index][0] & 0xFFF;
}

/* Advance each point while its angle remains within the corresponding limit. */
void x01_AdvancePtAngleRemainsLimit(Obj *obj) {
    SwingPoint *point = &D_800A37D8[obj->subtype];

    if (point->angle < point->maxAngle) {
        if (point->speed == 1) {
            Sound_PlayGetChannel(75);
        }
        if (point->speed < 32) {
            point->speed++;
        }
        point->angle += point->speed >> 2;
        point->y = point->centerY - rcos(point->angle) * point->radius / 4096;
        point->x = point->centerX + rsin(point->angle) * point->radius / 4096;
        point->tilt = (point->angle - 4096) / 2 + 100;
    }
    point = &D_800A37FA[obj->subtype];
    if (point->angle > point->minAngle) {
        if (point->speed == 1) {
            Sound_PlayGetChannel(76);
        }
        if (point->speed < 32) {
            point->speed++;
        }
        point->angle -= point->speed >> 2;
        point->y = point->centerY - rcos(point->angle) * point->radius / 4096;
        point->x = point->centerX + rsin(point->angle) * point->radius / 4096;
        point->tilt = (point->angle - 4096) / 2 + 100;
    }
}

extern void *D_8013DA3C[];

/* Build a vertical chain of nineteen objects and link each to its neighbors. */
void x01_BuildVertChainNineteenObjs(Obj *obj) {
    Obj *parts[19];
    Obj *prev;
    Obj *part;
    s32 i;

    switch (obj->state) {
    case 0:
        if (!obj->subtype) {
            parts[0] = obj;
            for (i = 1; i < 19; i++) {
                prev = Actor_AllocProp();
                if (!prev) {
                    break;
                }
                parts[i] = prev;
            }
            /* The original sorts all entries even on an early allocation failure. */
            Sort_U32Insertion(19, (u32 *)parts);
            obj = parts[0];
            obj->unk6C = 4;
            obj->unk6E = 8;
            obj->unk70 = 10;
            obj->unk72 = 20;
            obj->unk1E = 10;
            obj->unkD = 0;
            obj->model = D_1F8002D4[0];
            obj->variant = 0;
            obj->anim = D_8013DA3C[0];
            *(s16 *)&obj->unkAC = 0;
            obj->rot = 0;
            obj->state++;
            prev = obj;
            for (i = 1; i < 19; i++) {
                part = parts[i];
                part->active = 1;
                part->type = 16;
                part->dirFlags = 1;
                part->subtype = 1;
                *(s16 *)&part->unkAC = i;
                part->variant = i % 4;
                part->unkA = prev->unkA;
                part->model = D_1F8002D4[0];
                part->anim = D_8013DA3C[obj->variant];
                part->unk1E = prev->unk1E;
                part->unk6C = 4;
                part->unk6E = 8;
                part->unk70 = 10;
                part->unk72 = 20;
                part->unkD = 0;
                part->rot = 0;
                part->unk30 = 0;
                part->unk34 = 16 << 16;
                part->unk38 = 0;
                part->xRef->w = prev->xRef->w + part->unk30;
                part->y.w = prev->y.w + part->unk34;
                part->xRef2->w = prev->xRef2->w + part->unk38;
                part->parent = prev;
                prev->child = part;
                prev = part;
            }
            part->child = NULL;
        } else {
            obj->state++;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern u8 D_8009BCDD, D_8009C1A8;
/* This alias of g_GameState.unk75A keeps the two first-visit stores distinct. */
extern u8 D_8009C3FA[];

/* Start an interaction and remember whether the selected event has run. */
void x01_StartInteractRememberEventRun(Obj *obj) {
    u8 state = obj->state;
    u8 step;

    switch (state) {
    case 0:
        if (D_8009C122 < 2) {
            obj->state = 2;
            break;
        }
        obj->x.w = 4178 << 16;
        obj->y.w = -1773 * 65536;
        obj->z.w = 1344 << 16;
#ifdef VERSION_JP
        obj->active = 2;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->rot = 0;
        obj->unk69 = 0;
#else
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 24;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->rot = 0;
        obj->active = 1;
        obj->unk69 = 0;
#endif
        obj->state++;
        if (obj->subtype == 1) {
            obj->substate = 1;
        } else {
            obj->substate = 0;
        }
        obj->substate2 = 0;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        step = obj->substate;
        switch (step) {
        case 0:
#ifdef VERSION_JP
            if (obj->unk69) {
#else
            if (D_8009C618 == 1 && obj->unk69 && (sp_PadPressed & 16)) {
#endif
                obj->substate = step + 1;
                obj->substate2 = 0;
                obj->unk69 = 0;
            }
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                Seq_PrepareStage(1);
#ifdef VERSION_JP
                D_800A539C = 5;
                D_800A539D = 98;
                D_8009BCA7 = 1;
                D_8009BCDD = 3;
#else
                D_8009BCA7 = 1;
                D_8009BCDD = 3;
#endif
                obj->substate2++;
                /* fall through */
            case 1:
                if (D_8009BCDD == 1) {
                    Sound_StopAll();
                    D_1F8001CC = 1;
#ifdef VERSION_JP
                    if (D_8009C1A8) {
                        D_1F8001CD = 8;
                    } else {
                        D_1F8001CD = 5;
                    }
#else
                    if (D_8009C1A8) {
                        D_1F8001CD = 8;
                        if (!g_GameState.unk75A[1]) {
                            D_1F8003D0 = 0;
                            D_8009C3FA[1] = 1;
                        } else {
                            D_1F8003D0 = 1;
                        }
                    } else {
                        D_1F8001CD = 5;
                        if (!g_GameState.unk75A[0]) {
                            D_1F8003D0 = 0;
                            D_8009C3FA[0] = 1;
                        } else {
                            D_1F8003D0 = 1;
                        }
                    }
#endif
                    D_1F8001C6 = 2;
                    Thread_Open(1, Movie_Thread);
                    obj->substate++;
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                D_8009BCDD = 4;
                Seq_StartStageDefault();
                obj->substate2++;
                /* fall through */
            case 1:
                if (!D_8009BCDD) {
                    D_800A544A = 0;
#ifdef VERSION_JP
                    D_800A539C = 1;
                    D_800A539D = 0;
                    D_800A539E = 0;
#endif
                    D_8009BCA7 = 0;
                    Audio_InvalidateAndRestart(22, 0);
                    obj->substate = 0;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* The wider variant uses only the signed low byte of the initial facing. */
void x01_WiderVariantUsesSignedLow(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        obj->unk6C = 118;
        obj->unk6E = 238;
        obj->unk70 = 4;
        obj->unk72 = 8;
        obj->unkA = 17;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->rot = 0;
        obj->unk7A = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->unk38 = (s8)obj->dirFlags * 4096;
        obj->dirFlags = 2;
        obj->unk69 = 0;
        obj->state++;
        break;
    case 1:
        obj->unk6C = 118;
        obj->unk6E = 236;
        obj->unk70 = 4;
        obj->unk72 = 8;
        obj->unkA = 17;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->rot = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->unk38 = obj->dirFlags * 4096;
        obj->dirFlags = 2;
        obj->unk69 = 0;
        obj->state++;
        break;
    }
}

/* Tilt under contact, then slow to a stop when the center is unloaded. */
void x01_TiltContactSlowStopCenter(Obj *obj) {
    s16 speed;

    obj->dirFlags = 2;
    if (obj->unk69) {
        obj->unk69 = 0;
        if ((u16)(obj->velX2 + 8) < 16) {
            obj->dirFlags = 2;
        } else {
            obj->dirFlags = 0;
            if (obj->velX2 < 0) {
                obj->dirFlags = 1;
            }
        }
    }
    switch (obj->dirFlags) {
    case 0:
        speed = obj->velX - 10;
        obj->velX = speed - (obj->velX2 >> 1);
        if (obj->velX < -1536) {
            obj->velX = -1536;
        }
        break;
    case 1:
        speed = obj->velX + 10;
        obj->velX = speed - (obj->velX2 >> 1);
        if (obj->velX > 1536) {
            obj->velX = 1536;
        }
        break;
    case 2:
        if (obj->velX) {
            if (obj->velX > 0) {
                obj->velX -= 16;
                if (obj->velX < 0) {
                    obj->velX = 0;
                }
            } else {
                obj->velX += 16;
                if (obj->velX > 0) {
                    obj->velX = 0;
                }
            }
        }
        break;
    }
    switch (obj->subtype) {
    case 0:
        if (obj->velX > 0) {
            obj->unk38 += obj->velX;
            if (obj->unk38 > 0x38E00) {
                obj->unk38 = 0x38E00;
                obj->velX = 0;
            }
        } else {
            obj->unk38 += obj->velX;
            if (obj->unk38 < -0x38E00) {
                obj->unk38 = -0x38E00;
                obj->velX = 0;
            }
        }
        break;
    case 1:
        if (obj->velX > 0) {
            obj->unk38 += obj->velX;
            if (obj->unk38 > 0x80000) {
                obj->unk38 = 0x80000;
                obj->velX = 0;
            }
        } else {
            obj->unk38 += obj->velX;
            if (obj->unk38 < 0) {
                obj->unk38 = 0;
                obj->velX = 0;
            }
        }
        break;
    }
    obj->rot = (obj->unk38 >> 8) & 4095;
}

extern struct SpawnDesc D_8013B89C;

/* Initialize the wide object and advance its rotation during the event. */
void x01_InitWideObjAdvanceRot(Obj *obj) {
    Fix32 position[3];
    u8 state = obj->state;

    switch (state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            obj->unk6C = 118;
            obj->unk6E = 238;
            obj->unk70 = 4;
            obj->unk72 = 8;
            obj->unkA = 17;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->rot = 0;
            obj->unk7A = 0;
            obj->velX = 0;
            obj->velY = 0;
            obj->velX2 = 0;
            obj->unk38 = (s8)obj->dirFlags * 4096;
            obj->dirFlags = 2;
            obj->unk69 = 0;
            obj->state++;
            break;
        case 1:
            obj->unk6C = 118;
            obj->unk6E = 236;
            obj->unk70 = 4;
            obj->unk72 = 8;
            obj->unkA = 17;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->rot = 0;
            obj->velX = 0;
            obj->velY = 0;
            obj->velX2 = 0;
            obj->unk38 = obj->dirFlags * 4096;
            obj->dirFlags = 2;
            obj->unk69 = 0;
            obj->state++;
            break;
        }
        if (obj->variant && g_GameState.unk576 == 4) {
            position[0].h.i = obj->xRef->h.i;
            position[1].h.i = obj->y.h.i - 24;
            position[2].h.i = obj->xRef2->h.i;
            Obj_SpawnFromDesc(&D_8013B89C, (s32)position, 1, 0, 0);
        }
        break;
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 120);
        if (!obj->variant) {
            if (!D_8009BCAA) {
                x01_TiltContactSlowStopCenter(obj);
            }
            break;
        }
        switch (obj->substate) {
        case 0:
            x01_TiltContactSlowStopCenter(obj);
            if (g_GameState.unk576 == 1) {
                obj->rot = 0;
                obj->velX = 0;
                obj->unk38 = 0;
                obj->unk69 = 0;
                obj->substate++;
            }
            break;
        case 1:
            if (g_GameState.unk576 >= 2) {
                obj->unk38 += 64;
                if (obj->unk38 > 910) {
                    obj->unk38 = 910;
                }
                obj->rot = obj->unk38 & 4095;
                if (obj->rot >= 512) {
                    g_GameState.unk576 = 3;
                    obj->substate++;
                }
            }
            break;
        case 2:
            obj->unk38 += 32;
            if (obj->unk38 > 910) {
                obj->unk38 = 910;
            }
            obj->rot = obj->unk38 & 4095;
            if (g_GameState.unk576 == 4) {
                obj->rot = 0;
                obj->velX = 0;
                obj->unk38 = 0;
                obj->substate = 0;
                obj->unk69 = 0;
                obj->variant = 0;
            }
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern s16 D_8013BA08[][2], D_8013BA34[], D_8013BA4C[];

/* Start a swing on contact and attenuate its rotation over 48 ticks. */
void x01_StartSwingOnContactAttenuate(Obj *obj) {
    u8 state = obj->state;
    s16 radius;
    s16 *bounds;

    switch (state) {
    case 0:
        obj->unk6C = 12;
        obj->unk6E = 24;
        bounds = D_8013BA08[obj->subtype];
        obj->unk70 = *bounds++;
        obj->unk72 = *bounds;
        obj->state++;
        obj->unk38 = D_8013BA34[obj->subtype];
        obj->unk34 = obj->y.h.i - 24;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->rot = 0;
        obj->onFlaggedCell = 0;
        obj->active = 3;
        obj->depth = 4;
        break;
    case 1:
        if (obj->unk6C > obj->unk70) {
            radius = obj->unk6C + 32;
        } else {
            radius = obj->unk70 + 32;
        }
        if (D_8009BCAA) {
            Obj_DispatchIfVisibleMargin(obj, radius);
            break;
        }
        Obj_DispatchIfVisibleMargin(obj, radius);
        if (!obj->substate) {
            if (obj->active == 1) {
                obj->active = 3;
            }
            if (!obj->child) {
                obj->active = 1;
                obj->substate++;
            }
        }
        switch (obj->substate2) {
        case 0:
            if (obj->onFlaggedCell) {
                obj->velX2 = 128;
                if (obj->dirFlags & 1) {
                    obj->velX2 = 0;
                }
                obj->onFlaggedCell = 0;
                obj->timer = 0;
                obj->substate2++;
                obj->velY2 = D_8013BA4C[0];
            }
            break;
        case 1:
            if (obj->onFlaggedCell) {
                if (obj->dirFlags & 1) {
                    if ((u8)(obj->velX2 - 64) < 128) {
                        obj->velX2 = (~obj->velX2 - 127) & 255;
                    }
                } else {
                    if ((u8)(obj->velX2 - 64) > 128) {
                        obj->velX2 = (~obj->velX2 - 127) & 255;
                    }
                }
                obj->onFlaggedCell = 0;
                obj->timer = ((obj->velX2 >> 4) & 15) - 15;
            }
            obj->velX2 = (obj->velX2 + 16) & 255;
            obj->velX = g_SinTable[obj->velX2];
            obj->rot = (obj->velX >> obj->velY2) & 4095;
            if (++obj->timer == 48) {
                obj->rot = 0;
                obj->substate2--;
            }
            if (obj->timer < 0) {
                obj->velY2 = D_8013BA4C[0];
            } else {
                obj->velY2 = D_8013BA4C[(obj->timer >> 3) & 15];
            }
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

void x01_BendStripContactPtDamp(Obj *obj, s16 offset);

/* Clear the per-entry flags, then update the object with its camera offset. */
void x01_ClearEntryFlagsUpdateObj(Obj *obj) {
    u8 *flags;
    s16 count;

    switch (obj->state) {
    case 0:
#ifdef VERSION_JP
        {
            u8 *p = *(u8 **)((u8 *)obj + 0xA0);

            p += 4;
            count = *(u16 *)p;
            p += 4;
            do {
                *(s16 *)(p + 34) = 0;
                p += 52;
            } while (--count);
        }
#else
        flags = &obj->unkA5;
        count = (*(u16 **)((u8 *)obj + 0xA0))[2];
        do {
            *flags++ = 0;
        } while (--count);
#endif
        obj->onFlaggedCell = 0;
        obj->brightness = 0;
        obj->scriptControl = 0;
        obj->velY = 0;
        obj->unk34 = 0;
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
        if (D_1F8000EE < 1200) {
            obj->inView = 1;
            ObjList4_Push(obj);
        }
        x01_BendStripContactPtDamp(obj, (s16)(sp_CameraX - obj->x.h.i) >> 4);
        obj->onFlaggedCell = 0;
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
