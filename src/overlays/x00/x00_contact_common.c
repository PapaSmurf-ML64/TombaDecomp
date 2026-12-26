#include "common.h"

extern u16 g_PlayerAngleRaw;

/* Project offsets from the player angle, then restore the saved offsets and wait ten ticks. */
void common_ProjectOffsetWait10(Obj *o) {
    /* Keep the angle across both projections and finish saving X after the other coordinates. */
    s32 length;
    register s32 angle asm("s0");

    switch (o->substate2) {
    case 0:
        {
            register Fix32 *p asm("v0");
            register s32 x asm("a1");
            register s32 y asm("v1");
            register s32 dy asm("a0");

            p = o->xRef;
            x = (u16)p->h.i;
            y = (u16)o->y.h.i;
            dy = o->rotY;
            o->velY2 = y;
            y = o->rotX;
            o->velX = 1;
            o->animStartFrame = dy;
            o->rotX = 0;
            o->rotY = 0;
            o->animIndex = y;
            do {
                o->velX2 = x;
            } while (0);
        }
        if (g_PlayerDirFlags & 1)
            o->substate2 = 2;
        else
            o->substate2 = 1;
        break;
    case 1:
        angle = g_PlayerAngleRaw >> 4;
        length = o->velX;
        goto project;
    case 2:
        angle = 256;
        angle -= (s16)g_PlayerAngleRaw >> 4;
        length = o->velX;
    project:
        angle &= 255;
        o->rotX = Math_CosScale(angle, length) << 4;
        /* Store the projected offset before the optional reset. */
        *(volatile s32 *)&o->rotY = Math_SinScale(angle, o->velX) << 4;
        if (!g_PlayerContactState) {
            o->active = 2;
            o->timer = 10;
            o->hitFlag = 0;
            o->substate2 = 3;
            o->rotX = o->animIndex;
            o->rotY = o->animStartFrame;
        }
        break;
    case 3:
        if (--o->timer <= 0) {
            o->active = 1;
            o->timer = 0;
            o->hitFlag = 0;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
    switch ((s16)g_PlayerMoveSpeed) {
    case 0:
        o->velX = 1;
        break;
    case 1:
        o->velX = 2;
        break;
    case 2:
        o->velX = 3;
        break;
    default:
        o->velX = 4;
        break;
    }
}

/* Copy the child's visibility and follow its rotation after contact. */
void common_FollowChildRotAfterHit(Obj *obj) {
    /* Preserve the parent and child separately across visibility checks. */
    register Obj *o asm("s0") = obj;
    register Obj *child asm("s1");

    switch (o->substate) {
    case 0:
        child = o->child;
        Obj_DispatchIfVisible(child);
        o->inView = child->inView;
        if (!o->substate2)
            o->substate2++;
        if (o->hitFlag & 2) {
            child = o->child;
            child->substate = 1;
            child->substate2 = 0;
            o->substate = 1;
            o->substate2 = 0;
        }
        break;
    case 1:
        child = o->child;
        Obj_DispatchIfVisible(child);
        o->inView = child->inView;
        switch (o->substate2) {
        case 0:
            o->velX2 = o->xRef->h.i;
            o->velY2 = o->y.h.i;
            o->velX = 0;
            o->rot = 4096;
            o->substate2++;
            /* fall through */
        case 1:
            {
                register s32 flags asm("v0") = g_PlayerDirFlags;
                flags &= 1;
                if (!flags) {
                    flags = -1;
                } else {
                    flags = 1;
                }
                /* Complete the direction store before reloading the substate. */
                do {
                    o->limitY = flags;
                } while (0);
            }
            o->substate2++;
            /* fall through */
        case 2:
            child = o->child;
            /* Write the rotation even if the reset below clears it. */
            *(volatile s32 *)&o->rot = ((child->rotX >> 3) + 4096) & 4095;
            if (!g_PlayerContactState) {
                o->rot = 0;
                o->hitFlag = 0;
                o->substate = 0;
                o->substate2 = 0;
            }
            break;
        }
        break;
    }
}

/* Set bounds by subtype and start the contact response when the second flag is set. */
void common_InitSubtypeContactResp(Obj *o) {
    switch (o->state) {
    case 0:
        switch (o->variant) {
        case 1:
            o->drawMode = 17;
            o->boxHalfW = 0;
            o->boxW = 0;
            o->boxHalfH = 0;
            o->boxH = 0;
            o->active = 2;
            break;
        case 2:
            if (!g_Stage)
                *(s32 *)((u8 *)o + 0xA0) = 0;
            /* fall through */
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            o->boxHalfW = 8;
            o->boxW = 16;
            o->boxHalfH = 8;
            o->boxH = 16;
            o->drawMode = 17;
            break;
        }
        /* Complete the rotation reset before reloading the state. */
        do {
            o->rotX = 0;
            o->rotY = 0;
            o->rot = 0;
        } while (0);
        o->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(o);
        switch (o->variant) {
        case 1:
            common_FollowChildRotAfterHit(o);
            break;
        case 0:
        case 2 ... 8:
            if (o->inView) {
                switch (o->substate) {
                case 0:
                    if (!o->substate2)
                        o->substate2++;
                    if (o->hitFlag & 2) {
                        o->substate = 1;
                        o->substate2 = 0;
                    }
                    break;
                case 1:
                    common_ProjectOffsetWait10(o);
                    break;
                }
            }
            break;
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeProp(o);
        break;
    }
}
