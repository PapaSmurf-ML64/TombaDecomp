#include "common.h"

void common_TimerSpawnStageEffect(Obj *);
extern u8 g_MoveTableBounceA[];
extern void **common_sharedEffectAnims[];
extern void **common_stageEffectAnims[];

extern u8 g_PadAnalogFlag;
extern s16 common_moveSpeedMin[][58], common_moveSpeedMax[][58], common_moveSpeedCap[][58], common_moveSpeedBounds[][58];
extern u16 common_moveHorizAccel0[][58], common_moveHorizAccel1[][58], common_moveHorizAccel2[][58], common_moveHorizBase[][58];
extern u16 common_moveHorizAccel3[][58], common_moveHorizAccel4[][58], common_moveHorizDecel0[][58], common_moveHorizDecel1[][58];
extern u16 common_moveHorizDecel2[][58], common_moveHorizDecel3[][58], common_moveHorizDecel4[][58], common_moveHorizDecel5[][58];
extern u16 common_moveHorizDecel6[][58], common_moveHorizDecel7[][58];
extern u16 common_moveSlopeAccel0[][58], common_moveSlopeAccel1[][58], common_moveSlopeAccel2[][58], common_moveSlopeBase[][58];
extern u16 common_moveSlopeAccel3[][58], common_moveSlopeAccel4[][58], common_moveSlopeDecel0[][58], common_moveSlopeDecel1[][58];
extern u16 common_moveSlopeDecel2[][58], common_moveSlopeDecel3[][58];

/* Update horizontal speed from the movement group, controller mode and facing flags. */
void common_UpdateHorizSpeed(Obj *o) {
    /* Preserve the actor across the narrow base calculation and recompute the wide index for the flag branch. */
    register Obj *actor asm("a1") = o;
    register s32 group asm("a2") = actor->speedTier;
    register s16 base asm("a0") = group << 2;
    s16 tmp = g_EquippedPants + base;
    s16 idx;
    s16 mag;

    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        tmp = last | 3;
    }
    if (g_MouseFormActive)
        tmp = 8;
    if (g_PsychicFishActive)
        tmp = 8;
    idx = tmp;

#ifndef VERSION_JP
    if (g_DualShockPads == 7) {
        mag = g_PadAnalogFlag;
        switch (actor->dirFlags) {
        case 0:
        case 4:
        case 8:
            if (actor->moveSpeed >= common_moveSpeedMax[idx][0]) {
                actor->padBF[0] = 2;
                *(s16 *)actor->padBC = actor->moveSpeed;
            }
            switch (mag) {
            case 1:
                if (actor->moveSpeed < 0 && (actor->ceilingHitSide & 2)) {
                    actor->moveSpeed = 0;
                    break;
                }
                if (actor->moveSpeed == 0) {
                    actor->moveSpeed = common_moveHorizBase[idx][0];
                } else {
                    actor->moveSpeed = common_moveSpeedMin[idx][0];
                }
                break;
            case 2:
                if (actor->moveSpeed < 0 && (actor->ceilingHitSide & 2)) {
                    actor->moveSpeed = 0;
                    break;
                }
                if (actor->moveSpeed == 0) {
                    actor->moveSpeed = common_moveHorizBase[idx][0];
                } else {
                    actor->moveSpeed = common_moveSpeedMax[idx][0];
                }
                break;
            case 3:
                if (actor->moveSpeed < 0 && (actor->ceilingHitSide & 2)) {
                    actor->moveSpeed = 0;
                    break;
                }
                if (actor->moveSpeed == 0) {
                    actor->moveSpeed = common_moveHorizBase[idx][0];
                } else {
                    actor->moveSpeed = common_moveSpeedCap[idx][0];
                }
                break;
            }
            break;
        case 1:
        case 5:
        case 9:
            if (actor->moveSpeed <= -common_moveSpeedMax[idx][0]) {
                actor->padBF[0] = 3;
                *(s16 *)actor->padBC = actor->moveSpeed;
            }
            switch (mag) {
            case 1:
                if (actor->moveSpeed > 0 && (actor->ceilingHitSide & 2)) {
                    actor->moveSpeed = 0;
                    break;
                }
                if (actor->moveSpeed == 0) {
                    actor->moveSpeed = -common_moveHorizBase[idx][0];
                } else {
                    actor->moveSpeed = -common_moveSpeedMin[idx][0];
                }
                break;
            case 2:
                if (actor->moveSpeed > 0 && (actor->ceilingHitSide & 2)) {
                    actor->moveSpeed = 0;
                    break;
                }
                if (actor->moveSpeed == 0) {
                    actor->moveSpeed = -common_moveHorizBase[idx][0];
                } else {
                    actor->moveSpeed = -common_moveSpeedMax[idx][0];
                }
                break;
            case 3:
                if (actor->moveSpeed > 0 && (actor->ceilingHitSide & 2)) {
                    actor->moveSpeed = 0;
                    break;
                }
                if (actor->moveSpeed == 0) {
                    actor->moveSpeed = -common_moveHorizBase[idx][0];
                } else {
                    actor->moveSpeed = -common_moveSpeedCap[idx][0];
                }
                break;
            }
            break;
        case 2:
        case 3:
        case 6:
        case 7:
        case 10:
        case 11:
            actor->moveSpeed = 0;
            break;
        }
    } else
#endif
    {
        switch (actor->dirFlags) {
        case 0:
        case 4:
        case 8:
            if (actor->moveSpeed < 0 && (actor->ceilingHitSide & 2))
                actor->moveSpeed = 0;
            if (actor->moveSpeed < -common_moveSpeedMax[idx][0])
                actor->moveSpeed += common_moveHorizAccel0[idx][0];
            else if (actor->moveSpeed < -common_moveSpeedMin[idx][0])
                actor->moveSpeed += common_moveHorizAccel1[idx][0];
            else if (actor->moveSpeed < 0)
                actor->moveSpeed += common_moveHorizAccel2[idx][0];
            else if (actor->moveSpeed == 0)
                actor->moveSpeed = common_moveHorizBase[idx][0];
            else if (actor->moveSpeed < common_moveSpeedMax[idx][0])
                actor->moveSpeed += common_moveHorizAccel3[idx][0];
            else if (actor->moveSpeed < common_moveSpeedCap[idx][0])
                actor->moveSpeed += common_moveHorizAccel4[idx][0];
            else
                actor->moveSpeed = common_moveSpeedCap[idx][0];
            break;
        case 1:
        case 5:
        case 9:
            if (actor->moveSpeed > 0 && (actor->ceilingHitSide & 2))
                actor->moveSpeed = 0;
            if (actor->moveSpeed > common_moveSpeedMax[idx][0])
                actor->moveSpeed -= common_moveHorizAccel0[idx][0];
            else if (actor->moveSpeed > common_moveSpeedMin[idx][0])
                actor->moveSpeed -= common_moveHorizAccel1[idx][0];
            else if (actor->moveSpeed > 0)
                actor->moveSpeed -= common_moveHorizAccel2[idx][0];
            else if (actor->moveSpeed == 0)
                actor->moveSpeed = -common_moveHorizBase[idx][0];
            else if (actor->moveSpeed > -common_moveSpeedMax[idx][0])
                actor->moveSpeed -= common_moveHorizAccel3[idx][0];
            else if (actor->moveSpeed > -common_moveSpeedCap[idx][0])
                actor->moveSpeed -= common_moveHorizAccel4[idx][0];
            else
                actor->moveSpeed = -common_moveSpeedCap[idx][0];
            break;
        case 2:
        case 3:
        case 6:
        case 7:
        case 10:
        case 11:
            if (actor->ceilingHitSide & 2) {
                if (actor->moveSpeed >= -80 && actor->moveSpeed <= 80) {
                    actor->moveSpeed = 0;
                } else if (actor->moveSpeed > common_moveSpeedCap[idx][0]) {
                    actor->moveSpeed -= common_moveHorizDecel0[idx][0];
                } else if (actor->moveSpeed > common_moveSpeedMax[idx][0]) {
                    actor->moveSpeed -= common_moveHorizDecel1[idx][0];
                } else if (actor->moveSpeed > common_moveSpeedMin[idx][0]) {
                    actor->moveSpeed -= common_moveHorizDecel2[idx][0];
                } else if (actor->moveSpeed > 0) {
                    actor->moveSpeed -= common_moveHorizDecel3[idx][0];
                } else if (actor->moveSpeed < -common_moveSpeedCap[idx][0]) {
                    actor->moveSpeed += common_moveHorizDecel0[idx][0];
                } else if (actor->moveSpeed < -common_moveSpeedMax[idx][0]) {
                    actor->moveSpeed += common_moveHorizDecel1[idx][0];
                } else if (actor->moveSpeed < -common_moveSpeedMin[idx][0]) {
                    actor->moveSpeed += common_moveHorizDecel2[idx][0];
                } else if (actor->moveSpeed < 0) {
                    actor->moveSpeed += common_moveHorizDecel3[idx][0];
                }
            } else {
                if (actor->moveSpeed >= -80 && actor->moveSpeed <= 80) {
                    actor->moveSpeed = 0;
                } else if (actor->moveSpeed > common_moveSpeedCap[idx][0]) {
                    actor->moveSpeed -= common_moveHorizDecel4[idx][0];
                } else if (actor->moveSpeed > common_moveSpeedMax[idx][0]) {
                    actor->moveSpeed -= common_moveHorizDecel5[idx][0];
                } else if (actor->moveSpeed > common_moveSpeedMin[idx][0]) {
                    actor->moveSpeed -= common_moveHorizDecel6[idx][0];
                } else if (actor->moveSpeed > 0) {
                    actor->moveSpeed -= common_moveHorizDecel7[idx][0];
                } else if (actor->moveSpeed < -common_moveSpeedCap[idx][0]) {
                    actor->moveSpeed += common_moveHorizDecel4[idx][0];
                } else if (actor->moveSpeed < -common_moveSpeedMax[idx][0]) {
                    actor->moveSpeed += common_moveHorizDecel5[idx][0];
                } else if (actor->moveSpeed < -common_moveSpeedMin[idx][0]) {
                    actor->moveSpeed += common_moveHorizDecel6[idx][0];
                } else if (actor->moveSpeed < 0) {
                    actor->moveSpeed += common_moveHorizDecel7[idx][0];
                }
            }
            break;
        }
    }
}

