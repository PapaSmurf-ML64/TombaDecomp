#ifdef VERSION_JP
#define g_EvilPigsDefeated D_8009C62B_us_decl
#include "common.h"
#undef g_EvilPigsDefeated
extern u8 g_EvilPigsDefeated[];
#else
#include "common.h"
#endif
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
extern s16 sp_SoundPitch[];
extern s16 g_MovieFileIndices[];
#ifdef VERSION_JP
typedef struct {
    u8 pos[4];
    u32 size;
} CdFileInfo;
extern CdFileInfo g_CdFileTable[];
#else
extern u8 g_CdFileTable[][8];
#endif
extern s32 SpuReserveReverbWorkArea(s32);
extern s32 SpuSetReverbDepth(void *);
extern u32 SpuSetReverbVoice(s32, u32);
extern s32 Sound_AllocVoice(s32);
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

extern s32 g_VabBodyAddrs[], g_VabHeaderAddrs[];

typedef struct {
    s16 id;
    u8 slot;
    u8 tag;
    s32 dest;
    s32 size;
    s32 offset;
    s32 flags;
} Resource;

extern s32 g_CdRetryCount;
extern IntPair *sp_LoaderRingPtr;
extern Resource *sp_LoaderResPtr;
extern void *sp_LoaderDestPtr;
#ifdef VERSION_JP
extern volatile u32 sp_LoaderStatus;
#else
extern u32 sp_LoaderStatus;
#endif
extern u32 g_LoaderDestTable[][2];
s32 CdSync(s32, void *);
s32 CdRead(s32, void *, s32);
s32 CdReadSync(s32, void *);
#ifdef VERSION_JP
s32 CdGetSector(void *, s32);
void Loader_CdReadyCallbackJp(u8 status, u8 *result);
#endif
void SsVabClose(s16);
u32 SpuSetTransferStartAddr(u32);
u32 SpuWrite(void *, u32);
s32 SpuIsTransferCompleted(s32);
s16 SsVabFakeHead(void *, s16, u32);
s16 SsVabFakeBody(s16);

/* The loader keeps its primary state in the last halfword of STask.pad14. */
#define LOADER_STATE (*(u16 *)((u8 *)sp_CurThread + 0x48))

