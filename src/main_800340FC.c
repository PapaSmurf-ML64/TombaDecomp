#include "common.h"
#include "agentC_script.h"
#include "agentC_obj.h"

extern void func_800346A8(u8 *);

INCLUDE_ASM("asm/nonmatchings/main_800340FC", func_800340FC);

INCLUDE_ASM("asm/nonmatchings/main_800340FC", func_800341AC);

extern void (*D_8007D57C[])(u8 *);

/* Runs the update handler D_8007D57C[type] for each active entry of
   D_800A3D08 (10 entries of 0x6C bytes), index kept in scratchpad D_1F800198. */
void func_8003438C(void) {
    u8 *p = D_800A3D08;
    for (D_1F800198 = 0; D_1F800198 < 10; D_1F800198++, p += 0x6C) {
        if (p[0] != 0) {
            D_8007D57C[p[2]](p);
        }
    }
}


/* Probably a screen-fixed object: state 0 saves its position (0x30/0x34),
   state 1 places it relative to the camera scroll (D_1F800176/186) and
   draws it (func_80018D40); id 0x1B is hidden while D_8009C3F0 == 0xFF. */
void func_80034420(u8 *o) {
    switch (o[4]) {
    case 0:
        o[0xD] = 1;
        o[0xF] = 0;
        *(s32 *)(o + 0x30) = *(s16 *)(o + 0x12);
        *(s32 *)(o + 0x34) = *(s16 *)(o + 0x16);
        o[4]++;
        break;
    case 1:
        if (o[3] == 0x1B && D_8009C3F0 == 0xFF) {
            break;
        }
        o[1] = 1;
        *(s16 *)(o + 0x12) = *(s32 *)(o + 0x30) - D_1F800176;
        *(s16 *)(o + 0x16) = *(s32 *)(o + 0x34) - D_1F800186;
        func_80018D40(o);
        break;
    case 2:
        o[4]++;
        break;
    case 3:
        func_800188D0(o);
        break;
    }
}

extern u8 D_8009BCA6;
extern u8 D_800A539A; /* player unk2 (type/variant) */
extern void func_8003F1D4(void);

/* Per-frame player/object update: pick the player variant (unk2) for the
   current stage/area, then (except in stage 6 area 0 and stage 9 areas
   >= 6) run the player handler and, unless area 7 with D_8009BCA6 set, the
   D_800B07D8 entries (func_8003F1D4). */
void func_80034524(void) {
    Obj *pl = &D_800A5398;
    D_800A539A = 0;
    switch (D_8009BCC8) {
    case 2:
        switch (D_8009BCCA) {
        case 0:
            D_800A539A = 1;
            break;
        case 3:
            D_800A539A = 3;
            break;
        }
        break;
    case 5:
    case 8:
        switch (D_8009BCCA) {
        case 0:
        case 2:
            pl->unk2 = 2;
            break;
        }
        break;
    case 0x13:
        switch (D_8009BCCA) {
        case 0:
            D_800A539A = 1;
            break;
        case 2:
            D_800A539A = 2;
            break;
        }
        break;
    }
    if (D_8009BCC8 == 6 && D_8009BCCA == 0) {
        return;
    }
    if (D_8009BCC8 == 9 && D_8009BCCA >= 6) {
        return;
    }
    if (pl->unk0 != 0) {
        func_800346A8((u8 *)pl);
    }
    if (D_8009BCCA == 7 && D_8009BCA6 != 0) {
        return;
    }
    func_8003F1D4();
}

extern void func_80101574(u8 *);
extern void func_800E92C0(u8 *);
extern void func_800EA898(u8 *);
extern void func_800E9ED0(u8 *);

/* Dispatch on obj[2] (type 0..3) to overlay handlers. */
void func_800346A8(u8 *obj) {
    switch (obj[2]) {
    case 0:
        func_80101574(obj);
        break;
    case 1:
        func_800E92C0(obj);
        break;
    case 2:
        func_800EA898(obj);
        break;
    case 3:
        func_800E9ED0(obj);
        break;
    }
}
