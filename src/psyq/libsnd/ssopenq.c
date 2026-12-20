#include "common.h"
#include "retail_sound.h"

extern const char D_800162B0[];
s32 _SsInitSoundSeq(s16 seq, s16 bank, u8 *data);

typedef void (*ToneHandler)(s16, s16, s16, NrpnTone, s32, u8);

extern ToneHandler D_8009B6F4;
extern ToneHandler D_8009B6F8;
extern ToneHandler D_8009B6FC;
extern ToneHandler D_8009B700;
extern ToneHandler D_8009B704;
extern ToneHandler D_8009B708;
extern ToneHandler D_8009B70C;
extern ToneHandler D_8009B710;
extern ToneHandler D_8009B714;
extern ToneHandler D_8009B718;
extern ToneHandler D_8009B71C;
extern ToneHandler D_8009B720;
extern ToneHandler D_8009B724;
extern ToneHandler D_8009B728;
extern ToneHandler D_8009B72C;
extern ToneHandler D_8009B730;
extern ToneHandler D_8009B734;
extern ToneHandler D_8009B738;
extern ToneHandler D_8009B73C;
extern ToneHandler D_8009B740;

void _SsNoteOn(s16, s16, u8, u8);
void _SsSetProgramChange(s16, s16, u8);
void _SsSetPitchBend(s16, s16);
void _SsGetMetaEvent(s16, s16, u8);
void _SsSetControlChange(s16, s16, u8);
void _SsContBankChange(s16, s16, u8);
void _SsContDataEntry(s16, s16, u8);
void _SsContMainVol(s16, s16, u8);
void _SsContPanpot(s16, s16, u8);
void _SsContDamper(s16, s16, u8);
void _SsContNrpn1(s16, s16, u8);
void _SsContNrpn2(s16, s16, u8);
void _SsContRpn1(s16, s16, u8);
void _SsContRpn2(s16, s16, u8);
void _SsContExternal(s16, s16, u8);
void _SsContResetAll(s16, s16);

void _SsSetNrpnVabAttr0(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr1(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr2(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr3(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr4(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr5(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr6(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr7(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr8(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr9(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr10(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr11(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr12(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr13(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr14(s16, s16, s16, NrpnTone, s32, u8);
void func_8006D520(s16, s16, s16, NrpnTone, s32, u8);
void _SsSetNrpnVabAttr16(s16, s16, s16, NrpnTone, s32, u8);
void func_8006D56C(s16, s16, s16, NrpnTone, s32, u8);
void func_8006D590(s16, s16, s16, NrpnTone, s32, u8);
void func_8006D5B4(s16, s16, s16, NrpnTone, s32, u8);

/* Claim a sequence slot and install the event and tone handlers. */
s16 SsSeqOpen(void *data, s16 bank) {
    s16 id = 0;
    u8 *seq = data;
    s32 i;
    u8 found;
    s16 result;

    if (D_8009E46C == -1) {
        printf(D_800162B0);
        return -1;
    }
    for (i = 0, found = 0; !found; i++) {
        if ((D_8009E46C & (1u << i)) == 0) {
            id = i;
            found = 1;
        }
    }
    D_8009E46C |= 1u << id;
    result = _SsInitSoundSeq(id, bank, seq);

    D_8009B6B0 = _SsNoteOn;
    D_8009B6B4 = _SsSetProgramChange;
    D_8009B6BC = _SsGetMetaEvent;
    D_8009B6B8[0] = _SsSetPitchBend;
    D_8009B6C0 = _SsSetControlChange;
    D_8009B6C4 = _SsContBankChange;
    D_8009B6CC = _SsContMainVol;
    D_8009B6D0 = _SsContPanpot;
    D_8009B6D4 = _SsContDamper;
    D_8009B6D8 = _SsContNrpn1;
    D_8009B6DC = _SsContNrpn2;
    D_8009B6E0 = _SsContRpn1;
    D_8009B6E4 = _SsContRpn2;
    D_8009B6E8 = _SsContExternal;
    D_8009B6EC = _SsContResetAll;
    D_8009B6C8 = _SsContDataEntry;
    D_8009B6F4 = _SsSetNrpnVabAttr0;
    D_8009B6F8 = _SsSetNrpnVabAttr1;
    D_8009B6FC = _SsSetNrpnVabAttr2;
    D_8009B700 = _SsSetNrpnVabAttr3;
    D_8009B704 = _SsSetNrpnVabAttr4;
    D_8009B708 = _SsSetNrpnVabAttr5;
    D_8009B70C = _SsSetNrpnVabAttr6;
    D_8009B710 = _SsSetNrpnVabAttr7;
    D_8009B714 = _SsSetNrpnVabAttr8;
    D_8009B718 = _SsSetNrpnVabAttr9;
    D_8009B71C = _SsSetNrpnVabAttr10;
    D_8009B720 = _SsSetNrpnVabAttr11;
    D_8009B724 = _SsSetNrpnVabAttr12;
    D_8009B728 = _SsSetNrpnVabAttr13;
    D_8009B72C = _SsSetNrpnVabAttr14;
    D_8009B730 = func_8006D520;
    D_8009B734 = _SsSetNrpnVabAttr16;
    D_8009B738 = func_8006D56C;
    D_8009B73C = func_8006D590;
    D_8009B740 = func_8006D5B4;
    if (result == -1)
        return -1;
    return id;
}
