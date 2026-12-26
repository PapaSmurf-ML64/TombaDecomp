#include "common.h"
#include "script.h"

extern s32 g_SoundSubBankTable[];
extern u8 g_SoundInitialized;
s32 Seq_StartStage(s16);
extern s32 Sound_QueueCommand(s32, s32);
s32 Loader_PublishEntries(s32);
extern void Loader_Thread(void);
extern void func_8006E048(void);
extern void SsEnd(void);
extern void SpuSetKey(s32, s32);
extern void SsSeqSetVol(s16, s16, s16);
extern u8 g_MovieCdIndex[];
extern u8 g_CdMixParams[];
#ifdef VERSION_JP
extern s16 *g_JpMovieCdFileIds[];
#endif
#ifndef VERSION_JP
void Seq_Mute(void);
#endif
extern s16 g_MovieFileIndices[];
extern u8 g_CdFileTable[][8];
extern s32 SpuReserveReverbWorkArea(s32);
extern s32 SpuSetReverbDepth(void *);
extern u32 SpuSetReverbVoice(s32, u32);
#ifndef VERSION_JP
extern s32 Sound_AllocVoice(s32);
#endif
extern s16 g_SfxVoiceIds[];
extern s16 g_BgmSeqId, g_BgmFadePaused, g_BgmSavedVol;
extern u8 sp_LoadBusy;
extern void Pool_ResetAll(void);
extern u8 g_SfxBankIndex[], g_SfxEntryIndex[];
extern Frame8 *g_SfxBankTable[];
typedef struct { s32 a, b; } IntPair;
extern IntPair g_LoaderRing[];
extern s32 sp_LoaderAllocPtr, sp_SoundLoadEnd, sp_RandSeed;
extern s32 g_SoundLoadTable[];
extern u16 g_SfxPitchOverride, g_SfxVolOverride;
/* Keep the transition flag and mode stores ordered. */
extern volatile u8 g_CardMenuBusy;
extern volatile u16 g_CardMenuCmd, g_CardMenuArg2;
extern u16 g_CardMenuArg1;
extern u16 sp_SavedThreadMode, sp_SavedThreadStep;
extern u8 g_SpuKeyStatus[];
extern s16 g_SfxVoiceQueue[], g_SfxQueuePriority[];
extern s16 g_SfxVoicePriority[];
extern u8 g_PrimBuffers[], g_MovieInputBuf1[], g_MovieOutputBuf0[], g_MovieOutputBuf1[];

extern u8 g_StageLoadedOnce, g_KeepBgmOnEntry;
void Loader_QueueSound(s32);
void Loader_QueueEntry(s32, s32);
void Sound_StopAll(void);
s32 dspsub2_SaveLoadInput(void);

typedef struct {
    u8 *input[2];
    s32 inputIndex;
    u8 *output[2];
    s32 outputIndex;
    TileRect display[2];
    s32 displayIndex;
    TileRect strip;
    s32 complete;
} MovieBuffer;

typedef struct {
    u8 pad0[8];
    u32 frame;
    u8 padC[4];
    u16 width, height;
} MovieFrameHeader;

#ifdef VERSION_EU
extern s16 g_MovieFrameCounts[];
s32 StGetNext(u32 **data, MovieFrameHeader **header);
s32 CdMix(void *mix);
s32 DecDCTvlc(void *data, void *dest);
s32 StFreeRing(void *data);
s32 Seq_ReplacePrimary(s32 i);

/* Poll for a streamed movie frame with retries and submit it to the decoder. */
s32 Movie_AcquireFrameJp(MovieBuffer *buf) {
    /* Keep the descriptor in s1 while s0 holds poll count / frame pointer. */
    register MovieBuffer *b __asm__("s1") = buf;
    u32 *data;
    MovieFrameHeader *header;
    s32 tries = 2000;
    u32 *frame;

    tries = 2000;
retry_loop:
    {
        s32 poll = 2000;

        while (StGetNext(&data, &header)) {
            if (--poll == 0) {
                frame = 0;
                goto check_frame;
            }
        }
        if (header->frame >= g_MovieFrameCounts[sp_MovieId] - 3) {
            *(s16 *)((u8 *)sp_CurThread + 0x48) = 3;
            CdMix(g_CdMixParams);
        }
        if (sp_MovieId == 21 && !*((u8 *)sp_CurThread + 0x68) && header->frame >= 15) {
            Seq_ReplacePrimary(0);
            *((u8 *)sp_CurThread + 0x68) = 1;
        }
        frame = data;
        b->display[0].w = b->display[1].w = header->width;
        b->display[0].h = b->display[1].h = header->height;
        b->strip.h = header->height;
check_frame:
        if (frame) {
            b->inputIndex = 1 - b->inputIndex;
            DecDCTvlc(frame, b->input[b->inputIndex]);
            StFreeRing(frame);
            goto done;
        }
        if (--tries != 0) {
            goto retry_loop;
        }
        return -1;
    }
done:;
}
#endif

/* Set the indexed movie location and issue CD command 0x15 on success. */
void Movie_SeekAndStartCd(s16 i)
{
#ifdef VERSION_JP
    if (CdControl(2, g_CdFileTable[*g_JpMovieCdFileIds[i]], 0))
        CdControlF(0x15, 0);
#else
    if (CdControl(2, g_CdFileTable[g_MovieFileIndices[g_MovieCdIndex[i]]], 0))
        CdControlF(0x15, 0);
#endif
}

extern TileRect g_MovieDispRects[], g_MovieStripRect;
extern s32 g_MovieFrameDone;
/* Publish the buffer swap before reading the display index. */
extern volatile s32 g_MovieOutIdx, g_MovieDispBufIdx;
extern s16 g_MovieStripW, g_MovieStripH;
void DecDCTout(void *buffer, s32 words);
extern MovieBuffer g_MovieBuf;
extern s32 g_MdecInputSlot;
void Movie_InitBuffer(MovieBuffer *, s16, s16, s16, s32);
void Movie_Start(void *location);
#ifdef VERSION_EU
void DecDCTinCallback(void (*callback)(void));
#endif
void DecDCToutCallback(void (*callback)(void));
void DecDCTin(void *buffer, s32 mode);
void StUnSetRing(void);