/* Accelerate toward the facing direction or slow to a stop using the movement group. */
void common_AccelTowardFacingOrStop(Obj *o) {
    s32 unused[8]; /* Preserve the original 32-byte stack frame. */
    /* Preserve the actor across the narrow base calculation and recompute the wide index for the flag branch. */
    register Obj *actor asm("a2") = o;
    register s32 group asm("a1") = actor->speedTier;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = g_EquippedPants + base;
    register s32 bound asm("a1");
    register s32 raw asm("a1");
    register s32 signedSpeed asm("v1");
    register s32 saved asm("a3");
    register s32 offset asm("a0");
    register s32 high asm("t1");
    register s32 middle asm("a3");
    register s32 low asm("t0");
    register s32 value asm("v0");
    register s32 speed asm("a0");

    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
    saved = index;
    switch (actor->dirFlags & 3) {
    case 0:
        value = index * (sizeof(common_moveSpeedMin[0]) / sizeof(s32));
        index = value << 2;
        speed = actor->moveSpeed;
        bound = *(s16 *)((u8 *)common_moveSpeedMax + index);
        saved = speed;
        if (speed < -bound)
            value = saved + *(u16 *)((u8 *)common_moveSlopeAccel0 + index);
        else if (speed < -*(s16 *)((u8 *)common_moveSpeedMin + index))
            value = saved + *(u16 *)((u8 *)common_moveSlopeAccel1 + index);
        else if (speed < 0)
            value = saved + *(u16 *)((u8 *)common_moveSlopeAccel2 + index);
        else if (speed == 0) {
            actor->moveSpeed = value = *(u16 *)((u8 *)common_moveSlopeBase + index);
            return;
        } else if ((value = speed < bound))
            value = saved + *(u16 *)((u8 *)common_moveSlopeAccel3 + index);
        else {
            bound = value = *(s16 *)((u8 *)common_moveSpeedCap + index);
            if ((value = speed < value))
                value = saved + *(u16 *)((u8 *)common_moveSlopeAccel4 + index);
            else {
                actor->moveSpeed = bound;
                return;
            }
        }
        break;
    case 1:
        value = index * (sizeof(common_moveSpeedMin[0]) / sizeof(s32));
        index = value << 2;
        speed = actor->moveSpeed;
        bound = *(s16 *)((u8 *)common_moveSpeedMax + index);
        saved = speed;
        if (speed > bound)
            value = saved - *(u16 *)((u8 *)common_moveSlopeAccel0 + index);
        else if (speed > *(s16 *)((u8 *)common_moveSpeedMin + index))
            value = saved - *(u16 *)((u8 *)common_moveSlopeAccel1 + index);
        else if (speed > 0)
            value = saved - *(u16 *)((u8 *)common_moveSlopeAccel2 + index);
        else if (speed == 0)
            value = -*(u16 *)((u8 *)common_moveSlopeBase + index);
        else if ((value = speed > -bound))
            value = saved - *(u16 *)((u8 *)common_moveSlopeAccel3 + index);
        else {
            bound = value = *(s16 *)((u8 *)common_moveSpeedCap + index);
            /* Negate the temporary while retaining the positive bound. */
            do {
                value = -value;
            } while (0);
            if ((value = speed > value))
                value = saved - *(u16 *)((u8 *)common_moveSlopeAccel4 + index);
            else
                value = -bound;
        }
        break;
    case 2:
    case 3:
        raw = (u16)actor->moveSpeed;
        if ((u16)(raw + 80) <= 160) {
            actor->moveSpeed = 0;
            return;
        }
        index = saved;
        /* Form the row offset in words before reusing the temporary for each speed adjustment. */
        value = index * (sizeof(common_moveSpeedMin[0]) / sizeof(s32));
        offset = value << 2;
        value = (u32)raw << 16;
        high = *(s16 *)((u8 *)common_moveSpeedCap + offset);
        signedSpeed = value >> 16;
        if (signedSpeed > high) {
            value = raw - *(u16 *)((u8 *)common_moveSlopeDecel0 + offset);
        } else if (signedSpeed > (middle = *(s16 *)((u8 *)common_moveSpeedMax + offset))) {
            value = raw - *(u16 *)((u8 *)common_moveSlopeDecel1 + offset);
        } else if (signedSpeed > (low = *(s16 *)((u8 *)common_moveSpeedMin + offset))) {
            value = raw - *(u16 *)((u8 *)common_moveSlopeDecel2 + offset);
        } else if (signedSpeed > 0) {
            value = raw - *(u16 *)((u8 *)common_moveSlopeDecel3 + offset);
        } else if (signedSpeed < (value = -high)) {
            value = raw + *(u16 *)((u8 *)common_moveSlopeDecel0 + offset);
        } else if (signedSpeed < (value = -middle)) {
            value = raw + *(u16 *)((u8 *)common_moveSlopeDecel1 + offset);
        } else if (signedSpeed < (value = -low)) {
            value = raw + *(u16 *)((u8 *)common_moveSlopeDecel2 + offset);
        } else if (signedSpeed < 0) {
            value = raw + *(u16 *)((u8 *)common_moveSlopeDecel3 + offset);
        } else {
            return;
        }
        break;
    default:
        return;
    }
    actor->moveSpeed = value;
}

extern u16 common_moveSlopeStep0[][58], common_moveSlopeStep1[][58], common_moveSlopeStep2[][58], common_moveSlopeStep3[][58];
extern u16 common_moveSlopeStep4[][58], common_moveSlopeStep5[][58], common_moveSlopeStep6[][58], common_moveSlopeStep7[][58];
extern u16 common_moveSlopeStep8[][58], common_moveSlopeStep9[][58], common_moveSlopeStep10[][58];

/* Adjust speed using the movement group and the two direction flags. */
void common_AdjustSpeedTwoDirFlags(Obj *o) {
    s32 unused[16]; /* Preserve the 64-byte frame. */
    /* Keep the signed speed and the stored result separate across the four direction paths. */
    register Obj *actor asm("a1") = o;
    register s32 group asm("a2") = actor->speedTier;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = g_EquippedPants + base;
    register s32 speed asm("a0");
    register s32 value asm("v0");
    register s32 limit asm("t0");

    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
    switch (actor->groundAttr & 1) {
    case 0:
        if (actor->dirFlags & 1) {
            register s32 bound asm("a2");
            register s32 saved asm("a3");

            value = index * (sizeof(common_moveSpeedMin[0]) / sizeof(s32));
            index = value << 2;
            speed = actor->moveSpeed;
            bound = *(s16 *)((u8 *)common_moveSpeedMax + index);
            saved = speed;
            limit = bound;
            if (speed > bound)
                actor->moveSpeed = value = saved - *(u16 *)((u8 *)common_moveSlopeStep0 + index);
            else if (speed > *(s16 *)((u8 *)common_moveSpeedMin + index))
                actor->moveSpeed = value = saved - *(u16 *)((u8 *)common_moveSlopeStep1 + index);
            else if (speed > 0)
                actor->moveSpeed = value = saved - *(u16 *)((u8 *)common_moveSlopeStep2 + index);
            else if (speed == 0)
                actor->moveSpeed = -*(u16 *)((u8 *)common_moveSlopeStep3 + index);
            else if ((value = speed > (bound = -bound)))
                actor->moveSpeed = value = saved - *(u16 *)((u8 *)common_moveSlopeStep4 + index);
            else if ((value = speed < bound))
                actor->moveSpeed = value = -limit;
        } else {
            register s32 bound asm("a2");
            register s32 saved asm("a3");

            value = index * (sizeof(common_moveSpeedMin[0]) / sizeof(s32));
            index = value << 2;
            speed = actor->moveSpeed;
            bound = *(s16 *)((u8 *)common_moveSpeedMax + index);
            saved = speed;
            if (speed < -bound)
                actor->moveSpeed = value = saved + *(u16 *)((u8 *)common_moveSlopeStep5 + index);
            else if (speed < -*(s16 *)((u8 *)common_moveSpeedMin + index))
                actor->moveSpeed = value = saved + *(u16 *)((u8 *)common_moveSlopeStep6 + index);
            else if (speed < 0)
                actor->moveSpeed = value = saved + *(u16 *)((u8 *)common_moveSlopeStep7 + index);
            else if (speed == 0)
                actor->moveSpeed = *(u16 *)((u8 *)common_moveSlopeStep8 + index);
            else if ((value = speed < bound))
                actor->moveSpeed = value = saved + *(u16 *)((u8 *)common_moveSlopeStep9 + index);
            else {
                bound = value = *(s16 *)((u8 *)common_moveSpeedBounds + index);
                if ((value = speed < value))
                    actor->moveSpeed = value = saved + *(u16 *)((u8 *)common_moveSlopeStep10 + index);
                else
                    actor->moveSpeed = bound;
            }
        }
        break;
    case 1:
        if (actor->dirFlags & 1) {
            register s32 bound asm("a2");
            register s32 saved asm("a3");

            value = index * (sizeof(common_moveSpeedMin[0]) / sizeof(s32));
            index = value << 2;
            speed = actor->moveSpeed;
            bound = *(s16 *)((u8 *)common_moveSpeedMax + index);
            saved = speed;
            if (speed > bound)
                actor->moveSpeed = value = saved - *(u16 *)((u8 *)common_moveSlopeStep5 + index);
            else if (speed > *(s16 *)((u8 *)common_moveSpeedMin + index))
                actor->moveSpeed = value = saved - *(u16 *)((u8 *)common_moveSlopeStep6 + index);
            else if (speed > 0)
                actor->moveSpeed = value = saved - *(u16 *)((u8 *)common_moveSlopeStep7 + index);
            else if (speed == 0)
                actor->moveSpeed = -*(u16 *)((u8 *)common_moveSlopeStep8 + index);
            else if ((value = speed > -bound))
                actor->moveSpeed = value = saved - *(u16 *)((u8 *)common_moveSlopeStep9 + index);
            else {
                bound = value = *(s16 *)((u8 *)common_moveSpeedBounds + index);
                /* Keep the positive bound for the clamp. */
                do {
                    value = -value;
                } while (0);
                if ((value = speed > value))
                    actor->moveSpeed = value = saved - *(u16 *)((u8 *)common_moveSlopeStep10 + index);
                else
                    actor->moveSpeed = value = -bound;
            }
        } else {
            register s32 bound asm("a3");
            register s32 saved asm("a2");

            value = index * (sizeof(common_moveSpeedMin[0]) / sizeof(s32));
            index = value << 2;
            speed = actor->moveSpeed;
            bound = *(s16 *)((u8 *)common_moveSpeedMax + index);
            saved = speed;
            limit = bound;
            if (speed < -bound)
                actor->moveSpeed = value = saved + *(u16 *)((u8 *)common_moveSlopeStep0 + index);
            else if (speed < -*(s16 *)((u8 *)common_moveSpeedMin + index))
                actor->moveSpeed = value = saved + *(u16 *)((u8 *)common_moveSlopeStep1 + index);
            else if (speed < 0)
                actor->moveSpeed = value = saved + *(u16 *)((u8 *)common_moveSlopeStep2 + index);
            else if (speed == 0)
                actor->moveSpeed = *(u16 *)((u8 *)common_moveSlopeStep3 + index);
            else if ((value = speed < bound))
                actor->moveSpeed = value = saved + *(u16 *)((u8 *)common_moveSlopeStep4 + index);
            else if ((value = speed > bound))
                actor->moveSpeed = limit;
        }
        break;
    }
}

