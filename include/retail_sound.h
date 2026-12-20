#ifndef RETAIL_SOUND_H
#define RETAIL_SOUND_H

#include "common.h"

/* The controller passes a 32-byte tone record by value. */
typedef struct {
    u8 fields[16];
    u16 adsr1;
    u16 adsr2;
    u8 unk14[12];
} NrpnTone;

#endif