/* Stream and decode movie frames, then stop the CD and end the task. */
void Movie_Thread(void) {
#ifdef VERSION_EU
    /* Keep the state constants and buffer pointers in EU0 saved registers. */
    register s32 play __asm__("s2") = 1;
    register s32 run __asm__("s4") = 2;
    register s32 stop __asm__("s5") = 3;
    register s32 fail __asm__("s3") = -1;
    register MovieBuffer *b __asm__("s0") = &g_MovieBuf;
    register s32 *complete __asm__("s1") = &b->complete;
    s32 display, state;
    STask *task = sp_CurThread;

    sp_MainState = 1;
    *(u16 *)((u8 *)task + 0x48) = 0;
    *((u8 *)task + 0x68) = 0;
    for (;;) {
        if (sp_MoviePlayFlag == play) {
            *(u16 *)((u8 *)sp_CurThread + 0x48) = stop;
            CdMix(g_CdMixParams);
        }
        state = *(u16 *)((u8 *)sp_CurThread + 0x48);
        if (state == play) goto begin;
        if (state >= 2) goto upper;
        if (state == 0) goto init;
        goto yield;

upper:
        if (state == run) goto decode;
        if (state == stop) goto finish;
        goto yield;

init:
        Movie_InitBuffer(&g_MovieBuf, 384, 272, 704, 272);
        Movie_Start(g_CdFileTable[g_MovieFileIndices[g_MovieCdIndex[sp_MovieId]]]);
        (*(u16 *)((u8 *)sp_CurThread + 0x48))++;
        while (Movie_AcquireFrameJp(&g_MovieBuf) == fail) {}

begin:
        sp_MainState = run;
        *(u16 *)((u8 *)sp_CurThread + 0x48) = run;

decode:
        DecDCTin(b->input[g_MdecInputSlot], 2);
        display = sp_CurBufIdx;
        b->displayIndex = display;
        b->strip.x = g_MovieDispRects[display].x;
        b->strip.y = g_MovieDispRects[display].y;
        /* Index from the descriptor first to preserve the address addition order. */
        DecDCTout(((MovieBuffer *)((u32)b + (g_MovieOutIdx << 2)))->output[0],
                  b->strip.w * b->strip.h / 2);
        while (Movie_AcquireFrameJp(&g_MovieBuf) == fail) {}
        if (!*complete) {
            s32 timeout = 0x800000;
            s32 d = sp_CurBufIdx;
            do {
                if (--timeout == 0) {
                    *complete = play;
                    complete[-3] = d;
                    ((s16 *)complete)[-4] = g_MovieDispRects[d].x;
                    ((s16 *)complete)[-3] = g_MovieDispRects[d].y;
                }
            } while (!g_MovieFrameDone);
        }
        SetDispMask(1);
        g_MovieFrameDone = 0;
        sp_MainState = 3;
        sp_VSyncCount = 0;
        goto yield;

finish:
        DecDCTinCallback(0);
        DecDCToutCallback(0);
        StUnSetRing();
        StClearRing();
        while (!CdControlB(9, 0, 0)) {}
        sp_MainState = 0;
        sp_MoviePlayFlag = 0;
        Thread_ExitSelf();

yield:
        Thread_Yield(1);
    }
#else
    /* Keep the three state constants in saved registers before loading b. */
    register s32 play __asm__("s1") = 1;
    register s32 run __asm__("s2") = 2;
    register s32 stop __asm__("s3") = 3;
    MovieBuffer *b = &g_MovieBuf;
    s32 display, state;
    STask *task = sp_CurThread;

    sp_MainState = 1;
    *(u16 *)((u8 *)task + 0x48) = 0;
    task->step = 0;
    *((u8 *)task + 0x68) = 0;
    for (;;) {
        if (sp_MoviePlayFlag == play) {
            *(u16 *)((u8 *)sp_CurThread + 0x48) = stop;
            CdMix(g_CdMixParams);
        }
        state = *(u16 *)((u8 *)sp_CurThread + 0x48);
        if (state == play) goto begin;
        if (state >= 2) goto upper;
        if (state == 0) goto init;
        goto yield;

upper:
        if (state == run) goto decode;
        if (state == stop) goto finish;
        goto yield;

init:
        Movie_InitBuffer(&g_MovieBuf, 384, 256, 704, 256);
#ifdef VERSION_JP
        Movie_Start(g_CdFileTable[*g_JpMovieCdFileIds[sp_MovieId]]);
#else
        Movie_Start(g_CdFileTable[g_MovieFileIndices[g_MovieCdIndex[sp_MovieId]]]);
#endif
        (*(u16 *)((u8 *)sp_CurThread + 0x48))++;
        while (!Movie_AcquireFrame(&g_MovieBuf)) {}
        goto yield;

begin:
        sp_MainState = run;
        *(u16 *)((u8 *)sp_CurThread + 0x48) = run;

decode:
        while (!sp_CurThread->step) {
            Movie_AcquireFrame(&g_MovieBuf);
        }
        DecDCTin(b->input[g_MdecInputSlot], 2);
        display = sp_CurBufIdx;
        b->displayIndex = display;
        b->strip.x = g_MovieDispRects[display].x;
        b->strip.y = g_MovieDispRects[display].y;
        /* Index from the descriptor first to preserve the address addition order. */
        DecDCTout(((MovieBuffer *)((u32)b + (g_MovieOutIdx << 2)))->output[0],
                  b->strip.w * b->strip.h / 2);
        sp_CurThread->step = 0;
        while (!Movie_AcquireFrame(b) && g_MovieFrameDone != play) {}
        if (!g_MovieFrameDone) {
            do {} while (!b->complete);
        }
        SetDispMask(1);
        g_MovieFrameDone = 0;
        sp_MainState = 3;
        sp_VSyncCount = 0;
        goto yield;

finish:
        DecDCToutCallback(0);
        StUnSetRing();
        StClearRing();
        CdControlB(9, 0, 0);
        sp_MainState = 0;
        sp_MoviePlayFlag = 0;
        Thread_ExitSelf();

yield:
        Thread_Yield(1);
    }
#endif
}

/* Upload one movie strip, then request another or mark the frame complete. */
void Movie_UploadStrip(void) {
    TileRect *strip = &g_MovieStripRect;
    void **buffers = (void **)((u32)strip - 0x20);
    s32 next, display;
    /* Keep the advanced coordinate in one register across the display lookup. */
    register s16 x __asm__("$2");

    LoadImage(strip, buffers[g_MovieOutIdx]);
    next = 1 - g_MovieOutIdx;
    g_MovieOutIdx = next;
    x = strip->x + 16;
    /* Publish the strip position before fetching the display rectangle. */
    *(volatile s16 *)&strip->x = x;
    display = g_MovieDispBufIdx;
    if (x < g_MovieDispRects[display].x + g_MovieDispRects[display].w) {
        DecDCTout(buffers[next], g_MovieStripW * g_MovieStripH / 2);
    } else {
        g_MovieFrameDone = 1;
        strip->x = x - 16;
    }
}