extern u16 common_moveBrakeStep0[][58], common_moveBrakeStep1[][58], common_moveBrakeStep2[][58], common_moveBrakeStep3[][58];
extern u16 common_moveBrakeStep4[][58], common_moveBrakeStep5[][58], common_moveBrakeStep6[][58], common_moveBrakeStep7[][58];
extern u16 common_moveBrakeStep8[][58], common_moveBrakeStep9[][58], common_moveBrakeStep10[][58], common_moveBrakeStep11[][58];

/* Apply one of three speed adjustments and clamp to the movement group limit. */
void common_ApplySpeedAdjustClamp(Obj *o) {
    s32 unused[6]; /* Preserve the original 24-byte stack frame. */
    /* Preserve the actor across the narrow base calculation and recompute the wide index for the flag branch. */
    register Obj *actor asm("a2") = o;
    register s32 group asm("a1") = actor->speedTier;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = g_EquippedPants + base;
    register s32 flags asm("a1");
    register s32 mode asm("a0");
    register s32 limit asm("a0");
    register s32 row asm("a1");
    register s32 raw asm("a1");
    register s32 signedSpeed asm("v1");
    register s32 saved asm("t2");
    register s32 offset asm("a0");
    register s32 high asm("t1");
    register s32 middle asm("a3");
    register s32 low asm("t0");
    register s32 value asm("v0");
    register s32 speed asm("a0");

    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
    saved = index;
    mode = 0;
    flags = actor->groundAttr;
    if (flags) {
        value = actor->dirFlags;
        index = flags & 1;
        mode = (value & 1) == index ? 2 : 1;
    }
    /* Each movement row is 29 words. Isolate the first shift so GCC uses the
       working copy of the index and saves the original for the final clamp. */
    switch (mode) {
    case 0:
        raw = (u16)actor->moveSpeed;
        if ((u16)(raw + 80) <= 160) {
            actor->moveSpeed = 0;
            goto clamp;
        }
        index = saved;
        do {
            value = index << 3;
        } while (0);
        value = ((value - index) << 2) + index;
        offset = value << 2;
        value = (u32)raw << 16;
        high = *(s16 *)((u8 *)common_moveSpeedCap + offset);
        signedSpeed = value >> 16;
        if (signedSpeed > high) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep0 + offset);
        } else if (signedSpeed > (middle = *(s16 *)((u8 *)common_moveSpeedMax + offset))) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep1 + offset);
        } else if (signedSpeed > (low = *(s16 *)((u8 *)common_moveSpeedMin + offset))) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep2 + offset);
        } else if (signedSpeed > 0) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep3 + offset);
        } else if (signedSpeed < (value = -high)) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep0 + offset);
        } else if (signedSpeed < (value = -middle)) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep1 + offset);
        } else if (signedSpeed < (value = -low)) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep2 + offset);
        } else if (signedSpeed < 0) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep3 + offset);
        } else {
            goto clamp;
        }
        break;
    case 1:
        raw = (u16)actor->moveSpeed;
        if ((u16)(raw + 80) <= 160) {
            actor->moveSpeed = 0;
            goto clamp;
        }
        index = saved;
        do {
            value = index << 3;
        } while (0);
        value = ((value - index) << 2) + index;
        offset = value << 2;
        value = (u32)raw << 16;
        high = *(s16 *)((u8 *)common_moveSpeedCap + offset);
        signedSpeed = value >> 16;
        if (signedSpeed > high) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep4 + offset);
        } else if (signedSpeed > (middle = *(s16 *)((u8 *)common_moveSpeedMax + offset))) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep5 + offset);
        } else if (signedSpeed > (low = *(s16 *)((u8 *)common_moveSpeedMin + offset))) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep6 + offset);
        } else if (signedSpeed > 0) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep7 + offset);
        } else if (signedSpeed < (value = -high)) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep4 + offset);
        } else if (signedSpeed < (value = -middle)) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep5 + offset);
        } else if (signedSpeed < (value = -low)) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep6 + offset);
        } else if (signedSpeed < 0) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep7 + offset);
        } else {
            goto clamp;
        }
        break;
    case 2:
        value = saved;
        do {
            index = value << 3;
        } while (0);
        index = ((index - value) << 2) + value;
        index <<= 2;
        speed = actor->moveSpeed;
        high = *(s16 *)((u8 *)common_moveSpeedCap + index);
        raw = speed;
        if (speed > high) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep8 + index);
        } else if (speed > (middle = *(s16 *)((u8 *)common_moveSpeedMax + index))) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep9 + index);
        } else if (speed > (low = *(s16 *)((u8 *)common_moveSpeedMin + index))) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep10 + index);
        } else if (speed > 0) {
            value = raw + *(u16 *)((u8 *)common_moveBrakeStep11 + index);
        } else if (speed < (value = -high)) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep8 + index);
        } else if (speed < (value = -middle)) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep9 + index);
        } else if (speed < (value = -low)) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep10 + index);
        } else if (speed < 0) {
            value = raw - *(u16 *)((u8 *)common_moveBrakeStep11 + index);
        } else {
            goto clamp;
        }
        break;
    default:
        goto clamp;
    }
    actor->moveSpeed = value;

clamp:
    /* Rebuild the row row after the speed write and keep each bound in a separate register. */
    index = saved;
    value = index * (sizeof(common_moveSpeedBounds[0]) / sizeof(s32));
    row = value << 2;
    limit = index = *(s16 *)((u8 *)common_moveSpeedBounds + row);
    index = -index;
    if (actor->moveSpeed < index)
        actor->moveSpeed = (value = -limit);
    limit = value = *(s16 *)((u8 *)common_moveSpeedBounds + row);
    index = actor->moveSpeed;
    value = value < index;
    if (value)
        actor->moveSpeed = limit;
}


/* Slow the actor at one of four rates, then clamp speed to the movement group limit. */
void common_SlowAtFourRatesClamp(Obj *o) {
    s32 unused[4]; /* Preserve the original 16-byte stack frame. */
    /* Preserve the actor across the narrow base calculation and recompute the wide index for the flag branch. */
    register Obj *actor asm("a3") = o;
    register s32 group asm("a1") = actor->speedTier;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = g_EquippedPants + base;
    register s32 raw asm("a2");
    register s32 saved asm("t3");
    register s32 offset asm("a1");
    register s32 limit asm("a0");
    register s32 high asm("t2");
    register s32 middle asm("t0");
    register s32 low asm("t1");
    register s32 value asm("v0");
    register s32 speed asm("a0");

    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
    saved = index;
    raw = (u16)actor->moveSpeed;
    if ((u16)(raw + 80) <= 160) {
        actor->moveSpeed = 0;
        goto clamp;
    }
    /* Form the row offset in words before reusing the temporary for each speed adjustment. */
    value = index * (sizeof(common_moveSpeedMin[0]) / sizeof(s32));
    offset = value << 2;
    value = (u32)raw << 16;
    high = *(s16 *)((u8 *)common_moveSpeedCap + offset);
    speed = value >> 16;
    if (speed > high) {
        value = raw - *(u16 *)((u8 *)common_moveBrakeStep4 + offset);
    } else if (speed > (middle = *(s16 *)((u8 *)common_moveSpeedMax + offset))) {
        value = raw - *(u16 *)((u8 *)common_moveBrakeStep5 + offset);
    } else if (speed > (low = *(s16 *)((u8 *)common_moveSpeedMin + offset))) {
        value = raw - *(u16 *)((u8 *)common_moveBrakeStep6 + offset);
    } else if (speed > 0) {
        value = raw - *(u16 *)((u8 *)common_moveBrakeStep7 + offset);
    } else if (speed < (value = -high)) {
        value = raw + *(u16 *)((u8 *)common_moveBrakeStep4 + offset);
    } else if (speed < (value = -middle)) {
        value = raw + *(u16 *)((u8 *)common_moveBrakeStep5 + offset);
    } else if (speed < (value = -low)) {
        value = raw + *(u16 *)((u8 *)common_moveBrakeStep6 + offset);
    } else if (speed < 0) {
        value = raw + *(u16 *)((u8 *)common_moveBrakeStep7 + offset);
    } else {
        goto clamp;
    }
    actor->moveSpeed = value;

clamp:
    /* Rebuild the row offset after the speed write and keep each bound in a separate register. */
    index = saved;
    value = index * (sizeof(common_moveSpeedBounds[0]) / sizeof(s32));
    offset = value << 2;
    limit = index = *(s16 *)((u8 *)common_moveSpeedBounds + offset);
    index = -index;
    if (actor->moveSpeed < index)
        actor->moveSpeed = (value = -limit);
    limit = value = *(s16 *)((u8 *)common_moveSpeedBounds + offset);
    index = actor->moveSpeed;
    value = value < index;
    if (value)
        actor->moveSpeed = limit;
}

/* Probably: accelerate the 0xB2 speed towards the facing direction (0xBE bit0),
   with stronger steps when reversing and clamped to +-0x500. */
void common_AccelerateTowardFacing(Obj *o) {

    switch (o->groundAttr & 1) {
    case 0:
        if (o->moveSpeed < -0x144) {
            o->moveSpeed += 0x20;
        } else if (o->moveSpeed < -0x84) {
            o->moveSpeed += 0x22;
        } else if (o->moveSpeed < 0) {
            o->moveSpeed += 0x26;
        } else if (o->moveSpeed == 0) {
            o->moveSpeed = 0x88;
        } else if (o->moveSpeed < 0x144) {
            o->moveSpeed += 0x10;
        } else if (o->moveSpeed < 0x500) {
            o->moveSpeed += 0x20;
        } else {
            o->moveSpeed = 0x500;
        }
        break;
    case 1:
        if (o->moveSpeed > 0x144) {
            o->moveSpeed -= 0x20;
        } else if (o->moveSpeed > 0x84) {
            o->moveSpeed -= 0x22;
        } else if (o->moveSpeed > 0) {
            o->moveSpeed -= 0x26;
        } else if (o->moveSpeed == 0) {
            o->moveSpeed = -0x88;
        } else if (o->moveSpeed > -0x144) {
            o->moveSpeed -= 0x10;
        } else if (o->moveSpeed > -0x500) {
            o->moveSpeed -= 0x20;
        } else {
            o->moveSpeed = -0x500;
        }
        break;
    }
}

