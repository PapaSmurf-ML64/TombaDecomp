#define INCLUDE_ASM_USE_MACRO_INC 1
#include "include_asm.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define NULL ((void *)0)

#ifdef VERSION_EU_31
#define EU_BOOT_ASM "asm/regions/eu_boot_31/nonmatchings/eu_boot"
#else
#define EU_BOOT_ASM "asm/regions/eu_boot_30/nonmatchings/eu_boot"
#endif

INCLUDE_ASM(EU_BOOT_ASM, func_80010B48);

INCLUDE_ASM(EU_BOOT_ASM, func_80010C2C);

INCLUDE_ASM(EU_BOOT_ASM, func_80010CCC);

INCLUDE_ASM(EU_BOOT_ASM, func_80010E50);

INCLUDE_ASM(EU_BOOT_ASM, func_800114A0);

INCLUDE_ASM(EU_BOOT_ASM, func_80011668);

INCLUDE_ASM(EU_BOOT_ASM, func_80011804);

INCLUDE_ASM(EU_BOOT_ASM, func_80011C5C);

INCLUDE_ASM(EU_BOOT_ASM, func_80011E54);

INCLUDE_ASM(EU_BOOT_ASM, func_80011EC0);

INCLUDE_ASM(EU_BOOT_ASM, func_80011F24);

INCLUDE_ASM(EU_BOOT_ASM, func_80012040);

INCLUDE_ASM(EU_BOOT_ASM, func_80012098);

INCLUDE_ASM(EU_BOOT_ASM, func_80012104);

INCLUDE_ASM(EU_BOOT_ASM, func_8001217C);

INCLUDE_ASM(EU_BOOT_ASM, func_800121D8);