/* Initialise both movie buffers and set the display positions and strip size. */
void Movie_InitBuffer(MovieBuffer *b, s16 x, s16 y, s16 z, s32 w)
{
    b->input[0] = g_PrimBuffers;
    b->input[1] = g_MovieInputBuf1;
    b->output[0] = g_MovieOutputBuf0;
    b->output[1] = g_MovieOutputBuf1;
    b->inputIndex = 0;
    b->outputIndex = 0;
    b->display[0].x = x;
    b->display[0].y = y;
    b->display[1].x = z;
    b->complete = 0;
    b->strip.w = 0x10;
    b->strip.h = 0xE0;
    b->display[1].y = w;
}

void StSetRing(void *buffer, s32 size);
void StSetStream(s32 mode, s32 start, s32 end, void (*before)(void), void (*after)(void));
s32 CdRead2(s32 mode);
extern u8 g_MovieCdMix[];

/* Configure the movie decoder and start reading from the supplied disc location. */
void Movie_Start(void *location) {
    register s32 read_mode; /* Keep the mode in a saved register across retries. */

    DecDCTReset(0);
    DecDCToutCallback(Movie_UploadStrip);
    CdMix(g_MovieCdMix);
    StSetRing(g_StreamRingBuf, 0x20);
    StSetStream(0, 1, -1, 0, 0);
#ifdef VERSION_EU
    read_mode = 0x1C0;
    do {
        while (!CdControl(2, location, 0)) {
        }
    } while (!CdRead2(read_mode));
#else
    while (!CdControl(2, location, 0)) {
    }
    read_mode = 0x1C0;
    while (!CdRead2(read_mode)) {
    }
#endif
}

typedef struct {
    u16 command;
    u16 argument;
} SoundQueueEntry;

extern SoundQueueEntry g_SoundQueue[];
extern s16 g_SoundQueueCount, g_SoundQueueRead, g_SoundQueueWrite;

extern s16 g_BgmFadeInterval, g_BgmFadeTick, g_BgmFadeStep, g_BgmTargetVol;
extern s16 g_PitchBendPeriod, g_PitchBendTimer, g_PitchBendStep, g_PitchBendDuration, g_PitchBendActive, g_PitchBendVoice;
extern s16 g_PitchBendVabId, g_PitchBendProg, g_PitchBendBaseNote, g_PitchBendBaseFine, g_PitchBendNote, g_PitchBendFine;
extern s16 g_BgmFadeActive, g_BgmCurVol;
extern void SsSeqStop(s16);
extern void SsSeqClose(s16);
extern s16 g_JingleSeqId, g_JingleVabId;
void SpuGetAllKeysStatus(u8 *);
s16 SsIsEos(s16, s16);
s32 Sound_StartQueued(s32 command);
s32 Sound_KeyOffVoice(u16 voice);
s32 Sound_SetVoiceParam(s32 command);
s32 Seq_SetPrimaryParam(s32 command);
s32 Seq_SetSecondaryParam(s32 command);
#ifndef VERSION_JP
void Seq_Unmute(void);
#endif

/* Refresh voice priorities, drain the sound queue and advance volume and pitch. */
void Sound_Update(void) {
    s32 i;
    u16 command;

    SpuGetAllKeysStatus(g_SpuKeyStatus);
    for (i = 0; i < 24; i++) {
        if (!g_SpuKeyStatus[i]) {
            g_SfxVoicePriority[i] = 15;
        }
    }
    while (g_SoundQueueCount) {
        command = g_SoundQueue[g_SoundQueueRead].command;
        switch (command & 0xF000) {
        case 0:
            Sound_StartQueued(command);
            break;
        case 0x1000:
            Sound_KeyOffVoice(command & 0xFF);
            break;
        case 0x8000:
            Sound_SetVoiceParam(command);
            break;
        case 0x9000:
            Seq_SetPrimaryParam(command);
            break;
        case 0xA000:
            Seq_SetSecondaryParam(command);
            break;
        }
        g_SoundQueueRead = (g_SoundQueueRead + 1) & 0x7F;
        g_SoundQueueCount--;
    }

#ifdef VERSION_JP
    if (g_BgmFadeActive) {
        if (--g_BgmFadeTick == 0) {
            g_BgmFadeTick = g_BgmFadeInterval;
            if (g_BgmFadeStep < 0) {
                g_BgmCurVol += g_BgmFadeStep;
                if (g_BgmCurVol <= 0) {
                    if (g_BgmSeqId != -1) {
                        SsSeqStop(g_BgmSeqId);
                        SsSeqClose(g_BgmSeqId);
                        g_BgmSeqId = -1;
                    }
                    g_BgmFadeActive = 0;
                }
            } else if (g_BgmCurVol >= g_BgmTargetVol) {
                g_BgmFadeActive = 0;
            }
            SsSeqSetVol(g_BgmSeqId, g_BgmCurVol, g_BgmCurVol);
        }
    }
#else
    if (!g_BgmFadePaused && g_BgmFadeActive) {
        if (--g_BgmFadeTick == 0) {
            g_BgmFadeTick = g_BgmFadeInterval;
            if (g_BgmFadeStep < 0) {
                g_BgmCurVol += g_BgmFadeStep;
                if (g_BgmCurVol <= 0) {
                    if (g_BgmSeqId != -1) {
                        SsSeqStop(g_BgmSeqId);
                        SsSeqClose(g_BgmSeqId);
                        g_BgmSeqId = -1;
                    }
                    g_BgmFadeActive = 0;
                }
            } else if (g_BgmCurVol >= g_BgmTargetVol) {
                g_BgmFadeActive = 0;
            }
            g_BgmSavedVol = g_BgmCurVol;
        }
        SsSeqSetVol(g_BgmSeqId, g_BgmCurVol, g_BgmCurVol);
    }
#endif
    if (g_PitchBendActive) {
        if (--g_PitchBendTimer == 0) {
            g_PitchBendTimer = g_PitchBendPeriod;
            g_PitchBendFine += g_PitchBendStep;
            if (g_PitchBendFine < 0) {
                g_PitchBendFine += 128;
                g_PitchBendNote--;
            } else if (g_PitchBendFine >= 128) {
                g_PitchBendFine -= 128;
                g_PitchBendNote++;
            }
            SsUtChangePitch(g_PitchBendVoice, g_PitchBendVabId, g_PitchBendProg, g_PitchBendBaseNote,
                            g_PitchBendBaseFine, g_PitchBendNote, g_PitchBendFine);
        }
        if (--g_PitchBendDuration == 0) {
            Sound_KeyOffVoice(g_PitchBendVoice);
            g_PitchBendActive = 0;
        }
    }
#ifndef VERSION_JP
    if (g_BgmFadePaused) {
        Seq_Mute();
        if (g_JingleSeqId != -1 && !SsIsEos(g_JingleSeqId, 0)) {
            Seq_Unmute();
        }
    }
#endif
}