extern s16 common_moveAirDrag0[][58], common_moveAirDrag1[][58], common_moveAirDrag2[][58];

/* Slow horizontal motion with the selected group's thresholds and stop near zero. */
void common_SlowHorizGroupThresholds(Obj *o) {
    /* Preserve the actor while reusing the group and index registers for speed and table offsets. */
    register s32 group asm("a1") = o->speedTier;
    register s16 base asm("v0") = group << 2;
    register s32 index asm("v1") = g_EquippedPants + base;
    register Obj *actor asm("t1") = o;
    register u16 raw asm("a2");
    s32 speed;
    register s32 high asm("t0");
    register s32 value asm("v0");
    register s32 low asm("a3");

    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
    raw = o->moveSpeed;
    if ((u16)(raw + 80) <= 160) {
        o->moveSpeed = 0;
        return;
    }
    index *= sizeof(common_moveSpeedMin[0]);
    value = (s16)raw;
    high = *(s16 *)((u8 *)common_moveSpeedMax + index);
    speed = value;
    if (speed > high) {
        value = raw - *(u16 *)((u8 *)common_moveAirDrag0 + index);
        o->moveSpeed = value;
    } else if (speed > (low = *(s16 *)((u8 *)common_moveSpeedMin + index))) {
        value = raw - *(u16 *)((u8 *)common_moveAirDrag1 + index);
        o->moveSpeed = value;
    } else if (speed > 0) {
        value = raw - *(u16 *)((u8 *)common_moveAirDrag2 + index);
        o->moveSpeed = value;
    } else if (speed < (value = -high)) {
        value = raw + *(u16 *)((u8 *)common_moveAirDrag0 + index);
        o->moveSpeed = value;
    } else if (speed < (value = -low)) {
        value = raw + *(u16 *)((u8 *)common_moveAirDrag1 + index);
        o->moveSpeed = value;
    } else if (speed < 0) {
        value = raw + *(u16 *)((u8 *)common_moveAirDrag2 + index);
        actor->moveSpeed = value;
    }
}

extern u16 common_moveSwimStep0[][58], common_moveSwimStep1[][58], common_moveSwimStep2[][58], common_moveSwimStep3[][58];

/* Apply one of four deceleration rates according to speed and movement group. */
void common_ApplyFourDecelRates(Obj *o) {
    /* Preserve the actor across the narrow base calculation and recompute the wide index for the flag branch. */
    register Obj *actor asm("a2") = o;
    register s32 group asm("a1") = actor->speedTier;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = g_EquippedPants + base;
    register s32 raw asm("a1");
    s32 offset;
    register s32 high asm("t1");
    register s32 middle asm("a3");
    register s32 low asm("t0");
    register s32 value asm("v0");
    s32 speed;

    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
    raw = (u16)actor->moveSpeed;
    if ((u16)(raw + 80) <= 160) {
        actor->moveSpeed = 0;
        return;
    }
    /* Form the row offset in words before reusing the temporary for each speed adjustment. */
    value = index * (sizeof(common_moveSpeedMin[0]) / sizeof(s32));
    offset = value << 2;
    value = (s16)raw;
    high = *(s16 *)((u8 *)common_moveSpeedCap + offset);
    speed = value;
    if (speed > high) {
        value = raw - *(u16 *)((u8 *)common_moveSwimStep0 + offset);
    } else if (speed > (middle = *(s16 *)((u8 *)common_moveSpeedMax + offset))) {
        value = raw - *(u16 *)((u8 *)common_moveSwimStep1 + offset);
    } else if (speed > (low = *(s16 *)((u8 *)common_moveSpeedMin + offset))) {
        value = raw - *(u16 *)((u8 *)common_moveSwimStep2 + offset);
    } else if (speed > 0) {
        value = raw - *(u16 *)((u8 *)common_moveSwimStep3 + offset);
    } else if (speed < (value = -high)) {
        value = raw + *(u16 *)((u8 *)common_moveSwimStep0 + offset);
    } else if (speed < (value = -middle)) {
        value = raw + *(u16 *)((u8 *)common_moveSwimStep1 + offset);
    } else if (speed < (value = -low)) {
        value = raw + *(u16 *)((u8 *)common_moveSwimStep2 + offset);
    } else if (speed < 0) {
        value = raw + *(u16 *)((u8 *)common_moveSwimStep3 + offset);
    } else {
        return;
    }
    actor->moveSpeed = value;
}

extern u8 g_PadAnalogFlag;

/* Set horizontal speed from the direction buttons and the current speed level. */
void common_SetHorizSpeedFromPad(Obj *o) {
#ifdef VERSION_JP
    volatile u16 *pad = g_PadHeld;
    register Obj *idle asm("v1") = o;

    if (*pad & 0x8000) {
        o->velX2 = -0x200;
    } else if (*pad & 0x2000) {
        o->velX2 = 0x200;
    } else {
        idle->velX2 = 0;
    }
#else
    /* Keep distinct actor copies for the moving and idle stores and widen the speed only for the shift. */
    register Obj *actor asm("a1") = o;
    register s16 speed asm("a0") = 0x200;
    register Obj *idle asm("a2") = actor;
    volatile u16 *pad;

    if (g_DualShockPads == 7) {
        register s32 base asm("a0") = 0x200;
        speed = base >> (3 - g_PadAnalogFlag);
    }
    pad = g_PadHeld;
    if (*pad & 0x80) {
        register s16 left asm("v0") = -speed;
        actor->velX2 = left;
    } else if (*pad & 0x20)
        actor->velX2 = speed;
    else
        idle->velX2 = 0;
#endif
}

extern u8 g_MovementAccelShift;

/* Adjust vertical speed with the down button and clamp it to the movement range. */
void common_AdjustVertSpeedDownPad(Obj *o) {
#ifdef VERSION_JP
    if (g_PadHeld[0] & 0x4000)
        o->velY2 += 0x20;
    else
        o->velY2 -= 0x20;
    if (o->velY2 > 0x300)
        o->velY2 = 0x300;
    if (o->velY2 < 0xC0)
        o->velY2 = 0xC0;
#else
    /* The narrow acceleration and wide shift operand reuse the same argument register. */
    register Obj *actor asm("a1") = o;
    register s16 accel asm("a0") = 0x20;

    if (g_DualShockPads == 7) {
        register s32 base asm("a0") = 0x20;
        accel = base >> (3 - g_MovementAccelShift);
    }
    if (g_PadHeld[0] & 0x40)
        actor->velY2 += accel;
    else
        actor->velY2 -= accel;
    if (actor->velY2 > 0x300)
        actor->velY2 = 0x300;
    if (actor->velY2 < 0xC0)
        actor->velY2 = 0xC0;
#endif
}

extern u16 common_stagePropTpages[][6];
extern s16 common_stagePropTexSlots[][6];
extern void **common_stagePropAnims[][3];

/* Initialize collision bounds, model, animation and variant state. */
void common_InitBoundsModelVariant(Obj *o) {
    /* Keep the flags and variant in separate registers across the ordered stores. */
    register u32 flags asm("v0");
    register s32 variant asm("v1");

    o->boxHalfW = 32;
    o->boxW = 64;
    o->boxHalfH = 30;
    o->boxH = 60;
    o->tpage = common_stagePropTpages[o->subtype][0];
    o->model = sp_TexSlots[common_stagePropTexSlots[o->subtype][0]];
    o->anim = common_stagePropAnims[o->subtype][0][o->variant];
    Anim_ReloadCountdown(o);
    o->drawMode = 13;
    do {
        o->renderFlags = 128;
    } while (0);
    flags = o->dispatchList;
    do {
        o->depth = -7;
    } while (0);
    variant = o->subtype;
    o->rot = 0;
    do {
        o->brightness = 0;
    } while (0);
    o->dispatchList = flags | 0x80;
    if (variant == 2) {
        o->actionFlag = 0;
        o->active = 2;
    } else {
        o->actionFlag = 1;
        o->health = 2;
    }
    o->state++;
}

/* Fade an offset effect in and out while following the player's position. */
void common_FadeOffsetPlayerEffect(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->anim = common_stagePropAnims[o->subtype][0][o->variant];
        Anim_ReloadCountdown(o);
        o->timer = 180;
        o->actionFlag = 1;
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        o->timer--;
        o->inView = g_PlayerInView;
        if (o->timer > 60) {
            o->brightness = o->brightness < 127 ? o->brightness + 8 : o->brightness;
        } else if (o->timer < 0) {
            o->brightness = 0;
            o->state = 3;
        } else {
            o->brightness = o->brightness ? o->brightness - 2 : 0;
        }
        {
            /* Keep the flags separate from the loaded player coordinate. */
            register s32 flags asm("v0") = g_PlayerDirFlags;
            s32 x = g_PlayerXRef[1];
            o->xRef->h.i = (flags & 1) ? x + 2 : x - 2;
        }
        /* Keep position and draw priority stores in order. */
        *(volatile s16 *)&o->y.h.i = g_PlayerY - 8;
        *(volatile s16 *)&o->xRef2->h.i = g_PlayerZRef[1];
        *(volatile u8 *)&o->depth = g_PlayerDepth + 1;
        break;
    }
}

/* Fade a player effect in and out while following the player's position. */
void common_FadePlayerEffect(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->anim = common_stagePropAnims[o->subtype][0][o->variant];
        Anim_ReloadCountdown(o);
        o->actionFlag = 1;
        o->rotY = 0;
        o->timer = 180;
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        o->timer--;
        o->inView = 0;
        if (o->timer > 60) {
            o->brightness = o->brightness < 127 ? o->brightness + 8 : o->brightness;
        } else if (o->timer < 0) {
            o->brightness = 0;
            o->state = 3;
        } else {
            o->brightness = o->brightness ? o->brightness - 2 : 0;
        }
        /* Keep position and draw priority stores in order. */
        *(volatile s16 *)&o->xRef->h.i = g_PlayerXRef[1];
        *(volatile s16 *)&o->y.h.i = g_PlayerY - 8;
        *(volatile s16 *)&o->xRef2->h.i = g_PlayerZRef[1];
        *(volatile u8 *)&o->depth = g_PlayerDepth - 1;
        break;
    }
}

/* Probably: per-subtype update, then count down lifetime 0x22 (deactivate-ish flag at 0) and refresh it on hit (0x6A). */
void common_UpdateSubtypeLifetime(Obj *o) {
    switch (o->subtype) {
    case 0:
        common_FadeOffsetPlayerEffect(o);
        break;
    case 1:
        common_FadePlayerEffect(o);
        break;
    }
    if (o->timer2 != 0) {
        if (--o->timer2 <= 0) {
            o->active = 1;
        }
    }
    if (o->scriptControl) {
        o->scriptControl = 0;
        o->timer2 = 3;
    }
}

