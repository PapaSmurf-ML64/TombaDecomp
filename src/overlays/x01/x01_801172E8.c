#include "common.h"

extern s16 x01_scoreDigitMotions[][9];
extern s16 *x01_scoreDisplayMotions[];

/* Animate the six digits and the trailing display element, then release the slot. */
void x01_ScorePopupUpdate(ScoreDisplay *o) {
    s32 i;
    ScoreDigit *digit;
    s16 *motion;

    switch (o->obj.state) {
    case 0:
        if (--o->obj.timer == 0) {
            o->obj.state++;
        }
        break;
    case 1:
        if (!Obj_DispatchIfVisible(o)) {
            o->obj.state++;
        }
        for (i = 0; i < 6; i++) {
            s32 offset = o->display.slot * sizeof(ScorePopupSlot);
            ScoreDigit *column = (ScoreDigit *)g_ScorePopupPool + i;
            digit = (ScoreDigit *)(offset + (u32)column);
            switch (digit->active) {
            case 0:
            case 6:
                break;
            case 2:
            case 3:
                if (digit->speedY <= 0) {
                    digit->accelY = 0;
                }
                if (digit->endSpeedY <= 0) {
                    digit->endAccelY = 0;
                }
                /* fall through */
            case 1:
            case 4:
            case 5:
                digit->y -= digit->speedY;
                digit->endY -= digit->endSpeedY;
                digit->speedY += digit->accelY;
                digit->endSpeedY += digit->endAccelY;
                if (--digit->delay <= 0) {
                    motion = x01_scoreDigitMotions[digit->active];
                    digit->delay = *motion++;
                    digit->speedY = *motion++;
                    digit->accelY = *motion++;
                    digit->endSpeedY = *motion++;
                    digit->endAccelY = *motion;
                    digit->active++;
                }
                break;
            }
        }
        digit = (ScoreDigit *)&g_ScorePopupPool[o->display.slot] + 6;
        switch (digit->active) {
        case 0:
            break;
        case 1:
            if (--digit->delay <= 0) {
                o->display.motion = x01_scoreDisplayMotions[o->obj.subtype];
                digit->delay = 18;
                digit->active++;
            }
            break;
        case 2:
            motion = o->display.motion;
            digit->x += motion[0];
            digit->y += motion[1];
            digit->endX -= motion[0];
            digit->endY -= motion[1];
            o->display.motion = motion + 2;
            if (--digit->delay <= 0) {
                digit->delay = 30;
                digit->active++;
            }
            break;
        case 3:
            if (--digit->delay <= 0) {
                o->obj.state = 2;
            }
            break;
        }
        break;
    case 2:
        g_ScorePopupPool[o->display.slot].active = -1;
        o->obj.state++;
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

/* Set up the visible digits in a free display slot. Probably: a score popup. */
void x01_ScorePopupInit(s32 value, s16 x, s16 y, s16 z, s16 mode) {
    ScoreDisplay *o;
    ScoreDigit *digit;
    s32 i, count;
    s16 pos, top;

    Score_Update(value);
    for (i = 7; i >= 0; i--) {
        if (g_ScorePopupPool[i].active == -1) {
            break;
        }
    }
    if (i < 0) {
        return;
    }
    o = Actor_AllocEffect();
    if (!o) {
        return;
    }
    o->obj.type = 0;
    o->obj.active = 1;
    o->obj.drawMode = 4;
    o->obj.model = sp_CommonEffectModel;
    o->obj.tpage = 21;
    o->obj.depth = 5;
    o->obj.x.w = (u32)x << 16;
    o->obj.y.w = (u32)y << 16;
    o->obj.z.w = (u32)z << 16;
    /* Keep these stores after the three coordinates. */
    *(volatile u16 *)&o->obj.animTimer = 0;
    *(volatile u16 *)&o->obj.timer = mode;
    *(volatile u16 *)&o->display.slot = i;
    o->display.digits[0] = value / 100000 % 10;
    o->display.digits[1] = value / 10000 % 10;
    o->display.digits[2] = value / 1000 % 10;
    o->display.digits[3] = value / 100 % 10;
    o->display.digits[4] = value / 10 % 10;
    o->display.digits[5] = value % 10;
    if (mode == 1) {
        o->display.mode = 0;
    } else {
        o->display.mode = 1;
    }
    if (value < 1000) {
        o->obj.subtype = 0;
    } else if (value < 10000) {
        o->obj.subtype = 1;
    } else if (value < 20000) {
        o->obj.subtype = 2;
    } else if (value < 50000) {
        o->obj.subtype = 3;
    } else {
        o->obj.subtype = 4;
    }
    o->display.clut = GetClut(528, 481);
    o->display.color = GetClut(528, 481 + o->obj.subtype);
    count = 0;
    pos = 0;
    top = 0;
    for (i = 0; i < 6; i++) {
        s32 offset = o->display.slot * sizeof(ScorePopupSlot);
        ScoreDigit *column = (ScoreDigit *)g_ScorePopupPool + i;
        digit = (ScoreDigit *)(offset + (u32)column);
        digit->active = 0;
        if (o->display.digits[i] || count) {
            digit->delay = count * 4 + 1;
            digit->active = 1;
            digit->x = pos * 100;
            digit->y = top * 100;
            digit->endX = (pos + 8) * 100;
            digit->endY = (top + 8) * 100;
            digit->speedY = 0;
            digit->accelY = 0;
            digit->endSpeedY = 0;
            digit->endAccelY = 0;
            pos += 8;
            count++;
        }
    }
    digit = (ScoreDigit *)&g_ScorePopupPool[o->display.slot] + 6;
    g_Pool214Stack[0] = g_HudDigitAnims;
    g_HudGaugeSpritePtr = g_HudGaugeSprites;
    digit->active = 1;
    digit->delay = (count << 2) | 1;
    digit->x = count * 400;
    digit->y = -3200;
    digit->endX = count * 400;
    digit->endY = -3200;
}

extern void *x01_subtypeAnims[];
void x01_AdvanceHeadingBlinkLast30(Obj *obj);

/* Start the delayed sprite, set up subtype 2 vertices and update by subtype. */
void x01_StartDelaySpriteSetUp(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (obj->timer2) {
            obj->timer2--;
            break;
        }
        obj->state++;
        obj->tpage = 11;
        obj->renderFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x01_subtypeAnims[obj->subtype];
        if (obj->subtype == 2) {
            GteSVec *vertices = (GteSVec *)&obj->animSelect;

            vertices[0].z = -2;
            vertices[0].y = 0;
            vertices[0].x = 0;
            vertices[1].z = 2;
            vertices[1].y = 0;
            vertices[1].x = 0;
            vertices[2].z = -2;
            vertices[2].y = 32;
            vertices[2].x = 0;
            vertices[3].z = 2;
            vertices[3].y = 32;
            vertices[3].x = 0;
        }
        break;
    case 1:
        switch (obj->subtype) {
        case 1:
            x01_AdvanceHeadingBlinkLast30(obj);
            break;
        case 2:
            Obj_DispatchIfVisible(obj);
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

/* Advance along the selected heading and blink during the last 30 ticks. */
void x01_AdvanceHeadingBlinkLast30(Obj *obj) {
    s32 speed = g_CosTable256[obj->rotY];

    obj->rotY++;
    speed = (speed * 2) >> 4; /* Preserve the signed table load before scaling. */

    obj->xRef->w += g_CosTable256[obj->rotX] * speed >> 4;
    obj->y.w += g_SinTable[obj->rotX] * speed >> 4;
    if (obj->timer < 30) {
        if ((sp_FrameCount + sp_LoopIdx) & 1) {
            Obj_DispatchIfVisible(obj);
        }
    } else if (!Obj_DispatchIfVisible(obj)) {
        obj->state = 3;
    }
    if (--obj->timer == -1) {
        obj->state = 3;
    }
}

/* Spawn up to 32 objects in pairs around the supplied point. */
void x01_SpawnUp32ObjsIn(s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 32; i++) {
        Obj *obj = Actor_AllocEffect();

        if (obj) {
            obj->active = 1;
            obj->type = OBJ_EFFECT_X01_DELAYED_SPRITE;
            obj->xRef->w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->xRef2->w = (u32)z << 16;
            obj->timer = 64;
            obj->subtype = 1;
            obj->variant = 0;
            obj->timer2 = (i & 1) * 8;
            if ((i >> 1) & 1) {
                obj->timer2 += 8;
            }
            obj->rotX = (i >> 1) * 16;
            obj->dirFlags = 1;
            obj->rotY = 0;
            obj->xRef->w += g_CosTable256[obj->rotX] * 32;
            obj->y.w += g_SinTable[obj->rotX] * 32;
        }
    }
}

extern void *x01_subtypeAnimsC[];

/* Set the sprite scale and rotation from the packed parameter byte. */
void x01_SetSpriteScaleRotPacked(Obj *obj) {
    u32 scale, rotation;

    switch (obj->state) {
    case 0:
        if (obj->subtype < 2) {
            obj->tpage = 8;
        } else {
            obj->tpage = 10;
        }
        obj->renderFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x01_subtypeAnimsC[obj->subtype];
        obj->state++;
        scale = *(u8 *)&obj->boxHalfW >> 4;
        if (scale < 12) {
            obj->scale = 0x1000 + scale * 1024;
        } else {
            obj->scale = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->boxHalfW & 15;
        if (rotation < 8) {
            obj->rot = rotation * 4;
        } else {
            obj->rot = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        obj->inView = 1;
        ObjList3_Push(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern s16 x01_subtypeClutX[], x01_subtypeEnabled[];
extern void **x01_subtypeAnimTables[];

/* Select the sprite and optional palette, then decode its scale and rotation. */
void x01_SelectSpritePalDecodeScale(Obj *obj) {
    u32 scale, rotation;

    switch (obj->state) {
    case 0:
        obj->tpage = 9;
        obj->renderFlags = 0;
        if (x01_subtypeEnabled[obj->subtype]) {
            obj->renderFlags = 1;
            obj->clut = GetClut(x01_subtypeClutX[obj->subtype], x01_subtypeEnabled[obj->subtype] + obj->variant);
        }
        obj->model = sp_StageSpriteModels[0];
        obj->anim = *x01_subtypeAnimTables[obj->subtype];
        obj->state++;
        scale = *(u8 *)&obj->boxHalfW >> 4;
        if (scale < 12) {
            obj->scale = 0x1000 + scale * 1024;
        } else {
            obj->scale = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->boxHalfW & 15;
        if (rotation < 8) {
            obj->rot = rotation * 4;
        } else {
            obj->rot = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        break;
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 240);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x01_actionAnimsB[];

/* Emit a series of falling sprites, then blink each near expiry. */
void x01_EmitSeriesFallingSpritesBlink(Obj *obj) {
    Obj *child;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            if (!((sp_FrameCount + sp_LoopIdx) & 1)) {
                if (--obj->timer != -1) {
                    child = Actor_AllocEffect();
                    if (child) {
                        child->active = 1;
                        child->type = OBJ_EFFECT_X01_FALLING_BLINK;
                        child->subtype = 1;
                        child->xRef->w = obj->xRef->w;
                        child->xRef->h.i += obj->timer - 16;
                        child->y.w = obj->y.w;
                        child->xRef2->w = obj->xRef2->w;
                        child->variant = Rand() & 3;
                        *(s16 *)&child->actionId = obj->timer / 4;
                        child->timer = (Rand() & 31) + 48;
                        child->dirFlags = Rand() & 1;
                    }
                } else {
                    obj->subtype = 1;
                    obj->variant = 0;
                    *(s16 *)&obj->actionId = 0;
                    obj->timer = 90;
                    obj->dirFlags = 0;
                }
            }
            break;
        case 1:
            obj->tpage = 8;
            obj->drawMode = 2;
            obj->renderFlags = 0;
            obj->depth = -10;
            obj->anim = x01_actionAnimsB[*(s16 *)&obj->actionId];
            obj->model = sp_StageSpriteModels[0];
            obj->state++;
            obj->substate = 0;
            switch (obj->variant) {
            case 0:
                obj->velX = 0x200;
                obj->velX2 = -4;
                break;
            case 1:
                obj->velX = 0x180;
                obj->velX2 = -2;
                break;
            case 2:
                obj->velX = 0x100;
                obj->velX2 = -2;
                break;
            case 3:
                obj->velX = 0x80;
                obj->velX2 = -1;
                break;
            }
            obj->velY = 0;
            obj->velY2 = 96;
            break;
        }
        break;
    case 1:
        obj->y.w += obj->velY * 256;
        switch (*(s16 *)&obj->actionId) {
        case 0:
            if (obj->velY < 0x200) {
                obj->velY += obj->velY2;
            }
            break;
        case 1:
            if (obj->velY < 0x180) {
                obj->velY += obj->velY2;
            }
            break;
        case 2:
            if (obj->velY < 0x100) {
                obj->velY += obj->velY2;
            }
            break;
        }
        if (obj->dirFlags & 1) {
            obj->xRef->w += obj->velX * 256;
        } else {
            obj->xRef->w -= obj->velX * 256;
        }
        obj->velX += obj->velX2;
        switch (obj->substate) {
        case 0:
            if (Obj_DispatchIfVisible(obj)) {
                obj->substate++;
            }
            break;
        case 1:
            if (obj->timer < 30) {
                if ((sp_FrameCount + sp_LoopIdx) & 1) {
                    Obj_DispatchIfVisible(obj);
                }
            } else if (!Obj_DispatchIfVisible(obj)) {
                obj->state = 3;
            }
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

/* Spawn a type 0x1F object and start its lifetime timer. */
void x01_SpawnFallingBlinkEffect(s32 x, s32 y, s32 z) {
    Obj *obj = Actor_AllocEffect();

    if (obj != NULL) {
        Fix32 *xPos = obj->xRef;
        Fix32 *zPos;

        obj->active = 1;
        obj->type = OBJ_EFFECT_X01_FALLING_BLINK;
        obj->subtype = 0;
        xPos->w = (u32)x << 16;
        zPos = obj->xRef2;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
        obj->timer = 0xC;
    }
}

extern void *x01_subtypeAnimsB[];

/* Initialize the scaled sprite and advance when its animation finishes. */
void x01_InitScaleSpriteAdvanceAnim(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        s32 subtype;
        u32 model;

        obj->state = state + 1;
        obj->tpage = 8;
        obj->drawMode = 1;
        obj->scale = 0x1400;
        obj->depth = -20;
        obj->renderFlags = 0x80;
        subtype = obj->subtype;
        model = sp_StageSpriteModels[0];
        obj->model = model;
        obj->anim = x01_subtypeAnimsB[subtype];
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        if (Anim_Tick(obj)) {
            obj->state = 3;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Spawn a type 0x2D object with the supplied subtype and position. */
void x01_SpawnScaleAnimEffect(u8 subtype, s32 x, s32 y, s32 z) {
    Obj *obj = Actor_AllocEffect();

    if (obj != NULL) {
        Fix32 *xPos = obj->xRef;
        Fix32 *zPos;

        obj->subtype = subtype;
        obj->active = 1;
        obj->type = OBJ_EFFECT_X01_SCALE_ANIM;
        xPos->w = (u32)x << 16;
        zPos = obj->xRef2;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
    }
}

void x01_InitAltRotEffect(Obj *obj);

/* Spawn alternating sprites, then move and rotate each along its arc. */
void x01_SpawnAltSpritesMoveRot(Obj *obj) {
    Obj *child;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            if ((sp_FrameCount + sp_LoopIdx) & 7) {
                if (--obj->timer == -1) {
                    obj->state = 3;
                    break;
                }
                child = Actor_AllocEffect();
                if (child) {
                    u16 timer;
                    u8 frame;

                    timer = obj->timer;
                    child->subtype = 1;
                    frame = *(u8 *)&sp_FrameCount + sp_LoopIdx;
                    child->timer = 60;
                    *(s16 *)&child->actionId = timer & 1;
                    child->variant = frame & 3;
                    child->xRef->w = obj->xRef->w + 0x100000;
                    child->y.w = obj->y.w - 0x180000;
                    child->xRef2->w = obj->xRef2->w;
                    x01_InitAltRotEffect(child);
                }
            }
            break;
        case 1:
            obj->state = 1;
            x01_InitAltRotEffect(obj);
            obj->dirFlags = (sp_FrameCount + sp_LoopIdx) & 1;
            obj->x.h.i += (Rand() & 3) * 8;
            obj->y.h.i += (Rand() & 3) * 12;
            switch (obj->variant) {
            case 0:
                obj->velX = 0x180;
                obj->velX2 = -2;
                break;
            case 1:
                obj->velX = 0x100;
                obj->velX2 = -2;
                break;
            case 2:
                obj->velX = 0x80;
                obj->velX2 = -1;
                break;
            }
            obj->velY = -0x180;
            obj->velY2 = 16;
            break;
        }
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            obj->state = 3;
            break;
        }
        obj->y.w += obj->velY * 256;
        obj->velY += obj->velY2;
        if (obj->dirFlags & 1) {
            obj->xRef->w += obj->velX * 256;
        } else {
            obj->xRef->w -= obj->velX * 256;
        }
        obj->velX += obj->velX2;
        if (obj->dirFlags & 1) {
            obj->rot = (obj->rot + 4) & 255;
        } else {
            obj->rot = (obj->rot - 4) & 255;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x01_indexedAnimsB[];

/* Initialize the type 0x3D object and start its selected animation. */
void x01_InitAltRotEffect(Obj *obj) {
    s32 index;

    obj->active = 1;
    obj->type = 0x3D;
    obj->drawMode = 2;
    obj->depth = -0x1E;
    obj->tpage = 0xB;
    index = *(s16 *)&obj->actionId;
    obj->fixedDepth = 0;
    obj->renderFlags = 0;
    obj->model = sp_StageSpriteModels[0];
    obj->anim = x01_indexedAnimsB[index];
    Anim_ReloadCountdown(obj);
}