/* Read queued resources and dispatch decompression, image uploads and sound banks. */
void Loader_Thread(void) {
    TileRect rect;
    u8 mode;
    s32 status;
    s32 start, i, headers;
#ifdef VERSION_JP
    u32 *headerBase;
#endif
    s32 bodies;
#ifdef VERSION_JP
    s32 transferSize;
#else
    /* Keep the resolved length in s2 across the SPU calls. */
    register s32 transferSize asm("s2");
#endif
    u32 *block, *bodyBase, *bodyCursor;
    u32 *headerCursor;
#ifndef VERSION_JP
    /* Keep the header base in s3 so the count is read through the cursor. */
    register u32 *headerBase asm("s3");
#endif
    u32 offset;
    u32 addr;
    void *src;
    void *dest;

#ifndef VERSION_JP
    sp_LoadReady = 0;
#endif
    g_CdRetryCount = 0;
    mode = 0x80;
    LOADER_STATE = 0;
    sp_CurThread->mode = 0;
    while (!CdControl(14, &mode, 0)) {
    }
    for (;;) {
        switch (LOADER_STATE) {
        case 0:
            if (sp_LoaderRingWrite != sp_LoaderRingRead) {
                LOADER_STATE++;
            }
            break;
        case 1:
            sp_LoaderRingPtr = &g_LoaderRing[sp_LoaderRingRead];
            sp_LoaderResPtr = (Resource *)sp_LoaderRingPtr->a;
#ifdef VERSION_JP
            if (CdControl(2, g_CdFileTable[sp_LoaderResPtr->id].pos, 0)) {
                CdControlF(0x15, 0);
                LOADER_STATE++;
            }
            break;
        case 2:
            status = CdSync(1, 0);
            if (status == 2) {
                sp_LoaderStatus = (g_CdFileTable[sp_LoaderResPtr->id].size + 2047) >> 11;
                switch (sp_LoaderResPtr->flags & 15) {
                case 0:
                case 3:
                    if (sp_LoaderResPtr->flags & 16) {
                        sp_LoaderDestPtr = g_PrimBuffers;
                    } else {
                        sp_LoaderDestPtr = g_ScorePopupPool;
                    }
                    break;
                case 1:
                case 2:
                case 4:
                    sp_LoaderDestPtr = (void *)sp_LoaderRingPtr->b;
                    break;
                }
                CdReadyCallback(Loader_CdReadyCallbackJp);
                if (CdControlF(6, 0)) {
                    LOADER_STATE++;
                }
            } else if (status == 5) {
                s32 count = g_CdRetryCount;
                LOADER_STATE = 1;
                g_CdRetryCount = count + 1;
            }
            break;
        case 3:
            if ((s32)sp_LoaderStatus <= 0) {
                status = CdSync(1, 0);
                if (status == 2) {
                    if (sp_LoaderStatus == 0) {
                        u16 next = LOADER_STATE + 1;
                        g_CdRetryCount = 0;
                        LOADER_STATE = next;
                    } else {
                        goto retry_cd;
                    }
                } else if (status == 5) {
                retry_cd: {
                    s32 count = g_CdRetryCount;
                    LOADER_STATE = 1;
                    g_CdRetryCount = count + 1;
                }
                }
            }
            break;
        case 4:
#else
            CdControlF(2, g_CdFileTable[sp_LoaderResPtr->id]);
            LOADER_STATE++;
            break;
        case 2:
            status = CdSync(1, 0);
            if (status == 2) {
                LOADER_STATE++;
            } else if (status == 5) {
                s32 count = g_CdRetryCount;
                LOADER_STATE = 1;
                g_CdRetryCount = count + 1;
            }
            break;
        case 3:
            sp_LoaderStatus = (*(u32 *)&g_CdFileTable[sp_LoaderResPtr->id][4] + 2047) >> 11;
            switch (sp_LoaderResPtr->flags & 15) {
            case 0:
            case 3:
                if (sp_LoaderResPtr->flags & 16) {
                    sp_LoaderDestPtr = g_PrimBuffers;
                } else {
                    sp_LoaderDestPtr = g_ScorePopupPool;
                }
                break;
            case 1:
            case 2:
            case 4:
                sp_LoaderDestPtr = (void *)sp_LoaderRingPtr->b;
                break;
            }
            if (!CdRead(sp_LoaderStatus, sp_LoaderDestPtr, 0x80)) {
                g_CdRetryCount++;
            } else {
                LOADER_STATE++;
            }
            break;
        case 4:
            status = CdReadSync(1, 0);
            if (!status) {
                LOADER_STATE++;
            } else if (status == -1) {
                s32 count = g_CdRetryCount;
                LOADER_STATE = 1;
                g_CdRetryCount = count + 1;
            }
            break;
        case 5:
#endif
            switch (sp_CurThread->mode) {
            case 0:
                switch (sp_LoaderResPtr->flags & 15) {
                case 0:
                    switch (sp_LoaderResPtr->tag & 0xF0) {
                    case 0x10: sp_CurThread->mode = 2; break;
                    case 0x90: sp_CurThread->mode = 5; break;
                    }
                    break;
                case 1:
                    sp_CurThread->mode++;
                    break;
                case 2:
                case 4:
                    if ((sp_LoaderResPtr->tag & 0xF0) == 0x90) {
                        sp_CurThread->mode = 5;
                    } else {
                        goto finish;
                    }
                    break;
                case 3:
                    sp_CurThread->mode = 4;
                    break;
                }
                break;
            case 1:
                if (sp_LoaderResPtr->flags & 16) {
                    Lz_Decompress((void *)sp_LoaderRingPtr->b, g_PrimBuffers);
                } else {
                    Lz_Decompress((void *)sp_LoaderRingPtr->b, g_ScorePopupPool);
                }
                sp_CurThread->mode++;
                /* Fall through to upload the decompressed image. */
            case 2:
                /* Image descriptors pack the rectangle into the size and offset words. */
                rect.x = ((s16 *)sp_LoaderResPtr)[4];
                rect.y = ((s16 *)sp_LoaderResPtr)[5];
                rect.w = ((s16 *)sp_LoaderResPtr)[6];
                rect.h = ((s16 *)sp_LoaderResPtr)[7];
                if (sp_LoaderResPtr->flags & 16) {
                    LoadImage(&rect, g_PrimBuffers);
                } else {
                    LoadImage(&rect, g_ScorePopupPool);
                }
                sp_CurThread->mode++;
                break;
            case 3:
#ifndef VERSION_JP
                DrawSync(0);
#endif
                goto finish;
            case 4:
                /* Fetch the destination before selecting the source buffer. */
                if (sp_LoaderResPtr->flags & 16) {
                    do {
                        dest = (void *)sp_LoaderRingPtr->b;
                    } while (0);
                    src = g_PrimBuffers;
                } else {
                    do {
                        dest = (void *)sp_LoaderRingPtr->b;
                    } while (0);
                    src = g_ScorePopupPool;
                }
                Lz_Decompress(src, dest);
                goto finish;
            case 5:
#ifdef VERSION_JP
                block = (u32 *)sp_LoaderRingPtr->b;
                headerBase = (u32 *)((u8 *)block + block[0]);
                bodyBase = (u32 *)((u8 *)block + block[1]);
                headerCursor = headerBase;
                bodyCursor = bodyBase;
                start = sp_LoaderResPtr->tag & 15;
                headers = *headerCursor / 4 - 1;
                bodies = *bodyCursor / 4 - 1;
                for (i = 0; i < headers; i++) {
                    if (sp_SoundPitch[start + i] != -1) {
                        SsVabClose(sp_SoundPitch[start + i]);
                    }
                }
                for (i = 0; i < headers; i++) {
                    g_VabHeaderAddrs[start + i] = (s32)headerBase + *headerCursor++;
                }
                for (i = 0; i < bodies; i++) {
                    g_VabBodyAddrs[start + i] = (s32)bodyBase + *bodyCursor++;
                }
                addr = g_LoaderDestTable[((s16 *)sp_LoaderResPtr)[7]][0];
                for (i = 0; i < headers; i++) {
                    s32 length;

                    if (i == headers - 1) {
                        length = (s32)bodyBase + *bodyCursor - g_VabBodyAddrs[start + i];
                    } else {
                        length = g_VabBodyAddrs[start + i + 1] - g_VabBodyAddrs[start + i];
                    }
                    transferSize = length;
                    SpuSetTransferStartAddr(addr);
                    SpuWrite((void *)g_VabBodyAddrs[start + i], transferSize);
                    SpuIsTransferCompleted(1);
                    sp_SoundPitch[start + i] = SsVabFakeHead((void *)g_VabHeaderAddrs[start + i], -1, addr);
                    SsVabFakeBody(sp_SoundPitch[start + i]);
                    addr += transferSize;
                }
#else
                start = sp_LoaderResPtr->tag & 15;
                if (start == 15) {
                    start = 0;
                }
                block = (u32 *)sp_LoaderRingPtr->b;
                offset = block[1];
                headerBase = (u32 *)((u8 *)block + offset);
                headerCursor = headerBase;
                offset = block[0];
                bodyBase = (u32 *)((u8 *)block + offset);
                bodyCursor = bodyBase;
                headers = *headerCursor / 4 - 1;
                bodies = *bodyCursor / 4 - 1;
                for (i = 0; i < headers; i++) {
                    if (sp_SoundPitch[start + i] != -1) {
                        SsVabClose(sp_SoundPitch[start + i]);
                    }
                }
                for (i = 0; i < headers; i++) {
                    /* Load the relative header offset into v0 before indexing the table. */
                    register u32 value asm("v0") = *headerCursor++;
                    g_VabHeaderAddrs[start + i] = (s32)headerBase + value;
                }
                for (i = 0; i < bodies; i++) {
                    g_VabBodyAddrs[start + i] = (s32)bodyBase + *bodyCursor++;
                }
                addr = g_LoaderDestTable[((s16 *)sp_LoaderResPtr)[7]][0];
                for (i = 0; i < headers; i++) {
                    s32 length;

                    if (i == headers - 1) {
                        length = (s32)bodyBase + *bodyCursor - g_VabBodyAddrs[start + i];
                    } else {
                        length = g_VabBodyAddrs[start + i + 1] - g_VabBodyAddrs[start + i];
                    }
                    transferSize = length;
                    SpuSetTransferStartAddr(addr);
                    SpuWrite((void *)g_VabBodyAddrs[start + i], transferSize);
                    SpuIsTransferCompleted(1);
                    sp_SoundPitch[start + i] = SsVabFakeHead((void *)g_VabHeaderAddrs[start + i], -1, addr);
                    SsVabFakeBody(sp_SoundPitch[start + i]);
                    addr += transferSize;
                }
#endif
            finish:
                sp_CurThread->mode = 0;
                LOADER_STATE++;
                break;
            }
            break;
#ifdef VERSION_JP
        case 5:
            sp_LoaderRingRead = (sp_LoaderRingRead + 1) & 127;
            if (sp_LoaderRingWrite == sp_LoaderRingRead) {
                sp_LoadReady = 1;
                Thread_ExitSelf();
            } else {
                LOADER_STATE = 1;
            }
            break;
#else
        case 6:
            sp_LoaderRingRead = (sp_LoaderRingRead + 1) & 127;
            if (sp_LoaderRingWrite == sp_LoaderRingRead) {
                sp_LoadReady = 1;
                Thread_ExitSelf();
            } else {
                LOADER_STATE = 1;
                sp_CurThread->mode = 0;
            }
            break;
#endif
        }
        Thread_Yield(1);
    }
}