void PoolEC_Free(PoolObj *);

/* Initialize, update or release the actor, pausing during player states four and five. */
void common_ActorLifecyclePause45(Obj *o) {
    switch (o->state) {
    case 0:
        common_InitBoundsModelVariant(o);
        break;
    case 1:
        if ((u32)(g_Player.active - 4) < 2) {
            break;
        }
        Obj_DispatchIfVisible(o);
        switch (o->subtype) {
        case 0:
            common_FadeOffsetPlayerEffect(o);
            break;
        case 1:
            common_FadePlayerEffect(o);
            break;
        }
        if (o->timer2 && --o->timer2 <= 0) {
            o->active = 1;
        }
        if (o->scriptControl) {
            o->scriptControl = 0;
            o->timer2 = 3;
        }
        break;
    case 2:
        o->state = 3;
        break;
    case 3:
        PoolEC_Free((PoolObj *)o);
        break;
    }
}

/* Spawn a type-0xA object at the player position (g_Player.x..z). */
void common_SpawnLaunchBounceItemAtPlayer(s32 a0, s32 a1, s32 a2) {
    Obj *p;
    if ((p = PoolEC_Alloc()) != NULL) {
        p->active = 1;
        p->type = 0xA;
        p->subtype = a0;
        p->variant = a1;
        p->x.w = g_Player.x.w;
        p->y.w = g_Player.y.w;
        p->z.w = g_Player.z.w;
        p->substate = a2;
    }
}

void x00_SetUpLinkedPartsSelect(void);
void x04_SetUpLinkedPartChoose(void);
void x10_SetUpThreeLinkedParts(void);

/* Probably: stage-dependent hook (stages 0 / 4 / 10). */
void common_StageHook0_4_10(void) {
    if (g_GameState.stage == 0) {
        x00_SetUpLinkedPartsSelect();
    } else if (g_GameState.stage == 4) {
        x04_SetUpLinkedPartChoose();
    } else if (g_GameState.stage == 10) {
        x10_SetUpThreeLinkedParts();
    }
}

extern u8 common_scriptItemDescs[][6];
extern u8 *common_spawnItemLists[];
extern s16 common_spawnItemVelX[][2], common_spawnItemVelY[][2];
extern u8 g_InvFunkyParasol;

/* Spawn one object or a list at the actor position, choosing special entries by chance or flags. */
void common_SpawnActorOrList(Obj *o) {
    s16 pos[6];
    u8 *entry;
    u8 *list;
    s32 i;

    pos[1] = o->xRef->h.i;
    pos[3] = o->y.h.i;
    pos[5] = o->xRef2->h.i;
    entry = common_scriptItemDescs[o->scriptControl];
    if (*entry == 255) {
        list = common_spawnItemLists[entry[1]];
        for (i = 0; *list != 255; i++, list += 6)
            Obj_SpawnClass4Kind9(list, pos, common_spawnItemVelX[i][0], common_spawnItemVelY[i][0], (u8 *)o);
    } else if (*entry == 254) {
        switch (entry[1]) {
        case 0:
            /* Keep the comparison signed after masking the random roll. */
            if ((s16)(Rand() & 7) < 4) {
                Obj_SpawnClass4Kind9(common_spawnItemLists[1], pos, 0, -1024, (u8 *)o);
            } else {
                list = common_spawnItemLists[0];
                for (i = 0; *list != 255; i++, list += 6)
                    Obj_SpawnClass4Kind9(list, pos, common_spawnItemVelX[i][0], common_spawnItemVelY[i][0], (u8 *)o);
            }
            break;
        case 1:
#ifdef VERSION_JP
            if (g_AbilityFlags & 0x40)
#else
            if (g_EvAHungryMonkey == 255)
#endif
                Obj_SpawnClass4Kind9(common_spawnItemLists[8], pos, 0, -1024, (u8 *)o);
            else
                Obj_SpawnClass4Kind9(common_spawnItemLists[7], pos, 0, -1024, (u8 *)o);
            break;
        case 2:
            if (!g_InvFunkyParasol)
                Obj_SpawnClass4Kind9(common_spawnItemLists[9], pos, 0, -1024, (u8 *)o);
            else
                Obj_SpawnClass4Kind9(common_spawnItemLists[10], pos, 0, -1024, (u8 *)o);
            break;
        }
    } else {
        Obj_SpawnClass4Kind9(entry, pos, 0, -1024, (u8 *)o);
    }
}

extern s16 common_slopeVelTable[];

/* Apply slope movement on contact, fall otherwise and turn toward the slope. */
void common_SlopeMoveOrFall(Obj *o) {
    /* Keep the original frame and separate the velocity sum from its signed negation. */
    s32 unused[2];
    register s32 value asm("v0");
    register s32 delta asm("v1");
    register s32 speed asm("a0");
    u32 turn;

    if (o->hitFlag) {
        o->hitFlag = 0;
        o->limitX = ((o->originZ + 2048) & 4095) >> 4;
        if (o->limitX > 128)
            o->limitX = 128;
        o->velY2 = 256;
        value = common_slopeVelTable[((u32)(o->limitX - 64) >> 3) & 15];
        delta = value;
        if (!value)
            delta = o->velX2 < 0 ? 4 : -4;
        delta = (u16)o->velX2 + delta;
        do {
            o->velX2 = delta;
        } while (0);
        speed = -delta;
        speed = (s16)speed;
        o->velY = (speed * g_SinTable256[o->limitX]) >> 12;
        o->velX = (speed * g_CosTable256[o->limitX]) >> 12;
        o->xRef->w += o->velX << 8;
        o->y.w += o->velY << 8;
    } else {
        o->velY2 += 32;
        if (o->velY2 > 896)
            o->velY2 = 896;
        o->y.w += o->velY2 << 8;
    }
    speed = o->rot;
    delta = (u16)o->limitX;
    value = speed - 128;
    turn = (value - delta) & 255;
    if (turn) {
        value = turn < 128 ? speed - 1 : speed + 1;
        /* Store the turn before reloading the low byte. */
        *(volatile s32 *)&o->rot = value;
        o->rot = (u8)o->rot;
    }
}

/* Follow the parent until the camera or parent angle triggers release, then fall. */
void common_FollowParentUntilRelease(Obj *o) {
    Obj *parent = o->parent;
    s16 speed;
    u32 turn;
    /* Keep the current angle and offset separate through the turn test. */
    register s32 angle asm("a0");
    register s32 delta asm("v1");
    register s32 value asm("v0");

    o->xRef->h.i += parent->xRef->h.i - o->animSelect;
    o->y.h.i += parent->y.h.i - o->workA;
    o->animSelect = parent->xRef->h.i;
    o->workA = parent->y.h.i;
    if (Obj_DispatchIfVisible(o)) {
        switch (o->substate) {
        case 0:
            if (o->inView)
                o->substate++;
            break;
        case 1:
            o->xRef->h.i = parent->xRef->h.i + 24;
            /* Store the height before reloading X for the camera test. */
            do {
                o->y.h.i = parent->y.h.i - 16;
            } while (0);
            if (o->xRef->h.i < sp_CameraX)
                o->substate++;
            break;
        case 2:
            o->xRef->h.i = parent->xRef->h.i + 24;
            o->y.h.i = parent->y.h.i - 16;
            if (o->xRef->h.i + 24 > sp_CameraX && parent->rot > 336)
                break;
            o->velY2 = 256;
            o->hitFlag = 0;
            o->velX2 = 128;
            o->substate++;
            o->limitX = ((o->originZ + 2048) & 4095) >> 4;
            if (o->limitX > 128)
                o->limitX = 128;
            angle = o->rot;
            delta = (u16)o->limitX;
            value = angle - 128;
            turn = (value - delta) & 255;
            if (turn) {
                /* Store the turn before reloading the low byte. */
                value = turn < 128 ? angle - 1 : angle + 1;
                *(volatile s32 *)&o->rot = value;
                o->rot = (u8)o->rot;
            }
            speed = -o->velX2;
            o->velY = (speed * g_SinTable256[o->limitX]) >> 12;
            o->velX = (speed * g_CosTable256[o->limitX]) >> 12;
            /* fall through */
        case 3:
            common_SlopeMoveOrFall(o);
            if (o->y.h.i >= -174) {
                o->timer = 10;
                o->active = 2;
                o->state = 2;
#ifdef VERSION_JP
                o->substate = 5;
#else
                o->substate = 7;
#endif
            }
            break;
        }
    }
}

void common_BurstFiveDebris(Obj *, s16, s16, s16);
extern u8 common_pairItemDesc[];

/* Carry the player with the parent, then spawn two effects and start falling. */
void common_CarryPlayerThenFall(Obj *o) {
    Obj *parent = o->parent;
    s16 dy, dx;
    s16 *playerY;
    s16 pos[6];

    dx = parent->xRef->h.i - o->animSelect;
    dy = parent->y.h.i - o->workA;
    o->xRef->h.i += dx;
    o->y.h.i += dy;
    o->animSelect = parent->xRef->h.i;
    o->workA = parent->y.h.i;
    Obj_DispatchIfVisible(o);
    switch (o->substate) {
    case 0:
        g_PlayerXRef[1] += dx;
        playerY = &g_PlayerY;
        *playerY += dy;
        break;
    case 1:
        AreaFlags_Set(o->brightness);
        pos[1] = o->xRef->h.i;
        pos[3] = o->y.h.i;
        pos[5] = o->xRef2->h.i;
        Obj_SpawnClass4Kind9(common_pairItemDesc, pos, -64, -1024, (u8 *)o);
        Obj_SpawnClass4Kind9(common_pairItemDesc, pos, 64, -1024, (u8 *)o);
        o->substate = 3;
        /* Keep the timer and state stores in order before the stage check. */
        ((volatile Obj *)o)->timer = 10;
        *(volatile u16 *)&o->actionId = 1;
        if (*(s32 *)&g_Stage == 0x30009)
            o->anim = common_sharedEffectAnims[o->variant & 0x7F][1];
        else
            o->anim = common_stageEffectAnims[g_Stage * 4 + (o->variant & 0x7F)][1];
        Anim_ReloadCountdown(o);
        o->hitFlag = 0;
        o->velX2 = 128;
        o->velY2 = 256;
        o->limitX = ((o->originZ + 2048) & 4095) >> 4;
        if (o->limitX > 128)
            o->limitX = 128;
        o->rot = o->limitX + 128;
        break;
    case 2:
        o->active = 1;
        o->state = 1;
        o->substate = 0;
        break;
    case 3:
        if (--o->timer == -1) {
            o->active = 3;
            o->substate++;
        }
        /* fall through */
    case 4:
        if (!o->inView) {
            o->state = 3;
            break;
        }
        Obj_CullOffscreen(o);
        common_SlopeMoveOrFall(o);
        if (o->y.h.i >= -174) {
            o->timer = 10;
            o->active = 2;
#ifdef VERSION_JP
            o->substate = 2;
#else
            o->substate = 7;
#endif
        }
        break;
    case 5:
        common_BurstFiveDebris(o, o->x.h.i, o->y.h.i, o->z.h.i);
        AreaFlags_Set(o->brightness);
        o->state++;
        break;
    case 7:
        common_BurstFiveDebris(o, o->x.h.i, o->y.h.i, o->z.h.i);
        o->state++;
        break;
    }
}

