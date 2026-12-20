#include "common.h"

void SpuQuit(void);

/* Shut down the sound processor. */
void func_8006E048(void) {
    SpuQuit();
}
