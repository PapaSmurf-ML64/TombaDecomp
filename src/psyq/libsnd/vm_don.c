#include "common.h"

extern s16 D_8009C8FC;

/* Enable the sequencer damper. */
void _SsVmDamperOn(void) {
    D_8009C8FC = 2;
}