/* Probably: falling debris: accelerate down (max 0x400) until Coll_ProbeSideA hits ground, then flag and advance. */
void common_DebrisFall(Obj *o) {
    Obj_DispatchIfVisible(o);
    switch (o->substate) {
    case 0:
        o->velY += 0x20;
        if (o->velY > 0x400) {
            o->velY = 0x400;
        }
        o->y.w += o->velY << 8;
        if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 0x10))) {
            o->active = 1;
            o->substate++;
        }
        break;
    case 1:
        o->velY = 0x100;
        break;
    }
}

extern u8 common_splitItemDescs[][6];

/* Drop under gravity, launch a pair of objects and switch to the stage animation. */
void common_DropLaunchPairStageAnim(Obj *o) {
    Obj_DispatchIfVisible(o);
    switch (o->substate) {
    case 0:
        o->velY += 32;
        if (o->velY > 1024)
            o->velY = 1024;
        o->y.w += o->velY * 256;
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i + 16);
        break;
    case 1:
        Obj_SpawnClass4Kind9(common_splitItemDescs[0], (s16 *)&o->x, -64, -1024, (u8 *)o);
        Obj_SpawnClass4Kind9(common_splitItemDescs[1], (s16 *)&o->x, 64, -1024, (u8 *)o);
        o->substate = 3;
        /* Keep the timer store ahead of the stage lookup. */
        *(s16 *)((u8 *)o + 32) = 10;
        *(s16 *)&o->actionId = 1;
        if (*(s32 *)&g_Stage == 0x30009) {
            o->anim = common_sharedEffectAnims[o->variant & 0x7F][1];
        } else {
            o->anim = common_stageEffectAnims[g_Stage * 4 + (o->variant & 0x7F)][1];
        }
        Anim_ReloadCountdown(o);
        break;
    case 2:
        o->active = 1;
        o->state = 1;
        o->substate = 0;
        break;
    case 3:
        if (--o->timer == -1) {
            o->active = 3;
            o->velY = 0;
            o->substate++;
        }
        break;
    case 4:
        o->velY += 32;
        if (o->velY > 1024)
            o->velY = 1024;
        o->y.w += o->velY * 256;
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i + 16);
        Obj_CullOffscreen(o);
        break;
    case 7:
        common_BurstFiveDebris(o, o->x.h.i, o->y.h.i, o->z.h.i);
        o->state++;
        break;
    }
}

/* Clear state, y velocity and 0x84-0x8C. */
void common_ClearStateAndVelY(Obj *o) {
    o->drawMode = 0;
    o->velY = 0;
    o->rotX = 0;
    o->rotY = 0;
    o->rot = 0;
}

/* Set state 2, clear y velocity and 0x84-0x8C. */
void common_SetState2ClearVelY(Obj *o) {
    o->drawMode = 2;
    o->velY = 0;
    o->rotX = 0;
    o->rotY = 0;
    o->rot = 0;
}


/* Probably: init a child object from its parent (0x90): state 2, copy parent x/y into 0xB4/0xB6. */
void common_InitChildFromParentPos(Obj *o) {
    Obj *p = o->parent;
    o->drawMode = 2;
    o->moveTable = g_MoveTableBounceA;
    o->originZ = 0xD20;
    o->rotX = 0;
    o->rotY = 0;
    o->rot = 0;
    o->velX2 = 0;
    o->velY2 = 0x200;
    o->animSelect = p->xRef->h.i;
    o->workA = p->y.h.i;
}

/* Clear the actor state byte. */
void common_ClearActorState(Obj *o) {
    o->drawMode = 0;
}


/* Thin wrapper around Obj_DispatchIfVisible. */
void common_DispatchIfVisible(Obj *o) {
    Obj_DispatchIfVisible(o);
}


/* Probably: rise 4 px per frame until Coll_ProbeSideA reports ground; then take angle from sp_GroundSlope. */
void common_RiseUntilGroundProbe(Obj *o) {
    switch (o->substate) {
    case 0: {
        u16 y = o->y.h.i;
        o->y.h.i = y + 4;
        if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(y + 0x14))) {
            o->rot = (u8)(-*(s16 *)((u8 *)&sp_WorkMatrix + 0x27E) * 4);
            o->substate++;
        }
        o->originX = o->xRef->h.i;
        o->originY = o->y.h.i;
    }
    case 1:
        Obj_DispatchIfVisible(o);
        break;
    }
}

extern u8 g_X04MovementFlag;

/* Set the stage animation, check for ground and wait for a state change. */
void common_SetStageAnimCheckGround(Obj *o) {
    switch (o->substate) {
    case 0:
        /* Finish the position update before testing the stage. */
        do {
            o->y.h.i += 4;
            o->active = 4;
        } while (0);
        /* The struct view keeps the stage checks separate from the table index loads. */
        if (!g_GameState.stage && g_Inv100YearOldKey) {
            *(s16 *)((u8 *)o + 0xAC) = 1;
            if (*(s32 *)&g_Stage == 0x30009) {
                o->anim = common_sharedEffectAnims[o->variant & 0x7F][1];
            } else {
                o->anim = common_stageEffectAnims[g_Stage * 4 + (o->variant & 0x7F)][1];
            }
            Anim_ReloadCountdown(o);
        }
        if ((g_GameState.stage == 4 || g_GameState.stage == 12) && g_Inv1000YearOldKey) {
            *(s16 *)((u8 *)o + 0xAC) = 1;
            if (*(s32 *)&g_Stage == 0x30009) {
                o->anim = common_sharedEffectAnims[o->variant & 0x7F][1];
            } else {
                o->anim = common_stageEffectAnims[g_Stage * 4 + (o->variant & 0x7F)][1];
            }
            Anim_ReloadCountdown(o);
        }
        if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i + 16))
            o->substate++;
        /* fall through */
    case 1:
        if (g_X04MovementFlag) {
            o->state = 2;
            o->substate = 0;
        }
        Obj_DispatchIfVisible(o);
        break;
    }
}

void x09_ApplyParentMatrix(void);

/* Probably: call x09_ApplyParentMatrix unless in area 0x21 with BCA2 == 1. */
void common_CallAreaHook16814(void) {
    if (g_GameState.depthLayerCur != 0x21 || g_GameState.gameplayActive != 1) {
        x09_ApplyParentMatrix();
    }
}

/* Drop on activation, shake on failure and spawn an effect on contact. */
void common_DropShakeSpawnEffect(Obj *o) {
    s32 enabled;

    Obj_DispatchIfVisible(o);
    switch (o->substate) {
    case 0:
        break;
    case 1:
        switch (o->variant & 127) {
        case 0:
            if (g_Inv100YearOldKey) {
                enabled = 1;
                break;
            }
            goto locked;
        case 1:
            if (g_Inv1000YearOldKey) {
                enabled = 1;
                break;
            }
            goto locked;
        case 2:
            if (g_Inv10000YearOldKey) {
                enabled = 1;
                break;
            }
            goto locked;
        case 3:
            if (g_InvMillionYearOldKey) {
                enabled = 1;
                break;
            }
            goto locked;
        default:
        locked:
            Text_AllocObject(0, 2);
            enabled = 0;
            break;
        }
        if (!enabled) {
            Sound_Play(24, 18);
            o->substate = 5;
            o->timer = 20;
            break;
        }
        common_SpawnActorOrList(o);
        o->substate = 3;
        /* Keep the timer and state stores in order before the stage check. */
        ((volatile Obj *)o)->timer = 10;
        *(volatile u16 *)&o->actionId = 1;
        if (*(s32 *)&g_Stage == 0x30009)
            o->anim = common_sharedEffectAnims[o->variant & 0x7F][1];
        else
            o->anim = common_stageEffectAnims[g_Stage * 4 + (o->variant & 0x7F)][1];
        Anim_ReloadCountdown(o);
        Sound_Play(24, 8);
        if (o->subtype == 6)
            Audio_InvalidateAndRestart(25, 0);
        break;
    case 2:
        o->substate = 6;
        break;
    case 3:
        if (--o->timer == -1)
            o->substate++;
        break;
    case 4:
        if ((o->velY += 32) > 1024)
            o->velY = 1024;
        o->y.w += o->velY * 256;
        if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16))) {
            common_BurstFiveDebris(o, o->x.h.i, o->y.h.i, o->z.h.i);
            o->state = 3;
        } else {
            Obj_CullOffscreen(o);
        }
        break;
    case 5:
        if (--o->timer == -1)
            o->substate++;
        o->y.h.i = o->originY + (sp_FrameCount & 1);
        {
            s32 jitter = Rand() & 3;
            s32 x;

            x = o->originX - 2;
            o->xRef->h.i = x + jitter;
        }
        break;
    case 6:
        o->active = 1;
        o->state = 1;
        o->substate = 0;
        o->y.h.i = o->originY;
        o->xRef->h.i = o->originX;
        break;
    case 7:
        switch (o->variant & 127) {
        case 0:
            if (g_Inv100YearOldKey) {
                enabled = 1;
                break;
            }
            goto blocked;
        case 1:
            if (g_Inv1000YearOldKey) {
                enabled = 1;
                break;
            }
            goto blocked;
        case 2:
            if (g_Inv10000YearOldKey) {
                enabled = 1;
                break;
            }
            goto blocked;
        case 3:
            if (g_InvMillionYearOldKey) {
                enabled = 1;
                break;
            }
            goto blocked;
        default:
        blocked:
            Text_AllocObject(0, 2);
            enabled = 0;
            break;
        }
        if (!enabled) {
            Sound_Play(24, 18);
            o->substate = 5;
            o->timer = 20;
        } else {
            common_BurstFiveDebris(o, o->x.h.i, o->y.h.i, o->z.h.i);
            o->state++;
        }
        break;
    }
}