extern s16 g_SoundQueueVoices[], sp_SoundPitch[];
extern s32 g_LastSfxVoice;
Frame8 *Sound_GetEntry(u16 i);

/* Start the queued sound if its priority permits, applying the requested overrides. */
s32 Sound_StartQueued(s32 command) {
    u8 *sound = (u8 *)Sound_GetEntry(command & 0x3FF);
    s16 voice = g_SoundQueueVoices[g_SoundQueueRead * 2];
    s16 *priority;
    u8 requested;
    s32 current;

    g_SpuKeyStatus[voice] = 1;
    g_SfxVoiceIds[voice] = -1;
    priority = &g_SfxVoicePriority[voice];
    current = *priority;
    requested = sound[5];
    if (current < requested) {
        return -1;
    }
    *priority = requested;
    switch (command & 0xC00) {
    case 0:
        g_LastSfxVoice = SsUtKeyOnV(voice, sp_SoundPitch[sound[0]], sound[1], sound[2], sound[3], 0, sound[4], sound[4]);
        break;
    case 0x400:
        g_LastSfxVoice = SsUtKeyOnV(voice, sp_SoundPitch[sound[0]], sound[1], sound[2], (s16)g_SfxPitchOverride, 0, sound[4], sound[4]);
        break;
    case 0x800:
        g_LastSfxVoice = SsUtKeyOnV(voice, sp_SoundPitch[sound[0]], sound[1], sound[2], sound[3], 0, (s16)g_SfxVolOverride, (s16)g_SfxVolOverride);
        break;
    case 0xC00:
        g_LastSfxVoice = SsUtKeyOnV(voice, sp_SoundPitch[sound[0]], sound[1], sound[2], (s16)g_SfxPitchOverride, 0, (s16)g_SfxVolOverride, (s16)g_SfxVolOverride);
        break;
    }
    return g_LastSfxVoice;
}

/* Return the sound entry for sound id (two-level table). */
Frame8 *Sound_GetEntry(u16 i) { return g_SfxBankTable[g_SfxBankIndex[i * 2]] + g_SfxEntryIndex[i * 2]; }

/* Key off voice v if it is active; returns -1 if inactive. */
s32 Sound_KeyOffVoice(u16 v)
{
    if (g_SpuKeyStatus[v] != 0) {
        g_SfxVoicePriority[v] = 15;
        return (s16)SsUtKeyOffV(v);
    }
    return -1;
}

/* Set one of two sound params by command class (x & 0xF00). */
s32 Sound_SetVoiceParam(s32 x)
{
    switch (x & 0xF00) {
    case 0: g_SfxPitchOverride = x & 0xFF; break;
    case 0x100: g_SfxVolOverride = x & 0xFF; break;
    }
    return 0;
}

/* Set sequence params by command class (x & 0xF00); class 0x100 is sign-extended. */
s32 Seq_SetPrimaryParam(s32 x)
{
    switch (x & 0xF00) {
    case 0:
        g_BgmFadeInterval = x & 0xFF;
        g_BgmFadeTick = 1;
        break;
    case 0x100:
        x &= 0xFF;
        g_BgmFadeStep = x;
        if (x >= 0x80) g_BgmFadeStep = x | 0xFF00;
        break;
    case 0x200:
        g_BgmTargetVol = x & 0xFF;
        break;
    }
    return 0;
}

extern s32 g_LastSfxVoice;
/* Set sequence params (second set) by command class (x & 0xF00). */
s32 Seq_SetSecondaryParam(s32 x)
{
    switch (x & 0xF00) {
    case 0:
        g_PitchBendPeriod = x & 0xFF;
        g_PitchBendTimer = 1;
        break;
    case 0x100:
        x &= 0xFF;
        g_PitchBendStep = x;
        if (x >= 0x80) g_PitchBendStep = x | 0xFF00;
        break;
    case 0x200:
        g_PitchBendDuration = x & 0xFF;
        break;
    case 0x300:
        g_PitchBendActive = 1;
        g_PitchBendVoice = g_LastSfxVoice;
        break;
    }
    return 0;
}

#ifndef VERSION_JP
/* Allocate an SPU voice 0x10..0x17: first free one, else one whose priority is >= the sound priority; -1 if none. */
s32 Sound_AllocVoice(s32 id)
{
    s32 i;
    u8 prio;
    s32 k;
    for (i = 0x17; i >= 0x10; i--) {
        if (g_SpuKeyStatus[i] == 0 && g_SfxVoiceQueue[i - 0x10] == -1)
            return i;
    }
    i = 0x17;
    k = (u16)id * 2;
    {
        Frame8 *f = g_SfxBankTable[g_SfxBankIndex[k]];
        f += g_SfxEntryIndex[k];
        prio = ((u8 *)f)[5];
    }
    for (; i >= 0x10; i--) {
        if (g_SfxQueuePriority[i - 0x10] >= prio)
            return i;
    }
    return -1;
}
#endif

/* Play the sound and return its allocated channel. */
s32 Sound_PlayGetChannel(s32 id) {
#ifdef VERSION_JP
    s32 i, channel;

    for (i = 0x17; i >= 0x10; i--) {
        if (g_SpuKeyStatus[i] == 0 && g_SfxVoiceQueue[i - 0x10] == -1) {
            channel = i;
            goto found;
        }
    }
    channel = -1;
found:
#else
    s32 channel = Sound_AllocVoice(id);
#endif

    if (channel == -1) {
        return -1;
    }
    if (Sound_QueueCommand((u16)id & 0x3FF, channel) != -1) {
        g_SfxVoiceIds[channel] = id;
    }
    return channel;
}

