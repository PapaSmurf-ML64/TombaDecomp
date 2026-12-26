#include "common.h"

void x02_DispatchProgEventUpdatePlayer(Obj *obj);

typedef struct {
    s16 offset[2][8][2];
} X02SpawnOffsets;

extern X02SpawnOffsets x02_spawnOffsets;

/* Spawn a subtype-one object and offset its position using the frame counter. */
void x02_SpawnRandomBurstEffect(s32 group, s32 x, s32 y, s32 z) {
    X02SpawnOffsets table = x02_spawnOffsets;
    Obj *obj = Actor_AllocEffect();
    if (obj != NULL) {
        s16 *offset;
        Fix32 *xPos;
        obj->active = 1;
        obj->type = OBJ_EFFECT_RANDOM_BURST;
        obj->subtype = 1;
        xPos = obj->xRef;
        obj->x.h.i = x;
        obj->y.h.i = y;
        obj->z.h.i = z;
        offset = table.offset[group & 1][sp_FrameCount & 7];
        xPos->h.i += offset[0];
        obj->y.h.i += offset[1];
    }
}

/* Select the substate from progress flags and reset its step. */
void x02_SelectSubstateProgFlagsReset(Obj *obj) {
    if (g_EvSevenFriends == 0xFF) {
        obj->substate = 3;
    } else if (g_Info2DialogClearCount == 6) {
        obj->substate = 2;
    } else if (!g_EvSevenFriends && g_EvilPigsDefeated == 0x7F) {
        obj->substate = 1;
    } else {
        obj->substate = 0;
    }
    obj->substate2 = 0;
}

void x02_ChangeStartingFrameRequestedAnim(Obj *obj, s16 animation, s16 frame);
void Gfx_DrawScreenFade(s32);
extern u8 g_PlayerHitFlag, g_CameraTransitionFlag, g_X02MotionPhase, g_EvBaronsStrength, g_EvAMansBestFriend, g_InvBaron;

