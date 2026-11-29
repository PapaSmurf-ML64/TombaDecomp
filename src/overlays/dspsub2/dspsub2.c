#include "common.h"
#include "agentS_obj.h"

/* Memory card event handles (software and hardware sets). */
extern s32 D_8009E45C, D_8009E460, D_8009E464, D_8009E468;
extern s32 D_8009E474, D_8009E478, D_8009E47C, D_8009E480;
extern s32 TestEvent(s32 ev);
extern s32 open(char *name, s32 mode);
extern s32 lseek(s32 fd, s32 off, s32 whence);
extern s32 read(s32 fd, void *buf, s32 n);
extern s32 write(s32 fd, void *buf, s32 n);
extern s32 close(s32 fd);

/* Text draw request at 0x800F5D48 used by func_800EB0DC. */
typedef struct DspText {
    s16 x;
    s16 y;
    s16 kind;
    u16 clut;
    u8 pad8[0x10 - 0x8];
    void *data;  /* 0x10 */
    void *font;  /* 0x14 */
} DspText;
extern DspText D_800F5D48;
extern void **D_800F5C10[];
extern u8 D_800ECD90[];


INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E738C);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E7594);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E7714);

/* Reads `size` bytes at `offset` of a memory card file, 3 attempts.
   Returns 0 on success, -1 on failure. */
s32 func_800E7ACC(char *name, void *buf, s32 offset, s32 size) {
    s32 tries;
    s32 fd;

    for (tries = 3; tries > 0; tries--) {
        fd = open(name, 1);
        if (fd != -1) {
            if (lseek(fd, offset, 0) != -1 && read(fd, buf, size) != -1) {
                close(fd);
                return 0;
            }
            close(fd);
        }
    }
    return -1;
}

/* NONMATCHING notes: card write with 3 retries (create then open+write); GCC hoists blocks<<16 out of the loop and allocates -1 differently. */
INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E7B98);

/* Waits for one of the four card events; returns 0 = done, 1 = error,
   2 = timeout, 3 = new card (probably). */
s32 func_800E7C6C(void) {
    while (1) {
        if (TestEvent(D_8009E474) == 1) {
            return 0;
        }
        if (TestEvent(D_8009E478) == 1) {
            return 1;
        }
        if (TestEvent(D_8009E47C) == 1) {
            return 2;
        }
        if (TestEvent(D_8009E480) == 1) {
            return 3;
        }
    }
}

/* Waits for one of the four card events; returns 0 = done, 1 = error,
   2 = timeout, 3 = new card (probably). */
s32 func_800E7CF0(void) {
    while (1) {
        if (TestEvent(D_8009E45C) == 1) {
            return 0;
        }
        if (TestEvent(D_8009E460) == 1) {
            return 1;
        }
        if (TestEvent(D_8009E464) == 1) {
            return 2;
        }
        if (TestEvent(D_8009E468) == 1) {
            return 3;
        }
    }
}

/* Clears the four hardware card events. */
void func_800E7D74(void) {
    TestEvent(D_8009E474);
    TestEvent(D_8009E478);
    TestEvent(D_8009E47C);
    TestEvent(D_8009E480);
}

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E7DCC);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E7ECC);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E8C84);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E8EB8);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E954C);

/* Stores the XOR checksum of the first n-1 bytes in the last byte. */
u8 func_800E9C54(u8 *p, s32 n) {
    s32 unused;
    u8 sum = 0;
    s32 i;

    for (i = 0; i < n - 1; i++) {
        sum ^= *p++;
    }
    *p = sum;
    return sum;
}

/* Returns 1 if the last byte is the XOR checksum of the first n-1. */
s32 func_800E9C94(u8 *p, s32 n) {
    s32 unused;
    u8 sum = 0;
    s32 i;

    for (i = 0; i < n - 1; i++) {
        sum ^= *p++;
    }
    return *p == sum;
}

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E9CDC);

extern u8 D_800F5700[];
extern u8 D_800F5760[];
extern void func_800EA524(u8 *text, s32 x, s32 y);
extern void func_800EA6B8(s16 x, s16 y);
extern void func_8004F24C(s32 a, s32 b);

/* Window rectangle passed to func_8004C258. */
typedef struct DspWin {
    u8 pad0[8];
    s16 x, y, w, h;
    s16 unk10;
} DspWin;
extern void func_8004C258(DspWin *w, s32 a, s32 b);

/* Probably a yes/no prompt: draws the two option labels (if enabled), the
   cursor on option `sel` (1 or 2) and the window frame. */
void func_800EA448(s32 opt1, s32 opt2, s32 sel) {
    DspWin w;

    if (sel != 0) {
        if (opt1 != 0) {
            func_800EA524(D_800F5700, 0x68, 0x78);
        }
        if (opt2 != 0) {
            func_800EA524(D_800F5760, 0xA8, 0x78);
        }
        if (sel == 1) {
            func_800EA6B8(0x68, 0x70);
        } else if (sel == 2) {
            func_800EA6B8(0xA8, 0x70);
        }
        D_800F5D48.kind = 1;
        func_8004F24C(1, 1);
        w.unk10 = -1;
        w.x = 0x60;
        w.y = 0x68;
        w.w = 0x80;
        w.h = 0x20;
        func_8004C258(&w, 0, 0x14);
    }
}

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EA524);

/* Draws a 0x30 x 0x10 green tile at (x, y) (probably a cursor). */
void func_800EA6B8(s16 x, s16 y) {
    u32 *prim;

    SCR->x0 = x;
    prim = D_1F800164;
    SCR->len = 3;
    SCR->code = 0x60;
    SCR->r0 = 0;
    SCR->g0 = 0xFF;
    SCR->b0 = 0;
    SCR->code = 0x60;
    SCR->y0 = y;
    SCR->w = 0x30;
    SCR->h = 0x10;
    *(STile *)prim = *SCR;
    {
        u32 *ot = D_1F8001E0;
        *prim = (*prim & 0xFF000000) | (ot[1] & 0xFFFFFF);
        D_1F800164 = (u32 *)((u8 *)D_1F800164 + 0x10);
        ot[1] = (ot[1] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
    }
}

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EA7A4);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EAA50);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EAC00);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EAD70);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EB0DC);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EB358);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EB87C);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EBC44);

/* Draws text `idx` of message table `table` at (x, y). */
void func_800EBF1C(s32 table, s32 idx, s16 x, s16 y) {
    D_800F5D48.x = x;
    D_800F5D48.y = y;
    D_800F5D48.kind = 4;
    D_800F5D48.clut = GetClut(0x150, 0x1F0);
    D_800F5D48.data = D_800F5C10[table][idx];
    D_800F5D48.font = D_800ECD90;
    func_800EB0DC(5, 0);
}

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EBFBC);