/* Play sound id with param a (command 0x8000|a, then 0x400|id); returns channel or -1. */
s32 Sound_Play(s32 id, s32 arg)
{
#ifdef VERSION_JP
    /* Keep sound id in s1 and arg in a0 across the free-voice scan. */
    register s32 sid __asm__("s1") = id;
    register s32 arg0 __asm__("a0") = arg;
    s32 i, ch;
    for (i = 0x17; i >= 0x10; i--) {
        if (g_SpuKeyStatus[i] == 0 && g_SfxVoiceQueue[i - 0x10] == -1) {
            ch = i;
            goto found;
        }
    }
    ch = -1;
found:
    if (ch == -1)
        return -1;
    if (Sound_QueueCommand((arg0 & 0xFF) | 0x8000, ch) == -1)
        return -1;
    if (Sound_QueueCommand((sid & 0x3FF) | 0x400, ch) != -1)
        g_SfxVoiceIds[ch] = sid;
    return ch;
#else
    s32 ch = Sound_AllocVoice(id);
    if (ch == -1 || Sound_QueueCommand((arg & 0xFF) | 0x8000, ch) == -1)
        return -1;
    if (Sound_QueueCommand((id & 0x3FF) | 0x400, ch) != -1)
        g_SfxVoiceIds[ch] = id;
    return ch;
#endif
}

/* Like Sound_Play with commands 0x8100 / 0x800. */
s32 Sound_Play2(s32 id, s32 arg)
{
#ifdef VERSION_JP
    /* Keep sound id in s1 and arg in a0 across the free-voice scan. */
    register s32 sid __asm__("s1") = id;
    register s32 arg0 __asm__("a0") = arg;
    s32 i, ch;
    for (i = 0x17; i >= 0x10; i--) {
        if (g_SpuKeyStatus[i] == 0 && g_SfxVoiceQueue[i - 0x10] == -1) {
            ch = i;
            goto found;
        }
    }
    ch = -1;
found:
    if (ch == -1)
        return -1;
    if (Sound_QueueCommand((arg0 & 0xFF) | 0x8100, ch) == -1)
        return -1;
    if (Sound_QueueCommand((sid & 0x3FF) | 0x800, ch) != -1)
        g_SfxVoiceIds[ch] = sid;
    return ch;
#else
    s32 ch = Sound_AllocVoice(id);
    if (ch == -1 || Sound_QueueCommand((arg & 0xFF) | 0x8100, ch) == -1)
        return -1;
    if (Sound_QueueCommand((id & 0x3FF) | 0x800, ch) != -1)
        g_SfxVoiceIds[ch] = id;
    return ch;
#endif
}

/* Set both sound parameters and start playback on the selected channel. */
s32 Sound_PlayWithParams(s32 id, s32 first, s32 second) {
#ifdef VERSION_JP
    /* Keep sound id in s1, first in a0, and second in s3 across the free-voice scan. */
    register s32 sid __asm__("s1") = id;
    register s32 arg0 __asm__("a0") = first;
    register s32 arg2 __asm__("s3") = second;
    s32 i, channel;

    for (i = 0x17; i >= 0x10; i--) {
        if (g_SpuKeyStatus[i] == 0 && g_SfxVoiceQueue[i - 0x10] == -1) {
            channel = i;
            goto found;
        }
    }
    channel = -1;
found:
    if (channel == -1) {
        return -1;
    }
    if (Sound_QueueCommand((arg0 & 0xFF) | 0x8000, channel) == -1) {
        return -1;
    }
    if (Sound_QueueCommand((arg2 & 0xFF) | 0x8100, channel) == -1) {
        return -1;
    }
    if (Sound_QueueCommand((sid & 0x3FF) | 0xC00, channel) != -1) {
        g_SfxVoiceIds[channel] = sid;
    }
    return channel;
#else
    u16 stage = g_Stage;
    s32 channel;

    if ((stage == 2 || stage == 19) && id == 50) {
        id = 97;
    }
    channel = Sound_AllocVoice(id);
    if (channel == -1 ||
        Sound_QueueCommand((first & 0xFF) | 0x8000, channel) == -1 ||
        Sound_QueueCommand((second & 0xFF) | 0x8100, channel) == -1) {
        return -1;
    }
    if (Sound_QueueCommand((id & 0x3FF) | 0xC00, channel) != -1) {
        g_SfxVoiceIds[channel] = id;
    }
    return channel;
#endif
}

/* Stop the previous pitch change and queue a new timed effect on an allocated voice. */
s32 Sound_QueuePitchEffect(s32 id, s32 interval, s32 step, s32 duration) {
#ifdef VERSION_JP
    u8 *entry;
    s32 channel;
    s32 i;

    if (g_PitchBendActive) {
        u16 voice = g_PitchBendVoice;

        if (g_SpuKeyStatus[voice]) {
            g_SfxVoicePriority[voice] = 15;
            SsUtKeyOffV(voice);
        }
        g_PitchBendActive = 0;
    }
    entry = (u8 *)(g_SfxBankTable[g_SfxBankIndex[(u16)id * 2]] + g_SfxEntryIndex[(u16)id * 2]);
    g_PitchBendVabId = sp_SoundPitch[entry[0]];
    g_PitchBendProg = entry[1];
    g_PitchBendBaseNote = g_PitchBendNote = entry[3];
    g_PitchBendBaseFine = g_PitchBendFine = 0;
    for (i = 0x17; i >= 0x10; i--) {
        if (g_SpuKeyStatus[i] == 0 && g_SfxVoiceQueue[i - 0x10] == -1) {
            channel = i;
            goto found;
        }
    }
    channel = -1;
found:
    if (channel == -1) {
        return -1;
    }
    if (Sound_QueueCommand(id & 0x3FF, channel) == -1) {
        return -1;
    }
    if (Sound_QueueCommand((interval & 0xFF) | 0xA000, channel) == -1) {
        return -1;
    }
    if (Sound_QueueCommand((step & 0xFF) | 0xA100, channel) == -1) {
        return -1;
    }
    if (Sound_QueueCommand((duration & 0xFF) | 0xA200, channel) == -1) {
        return -1;
    }
    if (Sound_QueueCommand(0xA300, channel) != -1) {
        g_SfxVoiceIds[channel] = id;
    }
    return channel;
#else
    u16 sound;
    u8 *entry;
    s32 channel;

    if (g_PitchBendActive) {
        u16 voice = g_PitchBendVoice;

        if (g_SpuKeyStatus[voice]) {
            g_SfxVoicePriority[voice] = 15;
            SsUtKeyOffV(voice);
        }
        g_PitchBendActive = 0;
    }
    sound = id;
    entry = (u8 *)(g_SfxBankTable[g_SfxBankIndex[sound * 2]] + g_SfxEntryIndex[sound * 2]);
    g_PitchBendVabId = sp_SoundPitch[entry[0]];
    g_PitchBendProg = entry[1];
    g_PitchBendBaseNote = g_PitchBendNote = entry[3];
    g_PitchBendBaseFine = g_PitchBendFine = 0;
    channel = Sound_AllocVoice(id);
    if (channel == -1 ||
        Sound_QueueCommand(id & 0x3FF, channel) == -1 ||
        Sound_QueueCommand((interval & 0xFF) | 0xA000, channel) == -1 ||
        Sound_QueueCommand((step & 0xFF) | 0xA100, channel) == -1 ||
        Sound_QueueCommand((duration & 0xFF) | 0xA200, channel) == -1) {
        return -1;
    }
    if (Sound_QueueCommand(0xA300, channel) != -1) {
        g_SfxVoiceIds[channel] = sound;
    }
    return channel;
#endif
}

