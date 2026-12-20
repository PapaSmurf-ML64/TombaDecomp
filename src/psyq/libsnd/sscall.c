#include "common.h"
#include "retail_sound.h"

void _SsVmFlush(void);
void func_8006EEF8(s16 seq, s16 sep);
void _SsSndCrescendo(s16 seq, s16 sep);
void _SsSndDecrescendo(s16 seq, s16 sep);
void _SsSndTempo(s16 seq, s16 sep);
void _SsSndPause(s16 seq, s16 sep);
void _SsSndReplay(s16 seq, s16 sep);
void _SsSndStop(s16 seq, s16 sep);

/* Flush queued voices and process each active sequence once per tick. */
void SsSeqCalledTbyT(void) {
    s32 i, j;

    if (D_8009C970 == 1)
        return;
    D_8009C970 = 1;
    _SsVmFlush();
    for (i = 0; i < D_800A3022; i++) {
        if (D_8009E46C & (1u << i)) {
            for (j = 0; j < D_800A3024; j++) {
                if (D_800A2798[i][j].flags & 1) {
                    func_8006EEF8(i, j);
                    if (D_800A2798[i][j].flags & 0x10)
                        _SsSndCrescendo(i, j);
                    if (D_800A2798[i][j].flags & 0x20)
                        _SsSndDecrescendo(i, j);
                    if (D_800A2798[i][j].flags & 0x40)
                        _SsSndTempo(i, j);
                    if (D_800A2798[i][j].flags & 0x80)
                        _SsSndTempo(i, j);
                }
                if (D_800A2798[i][j].flags & 2)
                    _SsSndPause(i, j);
                if (D_800A2798[i][j].flags & 8)
                    _SsSndReplay(i, j);
                if (D_800A2798[i][j].flags & 4) {
                    _SsSndStop(i, j);
                    D_800A2798[i][j].flags = 0;
                }
            }
        }
    }
    D_8009C970 = 0;
}
