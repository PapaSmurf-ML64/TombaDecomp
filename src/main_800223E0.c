#include "common.h"
#include "script.h"

extern s32 g_SoundSubBankTable[];
extern u8 g_SoundInitialized;
s32 Seq_StartStage(s16);
extern s32 Sound_QueueCommand(s32, s32);
s32 Loader_PublishEntries(s32);
extern void Loader_Thread(void);
extern void func_8006E048(void);
extern void SsEnd(void);
extern void SpuSetKey(s32, s32);
extern void SsSeqSetVol(s16, s16, s16);
extern u8 g_MovieCdIndex[];
extern s16 g_MovieFileIndices[];
extern u8 g_CdFileTable[][8];
extern s32 SpuReserveReverbWorkArea(s32);
extern s32 SpuSetReverbDepth(void *);
extern u32 SpuSetReverbVoice(s32, u32);
extern s32 Sound_AllocVoice(s32);
extern s16 g_SfxVoiceIds[];
extern s16 g_BgmSeqId, g_BgmFadePaused, g_BgmSavedVol;
extern u8 sp_LoadBusy;
extern void Pool_ResetAll(void);
extern u8 g_SfxBankIndex[], g_SfxEntryIndex[];
extern Frame8 *g_SfxBankTable[];
typedef struct { s32 a, b; } IntPair;
extern IntPair g_LoaderRing[];
extern s32 sp_LoaderAllocPtr, sp_SoundLoadEnd, sp_RandSeed;
extern s32 g_SoundLoadTable[];
extern u16 g_SfxPitchOverride, g_SfxVolOverride;
/* Keep the transition flag and mode stores ordered. */
extern volatile u8 g_CardMenuBusy;
extern volatile u16 g_CardMenuCmd, g_CardMenuArg2;
extern u16 g_CardMenuArg1;
extern u16 sp_SavedThreadMode, sp_SavedThreadStep;
extern u8 g_SpuKeyStatus[];
extern s16 g_SfxVoiceQueue[], g_SfxQueuePriority[];
extern s16 g_SfxVoicePriority[];
extern u8 g_PrimBuffers[], g_MovieInputBuf1[], g_MovieOutputBuf0[], g_MovieOutputBuf1[];

extern u8 g_StageLoadedOnce, g_KeepBgmOnEntry;
void Loader_QueueSound(s32);
void Loader_QueueEntry(s32, s32);
void Sound_StopAll(void);
s32 dspsub2_SaveLoadInput(void);

extern u16 sp_PadPrev;
#ifdef VERSION_JP
extern u16 g_JpPad2Pressed;
extern u16 g_Pad1PollFlag;
#endif

/* Save the button masks and record new presses and releases. */
void Pad_Read(void) {
#ifdef VERSION_JP
    g_PadHeldPrev = g_PadHeld[0];
    g_Pad2HeldPrev = g_PadHeld[1];
    g_PadHeld[0] = *(volatile u16 *)g_RawPadBuf;
    g_PadHeld[1] = ((volatile u16 *)g_RawPadBuf)[1];
    sp_PadPressed = ~g_PadHeldPrev & g_PadHeld[0];
    g_JpPad2Pressed = ~(u16)g_Pad2HeldPrev & g_PadHeld[1];
    sp_PadPrev = ~g_PadHeld[0] & g_PadHeldPrev;
    g_Pad1PollFlag = ~g_PadHeld[1] & (u16)g_Pad2HeldPrev;
#else
    volatile u16 *held = g_PadHeld;
    s32 pressed;
    s32 current;

    g_PadHeldPrev = *held;
    g_Pad2HeldPrev = g_Pad2RawButtons;
    *held = Pad_ReadButtons(0);
    pressed = ~g_PadHeldPrev & *held;
    /* Refer to the array directly to reload the mask before storing the presses. */
    current = g_PadHeld[0];
    sp_PadPressed = pressed;
    sp_PadPrev = ~current & g_PadHeldPrev;
    Pad_UpdateVibration();
#endif
}

