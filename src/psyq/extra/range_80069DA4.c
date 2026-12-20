#include "retail_pad.h"

void func_8006A3AC(PadState *pad, u8 index);
void func_8006A3EC(PadState *pad);

/* Issue the next table command. */
void func_80069DA4(PadState *pad) {
    switch (pad->stage) {
    case 2:
        func_8006A38C(pad, pad->index);
        break;
    case 3:
        func_8006A3AC(pad, pad->index);
        break;
    case 4:
        if (!pad->unk48)
            func_8006A3CC(pad, pad->index);
        else
            func_8006A3EC(pad);
        break;
    }
}
