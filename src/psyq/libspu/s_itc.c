#include "common.h"

s32 TestEvent(s32 event);

/* Poll or wait for the transfer event and remember completion. */
s32 SpuIsTransferCompleted(s32 wait) {
    s32 done;

    if (D_800977E4 == 1 || D_80097C7C == 1) {
        return 1;
    }
    done = TestEvent(D_800977DC);
    if (wait == 1) {
        while (!done) {
            done = TestEvent(D_800977DC);
        }
        D_80097C7C = 1;
        return 1;
    } else if (done == 1) {
        D_80097C7C = done;
    }
    return done;
}