extern s16 sp_SoundPitch[];
/* Key on the voice allocated for sound id using its table entry (pitch from sp_SoundPitch). */
s32 Sound_KeyOn(s32 id)
{
#ifdef VERSION_JP
    /* Keep sound id in v1 across the free-voice scan. */
    register s32 sid __asm__("v1") = id;
    s32 i, ch;
    u8 *e;
    for (i = 0x17; i >= 0x10; i--) {
        if (g_SpuKeyStatus[i] == 0 && g_SfxVoiceQueue[i - 0x10] == -1) {
            ch = i;
            goto found;
        }
    }
    ch = -1;
found:
    sid = (sid & 0x3FF) * 2;
    e = (u8 *)(g_SfxBankTable[g_SfxBankIndex[sid]] + g_SfxEntryIndex[sid]);
    return SsUtKeyOnV((s16)ch, sp_SoundPitch[e[0]], e[1], e[2], e[3], 0, e[4], e[4]);
#else
    s32 ch = Sound_AllocVoice(id);
    u8 *e;
    id = (id & 0x3FF) * 2;
    e = (u8 *)(g_SfxBankTable[g_SfxBankIndex[id]] + g_SfxEntryIndex[id]);
    return SsUtKeyOnV((s16)ch, sp_SoundPitch[e[0]], e[1], e[2], e[3], 0, e[4], e[4]);
#endif
}

/* Like Sound_KeyOn but with an explicit note. */
s32 Sound_KeyOnNote(s32 id, s16 note)
{
#ifdef VERSION_JP
    /* Keep sound id in v1 across the free-voice scan. */
    register s32 sid __asm__("v1") = id;
    s32 i, ch;
    u8 *e;
    for (i = 0x17; i >= 0x10; i--) {
        if (g_SpuKeyStatus[i] == 0 && g_SfxVoiceQueue[i - 0x10] == -1) {
            ch = i;
            goto found;
        }
    }
    ch = -1;
found:
    sid = (sid & 0x3FF) * 2;
    e = (u8 *)(g_SfxBankTable[g_SfxBankIndex[sid]] + g_SfxEntryIndex[sid]);
    return SsUtKeyOnV((s16)ch, sp_SoundPitch[e[0]], e[1], e[2], note, 0, e[4], e[4]);
#else
    s32 ch = Sound_AllocVoice(id);
    u8 *e;
    id = (id & 0x3FF) * 2;
    e = (u8 *)(g_SfxBankTable[g_SfxBankIndex[id]] + g_SfxEntryIndex[id]);
    return SsUtKeyOnV((s16)ch, sp_SoundPitch[e[0]], e[1], e[2], note, 0, e[4], e[4]);
#endif
}

/* Send sound command 0x1000|x. */
void Sound_SendCommand1000(s32 x) { Sound_QueueCommand((x & 0xFF) | 0x1000, x); }

extern s16 g_SfxVoiceQueue[], g_SfxQueuePriority[];
/* Key off all active voices 0x10..0x17. */
void Sound_KeyOffAll(void)
{
    s32 i;
    for (i = 0x10; i < 0x18; i++) {
        if (g_SpuKeyStatus[i]) {
            g_SfxQueuePriority[i - 0x10] = 15;
            g_SfxVoiceQueue[i - 0x10] = -1;
            SsUtKeyOffV(i);
        }
    }
}

/* Seq_StartStage(-1). */
void Seq_StartStageDefault(void) { Seq_StartStage(-1); }

/* Seq_StartStage(x). */
void Seq_StartStageById(s16 x) { Seq_StartStage(x); }

/* Apply the stage and area volume adjustments to a supplied value. */
s32 Seq_AdjustVolumeForStage(s32 value) {
    switch (g_Stage) {
    case 0:
    case 2:
        value += 5;
        break;
    case 6:
        switch (g_Area) {
        case 0:
            value -= 5;
            break;
        /* Separate equal cases preserve the original three-way dispatch. */
        case 1:
            value += 12;
            break;
        case 2:
            value += 12;
            break;
        }
        break;
    case 9:
        switch (g_Area) {
        case 0:
            value -= 11;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            value += 10;
            break;
        }
        break;
    }
    return value;
}

extern u16 g_StageBgmTracks[];
s16 SsSeqOpen(void *data, s16 bank);
void SsSetMVol(s16 left, s16 right);
void SsSeqPlay(s16 id, u8 mode, s16 count);
extern s16 g_BgmVabId, g_BgmVolTable[];
extern u8 g_SpecialBgmTable[][4];
extern u8 g_StageBgmEntries[][4], *g_StageReverbDepths[];
extern s32 g_StageReverbModes[];
void Sound_SetReverb(s32 mode, s16 depth);

