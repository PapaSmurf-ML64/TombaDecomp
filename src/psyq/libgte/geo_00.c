#include "common.h"

s32 sin_1(s32 angle);

/* Wrap the angle to one turn and restore its sign. */
s32 rsin(s32 angle) {
    if (angle < 0)
        return -sin_1(-angle & 0xFFF);
    return sin_1(angle & 0xFFF);
}

/* Reflect a wrapped angle into the quarter-wave sine table. */
s32 sin_1(s32 angle) {
    if (angle <= 0x800) {
        if (angle <= 0x400)
            return D_80090DBC[angle];
        return D_80090DBC[0x800 - angle];
    }
    if (angle <= 0xC00)
        return -D_80090DBC[angle - 0x800];
    return -D_80090DBC[0x1000 - angle];
}
