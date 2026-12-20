#include "common.h"

/* Enable the sequencer damper. */
void _SsVmDamperOn(void) {
    D_8009C8FC = 2;
}
