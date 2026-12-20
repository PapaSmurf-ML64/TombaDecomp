#include "common.h"

void func_800740B4(void);
void _SsInit(void);

/* Initialize callbacks and the SPU before setting up sequences. */
void func_8006BA8C(void) {
    ResetCallback();
    func_800740B4();
    _SsInit();
}