/* Run the progress sequence with orbiting sprites and timed dialogue. */
void x02_RunProgSeqOrbitSprites(Obj *obj) {
    SPos pos;
    Obj *speaker = g_ScriptObjSlots[0];
    Obj *actor = g_ScriptObjSlots[1];
    Obj *falling = g_ScriptObjSlots[8];
    Obj *sprite = g_ScriptObjSlots[20];

    /* In steps 0–2, load both position pointers in v1 and a0 before saving Y
     * in s2. Each orbit spawn in steps 4–7 saves depth in s3 across allocation. */
    switch (obj->substate2) {
    case 0:
        {
            register s16 *px asm("v1") = g_PlayerXRef;
            register s16 *pz asm("a0") = g_PlayerZRef;
            register s16 y asm("s2") = g_PlayerY;
            s16 x = px[1];
            s16 z = pz[1];
            X02SpawnOffsets table = x02_spawnOffsets;
            Obj *child = Actor_AllocEffect();
            if (child != NULL) {
                s16 *offset;
                Fix32 *xPos;
                child->active = 1;
                child->type = OBJ_EFFECT_RANDOM_BURST;
                child->subtype = 1;
                xPos = child->xRef;
                child->x.h.i = x;
                child->y.h.i = y;
                child->z.h.i = z;
                offset = table.offset[0][sp_FrameCount & 7];
                xPos->h.i += offset[0];
                child->y.h.i += offset[1];
            }
        }
        if (g_GameplayActive) {
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            obj->substate2++;
        }
        break;
    case 1:
        {
            register s16 *px asm("v1") = g_PlayerXRef;
            register s16 *pz asm("a0") = g_PlayerZRef;
            register s16 y asm("s2") = g_PlayerY;
            s16 x = px[1];
            s16 z = pz[1];
            X02SpawnOffsets table = x02_spawnOffsets;
            Obj *child = Actor_AllocEffect();
            if (child != NULL) {
                s16 *offset;
                Fix32 *xPos;
                child->active = 1;
                child->type = OBJ_EFFECT_RANDOM_BURST;
                child->subtype = 1;
                xPos = child->xRef;
                child->x.h.i = x;
                child->y.h.i = y;
                child->z.h.i = z;
                offset = table.offset[0][sp_FrameCount & 7];
                xPos->h.i += offset[0];
                child->y.h.i += offset[1];
            }
        }
        if (g_PlayerHitFlag) {
            obj->substate2++;
        }
        break;
    case 2:
        {
            register Fix32 *px asm("v1") = falling->xRef;
            register Fix32 *pz asm("a0") = falling->xRef2;
            register s16 y asm("s2") = falling->y.h.i;
            s16 x = px->h.i;
            s16 z = pz->h.i;
            X02SpawnOffsets table = x02_spawnOffsets;
            Obj *child = Actor_AllocEffect();
            if (child != NULL) {
                s16 *offset;
                Fix32 *xPos;
                child->active = 1;
                child->type = OBJ_EFFECT_RANDOM_BURST;
                child->subtype = 1;
                xPos = child->xRef;
                child->x.h.i = x;
                child->y.h.i = y;
                child->z.h.i = z;
                offset = table.offset[0][sp_FrameCount & 7];
                xPos->h.i += offset[0];
                child->y.h.i += offset[1];
            }
        }
        if (++falling->y.h.i > g_Player.y.h.i - 32) {
            falling->state = 3;
            Audio_InvalidateAndRestart(0x9F, 0);
            obj->clut = 350;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->clut <= 0) {
            Audio_InvalidateAndRestart(0x90, 0);
            obj->clut = 300;
            obj->substate2++;
        }
        break;
    case 4:
        {
            s16 x, y;
#ifdef VERSION_JP
            obj->x.w = (obj->x.w + 1) & 255;
#else
            obj->x.w = (obj->x.w + 4) & 255;
#endif
            x = Math_CosScale(255 - obj->x.w, 64) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(255 - obj->x.w, 64) + 144;
#else
            y = -(Math_SinScale(255 - obj->x.w, 64) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
            x = Math_CosScale(obj->x.w, 32) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(obj->x.w, 64) + 144;
#else
            y = -(Math_SinScale(obj->x.w, 64) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
            x = Math_CosScale(obj->x.w, 64) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(obj->x.w, 32) + 144;
#else
            y = -(Math_SinScale(obj->x.w, 32) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
        }
        if (--obj->clut <= 0) {
            obj->substate2++;
        }
        break;
    case 5:
        {
            s16 x, y;
#ifdef VERSION_JP
            obj->x.w = (obj->x.w + 1) & 255;
#else
            obj->x.w = (obj->x.w + 4) & 255;
#endif
            x = Math_CosScale(255 - obj->x.w, 64) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(255 - obj->x.w, 64) + 144;
#else
            y = -(Math_SinScale(255 - obj->x.w, 64) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
            x = Math_CosScale(obj->x.w, 32) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(obj->x.w, 64) + 144;
#else
            y = -(Math_SinScale(obj->x.w, 64) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
            x = Math_CosScale(obj->x.w, 64) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(obj->x.w, 32) + 144;
#else
            y = -(Math_SinScale(obj->x.w, 32) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
        }
        if (g_GameState.areaTransitionState == 0) {
            g_CameraTransitionFlag = 1;
            x02_SelectSubtypeAnimSetLayer(sprite, 0, 0);
            *(s16 *)&obj->drawMode = 200;
            obj->substate2++;
        }
        break;
    case 6:
        {
            s16 x, y;
#ifdef VERSION_JP
            obj->x.w = (obj->x.w + 1) & 255;
#else
            obj->x.w = (obj->x.w + 4) & 255;
#endif
            x = Math_CosScale(255 - obj->x.w, 64) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(255 - obj->x.w, 64) + 144;
#else
            y = -(Math_SinScale(255 - obj->x.w, 64) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
            x = Math_CosScale(obj->x.w, 32) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(obj->x.w, 64) + 144;
#else
            y = -(Math_SinScale(obj->x.w, 64) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
            x = Math_CosScale(obj->x.w, 64) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(obj->x.w, 32) + 144;
#else
            y = -(Math_SinScale(obj->x.w, 32) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
        }
        obj->clut = (obj->clut + 8) & 255;
        Gfx_DrawScreenFade((s16)(Math_CosScale(obj->clut, 64) + 64));
        if (--*(s16 *)&obj->drawMode <= 0) {
            obj->clut = 128;
            obj->substate2++;
        }
        break;
    case 7:
        {
            s16 x, y;
#ifdef VERSION_JP
            obj->x.w = (obj->x.w + 1) & 255;
#else
            obj->x.w = (obj->x.w + 4) & 255;
#endif
            x = Math_CosScale(255 - obj->x.w, 64) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(255 - obj->x.w, 64) + 144;
#else
            y = -(Math_SinScale(255 - obj->x.w, 64) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
            x = Math_CosScale(obj->x.w, 32) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(obj->x.w, 64) + 144;
#else
            y = -(Math_SinScale(obj->x.w, 64) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
            x = Math_CosScale(obj->x.w, 64) + 160;
#ifdef VERSION_JP
            y = Math_SinScale(obj->x.w, 32) + 144;
#else
            y = -(Math_SinScale(obj->x.w, 32) + 96);
#endif
            {
                register s16 z asm("s3") = 300;
                X02SpawnOffsets table = x02_spawnOffsets;
                Obj *child = Actor_AllocEffect();
                if (child != NULL) {
                    s16 *offset;
                    Fix32 *xPos;
                    child->active = 1;
                    child->type = OBJ_EFFECT_RANDOM_BURST;
                    child->subtype = 1;
                    xPos = child->xRef;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->z.h.i = z;
                    offset = table.offset[0][sp_FrameCount & 7];
                    xPos->h.i += offset[0];
                    child->y.h.i += offset[1];
                }
            }
        }
        obj->clut -= 16;
        Gfx_DrawScreenFade(obj->clut);
        if (obj->clut <= 0) {
            obj->clut = 120;
            x02_SelectSubtypeAnimSetLayer(sprite, 1, 0);
            obj->substate2 = 8;
        }
        break;
    case 8:
        if (--obj->clut <= 0) {
            obj->clut = 60;
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->parent = Text_CreateDefault(7, 3, &pos);
            x02_ChangeStartingFrameRequestedAnim(speaker, 2, 0);
            obj->substate2++;
        }
        break;
    case 9:
        Anim_Tick(speaker);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            x02_ChangeStartingFrameRequestedAnim(speaker, 1, 0);
            obj->clut = 64;
            obj->substate2++;
        }
        break;
    case 10:
        Anim_Tick(speaker);
        speaker->xRef->h.i++;
        if (--obj->clut <= 0) {
            Audio_StartUncachedEntry(0xA0, 0, 0);
            obj->clut = 200;
            obj->substate2++;
        }
        break;
    case 11:
        if (--obj->clut <= 0 && g_GameState.areaTransitionState == 0) {
            g_CameraTransitionFlag = 1;
            obj->clut = 128;
            obj->substate2++;
        }
        break;
    case 12:
        Gfx_DrawScreenFade(obj->clut);
        g_X02MotionPhase = 1;
        obj->substate2++;
        break;
    case 13:
        obj->clut -= 16;
        Gfx_DrawScreenFade(obj->clut);
        if (obj->clut <= 0) {
            obj->clut = 120;
            obj->substate2++;
        }
        break;
    case 14:
        if (--obj->clut <= 0) {
            pos.x = 160;
            pos.y = -80;
            speaker->parent = Text_CreateDefault(9, 0, &pos);
            obj->substate2++;
        }
        break;
    case 15:
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            obj->clut = 80;
            obj->substate2++;
        }
        break;
    case 16:
        if (--obj->clut <= 0) {
            g_X02MotionPhase = 2;
            obj->clut = 300;
            obj->substate2++;
        }
        break;
    case 17:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            x02_SelectSubtypeAnimSetLayer(sprite, 3, 0);
            speaker->parent = Text_CreateDefault(7, 4, &pos);
            x02_ChangeStartingFrameRequestedAnim(speaker, 2, 0);
            obj->substate2++;
        }
        break;
    case 18:
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            x02_ChangeStartingFrameRequestedAnim(speaker, 1, 0);
            obj->clut = 8;
            obj->substate2++;
        }
        break;
    case 19:
        Anim_Tick(speaker);
        speaker->xRef->h.i++;
        if (--obj->clut <= 0) {
            x02_ChangeStartingFrameRequestedAnim(speaker, 0, 0);
            g_GameState.hudHidden = 1;
            Audio_StartUncachedEntry(0x9D, 0, 0);
            obj->clut = 200;
            obj->substate2++;
        }
        break;
    case 20:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->parent = Text_CreateDefault(7, 5, &pos);
            x02_ChangeStartingFrameRequestedAnim(speaker, 2, 0);
            obj->substate2++;
        }
        break;
    case 21:
        Anim_Tick(obj);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            x02_ChangeStartingFrameRequestedAnim(speaker, 0, 0);
            if (g_EvBaronsStrength == 0xFF) {
                /* This path passes the position without initializing it. */
                speaker->parent = Text_CreateDefault(7, 6, &pos);
                x02_ChangeStartingFrameRequestedAnim(speaker, 2, 0);
                obj->substate2 = 25;
            } else if (g_EvAMansBestFriend) {
                pos = *(SPos *)&speaker->x;
                pos.y -= 80;
                speaker->parent = Text_CreateDefault(7, 7, &pos);
                x02_ChangeStartingFrameRequestedAnim(speaker, 2, 0);
                obj->substate2 = 22;
            } else {
                pos = *(SPos *)&speaker->x;
                pos.y -= 80;
                speaker->parent = Text_CreateDefault(7, 8, &pos);
                x02_ChangeStartingFrameRequestedAnim(speaker, 2, 0);
                obj->substate2 = 22;
            }
        }
        break;
    case 22:
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            x02_ChangeStartingFrameRequestedAnim(speaker, 0, 0);
            actor->depth = -8;
            actor->dirFlags = 1;
            x02_ChangeStartingFrameRequestedAnim(actor, 3, 0);
            obj->clut = actor->xRef->h.i - g_PlayerXRef[1];
            obj->substate2++;
        }
        break;
    case 23:
        actor->xRef->h.i--;
        Anim_Tick(actor);
        if (--obj->clut <= 0) {
            if (!g_InvBaron) {
                Inventory_Add(14, 1, 1);
            }
            actor->state = 3;
            obj->clut = 60;
            obj->substate2++;
        }
        break;
    case 24:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->parent = Text_CreateDefault(7, 6, &pos);
            x02_ChangeStartingFrameRequestedAnim(speaker, 2, 0);
            obj->substate2 = 25;
        }
        break;
    case 25:
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            obj->clut = 48;
            obj->substate2 = 99;
        }
        break;
    case 99:
        g_EventLocked = 0;
        g_InputLocked = 0;
        g_GameState.hudHidden = 0;
        g_PlayerMoveSpeed = 0;
        {
            /* Read the saved layer before clearing the scratchpad flag. */
            s16 layer = *(volatile s16 *)&obj->anim;
            sp_FadeLevel = 0;
            *(volatile u8 *)&obj->depth = layer;
        }
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Sequence four messages, two actor jumps and the player's exit movement. */
void x02_SeqFourMsgsTwoActor(Obj *obj) {
    SPos pos;
    Obj *speaker = g_ScriptObjSlots[0];
    Obj *actor = g_ScriptObjSlots[1];
    Obj *first = g_ScriptObjSlots[20];
    Obj *second = g_ScriptObjSlots[21];

    switch (obj->substate2) {
    case 0:
        if (g_GameplayActive) {
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerDirFlags = 1;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2++;
        }
        break;
    case 1:
        obj->clut = 60;
        pos = *(SPos *)&speaker->x;
        pos.y -= 80;
        speaker->parent = Text_CreateDefault(7, 9, &pos);
        x02_ChangeStartingFrameRequestedAnim(speaker, 2, 0);
        obj->substate2++;
        break;
    case 2:
        Anim_Tick(speaker);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            x02_ChangeStartingFrameRequestedAnim(speaker, 1, 0);
            obj->clut = 60;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->clut <= 0) {
            actor->dirFlags = 1;
            actor->xRef->h.i = g_PlayerXRef[1];
            actor->y.h.i = g_Player.y.h.i;
            actor->velX2 = (40 - actor->xRef->h.i) * 4;
            actor->velY2 = (-70 - actor->y.h.i) * 4;
            actor->velY = -512;
            x02_ChangeStartingFrameRequestedAnim(actor, 4, 0);
            obj->clut = 64;
            obj->substate2++;
        }
        break;
    case 4:
        actor->xRef->w += actor->velX2 * 256;
        actor->y.w += actor->velY2 * 256;
        actor->y.w += actor->velY * 256;
        actor->velY += 16;
        if (--obj->clut <= 0) {
            actor->depth = 4;
            x02_ChangeStartingFrameRequestedAnim(actor, 0, 0);
            x02_SelectSubtypeAnimSetLayer(second, 3, 0);
            /* Keep the timer ahead of the progress flag. */
#ifdef VERSION_JP
            obj->clut = 60;
#else
            *(volatile s16 *)&obj->clut = 60;
            g_X02AreaFlagA = 1;
#endif
            obj->substate2++;
        }
        break;
    case 5:
        if (actor->y.h.i < -62) {
            actor->y.h.i++;
        }
        if (--obj->clut <= 0) {
            Audio_InvalidateAndRestart(0x9D, 0);
            obj->clut = 200;
            obj->substate2++;
        }
        break;
    case 6:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->parent = Text_CreateDefault(7, 10, &pos);
            x02_ChangeStartingFrameRequestedAnim(speaker, 2, 0);
            obj->substate2++;
        }
        break;
    case 7:
        Anim_Tick(speaker);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->parent = Text_CreateDefault(3, 3, &pos);
            obj->substate2++;
        }
        break;
    case 8:
        Anim_Tick(speaker);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            pos = *(SPos *)&speaker->x;
            pos.y -= 80;
            speaker->parent = Text_CreateDefault(3, 4, &pos);
            obj->substate2++;
        }
        break;
    case 9:
        Anim_Tick(speaker);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            x02_SelectSubtypeAnimSetLayer(first, 1, 0);
            obj->clut = 120;
            obj->substate2 = 11;
        }
        break;
    case 11:
        if (--obj->clut <= 0) {
            g_Player.state = 5;
            g_PlayerSubstate = 100;
            g_PlayerSubstate2 = 0;
            common_SetHudAnimAndLatch(&g_Player, 1, 0);
            obj->clut = g_PlayerXRef[1] - 160;
            obj->substate2 = 20;
        }
        break;
    case 20:
        g_PlayerXRef[1]--;
        if (--obj->clut <= 0) {
            common_SetHudAnimAndLatch(&g_Player, 43, 0);
            sp_FadeLevel = 0;
            obj->clut = 80;
            obj->substate2++;
        }
        break;
    case 21:
        g_PlayerZRef[1] += 8;
        if (--obj->clut <= 0) {
            actor->velX2 = (160 - actor->xRef->h.i) * 4;
            actor->velY2 = (-70 - actor->y.h.i) * 4;
            actor->velY = -512;
            actor->dirFlags = 0;
            x02_ChangeStartingFrameRequestedAnim(actor, 4, 0);
            obj->clut = 64;
            obj->substate2++;
        }
        break;
    case 22:
        g_PlayerZRef[1] += 8;
        actor->xRef->w += actor->velX2 * 256;
        actor->y.w += actor->velY2 * 256;
        actor->y.w += actor->velY * 256;
        actor->velY += 16;
        if (--obj->clut <= 0) {
            actor->state = 3;
            obj->substate2++;
        }
        break;
    case 23:
        g_PlayerZRef[1]++;
        break;
    case 99:
        g_EventLocked = 0;
        g_InputLocked = 0;
        g_GameState.hudHidden = 0;
        g_PlayerMoveSpeed = 0;
        {
            /* Read the saved layer before clearing the scratchpad flag. */
            s16 layer = *(volatile s16 *)&obj->anim;
            sp_FadeLevel = 0;
            *(volatile u8 *)&obj->depth = layer;
        }
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}


