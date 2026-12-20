#include "common.h"

/* Disable reverb. */
void func_80070864(void) {
    SpuSetReverb(0);
}

/* Enable reverb. */
void func_80070884(void) {
    SpuSetReverb(1);
}