/* Check the subtype flag before activation or release and shake on failure. */
void common_CheckSubtypeFlagOrShake(Obj *o) {
    s32 enabled;

    Obj_DispatchIfVisible(o);
    switch (o->substate) {
    case 0:
        break;
    case 1:
        switch (o->variant & 127) {
        case 0:
            if (g_Inv100YearOldKey) {
                enabled = 1;
                break;
            }
            goto locked;
        case 1:
            if (g_Inv1000YearOldKey) {
                enabled = 1;
                break;
            }
            goto locked;
        case 2:
            if (g_Inv10000YearOldKey) {
                enabled = 1;
                break;
            }
            goto locked;
        case 3:
            if (g_InvMillionYearOldKey) {
                enabled = 1;
                break;
            }
            goto locked;
        default:
        locked:
            Text_AllocObject(0, 2);
            enabled = 0;
            break;
        }
        if (!enabled) {
            Sound_Play(24, 18);
            o->substate = 5;
            o->timer = 10;
            break;
        }
        common_SpawnActorOrList(o);
        o->substate = 3;
        /* Keep the timer and state stores in order before the stage check. */
        ((volatile Obj *)o)->timer = 10;
        *(volatile u16 *)&o->actionId = 1;
        if (*(s32 *)&g_Stage == 0x30009)
            o->anim = common_sharedEffectAnims[o->variant & 0x7F][1];
        else
            o->anim = common_stageEffectAnims[g_Stage * 4 + (o->variant & 0x7F)][1];
        Anim_ReloadCountdown(o);
        Sound_Play(24, 8);
        break;
    case 2:
        o->substate = 6;
        break;
    case 3:
        if (--o->timer == -1) {
            o->active = 3;
            o->substate++;
        }
        break;
    case 4:
        if (!o->inView)
            o->state = 3;
        else
            Obj_CullOffscreen(o);
        break;
    case 5:
        if (--o->timer == -1)
            o->substate++;
        o->y.h.i = o->originY + (sp_FrameCount & 1);
        {
            s32 jitter = Rand() & 3;
            s32 x;

            x = o->originX - 2;
            o->xRef->h.i = x + jitter;
        }
        break;
    case 6:
        o->active = 1;
        o->state = 1;
        o->substate = 0;
        o->y.h.i = o->originY;
        o->xRef->h.i = o->originX;
        break;
    case 7:
        switch (o->variant & 127) {
        case 0:
            if (g_Inv100YearOldKey) {
                enabled = 1;
                break;
            }
            goto blocked;
        case 1:
            if (g_Inv1000YearOldKey) {
                enabled = 1;
                break;
            }
            goto blocked;
        case 2:
            if (g_Inv10000YearOldKey) {
                enabled = 1;
                break;
            }
            goto blocked;
        case 3:
            if (g_InvMillionYearOldKey) {
                enabled = 1;
                break;
            }
            goto blocked;
        default:
        blocked:
            Text_AllocObject(0, 2);
            enabled = 0;
            break;
        }
        if (!enabled) {
            Sound_Play(24, 18);
            o->substate = 5;
            o->timer = 10;
        } else {
            common_BurstFiveDebris(o, o->x.h.i, o->y.h.i, o->z.h.i);
            o->state++;
        }
        break;
    }
}

/* Probably: one-time init: pick the animation set from a per-stage table (special case for stage 9 area 3), then play sound 0x18. */
void common_InitStageAnimSet(Obj *o) {
    Obj_DispatchIfVisible(o);
    if (o->substate == 0) {
        o->substate++;
        *(s16 *)&o->actionId = 1;
        if (*(s32 *)&g_Stage == 0x30009) {
            o->anim = common_sharedEffectAnims[o->variant & 0x7F][1];
        } else {
            o->anim = common_stageEffectAnims[g_Stage * 4 + (o->variant & 0x7F)][1];
        }
        Anim_ReloadCountdown(o);
        Sound_Play(0x18, 8);
    }
}

extern u8 common_variantItemTpages[], common_stageItemTpages[];
extern void (*common_itemInitHandlers[])(Obj *), (*common_itemUpdateHandlers[])(Obj *), (*common_itemPostHandlers[])(Obj *);

/* Select stage graphics and dimensions, then dispatch by state and subtype. */
void common_SelectStageGfxDispatch(Obj *o) {
    s32 enabled;
    u16 *stage;
    switch (o->state) {
    case 0:
        o->displayHealth = 0;
        if (o->dirFlags) {
            o->displayHealth = o->dirFlags;
            o->dirFlags = 0;
            enabled = 0;
            if (o->displayHealth == 1)
                enabled = g_Info2SceneFlagA == 2;
            if (!enabled) {
                o->state = 3;
                break;
            }
        }
        stage = &g_Stage;
        if (*(s32 *)stage == 0x30009) {
            o->tpage = 10;
            o->model = sp_StageSpriteModels[3];
        } else {
            if (*stage == 1 && g_Area < 2)
                o->tpage = common_variantItemTpages[o->variant & 0x7F];
            else {
                /* Keep the subtype in v1 while scaling the stage in v0. */
                register s32 index asm("v1");
                index = (o->variant & 0x7F);
                o->tpage = common_stageItemTpages[index + g_Stage * 4];
            }
            o->model = sp_StageSpriteModels[0];
        }
        o->state++;
        o->renderFlags = 0;
        o->scriptControl = o->depth;
        o->originX = o->xRef->h.i;
        o->originY = o->y.h.i;
        o->boxHalfW = 16;
        o->boxW = 32;
        if (o->variant == 1) {
            o->boxHalfH = 17;
            o->boxH = 33;
        } else {
            o->boxHalfH = 13;
            o->boxH = 29;
        }
        o->depth = -3;
        *(u16 *)&o->actionId = 0;
        if (*(s32 *)&g_Stage == 0x30009)
            o->anim = common_sharedEffectAnims[o->variant & 0x7F][0];
        else
            o->anim = common_stageEffectAnims[g_Stage * 4 + (o->variant & 0x7F)][0];
        Anim_ReloadCountdown(o);
        common_itemInitHandlers[o->subtype](o);
        break;
    case 1:
        common_itemUpdateHandlers[o->subtype](o);
        break;
    case 2:
        common_itemPostHandlers[o->subtype](o);
        break;
    case 3:
        Actor_FreeEnemy(o);
        break;
    }
}

extern void **common_itemAnims[];

/* Probably: select animation 0x74 from the per-type table and start it with 0x76. */
void common_StartAnimFromTypeTable(Obj *o) {
    o->anim = common_itemAnims[o->subtype * 4][o->animIndex];
    Anim_Step(o, o->animStartFrame);
}

/* Thin wrapper around Anim_Tick (animation step). */
void common_AnimTick(Obj *o) {
    Anim_Tick(o);
}

/* Probably: stop, then sink 4 px/frame snapping to ground for 0x20 frames, then reset state. */
void common_SinkSnapGround32(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->velX2 = 0;
        o->velY2 = 0;
        o->velX = 0;
        o->velY = 0;
        o->substate2++;
    case 1:
        Anim_Tick(o);
        o->y.w += 0x40000;
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + o->boxH - o->boxHalfH));
        if (--o->timer == 0) {
            o->scriptControl = 0;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}

