#ifndef AGENTM4_LIST_H
#define AGENTM4_LIST_H

#include "common.h"

/* One image and its position in a text object's display list. */
typedef struct {
    s16 id;
    u16 clut;
    s16 x, y;
} ListEntA;

extern ListEntA D_800A4140[][0x80];

#endif
