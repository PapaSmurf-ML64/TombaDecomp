#include "common.h"


/* Fold a 4096-unit turn into the quarter-wave sine table for cosine. */
s32 rcos(s32 angle) {
    if (angle < 0)
        angle = -angle;
    angle &= 0xFFF;
    if (angle <= 0x800) {
        if (angle <= 0x400)
            return D_80090DBC[0x400 - angle];
        return -D_80090DBC[angle - 0x400];
    }
    if (angle <= 0xC00)
        return -D_80090DBC[0xC00 - angle];
    return D_80090DBC[angle - 0xC00];
}