#undef LOADER_STATE

#ifdef VERSION_JP
/* JP CD ready callback: read one sector into sp_LoaderDestPtr and pause on completion or error. */
void Loader_CdReadyCallbackJp(u8 status, u8 *result) {
    if (status == 1) {
        CdGetSector(sp_LoaderDestPtr, 0x200);
        sp_LoaderStatus = sp_LoaderStatus - 1;
        sp_LoaderDestPtr = (u8 *)sp_LoaderDestPtr + 0x800;
        if (sp_LoaderStatus != 0) {
            return;
        }
    } else {
        sp_LoaderStatus = -1;
    }
    CdReadyCallback(0);
    CdControlF(9, 0);
}
#endif

/* Stub returning 0. */
s32 Loader_NopStub(void) {
#ifdef VERSION_JP
    sp_LoaderRingRead = 0;
    sp_LoaderRingWrite = 0;
#endif
    return 0;
}

/* Append (y,x) to the 128-entry ring buffer g_LoaderRing. */
void Loader_RingAppend(s32 x, s32 y) { s32 i = sp_LoaderRingWrite; g_LoaderRing[i].a = y; g_LoaderRing[i].b = x; sp_LoaderRingWrite = (i + 1) & 0x7F; }

#ifdef VERSION_JP
extern u16 g_CdLoadReadyFlag;