/* Start the stage sequence with adjusted volume and area-specific reverb. */
s32 Seq_StartStage(s16 depth) {
    /* Keep the fade target in v1 and copy a1 to s0 across SsSeqSetVol. */
#ifndef VERSION_JP
    register s16 value __asm__("$16");
#endif
    register s32 adjusted __asm__("$5");
    register s32 target __asm__("$3");
    u16 *stage;

    if (g_BgmSeqId != -1) {
        SsSeqStop(g_BgmSeqId);
        SsSeqClose(g_BgmSeqId);
        g_BgmSeqId = -1;
    }
#ifndef VERSION_JP
    g_BgmFadePaused = 0;
#endif
    g_BgmVabId = sp_SoundPitch[g_StageBgmEntries[0][1]];
    g_BgmSeqId = SsSeqOpen(g_SeqDataAddrs[g_StageBgmEntries[0][0]], g_BgmVabId);
    SsSetMVol(100, 100);
    stage = &g_Stage;
    if (g_StageBgmEntries[*stage][2]) {
        SsSeqSetVol(g_BgmSeqId, 0, 0);
        g_BgmCurVol = 0;
        target = (s16)g_StageBgmTracks[*stage];
        switch (g_Stage) {
        case 0:
        case 2:
            target += 5;
            break;
        case 6:
            switch (g_Area) {
            case 0:
                target -= 5;
                break;
            /* Separate equal cases preserve the original three-way dispatch. */
            case 1:
                target += 12;
                break;
            case 2:
                target += 12;
                break;
            }
            break;
        case 9:
            switch (g_Area) {
            case 0:
                target -= 11;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                target += 10;
                break;
            }
            break;
        }
        g_BgmTargetVol = target;
        g_BgmFadeActive = 1;
    } else {
        adjusted = (s16)g_StageBgmTracks[*stage];
        switch (g_Stage) {
        case 0:
        case 2:
            adjusted += 5;
            break;
        case 6:
            switch (g_Area) {
            case 0:
                adjusted -= 5;
                break;
            /* Separate equal cases preserve the original three-way dispatch. */
            case 1:
                adjusted += 12;
                break;
            case 2:
                adjusted += 12;
                break;
            }
            break;
        case 9:
            switch (g_Area) {
            case 0:
                adjusted -= 11;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                adjusted += 10;
                break;
            }
            break;
        }
#ifdef VERSION_JP
        SsSeqSetVol(g_BgmSeqId, adjusted, adjusted);
        g_BgmFadeActive = 0;
#else
        value = adjusted;
        SsSeqSetVol(g_BgmSeqId, value, value);
        g_BgmSavedVol = value;
        g_BgmFadeActive = 0;
#endif
    }
    if (depth < 0) {
        /* Keep the row and area separate from the shared stage index in a0. */
        register s32 area __asm__("$3") = g_Area;
        register u8 *row __asm__("$2") = g_StageReverbDepths[g_Stage];
        Sound_SetReverb(g_StageReverbModes[g_Stage], row[area] << 8);
    } else {
        Sound_SetReverb(1, depth);
    }
    SsSeqPlay(g_BgmSeqId, 1, 1);
    return 0;
}

/* Replace the primary sequence and save its playback volume. */
s32 Seq_ReplacePrimary(s32 i) {
    s16 *volume;

    if (g_BgmSeqId != -1) {
        SsSeqStop(g_BgmSeqId);
        SsSeqClose(g_BgmSeqId);
        g_BgmSeqId = -1;
    }
    g_BgmVabId = sp_SoundPitch[g_SpecialBgmTable[i][1]];
    g_BgmSeqId = SsSeqOpen(g_SeqDataAddrs[g_SpecialBgmTable[i][0]], g_BgmVabId);
    SsSetMVol(100, 100);
#ifdef VERSION_JP
    SsSeqSetVol(g_BgmSeqId, g_BgmVolTable[i], g_BgmVolTable[i]);
    g_BgmFadeActive = 0;
#else
    {
        /* Set up the table base before scaling the saved index. */
        register s16 *table __asm__("$2") = g_BgmVolTable;
        volume = table + i;
    }
    SsSeqSetVol(g_BgmSeqId, *volume, *volume);
#ifdef VERSION_EU
    {
        s16 v = *volume;
        g_BgmFadePaused = 0;
        g_BgmFadeActive = 0;
        g_BgmSavedVol = v;
    }
#else
    g_BgmSavedVol = *volume;
    g_BgmFadeActive = 0;
#endif
#endif
    SsSeqPlay(g_BgmSeqId, 1, 1);
    return 0;
}

/* Prepare the stage's sequence playback or stop and close the active sequence. */
void Seq_PrepareStage(s32 start) {
    if (start) {
        s32 stage = g_Stage;
        /* Keep the playback flags and table value in the retail registers. */
        register s32 active __asm__("$4") = 1;
        register s32 last __asm__("$3");

        g_BgmFadeInterval = active;
        g_BgmFadeTick = active;
        g_BgmFadeActive = active;
        last = g_StageBgmTracks[stage];
        g_BgmFadeStep = -1;
        g_BgmCurVol = last - 1;
    } else {
        if (g_BgmSeqId != -1) {
            SsSeqStop(g_BgmSeqId);
            SsSeqClose(g_BgmSeqId);
            g_BgmSeqId = -1;
        }
        g_BgmFadeActive = 0;
    }
}

#ifndef VERSION_JP
/* Restore the active sequence volume with the stage and area adjustments. */
void Seq_RestoreVolume(void) {
    s32 value;

    if (g_BgmSeqId == -1) {
        return;
    }
    /* The table lookup and adjustment read the stage independently. */
    value = (s16)g_StageBgmTracks[g_GameState.stage];
    switch (g_Stage) {
    case 0:
    case 2:
        value += 5;
        break;
    case 6:
        switch (g_Area) {
        case 0:
            value -= 5;
            break;
        /* Separate equal cases preserve the original three-way dispatch. */
        case 1:
            value += 12;
            break;
        case 2:
            value += 12;
            break;
        }
        break;
    case 9:
        switch (g_Area) {
        case 0:
            value -= 11;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            value += 10;
            break;
        }
        break;
    }
    SsSeqSetVol(g_BgmSeqId, value, value);
    g_BgmFadePaused = 0;
}
#endif

/* Play a secondary sequence, closing the primary sequence for entry 1. */
s32 Seq_PlaySecondary(s32 i) {
    if (g_JingleSeqId != -1) {
        SsSeqStop(g_JingleSeqId);
        SsSeqClose(g_JingleSeqId);
        g_JingleSeqId = -1;
    }
    if (i == 1 && g_BgmSeqId != -1) {
        SsSeqStop(g_BgmSeqId);
        SsSeqClose(g_BgmSeqId);
        g_BgmSeqId = -1;
    }
    g_JingleVabId = sp_SoundPitch[2];
    g_JingleSeqId = SsSeqOpen(g_SeqDataAddrs[i], g_JingleVabId);
    SsSetMVol(100, 100);
    SsSeqSetVol(g_JingleSeqId, 80, 80);
    SsSeqPlay(g_JingleSeqId, 1, 1);
    return 0;
}