/* Dispatch the progress event or update the player flags inside its X range. */
void x02_DispatchProgEventUpdatePlayer(Obj *obj) {
    switch (obj->substate) {
    case 0: {
        s32 next;

        if (g_EvSevenFriends == 0xFF) {
            next = 3;
            goto start;
        } else if (g_Info2DialogClearCount == 6) {
            next = 2;
            goto start;
        } else if (!g_EvSevenFriends && g_EvilPigsDefeated == 0x7F) {
            next = 1;
        start:
            obj->substate = next;
            obj->substate2 = 0;
        } else {
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
    case 1:
        x02_RunProgSeqOrbitSprites(obj);
        break;
    case 2:
        x02_SeqFourMsgsTwoActor(obj);
        break;
    case 3:
        if ((u32)((u16)g_PlayerXRef[1] - 146) < 32) {
            g_PlayerCamLock = 1;
            g_PlayerCarryTimer = 8;
        } else {
            g_PlayerCamLock = 0;
            g_PlayerCarryTimer = 0;
        }
        break;
    }
}

/* Set the object's state to 3. */
void x02_ObjClose2(Obj *obj) {
    obj->state = 3;
}

/* Initialize, update, advance or release the object according to its state. */
void x02_ObjLifecycle(Obj *obj) {
    switch (obj->state) {
    case 0:
        x02_SpawnThreeObjGroupsAdjust(obj);
        obj->state++;
        break;
    case 1:
        x02_DispatchProgEventUpdatePlayer(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