/* JP synchronous CD file read with optional VRAM LoadImage upload. */
s32 Loader_ReadCdSyncJp(void *dest, Resource *desc) {
    TileRect rect;

    if (g_CdLoadReadyFlag != 0) {
        return -1;
    }
    sp_LoaderDestPtr = dest;
    if (CdControl(2, g_CdFileTable[desc->id].pos, 0)) {
        sp_LoaderStatus = (g_CdFileTable[desc->id].size + 2047) >> 11;
        CdRead(sp_LoaderStatus, sp_LoaderDestPtr, 0x80);
    }
    if (CdReadSync(0, 0) == -1) {
        return -1;
    }
    if ((desc->tag & 0xF0) == 0x10) {
        rect.x = ((s16 *)desc)[4];
        rect.y = ((s16 *)desc)[5];
        rect.w = ((s16 *)desc)[6];
        rect.h = ((s16 *)desc)[7];
        LoadImage(&rect, dest);
    }
    return g_CdFileTable[desc->id].size;
}
#endif

/* Load sound bank entry i. */
void SoundBank_Load(s32 a, s32 i) {
#ifdef VERSION_JP
    Loader_PublishEntries(((s32 **)g_SoundSubBankTable)[a][i]);
    sp_LoadReady = 0;
    if (g_CdLoadReadyFlag == 0) {
        Thread_Open(2, Loader_Thread);
    }
#else
    Loader_PublishEntries(g_SoundSubBankTable[i]);
#endif
}

#ifndef VERSION_JP
/* Start the sound loader thread (slot 2, Loader_Thread). */
void Loader_Start(void) { sp_LoadReady = 0; Thread_Open(2, Loader_Thread); }

extern u8 sp_LoadedOverlayId;
extern s32 g_LoaderInitList[];
extern u16 g_CdLoadReadyFlag;
/* Load sound bank i (if not already loaded) and wait for the loader thread. */
void SoundBank_LoadAndWait(s32 i)
{
    if (sp_LoadedOverlayId != i + 1) {
        sp_LoadedOverlayId = i + 1;
        Loader_PublishEntries(g_LoaderInitList[i]);
        sp_LoadReady = 0;
        Thread_Open(2, Loader_Thread);
        while (sp_LoadReady == 0) {
            if (g_CdLoadReadyFlag == 0) break;
            Thread_Yield(1);
        }
    }
}
#endif