/* Queue a sound command unless the pending ring already contains it. */
s32 Sound_QueueCommand(command, argument)
    s16 command;
    s32 argument;
{
    u8 unused[4]; /* Preserve the original stack frame. */
    s32 i;
    s16 count = g_SoundQueueCount;
    s16 cursor = g_SoundQueueRead;
    s32 tail;
    u16 next_count;

    for (i = 0; i < count; i++) {
        if (g_SoundQueue[cursor].command == (u16)command) {
            return -1;
        }
        cursor = (cursor + 1) & 0x7F;
    }

    next_count = g_SoundQueueCount + 1;
    tail = g_SoundQueueWrite;
    g_SoundQueue[tail].command = command;
    g_SoundQueue[tail].argument = argument;
    g_SoundQueueWrite = (tail + 1) & 0x7F;
    g_SoundQueueCount = next_count;
    return 0;
}

/* Stop active sequences, reset voice bookkeeping, and key off all SPU voices. */
void Sound_StopAll(void) {
#ifdef VERSION_JP
    if (g_BgmSeqId != -1) {
        SsSeqStop(g_BgmSeqId);
        SsSeqClose(g_BgmSeqId);
        g_BgmSeqId = -1;
    }
    g_BgmFadeActive = 0;
    g_PitchBendActive = 0;
    g_SoundQueueCount = 0;
    g_SoundQueueRead = g_SoundQueueWrite;
    SpuSetKey(0, 0xFFFFFF);
#else
    s32 voice;
    s16 *ids;
    s16 *levels;
    s16 initialLevel;
    s16 unusedId;

    if (g_BgmSeqId != -1) {
        SsSeqStop(g_BgmSeqId);
        SsSeqClose(g_BgmSeqId);
        g_BgmSeqId = -1;
    }
    if (g_JingleSeqId != -1) {
        SsSeqStop(g_JingleSeqId);
        SsSeqClose(g_JingleSeqId);
        g_JingleSeqId = -1;
    }
    voice = 0;
    initialLevel = 15;
    unusedId = -1;
    ids = g_SfxVoiceIds;
    levels = g_SfxVoicePriority;
    g_BgmFadeActive = 0;
    g_PitchBendActive = 0;
    do {
        *levels = initialLevel;
        *ids = unusedId;
        ids++;
        voice++;
        levels++;
    } while (voice < 24);
    g_SoundQueueWrite = 0;
    g_SoundQueueRead = 0;
    g_SoundQueueCount = 0;
    SpuSetKey(0, 0xFFFFFF);
#endif
}

typedef struct { s32 mask; s32 mode; s16 l, r; s32 pad[3]; } RevAttr;
/* Configure and enable SPU reverb (mode, depth). */
void Sound_SetReverb(s32 mode, s16 depth)
{
    RevAttr r;
    r.mask = 7;
    r.mode = mode | 0x100;
    r.l = depth;
    r.r = depth;
    SpuReserveReverbWorkArea(1);
    SpuSetReverbModeParam(&r);
    SpuSetReverb(1);
    SpuSetReverbDepth(&r);
    SpuSetReverbVoice(1, 0xFFFF);
    SpuSetReverbVoice(0, 0xFF0000);
}

#ifndef VERSION_JP
/* Mute the current sequence (volume 0). */
void Seq_Mute(void) { g_BgmFadePaused = 1; SsSeqSetVol(g_BgmSeqId, 0, 0); }

/* Restore the current sequence volume. */
void Seq_Unmute(void) { g_BgmFadePaused = 0; SsSeqSetVol(g_BgmSeqId, g_BgmSavedVol, g_BgmSavedVol); }
#endif

/* Key off SPU voices 16 through 23. */
void Sound_KeyOffSfxVoices(s32 unused) { SpuSetKey(0, 0xFF0000); }

extern u8 g_SsSeqTableBuf[];
extern s32 g_SpuCommonAttr[], g_SpuCdEnable;
extern s16 g_SpuMasterVolL, g_SpuMasterVolR, g_SpuCdVolL, g_SpuCdVolR;
extern void func_8006BA8C(void);
extern void func_80073AF0(s32);
extern void SsSetTableSize(void *, s16, s16);
extern void SsSetTickMode(s32);
extern u8 SsSetReservedVoice(u8);
extern void SsStart(void);
void Sound_Shutdown(void);

/* Start the sound system and reset voice, bank and sequence state. */
void Sound_Init(void) {
    s32 i;
    s32 empty;

    if (g_SoundInitialized) {
        Sound_Shutdown();
    }
    func_8006BA8C();
    SsSetTableSize(g_SsSeqTableBuf, 4, 1);
    SsSetTickMode(1);
    func_80073AF0(0);
    SpuSetKey(0, 0xFFFFFF);
    SsSetReservedVoice(16);
    g_SpuCommonAttr[0] = 0x2C3;
    g_SpuMasterVolL = 0x3FFF;
    g_SpuMasterVolR = 0x3FFF;
    g_SpuCdVolL = 0x7FFF;
    g_SpuCdVolR = 0x7FFF;
    g_SpuCdEnable = 1;
    SpuSetCommonAttr(g_SpuCommonAttr);
    SsStart();
    g_SoundQueueWrite = 0;
    g_SoundQueueRead = 0;
    g_SoundQueueCount = 0;
#ifndef VERSION_JP
    g_BgmSavedVol = 0;
#endif
    g_BgmFadeActive = 0;
    g_PitchBendActive = 0;
    for (i = 0; i < 24; i++) {
        g_SfxVoicePriority[i] = 15;
        g_SfxVoiceIds[i] = -1;
    }
    /* The bank reset loads its sentinel before the loop index. */
    empty = -1;
    for (i = 7; i >= 0; i--) {
        sp_SoundPitch[i] = empty;
    }
    g_BgmSeqId = -1;
    g_JingleSeqId = -1;
    g_SoundInitialized = 1;
}

/* Shut down the sound system. */
void Sound_Shutdown(void) { g_SoundInitialized = 0; SsEnd(); func_8006E048(); }