/* Move for a fixed time, restricting horizontal travel in stage two. */
void common_TimedMoveRestrictStage2(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        o->xRef->w += o->velX2 * 256;
        /* Complete the Y update before loading the stage number. */
        do {
            o->y.w += 4 << 16;
        } while (0);
        if (g_Stage == 2) {
            if (o->xRef->h.i < 43)
                o->xRef->h.i = 43;
            if (o->xRef->h.i > 304)
                o->xRef->h.i = 304;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i + o->boxH - o->boxHalfH);
        if (--o->timer == 0) {
            o->scriptControl = 0;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}

/* Position triple viewed as halfword pairs (2-byte aligned -> lwl/lwr copies). */
typedef struct OvlPos16 {
    u16 xf;
    s16 x;
    u16 yf;
    s16 y;
    u16 zf;
    s16 z;
} OvlPos16;

/* Probably: sub-state 0 spawns effect 0xD 64px above the object (child in 0x90); sub-state 1 counts timer 0x20 down then deactivates. */
void common_SpawnEffect0DAboveTimer(Obj *o) {
    OvlPos16 pos;
    switch (o->substate2) {
    case 0:
        pos = *(OvlPos16 *)&o->x;
        pos.y -= 0x40;
        o->parent = Text_CreateWithArg(0xD, 2, &pos, o->timer);
        o->substate2++;
        break;
    case 1:
        Anim_Tick(o);
        if (--o->timer == 0) {
            o->scriptControl = 0;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}


/* Probably: wait for child object 0x90 to reach state 2, then advance it and restart the player (clearing area/lock flags). */
void common_WaitChildState2Restart(Obj *o) {
    Obj *c;
    s32 unused[4];
    switch (o->substate2) {
    case 0:
        o->onFlaggedCell = 0;
        o->substate2++;
    case 1:
        Anim_Tick(o);
        c = o->parent;
        if (c->state == 2) {
            c->state = 3;
            g_Player.state = 1;
            sp_FadeLevel = 0;
            g_GameState.eventLock = 0;
            g_Player.moveSpeed = 0;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            if (g_Player.auxWork32 == 1) {
                g_GameState.inputLocked = 0;
                g_Player.auxWork32 = 0;
            }
            o->onFlaggedCell = 0;
            o->scriptControl = 0;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}

/* Follow a jump arc and reset on contact or landing. */
void common_JumpArcResetOnLand(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->hitFlag = 0;
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 32;
        if (o->velY2 > 0) {
            o->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(o);
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 32;
        if (o->hitFlag || Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i + (o->boxH - o->boxHalfH))) {
            o->scriptControl = 0;
            o->substate = 0;
            o->substate2 = 0;
            o->hitFlag = 0;
        }
        break;
    }
}

/* Return immediately. */
void common_MovementNop(void) {
}

/* Move in an arc toward a multiple of ninety on the depth axis and stop on landing. */
void common_ArcToDepthMultiple90(Obj *o) {
    switch (o->substate2) {
    case 0:
        if (o->limitX > 0)
            o->limitY = (o->xRef2->h.i + 90) / 90 * 90;
        else
            o->limitY = (o->xRef2->h.i - 90) / 90 * 90;
        o->hitFlag = 0;
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        o->xRef->w += o->velX2 * 256;
        o->xRef2->w += o->limitX * 256;
        if (o->limitX > 0) {
            if (o->xRef2->h.i > o->limitY)
                o->xRef2->h.i = o->limitY;
        } else {
            if (o->xRef2->h.i < o->limitY)
                o->xRef2->h.i = o->limitY;
        }
        o->y.w += o->velY2 * 256;
        o->velY2 += 32;
        if (o->velY2 > 0)
            o->substate2 = 2;
        break;
    case 2:
        Anim_Tick(o);
        o->xRef->w += o->velX2 * 256;
        o->xRef2->w += o->limitX * 256;
        if (o->limitX > 0) {
            if (o->xRef2->h.i > o->limitY)
                o->xRef2->h.i = o->limitY;
        } else {
            if (o->xRef2->h.i < o->limitY)
                o->xRef2->h.i = o->limitY;
        }
        o->y.w += o->velY2 * 256;
        o->velY2 += 32;
        if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i + (o->boxH - o->boxHalfH))) {
            o->scriptControl = 0;
            o->substate = 0;
            o->substate2 = 0;
            o->hitFlag = 0;
        }
        break;
    }
}

/* Keep the player outside the object and dispatch timed movement and effects. */
void common_KeepPlayerOutDispatch(Obj *o) {
    Obj *c;
    s16 *player;
    s16 edge;
    OvlPos16 pos;

    if ((o->active & 8) && g_GameplayActive && (u16)(o->y.h.i - g_PlayerY + 128) < 256) {
        if (o->dirFlags & 1) {
            player = g_PlayerXRef;
            if (o->xRef->h.i - o->boxHalfW < player[1]) {
                edge = o->xRef->h.i - o->boxHalfW;
                player[1] = edge;
            }
        } else {
            player = g_PlayerXRef;
            if (o->xRef->h.i + (o->boxW - o->boxHalfW) > player[1]) {
                edge = o->xRef->h.i + (o->boxW - o->boxHalfW);
                player[1] = edge;
            }
        }
    }
    switch (o->substate) {
    case 0:
        Anim_Tick(o);
        break;
    case 1:
        switch (o->substate2) {
        case 0:
            o->velX2 = 0;
            o->velY2 = 0;
            o->velX = 0;
            o->velY = 0;
            o->substate2++;
            /* fall through */
        case 1:
            Anim_Tick(o);
            o->y.w += 0x40000;
            Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + o->boxH - o->boxHalfH));
            if (--o->timer == 0) {
                o->scriptControl = 0;
                o->substate = 0;
                o->substate2 = 0;
            }
            break;
        }
        break;
    case 2:
        common_TimedMoveRestrictStage2(o);
        break;
    case 3:
        if (!o->inView)
            break;
        switch (o->substate2) {
        case 0:
            pos = *(OvlPos16 *)&o->x;
            pos.y -= 0x40;
            o->parent = Text_CreateWithArg(0xD, 2, &pos, o->timer);
            o->substate2++;
            break;
        case 1:
            Anim_Tick(o);
            if (--o->timer == 0) {
                o->scriptControl = 0;
                o->substate = 0;
                o->substate2 = 0;
            }
            break;
        }
        break;
    case 4:
        switch (o->substate2) {
        case 0:
            o->onFlaggedCell = 0;
            o->substate2++;
            /* fall through */
        case 1:
            Anim_Tick(o);
            c = o->parent;
            if (c->state == 2) {
                c->state = 3;
                g_Player.state = 1;
                sp_FadeLevel = 0;
                g_GameState.eventLock = 0;
                g_Player.moveSpeed = 0;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                if (g_Player.auxWork32 == 1) {
                    g_GameState.inputLocked = 0;
                    g_Player.auxWork32 = 0;
                }
                o->onFlaggedCell = 0;
                o->scriptControl = 0;
                o->substate = 0;
                o->substate2 = 0;
            }
            break;
        }
        break;
    case 5:
        common_JumpArcResetOnLand(o);
        break;
    case 7:
        common_ArcToDepthMultiple90(o);
        break;
    }
}

/* Wait for the timer, spawn the stage effect and restore the player on contact. */
void common_TimerSpawnStageEffect(Obj *o) {
    OvlPos16 pos;
    u16 *stage;

    switch (o->substate2) {
    case 0:
        o->timer = 60;
        o->substate2++;
        /* fall through */
    case 1:
        if (--o->timer > 0)
            break;
        o->timer = 0;
        pos = *(OvlPos16 *)&o->x;
        stage = &g_Stage;
        if (*stage == 2)
            pos.x -= 80;
        pos.y -= 32;
        o->onFlaggedCell = 0;
        o->scriptControl = 1;
        /* The separate stage paths preserve the two effect dispatches. */
        if (*stage == 2) {
            switch (g_EvBeginnersDwarfLang) {
            case 1:
                o->parent = Text_CreateWithArg(2, 0, &pos, 120);
                break;
            case 2:
                o->parent = Text_CreateWithArg(2, 1, &pos, 120);
                break;
            case 3:
                o->parent = Text_CreateWithArg(2, 1, &pos, 120);
                break;
            case 4:
                o->parent = Text_CreateWithArg(2, 2, &pos, 120);
                break;
            }
        } else {
            switch (g_EvBeginnersDwarfLang) {
            case 1:
                o->parent = Text_CreateWithArg(2, 0, &pos, 120);
                break;
            case 2:
                o->parent = Text_CreateWithArg(2, 1, &pos, 120);
                break;
            case 3:
                o->parent = Text_CreateWithArg(2, 1, &pos, 120);
                break;
            case 4:
                o->parent = Text_CreateWithArg(2, 2, &pos, 120);
                break;
            }
        }
        g_PlayerState = 6;
        g_PlayerSubstate = 5;
        g_PlayerSubstate2 = 0;
        g_PlayerWork[9] = 10;
        if (*(s32 *)&g_Stage == 0x10002) {
            g_PlayerDirFlags = 1;
            g_PlayerVelX2 = 192;
        } else {
            g_PlayerDirFlags = 0;
            g_PlayerVelX2 = -192;
        }
        g_PlayerHitFlag = 0;
        o->substate2++;
        break;
    case 2:
        if (g_Stage == 1)
            o->xRef->h.i += 4;
        else if (g_Stage == 2)
            o->xRef->h.i -= 4;
        o->y.w += 0x80000;
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + o->boxH - o->boxHalfH));
        Anim_Tick(o);
        if (g_PlayerHitFlag) {
            if (g_Stage == 2) {
                if (g_EvBeginnersDwarfLang == 4)
                    Text_AllocObject(8, 3);
            } else if (g_EvBeginnersDwarfLang != 255) {
                Text_AllocObject(g_EvBeginnersDwarfLang + 7, 2);
            }
            /* Finish clearing the slot before restoring the player state. */
            do {
                o->scriptControl = 0;
                g_ScriptObjSlots[o->variant] = NULL;
            } while (0);
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            o->state = 3;
        }
        break;
    }
}

/* Call common_TimerSpawnStageEffect unless byte 5 is set. */
void common_RunTimerEffectUnlessSub5(Obj *o) {
    if (o->substate == 0) {
        common_TimerSpawnStageEffect(o);
    }
}

extern s16 common_itemBoxHalfW[][8], common_itemBoxW[][8], common_itemBoxHalfH[][8];
extern s16 common_itemBoxH[][8], common_itemTpage[][8], common_itemTexSlot[][8];
void common_KeepPlayerOutDispatch(Obj *);

/* Load the subtype bounds and animation, then dispatch updates by state. */
void common_InitSubtypeBoundsDispatch(Obj *o) {
    s32 unused[4]; /* Preserve the original 40-byte stack frame. */

    switch (o->state) {
    case 0:
        o->boxHalfW = common_itemBoxHalfW[o->subtype][0];
        o->boxW = common_itemBoxW[o->subtype][0];
        o->boxHalfH = common_itemBoxHalfH[o->subtype][0];
        o->boxH = common_itemBoxH[o->subtype][0];
        o->tpage = common_itemTpage[o->subtype][0];
        o->model = sp_TexSlots[common_itemTexSlot[o->subtype][0]];
        o->anim = common_itemAnims[o->subtype * 4][o->animIndex];
        Anim_Step(o, o->animStartFrame);
        o->drawMode = 2;
        o->rot = 0;
        o->renderFlags = 0;
        switch (o->subtype) {
        case 9:
            o->renderFlags = 1;
            o->clut = 0x7FC8;
            o->drawMode = 0;
            break;
        case 10:
            o->renderFlags = 1;
            o->clut = 0x7809;
            break;
        }
        o->dispatchList |= 128;
        o->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(o);
        common_KeepPlayerOutDispatch(o);
        break;
    case 2:
        Obj_DispatchIfVisible(o);
        if (!o->substate)
            common_TimerSpawnStageEffect(o);
        break;
    case 3:
        Actor_FreeEnemy(o);
        break;
    }
}

void x01_DispatchSpriteMoveCountCompleted(void);
void x10_DispatchWaveMovePlayerEvent(void);

/* Probably: area-dependent dispatch (g_GameState.unk28 == 1). */
void common_Stage1DispatchHook(void) {
    if (g_GameState.stage == 1) {
        x01_DispatchSpriteMoveCountCompleted();
    } else {
        x10_DispatchWaveMovePlayerEvent();
    }
}

/* Spawn a type-0x1F object at (x, y, z) with parent a0. */
void common_SpawnFallingBlinkWithParent(a0, id, x, y, z) s32 a0; u8 id; s32 x; s32 y; s16 z; {
    Obj *p = Actor_AllocEnemy();
    if (p != NULL) {
        p->active = 1;
        p->type = OBJ_ENEMY_COMMON_STAGE1_HOOK;
        p->subtype = id;
        p->xRef->w = x << 16;
        p->y.w = y << 16;
        p->xRef2->w = z << 16;
        p->parent = (Obj *)a0;
    }
}

/* Spawn a type-0x1F object at (x, y, z) and count it in g_SpawnedType1FCount. */
void common_SpawnType1FCounted(a0, id, x, y, z) s32 a0; u8 id; s32 x; s32 y; s16 z; {
    Obj *p = Actor_AllocEnemy();
    if (p != NULL) {
        p->active = 1;
        p->type = OBJ_ENEMY_COMMON_STAGE1_HOOK;
        p->subtype = id;
        p->xRef->w = x << 16;
        p->y.w = y << 16;
        p->xRef2->w = z << 16;
        g_GameState.spawnCount++;
    }
}

void x03_SetBoundsPalAnimRunning(void);
void x04_SetUpOneFourAppearances(void);

/* Probably: area-dependent dispatch (g_GameState.unk28 == 3). */
void common_Stage3DispatchHook(void) {
    if (g_GameState.stage == 3) {
        x03_SetBoundsPalAnimRunning();
    } else {
        x04_SetUpOneFourAppearances();
    }
}
