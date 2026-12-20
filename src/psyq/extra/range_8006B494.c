#include "retail_pad.h"

/* Return zero only when the flag is set and the controller state is 255. */
s32 func_8006B494(PadState *pad) {
    if (!pad->unkE6 || pad->stage != 255)
        return 1;
    return 0;
}