/* Sound bank table: per bank, [0] header entry, [1..] sub-bank entries. */
extern s32 *g_LoaderEntryTables[];
extern s32 sp_LoaderSlotAddrs[], sp_SoundSubBankEnd;
/* Load sound bank a header (or key off all voices when c == 0) and its sub-bank b; remember load addresses. */
void SoundBank_LoadHeader(s32 a, s32 b, s32 c)
{
#ifdef VERSION_JP
    if (c == 0) {
        Sound_KeyOffSfxVoices(1);
    } else {
        Loader_PublishEntries((s32)g_LoaderEntryTables[a]);
        sp_LoaderSlotAddrs[0] = sp_LoaderAllocPtr;
    }
    Loader_PublishEntries(((s32 **)g_SoundSubBankTable)[a][b]);
    sp_LoadReady = 0;
    sp_SoundSubBankEnd = sp_LoaderAllocPtr;
    if (g_CdLoadReadyFlag == 0) {
        Thread_Open(2, Loader_Thread);
    }
#else
    s32 *t;
    if (c == 0) {
        Sound_KeyOffSfxVoices(1);
    } else {
        t = g_LoaderEntryTables[a];
        Loader_PublishEntries(*t);
        sp_LoaderSlotAddrs[0] = sp_LoaderAllocPtr;
    }
    t = g_LoaderEntryTables[a];
    Loader_PublishEntries(t[b + 1]);
    sp_SoundSubBankEnd = sp_LoaderAllocPtr;
#endif
}

extern u8 g_OverlayLoadAddr[], g_LoaderScratchDest[];

/* Each scalar scratchpad symbol names the first slot in a table. */
typedef u8 *ResourcePointers[];
typedef s32 ResourceAddresses[];
typedef ScriptHeader *ScriptPointers[];

