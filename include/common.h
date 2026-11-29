#ifndef COMMON_H
#define COMMON_H

#define INCLUDE_ASM_USE_MACRO_INC 1
#include "include_asm.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define NULL ((void *)0)

/* A pair of 16-bit coordinates, passed by value in one register. */
typedef struct { s16 x, y; } SVec2;

#include "functions.h"
#include "obj.h"
#include "globals.h"

#endif
