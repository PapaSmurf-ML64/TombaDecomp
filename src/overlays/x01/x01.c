#include "common.h"

/* Interpolate the height for each sloped section of the current area. */
void func_80115910(u8 *obj) {
    s16 x = (*(Fix32 **)(obj + 0x34))->h.i;

    if (D_8009BCCA == 0) {
        if (x < 1697) {
            ((Fix32 *)(obj + 0x30))->h.i = x * 170 / 1696 - 170;
        } else if (x < 2628) {
            ((Fix32 *)(obj + 0x30))->h.i = 0;
        } else if (x < 2728) {
            x -= 2628;
            x = x * -290 / 99;
            ((Fix32 *)(obj + 0x30))->h.i = x;
        } else {
            ((Fix32 *)(obj + 0x30))->h.i = -290;
        }
    } else if (D_8009BCCA == 1) {
        if (D_8009C62B & 1) {
            ((Fix32 *)(obj + 0x30))->h.i = -237;
        }
    } else if (D_8009BCCA == 2) {
        if (D_8009C1A5 == 255) {
            if (x < 280) {
                ((Fix32 *)(obj + 0x30))->h.i = -258;
            } else if (x < 320) {
                x -= 280;
                ((Fix32 *)(obj + 0x30))->h.i = x * 208 / 40 - 258;
            } else if (x < 1809) {
                ((Fix32 *)(obj + 0x30))->h.i = -50;
            } else if (x < 1842) {
                x -= 1809;
                ((Fix32 *)(obj + 0x30))->h.i = x * -208 / 33 - 50;
            } else {
                ((Fix32 *)(obj + 0x30))->h.i = -258;
            }
        }
    } else if (D_8009BCCA == 3) {
        if (x < 900) {
            ((Fix32 *)(obj + 0x30))->h.i = -418;
        } else if (x < 1141) {
            x -= 900;
            ((Fix32 *)(obj + 0x30))->h.i = x * -155 / 240 - 418;
        } else if (x < 1401) {
            ((Fix32 *)(obj + 0x30))->h.i = -573;
        } else if (x < 1741) {
            x -= 1400;
            ((Fix32 *)(obj + 0x30))->h.i = x * -127 / 340 - 573;
        } else if (x < 2061) {
            ((Fix32 *)(obj + 0x30))->h.i = -700;
        } else if (x < 2371) {
            x -= 2060;
            ((Fix32 *)(obj + 0x30))->h.i = x * 160 / 310 - 700;
        } else if (x < 2800) {
            x -= 2370;
            ((Fix32 *)(obj + 0x30))->h.i = x * 28 / 390 - 540;
        }
    } else if (D_8009BCCA == 4) {
        if (x < 1761) {
            ((Fix32 *)(obj + 0x30))->h.i = -710;
        } else if (x < 2216) {
            x -= 1760;
            ((Fix32 *)(obj + 0x30))->h.i = x * 230 / 455 - 710;
        }
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80115CE0);

void func_80115CE0(Obj *obj);

/* Run the object update. */
void func_801167E0(Obj *obj) {
    func_80115CE0(obj);
}
