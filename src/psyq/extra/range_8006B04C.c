#include "retail_pad.h"

extern s32 (*D_80097528)(PadState *);
extern s32 (*D_8009752C)(PadState *);
extern void (*D_80097530)(PadState *);

extern s32 func_8006B080(PadState *pad);
extern void func_8006B154(PadState *pad);
extern s32 func_8006B494(PadState *pad);

/* Register the default pad command, ready-check, and response handlers. */
void func_8006B04C(void) {
    D_80097528 = func_8006B080;
    D_8009752C = func_8006B494;
    D_80097530 = func_8006B154;
}
