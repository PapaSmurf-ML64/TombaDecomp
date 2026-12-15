#ifndef AGENTM5_X14_H
#define AGENTM5_X14_H

#include "common.h"

typedef struct {
    s16 unk0, unk2;
    s16 delay;
    s16 unk6;
} X14Timing;

/* Object work area starting at offset 0xB4. */
typedef struct {
    u16 unk0, unk2, unk4;
    u16 angle;
    u16 repeats;
    u16 variant;
    u16 unkC, unkE;
} X14EventWork;

extern u8 D_8009BCC0;

/* Animation and sound helpers shared by the x14 event handlers. */
void func_80115FEC(Obj *parent);
void func_8011CBD0(Obj *obj, s16 index);
void func_8011CC8C(Obj *obj);
void func_8011EB94(void);
void func_8011EBCC(void);

#endif