/* Set actor unk2E according to the integer X threshold. */
void Obj_SetFacingByX(Obj *a)
{
    Obj *b = a;
    if (((s16 *)a->xRef)[1] > sp_CameraX) {
        a->dirFlags = 1;
    } else {
        b->dirFlags = 0;
    }
}

/* Return whether the actor’s integer X exceeds sp_CameraX. */
s32 Obj_IsRightOfCamera(Obj *a) { return ((s16 *)a->xRef)[1] > sp_CameraX; }

/* Play sound x if p[1] is set. */
void Obj_PlaySoundIfVisible(u8 *p, s32 x) { if (p[1]) Sound_PlayGetChannel(x); }

/* Spawn a type-3 effect actor with kind a and position (b,c,d). */
void Effect_Spawn(u8 a, s16 b, s16 c, s16 d)
{
    u8 *p = Actor_AllocEffect();
    if (p) {
        p[0] = 1;
        p[2] = OBJ_EFFECT_NEAR_PLAYER_ANIM;
        p[3] = a;
        *(s16 *)(p + 0x12) = b;
        *(s16 *)(p + 0x16) = c;
        *(s16 *)(p + 0x1A) = d;
    }
}

/* Linear congruential RNG (seed*0x41C64E6D+12345), returns 16-bit value. */
u16 Rand(void) { sp_RandSeed = sp_RandSeed * 0x41C64E6D + 0x3039; return (sp_RandSeed / 65536) & 0xFFFF; }

/* Move actor X and Y by velocity table entry i. */
void Obj_MoveByTable(Obj *a, u16 i)
{
    Pair16 *p = (Pair16 *)a->moveTable + i;
    Fix32 *x = a->xRef;
    s32 v;
    v = p->dx << 8; x->w += v;
    v = p->dy << 8; a->y.w += v;
}

/* Move actor Y by velocity table entry i. */
void Obj_MoveYByTable(Obj *a, u16 i) { Pair16 *p = (Pair16 *)a->moveTable + i; a->y.w += p->dy << 8; }

/* Move actor X by velocity table entry i. */
void Obj_MoveXByTable(Obj *a, u16 i) { Pair16 *p = (Pair16 *)a->moveTable + i; a->xRef->w += p->dx << 8; }

/* Move actor X and Y by velocity table entry unk2E. */
void Obj_MoveByFacingTable(Obj *a)
{
    Pair16 *p = (Pair16 *)a->moveTable + a->dirFlags;
    Fix32 *x = a->xRef;
    s32 v;
    v = p->dx << 8; x->w += v;
    v = p->dy << 8; a->y.w += v;
}

/* Move actor X by velocity table entry unk2E. */
void Obj_MoveXByFacingTable(Obj *a) { Pair16 *p = (Pair16 *)a->moveTable + a->dirFlags; a->xRef->w += p->dx << 8; }

/* Move actor Y by velocity table entry unk2E. */
void Obj_MoveYByFacingTable(Obj *a) { Pair16 *p = (Pair16 *)a->moveTable + a->dirFlags; a->y.w += p->dy << 8; }

/* Move actor X and Y by entry unk2E of velocity table p. */
void Obj_MoveByCustomTable(Obj *a, Pair16 *p)
{
    Fix32 *x = a->xRef;
    s32 v;
    p += a->dirFlags;
    v = p->dx << 8; x->w += v;
    v = p->dy << 8; a->y.w += v;
}

/* Move actor X by entry unk2E of table p. */
void Obj_MoveXByCustomTable(Obj *a, Pair16 *p) { p += a->dirFlags; a->xRef->w += p->dx << 8; }

/* Set actor velocity (0x80/0x82) from angle/speed (sin/cos tables). */
void Obj_SetVelocityFromAngle(Obj *a, s16 x, s16 y)
{
    s16 u = Math_CosScale2(x, y);
    s16 v = Math_SinTableScale(x, y);
    a->velX = u;
    a->velY = v;
}