/* Queue individual and grouped resources and save the next aligned load address. */
s32 Loader_PublishEntries(s32 address) {
    Resource *desc = (Resource *)address;
    s32 dest, saved;
    s32 redirected = 0;
    s32 index;

    /* The first descriptor must supply a destination or restore a saved slot. */
    while (desc->id != -1) {
#ifdef VERSION_JP
        if ((desc->tag & 0xF0) == 0x90 || (desc->tag & 0xF0) == 0xB0) {
            switch (((s16 *)desc)[6]) {
            case 1:
                if (g_EvilPigsDefeated[0] & 2) {
                    desc++;
                    continue;
                }
                break;
            case 2:
                if (!(g_EvilPigsDefeated[0] & 2)) {
                    desc++;
                    continue;
                }
                break;
            case 3:
                if (g_EvilPigsDefeated[0] & 4) {
                    desc++;
                    continue;
                }
                break;
            case 4:
                if (!(g_EvilPigsDefeated[0] & 4)) {
                    desc++;
                    continue;
                }
                break;
            }
        }
#endif
        if ((desc->tag & 0xD0) != 0xD0 && desc->tag != 0x55 && redirected == 1) {
            dest = saved;
            redirected = 0;
        }
        if (desc->dest) {
            dest = desc->dest;
        }
        if (desc->slot != 255) {
            if (desc->slot < 128) {
                sp_LoaderSlotAddrs[desc->slot] = dest;
            } else {
                dest = sp_LoaderSlotAddrs[desc->slot & 127];
            }
        }
        if (desc->tag == 0xF0) {
#ifdef VERSION_JP
            redirected = 1;
            saved = dest;
            dest = (s32)g_OverlayLoadAddr;
#else
            saved = dest;
            dest = (s32)g_OverlayLoadAddr;
            redirected = 1;
#endif
        }
#ifndef VERSION_JP
        else if (desc->tag == 0xF8) {
            redirected = 1;
            saved = dest;
            dest = (s32)g_LoaderScratchDest;
        }
#endif
        g_LoaderRing[sp_LoaderRingWrite].a = (s32)desc;
        g_LoaderRing[sp_LoaderRingWrite].b = dest;
        sp_LoaderRingWrite = (sp_LoaderRingWrite + 1) & 127;
        /* Separate ignored tags preserve the two switch layouts. */
        if ((desc->flags & 15) < 3) {
            index = desc->tag & 15;
            switch (desc->tag & 0xF0) {
            case 0: break;
            case 0x10: break;
            case 0x20: break;
            case 0x30: (*(ResourceAddresses *)&sp_TexSlots)[index] = dest; break;
            case 0x40: (*(ResourcePointers *)&sp_StageMesh0)[index] = (u8 *)dest; break;
            case 0x50: (*(ResourceAddresses *)&sp_ModelResTable)[index] = dest; break;
            case 0x60: (*(ResourcePointers *)&sp_BigItemArchive)[index] = (u8 *)dest; break;
            case 0x70: sp_CollisionMaps[index] = (u8 *)dest; break;
            case 0x80: sp_AreaResTable[index] = dest; break;
            case 0x90: break;
            case 0xA0: break;
            case 0xB0: g_SeqDataAddrs[index] = (void *)dest; break;
            case 0xC0: (*(ScriptPointers *)&sp_ScriptHeader)[index] = (ScriptHeader *)dest; break;
            case 0xD0: sp_TextResTable[index] = dest; break;
            }
#ifdef VERSION_JP
            if ((desc->tag & 0xF0) == 0x90) {
                dest += g_LoaderDestTable[((s16 *)desc)[7]][1];
            } else if ((desc->tag & 0xF0) != 0x10) {
                dest += desc->size;
            }
#else
            if ((desc->tag & 0xF0) != 0x10) {
                dest += desc->size;
            }
#endif
            desc++;
        } else {
            do {
                index = desc->tag & 15;
                switch (desc->tag & 0xF0) {
                case 0: break;
                case 0x10: break;
                case 0x20: break;
                case 0x30: (*(ResourceAddresses *)&sp_TexSlots)[index] = dest; break;
                case 0x40: (*(ResourcePointers *)&sp_StageMesh0)[index] = (u8 *)dest; break;
                case 0x50: (*(ResourceAddresses *)&sp_ModelResTable)[index] = dest; break;
                case 0x60: (*(ResourcePointers *)&sp_BigItemArchive)[index] = (u8 *)dest; break;
                case 0x70: sp_CollisionMaps[index] = (u8 *)dest; break;
                case 0x80: sp_AreaResTable[index] = dest; break;
                case 0x90: g_VabBodyAddrs[index] = dest; break;
                case 0xA0: g_VabHeaderAddrs[index] = dest; break;
                case 0xB0: g_SeqDataAddrs[index] = (void *)dest; break;
                case 0xC0: (*(ScriptPointers *)&sp_ScriptHeader)[index] = (ScriptHeader *)dest; break;
                case 0xD0: sp_TextResTable[index] = dest; break;
                }
#ifdef VERSION_JP
                if ((desc->tag & 0xF0) == 0x90) {
                    dest += g_LoaderDestTable[((s16 *)desc)[7]][1];
                } else if ((desc->tag & 0xF0) != 0x10) {
                    dest += desc->size;
                }
#else
                if ((desc->tag & 0xF0) != 0x10) {
                    dest += desc->size;
                }
#endif
                desc++;
            } while (desc->flags == -1);
        }
        /* Fall through to round up to the next word. */
        switch (dest & 3) {
        case 1: dest++;
        case 2: dest++;
        case 3: dest++;
        }
    }
    if (redirected == 1) {
        sp_LoaderAllocPtr = saved;
    } else {
        sp_LoaderAllocPtr = dest;
    }
    return 0;
}

extern s32 g_LoaderInitEntry;
extern s32 g_LoaderPostEntries[];

/* Clear any cached group, queue an entry and optionally start the loader. */
void Loader_QueueEntry(s32 i, s32 start) {
#ifdef VERSION_JP
    Loader_PublishEntries(g_SoundLoadTable[i]);
    sp_LoadReady = 0;
    if (g_CdLoadReadyFlag == 0) {
        Thread_Open(2, Loader_Thread);
    }
#else
    if (sp_LoadedOverlayId) {
        sp_LoadedOverlayId = 0;
        Loader_PublishEntries(g_LoaderInitEntry);
        sp_LoadReady = 0;
        Thread_Open(2, Loader_Thread);
        while (!sp_LoadReady) {
            if (!g_CdLoadReadyFlag) {
                break;
            }
            Thread_Yield(1);
        }
    }
    Loader_PublishEntries(g_LoaderPostEntries[i]);
    if (start) {
        sp_LoadReady = 0;
        Thread_Open(2, Loader_Thread);
    }
#endif
}

#ifndef VERSION_JP
/* Queue sound data entry i and save the resulting destination cursor. */
void Loader_QueueSound(s32 i) { Loader_PublishEntries(g_SoundLoadTable[i]); sp_SoundLoadEnd = sp_LoaderAllocPtr; }
#endif

