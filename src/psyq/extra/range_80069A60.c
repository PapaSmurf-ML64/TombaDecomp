#include "common.h"

extern volatile u16 *D_80097574;

/* Wait until the controller receive-ready status bit is set. */
void func_80069A60(void) {
    while (!(D_80097574[2] & 2))
        ;
}
