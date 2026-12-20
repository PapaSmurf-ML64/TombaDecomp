#include "retail_pad.h"

extern PadState *(*D_80097524)(s32);
extern PadState *D_80097544;
extern s32 D_8009755C;
extern s32 func_800691C4(void);
extern void func_800691D8(void);
extern void func_800692A4(void);

/* Read and clear the pending controller value. */
s32 func_800689FC(void) {
    return func_800691C4();
}

/* Start controller processing. */
void func_80068A1C(void) {
    func_800691D8();
}

/* Stop controller processing. */
void func_80068A3C(void) {
    func_800692A4();
}

/* Check for value 8 in the enabled port table. */
s32 func_80068A5C(s32 port) {
    if (D_8009755C)
        return D_80097544[port >> 4].type == 8;
    return 0;
}

/* Remap controller states 2, 3 and 6 when the status checks are active. */
s32 func_80068AA8(s32 port) {
    PadState *p = D_80097524(port);

    if ((p->request.word & 0xFFFF0000) || (p != p->parent && p->unk38) || *p->result) {
        switch (p->status) {
        case 2:
            return 1;
        case 3:
            return 1;
        case 6:
            return 4;
        }
    }
    return p->status;
}
