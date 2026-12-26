#ifndef X14_H
#define X14_H

#include "common.h"

typedef struct {
    s16 pad0, pad2;
    s16 delay;
    s16 pad6;
} X14Timing;

/* Object work area starting at offset 0xB4. */
typedef struct {
    u16 pad0, pad2, pad4;
    u16 angle;
    u16 repeats;
    u16 variant;
    u16 padC, active;
} X14EventWork;

extern u8 g_BossIntroFlag;

/* Animation and sound helpers shared by the x14 event handlers. */
void x14_SpawnChildParentPosSubstate(Obj *parent);
void x14_LoadAnimFourBoundingValues(Obj *obj, s16 index);
void x14_PickAnimBoundsBits1(Obj *obj);
void x14_PlayAreaSound(void);
void x14_PlayAreaSound2(void);

#endif