/* Set actor velocity (0x80/0x82) from angle/speed. */
void Obj_SetVelocityFromAngle2(Obj *a, s32 x, s32 y)
{
    s16 u = Math_CosScale(x, y);
    s16 v = Math_SinScale(x, y);
    a->velX = u;
    a->velY = v;
}

/* Set actor velocity (0x7C/0x7E) from angle/speed. */
void Obj_SetVelocity2FromAngle(Obj *a, s16 x, s16 y)
{
    s16 u = Math_CosScale(x, y);
    s16 v = Math_SinScale(x, y);
    a->velX2 = u;
    a->velY2 = v;
}

/* Apply velocity (0x80, 0x82) to actor position. */
void Obj_ApplyVelocity(Obj *a) { a->xRef->w += a->velX << 8; a->y.w += a->velY << 8; }

/* Apply X velocity 0x80. */
void Obj_ApplyVelX(Obj *a) { a->xRef->w += a->velX << 8; }

/* Apply Y velocity 0x82. */
void Obj_ApplyVelY(Obj *a) { a->y.w += a->velY << 8; }

/* Apply velocity (0x7C, 0x7E) to actor position. */
void Obj_ApplyVelocity2(Obj *a) { a->xRef->w += a->velX2 << 8; a->y.w += a->velY2 << 8; }

/* Apply X velocity 0x7C. */
void Obj_ApplyVelX2(Obj *a) { a->xRef->w += a->velX2 << 8; }

/* Apply Y velocity 0x7E. */
void Obj_ApplyVelY2(Obj *a) { a->y.w += a->velY2 << 8; }

/* (sin-ish table[a] * b) >> 12. */
s16 Math_SinScale(s16 a, s16 b) { return (g_SinTable256[a] * b * 16) >> 16; }

/* (table g_CosTable256[a] * b) >> 12. */
s16 Math_CosScale(s16 a, s16 b) { return (g_CosTable256[a] * b * 16) >> 16; }

/* (table g_SinTable[a] * b) >> 12. */
s16 Math_SinTableScale(s16 a, s16 b) { return (g_SinTable[a] * b * 16) >> 16; }

/* (table g_CosTable256[a] * b) >> 12. */
s16 Math_CosScale2(s16 a, s16 b) { return (g_CosTable256[a] * b * 16) >> 16; }

/* Reload the animation countdown from the current frame. */
void Anim_ReloadCountdown(Obj *a) { a->animTimer = ((Frame8 *)a->anim)->duration & 0x3FFF; }

/* Reload the animation countdown from unk20. */
void Anim_ReloadTimer(Obj *a) { a->animTimer = a->timer; }

/* Step the animation pointer by n entries and reload the countdown. */
void Anim_Step(Obj *a, s16 n) { a->animTimer = ((Frame8 *)a->anim)[n].duration & 0x3FFF; a->anim = (Frame8 *)a->anim + n; }

/* Step the animation using the duration stored in each frame. */
s32 Anim_Tick(Obj *obj) {
    Frame8 *frame;

    if (--obj->animTimer == 0) {
        frame = obj->anim;
        switch (frame->duration & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            break;
        case 0x4000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            break;
        case 0x8000:
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            return 1;
        case 0xC000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Step the animation using the object's fixed frame duration. */
s32 Anim_TickFixedDuration(Obj *obj) {
    Frame8 *frame;

    if (--obj->animTimer == 0) {
        frame = obj->anim;
        switch (frame->duration & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            obj->animTimer = obj->timer;
            break;
        case 0x4000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            obj->animTimer = obj->timer;
            break;
        case 0x8000:
            obj->animTimer = obj->timer;
            return 1;
        case 0xC000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            obj->animTimer = obj->timer;
            return 1;
        }
    }
    return 0;
}
