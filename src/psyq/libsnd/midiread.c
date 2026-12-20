#include "retail_sound.h"

void _SsSndNextSep(s16 id, s16 track);
void _SsGetSeqData(s16 id, s16 track);

/* Advance a track by one tick and consume events that have come due. */
void _SsSeqPlay(s16 id, s16 track) {
    SeqTrack *s = &D_800A2798[id][track];
    s32 elapsed;

    if (s->delay - s->increment > 0) {
        if (s->unk6E > 0) {
            s->unk6E--;
        } else if (s->unk6E == 0) {
            s->unk6E = s->increment;
            s->delay--;
        } else {
            s->delay -= s->increment;
        }
    } else if (s->increment >= s->delay) {
        elapsed = s->delay;
        do {
            do {
                _SsGetSeqData(id, track);
            } while (!s->delay);
            elapsed += s->delay;
        } while (elapsed < s->increment);
        s->delay = elapsed - s->increment;
    }
}

/* Restart the current track or stop it and trigger the next track. */
void _SsSeqGetEof(s16 id, s16 track, u8 event) {
    SeqTrack *s = &D_800A2798[id][track];

    s->iteration++;
    if (s->repeat == 0) {
        s->unk80 = 0;
        s->unk27 = 0;
        s->delay = 0;
        s->cursor = s->start;
    } else if (s->iteration < s->repeat) {
        s->unk80 = 0;
        s->unk27 = 0;
        s->delay = 0;
        s->cursor = s->start;
        s->unkC = s->start;
    } else {
        D_800A2798[id][track].flags &= ~1;
        D_800A2798[id][track].flags &= ~8;
        D_800A2798[id][track].flags &= ~2;
        D_800A2798[id][track].flags |= 0x200;
        D_800A2798[id][track].flags |= 4;
        s->playing = 0;
        s->unkC = s->start;
        if (s->unk3C != 255) {
            s->playing = 0;
            _SsSndNextSep(s->unk3C, s->unk0);
            _SsVmSeqKeyOff(id | ((u16)track << 8));
        }
        _SsVmSeqKeyOff(id | ((u16)track << 8));
        s->delay = s->increment;
    }
}

/* Dispatch a MIDI event with an explicit status byte or running status. */
void _SsGetSeqData(s16 id, s16 track) {
    SeqTrack *s = &D_800A2798[id][track];
    u8 data = *s->cursor++;
    u8 velocity, event;

    if (data & 0x80) {
        s->currentChannel = data & 15;
        switch (data & 0xF0) {
        case 0x90:
            s->unk11 = 0x90;
            event = *s->cursor++;
            velocity = *s->cursor++;
            s->delay = _SsReadDeltaValue(id, track);
            D_8009B6B0(id, track, event, velocity);
            break;
        case 0xB0:
            s->unk11 = 0xB0;
            event = *s->cursor++;
            D_8009B6C0(id, track, event);
            break;
        case 0xC0:
            s->unk11 = 0xC0;
            event = *s->cursor++;
            D_8009B6B4(id, track, event);
            break;
        case 0xE0:
            s->unk11 = 0xE0;
            s->cursor++;
            D_8009B6B8[0](id, track);
            break;
        case 0xF0:
            s->unk11 = 0xFF;
            s->currentChannel = data & 15;
            event = *s->cursor++;
            if (event == 0x2F) {
                _SsSeqGetEof(id, track, event);
            } else {
                D_8009B6BC(id, track, event);
            }
            break;
        }
    } else {
        switch (s->unk11) {
        case 0x90:
            velocity = *s->cursor++;
            s->delay = _SsReadDeltaValue(id, track);
            D_8009B6B0(id, track, data, velocity);
            break;
        case 0xB0:
            D_8009B6C0(id, track, data);
            break;
        case 0xC0:
            D_8009B6B4(id, track, data);
            break;
        case 0xE0:
            D_8009B6B8[0](id, track);
            break;
        case 0xFF:
            if (data == 0x2F) {
                _SsSeqGetEof(id, track, data);
            } else {
                D_8009B6BC(id, track, data);
            }
            break;
        }
    }
}
