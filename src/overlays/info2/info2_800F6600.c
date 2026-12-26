#include "common.h"
extern SAnimSet info2_npcAnimSetsA[];
extern SAnimSet info2_npcAnimSetsB[];
extern SAnimSet info2_npcAnimSetsC[];
extern SAnimSet info2_npcAnimSetsD[];
extern SAnimSet info2_npcAnimSetsE[];
extern u8 g_Info2LayoutPhase;
extern SAnimSet info2_animSets[];
typedef struct { u16 unk0; u16 pad[5]; } SU16x12;
typedef struct { s16 unk0; s16 pad[5]; } SS16x12;
extern SU16x12 info2_npcTpages[];
extern SS16x12 info2_npcTexSlots[];
typedef struct SAnimSet32 {
    void *anims;
    u8 pad4[0x1C];
} SAnimSet32;
typedef struct STypeAttr {
    u16 tpage;
    s16 pad2;
    s16 idx;
    s16 pad6;
    void **anims;
} STypeAttr;
extern void (*g_InfoObjHandlers[])(Obj *obj);
extern void *g_MapAnimIdleDown;
extern void *g_MapAnimIdleDownSide, *g_MapAnimIdleSide, *g_MapAnimIdleUpSide, *g_MapAnimIdleUp, *g_MapAnimWalkDown,
    *g_MapAnimWalkDownSide, *g_MapAnimWalkSide, *g_MapAnimWalkUpSide, *g_MapAnimWalkUp, *g_MapAnimRunDown,
    *g_MapAnimRunDownSide, *g_MapAnimRunSide, *g_MapAnimRunUpSide, *g_MapAnimRunUp;
s32 rand(void);
extern void *g_MapAnimFidget[];
extern void *g_MapAnimTalk[];
extern void *g_MapAnimCheer[];
void info2_UpdateDirAnim(Obj *obj);
extern u8 g_AreaTransitionState;
void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);
void Pad_AnalogToButtons(void);
void info2_PlayerRectTriggerCheck(Obj *obj);
extern u16 sp_PadPrev;
extern u8 g_RawPadBuf[];
extern u16 info2_mapSprites[][6];
extern u8 *info2_mapCellFlags; 
extern u16 *sp_MapViewHeader;
extern u8 *sp_MapViewClut;
extern u16 LoadClut(void *clut, s32 x, s32 y);
extern void info2_MapCopyLayer(s32 layer, u8 *buf);
extern u8 *info2_mapLayerConfig;
extern u8 sp_ContactFlag, g_PlayerHitFlag;
extern s16 *g_PlayerAnim;
extern s16 info2_areaBounds[][4];
extern Obj **sp_ObjList2;
extern s16 sp_ObjList2Count;
extern s16 info2_npcRewardTable[][4], info2_npcVariantMap[];
extern void *info2_npcWalkAnims[];
extern SAnimSet32 info2_npcAnimSets32[];
extern s16 info2_npcTextGroups[][4], info2_npcTextIds[][4];
extern s16 info2_npcAnimIds[][4];
extern void *g_InfoNpcAnimTable[];
typedef enum {
    WALK_VERTICAL,
    WALK_HORIZONTAL,
    WALK_SAME_SIGN,
    WALK_OPPOSITE_SIGN
} WalkPath;
typedef enum {
    WALK_DD84,
    WALK_DEC0,
    WALK_DEFC,
    WALK_DF6C,
    WALK_DFFC
} WalkTable;
extern SBoxAttr info2_objBoxesA[];
extern STypeAttr info2_objTypesB[];
extern STypeAttr info2_objTypesC[];
void info2_CharDrawActive(Obj *obj);
extern STypeAttr info2_objTypesD[];
void info2_CharMoveThreeStops(Obj *obj);
extern STypeAttr info2_objTypesE[];
extern SBoxAttr info2_objBoxesE[];
extern volatile u8 g_FlagGotPipe;
extern u16 info2_propDefaultTpage;
extern s16 info2_propDefaultTexSlot;
extern void **info2_propAnims;
extern u8 g_Info2CharIntroSeen;
extern SBoxAttr info2_objBoxesF[];
extern u8 g_EvSlot3D;
extern u8 g_EvTreeOfKnowledgeKnows;
extern u8 g_Info2VisitCount;
extern SBoxAttr info2_objBoxesG[];
extern u8 g_EvSlot63;
extern SBoxAttr info2_objBoxesH[];
extern SBoxAttr info2_objBoxesI[];
void info2_CharInitTableFDFA0(Obj *obj);
extern SBoxAttr info2_objBoxesK[];
extern u8 g_EvLeafButterflies;
extern STypeAttr info2_objTypesJ[];

/* Source file of the info2 overlay whose rodata starts at 0x800E7AB4 (jtbl_800E7AB4).
 * The text boundary is provisional: the file starts after info2_CharUpdateE, at or
 * before info2_DialogueTwoSpeakersA. */

extern u8 g_Info2QuestStageA, g_DeathFruitTalked, g_HudHidden;

/* Run the two-speaker conversation from the progress-dependent starting line. */
void info2_DialogueTwoSpeakersA(Obj *obj) {
    Obj *first = g_ScriptObjSlots[0];
    Obj *second = g_ScriptObjSlots[1];
    SPos pos;

    switch (obj->substate2) {
    case 0: {
        u8 *progress = &g_EvDeathFruitJuice;

        first->substate = 2;
        first->substate2 = 0;
        second->substate = 2;
        second->substate2 = 0;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->clut = 60;
        obj->substate2++;
        info2_SetOwnAnim(first, 3, 0);
        info2_SetOwnAnim(second, 3, 0);
        if (*progress == 255) {
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 18, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            obj->substate2 = 19;
        }
        if (*progress == 1) {
            if (g_DeathFruitCount[0] >= 5) {
                Audio_InvalidateAndRestart(0x26, 0);
                obj->clut = 200;
                obj->substate2 = 13;
            } else {
                obj->clut = 4;
                obj->substate2 = 10;
            }
        }
        break;
    }
    case 1:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&first->x;
            first->dirFlags = 3;
            first->parent = Text_CreateDefault(2, 4, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 2:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->dirFlags = 3;
            second->parent = Text_CreateDefault(2, 5, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            obj->substate2++;
        }
        break;
    case 3:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 6, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 4:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->dirFlags = 3;
            second->parent = Text_CreateDefault(2, 7, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 8, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 6:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->dirFlags = 3;
            second->parent = Text_CreateDefault(2, 9, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            obj->substate2++;
        }
        break;
    case 7:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            Audio_StartUncachedEntry(0x26, 0, 0);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->clut = 200;
            obj->substate2++;
        }
        break;
    case 8:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 10, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 9:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 3, 0);
            Inventory_Add(0x79, 1, 1);
            obj->clut = 60;
            obj->substate2++;
        }
        break;
    case 10:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 11, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            obj->substate2++;
        }
        break;
    case 11:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 12, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 12:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2 = 20;
        }
        break;
    case 13:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&first->x;
            first->dirFlags = 3;
            first->parent = Text_CreateDefault(2, 13, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 14:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&first->x;
            second->parent = Text_CreateDefault(2, 14, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            obj->substate2++;
        }
        break;
    case 15:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 15, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 16:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 16, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            Inventory_Add(7, 1, 1);
            obj->substate2++;
        }
        break;
    case 17:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 17, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            Health_Refill();
            Text_AllocObject(0x15, 3);
            obj->substate2++;
        }
        break;
    case 18:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 18, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            g_Info2QuestStageA = 1;
            obj->substate2++;
        }
        break;
    case 19:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 20:
        first->onFlaggedCell = 0;
        second->onFlaggedCell = 0;
        first->substate = 0;
        first->substate2 = 0;
        second->substate = 0;
        second->substate2 = 0;
        g_DeathFruitTalked = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerActionId = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_EvSomeCheesePlease, g_Info2DialogPhaseD, g_InvCheese;
extern u8 g_Info2NpcTalkedA;

/* Select the conversation by progress, exchange items and release the player after a delay. */
void info2_DialogueItemExchange(Obj *obj) {
    Obj *speaker = g_ScriptObjSlots[2];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        speaker->substate = 2;
        speaker->substate2 = 0;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
#ifndef VERSION_JP
        g_HudHidden = 1;
#endif
        g_EventLocked = 1;
        /* Store the timer before loading the progress flag. */
        *(volatile s16 *)&obj->clut = 60;
        obj->substate2++;
#ifdef VERSION_JP
        if (g_EvSomeCheesePlease == 0xFF) {
#else
        if (g_Info2DialogPhaseD >= 2) {
#endif
            pos = *(SPos *)&speaker->x;
            pos.x += 16;
            speaker->dirFlags = speaker->hitFlag - 1;
            speaker->parent = Text_CreateDefault(2, 0x30, &pos);
            info2_SetOwnAnim(speaker, 11, 0);
            obj->substate2 = 15;
#ifdef VERSION_JP
        } else if (g_EvSomeCheesePlease == 1) {
#else
        } else if (g_EvSomeCheesePlease) {
#endif
            speaker->dirFlags = speaker->hitFlag - 1;
            obj->substate2 = 5;
        } else if (g_EvilPigsDefeated & 0x10) {
            pos = *(SPos *)&speaker->x;
            pos.x -= 80;
            pos.y += 160;
            speaker->dirFlags = 3;
            speaker->parent = Text_CreateDefault(2, 0x2C, &pos);
            info2_SetOwnAnim(speaker, 11, 0);
            obj->substate2 = 4;
        } else {
            info2_SetOwnAnim(speaker, 16, 0);
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (--obj->clut <= 0) {
            pos = *(SPos *)&speaker->x;
            pos.x -= 80;
            pos.y += 160;
            speaker->parent = Text_CreateDefault(2, 0x2A, &pos);
            info2_SetOwnAnim(speaker, 11, 0);
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            pos = *(SPos *)&speaker->x;
            pos.x -= 80;
            pos.y += 160;
            speaker->dirFlags = 3;
            speaker->parent = Text_CreateDefault(2, 0x2B, &pos);
            info2_SetOwnAnim(speaker, 11, 0);
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            pos = *(SPos *)&speaker->x;
            pos.x -= 80;
            pos.y += 160;
            speaker->parent = Text_CreateDefault(2, 0x2C, &pos);
            speaker->dirFlags = 3;
            info2_SetOwnAnim(speaker, 11, 0);
            obj->substate2++;
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
#ifdef VERSION_JP
            Audio_CheckCacheStatus(0x2F, 0, 0);
            g_EvSomeCheesePlease = 1;
            obj->substate2 = 9;
#else
            Audio_StartUncachedEntry(0x2F, 0, 0);
            obj->clut = 330;
            obj->substate2 = 10;
#endif
        }
        break;
    case 5:
        pos = *(SPos *)&speaker->x;
        pos.x -= 80;
        pos.y += 160;
#ifdef VERSION_JP
        *(Obj *volatile *)&speaker->parent = Text_CreateDefault(2, 0x2D, &pos);
        g_InputLocked = 1;
        g_EventLocked = 1;
#else
        speaker->parent = Text_CreateDefault(2, 0x2D, &pos);
#endif
        speaker->dirFlags = speaker->hitFlag - 1;
        info2_SetOwnAnim(speaker, speaker->dirFlags + 8, 0);
        obj->substate2++;
        break;
    case 6:
        Anim_Tick(obj);
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            pos = *(SPos *)&speaker->x;
            pos.x -= 80;
            pos.y += 160;
#ifdef VERSION_JP
            if (g_InvCheese < 10) {
                obj->substate2 = 9;
            } else if (g_InvCheese >= 15) {
                speaker->parent = Text_CreateDefault(2, 0x2F, &pos);
                obj->substate2 = 8;
            } else {
                speaker->parent = Text_CreateDefault(2, 0x2E, &pos);
                obj->substate2 = 7;
            }
#else
            switch (g_Info2DialogPhaseD) {
            case 0:
                if (g_InvCheese < 10) {
                    obj->substate2 = 9;
                } else if (g_InvCheese >= 15) {
                    Inventory_Remove(0x37, 15);
                    speaker->parent = Text_CreateDefault(2, 0x2F, &pos);
                    obj->substate2 = 8;
                } else {
                    Inventory_Remove(0x37, 10);
                    speaker->parent = Text_CreateDefault(2, 0x2E, &pos);
                    obj->substate2 = 7;
                }
                break;
            case 1:
                if (g_InvCheese >= 5) {
                    Inventory_Remove(0x37, 5);
                    speaker->parent = Text_CreateDefault(2, 0x2F, &pos);
                    obj->substate2 = 8;
                } else {
                    obj->substate2 = 9;
                }
                break;
            case 2:
            case 3:
                obj->substate2 = 9;
                break;
            }
#endif
        }
        break;
    case 7:
        Anim_Tick(obj);
        if (speaker->parent->state == 2) {
#ifdef VERSION_JP
            speaker->parent->state = 3;
            Inventory_Add(0x1F, 1, 1);
            Inventory_Add(0x1F, 1, 1);
            Inventory_Remove(0x37, g_InvCheese);
            Audio_InvalidateAndRestart(0x2F, 0);
            obj->substate2 = 9;
#else
            u8 *progress = &g_Info2DialogPhaseD;

            speaker->parent->state = 3;
            Inventory_Add(0x1F, 1, 1);
            Inventory_Add(0x1F, 1, 1);
            *progress |= 1;
            if (g_EvSomeCheesePlease != 255) {
                Audio_InvalidateAndRestart(0x2F, 0);
                obj->clut = 330;
                obj->substate2 = 10;
            } else {
                obj->substate2 = 9;
            }
#endif
        }
        break;
    case 8:
        Anim_Tick(obj);
        if (speaker->parent->state == 2) {
#ifdef VERSION_JP
            speaker->parent->state = 3;
            Inventory_Add(0x5E, 1, 1);
            Inventory_Remove(0x37, g_InvCheese);
            Audio_InvalidateAndRestart(0x2F, 0);
            obj->substate2 = 9;
#else
            u8 *progress = &g_Info2DialogPhaseD;

            speaker->parent->state = 3;
            Inventory_Add(0x5E, 1, 1);
            *progress |= 2;
            if (g_EvSomeCheesePlease != 255) {
                Audio_InvalidateAndRestart(0x2F, 0);
                obj->clut = 330;
                obj->substate2 = 10;
            } else {
                obj->substate2 = 9;
            }
#endif
        }
        break;
    case 9:
        speaker->onFlaggedCell = 0;
        info2_SetOwnAnim(speaker, 3, 0);
        speaker->substate = 0;
        speaker->substate2 = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_Info2NpcTalkedA = 0;
        g_PlayerActionId = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
#ifndef VERSION_JP
    case 10:
        if (--obj->clut == -1) {
            obj->substate2 = 9;
        }
        break;
#endif
    case 15:
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            obj->substate2 = 9;
        }
        break;
    }
}

extern Obj *g_DialogSpeakerObj;
extern u8 g_Info2Entry2Flag;

/* Run the dialogue or walk the speaker around the player and move both left. */
void info2_DialogueWalkLeft(Obj *obj) {
    Obj *speaker = g_DialogSpeakerObj;
    SPos pos;

    switch (obj->substate2) {
    case 0:
        info2_SetOwnAnim(speaker, 8, 0);
        speaker->substate = 2;
        speaker->substate2 = 0;
        g_PlayerSubstate = 4;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        speaker->dirFlags = speaker->hitFlag - 1;
        obj->substate2++;
        if (g_EvRoadToBaccusLake == 1 && g_EvDrinkForGrownups == 1) {
            obj->substate2 = 10;
        }
        break;
    case 1:
        pos = *(SPos *)&speaker->x;
        speaker->parent = Text_CreateDefault(2, 0x5D, &pos);
        info2_SetOwnAnim(speaker, 8, 0);
        obj->substate2++;
        break;
    case 2:
        if (speaker->parent->state == 2) {
            u8 *progress = &g_EvRoadToBaccusLake;

            speaker->parent->state = 3;
            speaker->onFlaggedCell = 0;
            info2_SetOwnAnim(speaker, 0, 0);
            if (!*progress) {
                Audio_CheckCacheStatus(0x32, 0, 0);
                *progress = 1;
                obj->clut = 120;
            } else {
                obj->clut = 2;
            }
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->clut <= 0) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        speaker->onFlaggedCell = 0;
        speaker->scriptControl = 0;
        speaker->substate = 0;
        speaker->substate2 = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 10:
        pos = *(SPos *)&speaker->x;
        info2_SetOwnAnim(speaker, 8, 0);
        speaker->parent = Text_CreateDefault(2, 0x5E, &pos);
        obj->substate2++;
        break;
    case 11:
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            speaker->dirFlags = 1;
            info2_SetOwnAnim(speaker, 5, 0);
            obj->clut = 8;
            obj->substate2++;
            g_Info2Entry2Flag = 1;
        }
        break;
    case 12:
        speaker->y.w -= 0x18000;
        if (--obj->clut <= 0) {
            speaker->dirFlags = 0;
            info2_SetOwnAnim(speaker, 4, 0);
            obj->clut = 24;
            obj->substate2++;
        }
        break;
    case 13:
        speaker->xRef->w += 0x18000;
        if (--obj->clut <= 0) {
            speaker->dirFlags = 0;
            info2_SetOwnAnim(speaker, 4, 0);
            obj->clut = 8;
            obj->substate2++;
        }
        break;
    case 14:
        speaker->y.w += 0x18000;
        if (--obj->clut <= 0) {
            speaker->dirFlags = 2;
            info2_SetOwnAnim(speaker, 2, 0);
            obj->clut = 16;
            obj->substate2++;
        }
        break;
    case 15:
        if (--obj->clut <= 0) {
            u16 x = g_PlayerXRef[1];

            /* Keep the player X load before the speaker coordinate pointer. */
            do {
                speaker->xRef->h.i = x + 8;
            } while (0);
            speaker->y.h.i = g_PlayerY - 8;
            obj->clut = 16;
            obj->substate2++;
        }
        break;
    case 16:
        if (--obj->clut <= 0) {
            /* The player animation field is at offset 0x24. */
            s16 **anim = &g_PlayerAnim;

            *anim = g_MapAnimRunSide;
            Anim_ReloadCountdown((Obj *)((u8 *)anim - 0x24));
            obj->substate2++;
        }
        break;
    case 17:
        *(s32 *)g_PlayerXRef -= 0x28000;
        speaker->xRef->h.i = g_PlayerXRef[1] + 8;
        Anim_Tick(&g_Player);
        break;
    }
}


/* Probably: scripted scene with the speaker g_DialogSpeakerObj, by step unk6:
   0 = put the player 0x20 to the speaker's right, 1 = once game-state byte
   2 is set, start the talk (player state 4) and go to 18; 18 = spawn the
   helper (kind 2/0x60); 19 = when the helper reaches state 2, advance it,
   set C13D to 2 and go to 9; 9 = restore player control and finish. */
void info2_SceneStepC13D(Obj *obj) {
    Obj *speaker = g_DialogSpeakerObj;
    SPos pos;
    Obj *helper;

    switch (obj->substate2) {
    case 0:
        g_PlayerXRef[1] = speaker->xRef->h.i + 0x20;
        g_PlayerY = speaker->y.h.i;
        obj->substate2++;
        /* fall through */
    case 1:
        if (g_GameplayActive != 0) {
            info2_SetOwnAnim(speaker, 8, 0);
            speaker->substate = 2;
            speaker->substate2 = 0;
            g_PlayerSubstate = 4;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerDirFlags = 4;
            g_PlayerSubstate2 = 0;
            obj->substate2 = 0x12;
        }
        break;
    case 9:
        speaker->onFlaggedCell = 0;
        speaker->scriptControl = 0;
        speaker->substate = 0;
        speaker->substate2 = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 18:
        pos = *(SPos *)&speaker->x;
        speaker->parent = Text_CreateDefault(2, 0x60, &pos);
        obj->substate2++;
        break;
    case 19:
        helper = speaker->parent;
        if (helper->state == 2) {
            helper->state = 3;
            info2_SetOwnAnim(speaker, 0, 0);
            g_EvDrinkForGrownups = 2;
            obj->substate2 = 9;
        }
        break;
    }
}

extern Obj *g_SceneSpeakerObjD;
extern u8 g_DrinkForGrownupsSub;

/* Probably: scripted scene with the speaker g_SceneSpeakerObjD, by step unk6:
   0 = start the talk facing unk69 - 1; 1 = spawn the helper (kind 2/0x48
   once C13D is 0xFF, else 2/0x36); 2 = when the helper reaches state 2,
   pick the speaker's next move by the player's height and C258/C13D;
   3 = walk the speaker up to y 0x10E, then set C258 to 2; 9 = restore
   player control and finish. */
void info2_SceneStepA(Obj *obj) {
    Obj *speaker = g_SceneSpeakerObjD;
    SPos pos;
    Obj *helper;

    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        info2_SetOwnAnim(speaker, 9, 0);
        speaker->substate = 2;
        speaker->substate2 = 0;
        *(volatile s16 *)&speaker->dirFlags = speaker->hitFlag - 1;
#else
        speaker->substate = 2;
        speaker->substate2 = 0;
        speaker->dirFlags = speaker->hitFlag - 1;
        info2_SetDirAnimIfChangedA(speaker, 8, 0);
#endif
        g_PlayerSubstate = 4;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1:
        pos = *(SPos *)&speaker->x;
        if (g_EvDrinkForGrownups == 0xFF) {
            speaker->parent = Text_CreateDefault(2, 0x48, &pos);
        } else {
            speaker->parent = Text_CreateDefault(2, 0x36, &pos);
        }
        obj->substate2++;
        break;
    case 2:
        helper = speaker->parent;
        if (helper->state == 2) {
            helper->state = 3;
#ifndef VERSION_JP
            if (g_PlayerY > speaker->y.h.i) {
                info2_SetOwnAnim(speaker, 6, 0);
                obj->substate2++;
            } else
#endif
            if (g_DrinkForGrownupsSub == 1) {
                info2_SetOwnAnim(speaker, 6, 0);
                if (g_EvDrinkForGrownups == 0 || g_EvDrinkForGrownups == 0xFF) {
                    obj->substate2++;
                } else {
                    info2_SetOwnAnim(speaker, 1, 0);
                    obj->substate2 = 9;
                }
            } else {
                info2_SetOwnAnim(speaker, 1, 0);
                obj->substate2 = 9;
            }
        }
        break;
    case 3:
        speaker->xRef->w -= 0x10000;
        if (speaker->xRef->h.i < 0x10E) {
            /* g_DrinkForGrownupsSub, stored through the game state so unk40 is reloaded. */
            ((u8 *)&g_GameState)[0x5B8] = 2;
            speaker->xRef->h.i = 0x10E;
            info2_SetOwnAnim(speaker, 1, 0);
            speaker->dirFlags = 1;
            obj->substate2 = 9;
        }
        break;
    case 9:
        speaker->onFlaggedCell = 0;
        speaker->scriptControl = 0;
        speaker->substate = 0;
        speaker->substate2 = 0;
#ifndef VERSION_JP
        speaker->dirFlags = 1;
        info2_SetDirAnimIfChangedA(speaker, 0, 0);
#endif
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern Obj *g_SceneSpeakerObj;

/* Probably: as info2_SceneStepA, with the speaker g_SceneSpeakerObj, by step unk6:
   0 = start the talk facing unk69 - 1; 1 = spawn the helper (kind 2/0x49
   once C13D is 0xFF, else 2/0x37); 2 = when the helper reaches state 2,
   pick the speaker's next move by the player's height and C258/C13D;
   3 = walk the speaker down to y 0x146, then set C258 to 2; 9 = restore
   player control and finish. */
void info2_SceneStepB(Obj *obj) {
    Obj *speaker = g_SceneSpeakerObj;
    SPos pos;
    Obj *helper;

    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        info2_SetOwnAnim(speaker, 9, 0);
        speaker->substate = 2;
        speaker->substate2 = 0;
#else
        speaker->substate = 2;
        speaker->substate2 = 0;
        speaker->dirFlags = speaker->hitFlag - 1;
        info2_SetDirAnimIfChangedA(speaker, 8, 0);
#endif
        g_PlayerSubstate = 4;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1:
        pos = *(SPos *)&speaker->x;
        if (g_EvDrinkForGrownups == 0xFF) {
            speaker->parent = Text_CreateDefault(2, 0x49, &pos);
        } else {
            speaker->parent = Text_CreateDefault(2, 0x37, &pos);
        }
        obj->substate2++;
        break;
    case 2:
        helper = speaker->parent;
        if (helper->state == 2) {
            helper->state = 3;
#ifndef VERSION_JP
            if (g_PlayerY > speaker->y.h.i) {
                info2_SetOwnAnim(speaker, 6, 0);
                obj->substate2++;
            } else
#endif
            if (g_DrinkForGrownupsSub == 1) {
                info2_SetOwnAnim(speaker, 4, 0);
                if (g_EvDrinkForGrownups == 0 || g_EvDrinkForGrownups == 0xFF) {
                    obj->substate2++;
                } else {
                    info2_SetOwnAnim(speaker, 1, 0);
                    obj->substate2 = 9;
                }
            } else {
                info2_SetOwnAnim(speaker, 1, 0);
                obj->substate2 = 9;
            }
        }
        break;
    case 3:
        speaker->xRef->w += 0x10000;
        if (speaker->xRef->h.i >= 0x147) {
            /* g_DrinkForGrownupsSub, stored through the game state so unk40 is reloaded. */
            ((u8 *)&g_GameState)[0x5B8] = 2;
            speaker->xRef->h.i = 0x146;
            info2_SetOwnAnim(speaker, 1, 0);
            speaker->dirFlags = 1;
            obj->substate2 = 9;
        }
        break;
    case 9:
        speaker->onFlaggedCell = 0;
        speaker->scriptControl = 0;
        speaker->substate = 0;
        speaker->substate2 = 0;
#ifndef VERSION_JP
        speaker->dirFlags = 1;
        info2_SetDirAnimIfChangedA(speaker, 0, 0);
#endif
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern Obj *g_SceneSpeakerObjC;

/* Probably: scripted scene with the speaker g_SceneSpeakerObjC, by step unk6:
   0, 1 = turn the speaker toward the player (3 when the player is low,
   2 when left of it, else 0) and start the talk; 2 = spawn the helper
   (kind 2/0x1F); 3 = when the helper reaches state 2, play cue 0x2B and
   wait 200 updates (step 8); 9 = restore player control and finish. */
void info2_SceneStepWait200(Obj *obj) {
    Obj *speaker = g_SceneSpeakerObjC;
    SPos pos;
    Obj *helper;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        /* fall through */
    case 1:
#ifdef VERSION_JP
        info2_SetOwnAnim(speaker, 11, 0);
        speaker->substate = 2;
        speaker->substate2 = 0;
        g_PlayerSubstate = 4;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerSubstate2 = 0;
        *(s16 *)((u8 *)speaker + 0x2E) = 3;
        g_PlayerDirFlags = 2;
        obj->substate2++;
        break;
    case 2:
        info2_SetOwnAnim(speaker, 11, 0);
        pos = *(SPos *)&speaker->x;
        speaker->parent = Text_CreateDefault(2, 0x1F, &pos);
        obj->substate2++;
        /* fall through */
    case 3:
        helper = speaker->parent;
        if (helper->state == 2) {
            helper->state = 3;
            Audio_InvalidateAndRestart(0x2B, 1);
            info2_SetOwnAnim(speaker, 3, 0);
            obj->clut = 200;
            obj->substate2 = 8;
        }
        break;
#else
        if (g_PlayerY < 0xC6) {
            if (g_PlayerXRef[1] < speaker->xRef->h.i) {
                speaker->dirFlags = 2;
            } else {
                speaker->dirFlags = 0;
            }
        } else {
            speaker->dirFlags = 3;
        }
        info2_SetDirAnimIfChangedA(speaker, 8, 0);
        speaker->substate = 2;
        speaker->substate2 = 0;
        g_PlayerSubstate = 4;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 2:
        pos = *(SPos *)&speaker->x;
        speaker->parent = Text_CreateDefault(2, 0x1F, &pos);
        obj->substate2++;
        /* fall through */
    case 3:
        helper = speaker->parent;
        if (helper->state == 2) {
            helper->state = 3;
            Audio_InvalidateAndRestart(0x2B, 0);
            speaker->dirFlags = 3;
            info2_SetDirAnimIfChangedA(speaker, 0, 0);
            obj->clut = 200;
            obj->substate2 = 8;
        }
        break;
#endif
    case 8:
        if (--obj->clut <= 0) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        speaker->onFlaggedCell = 0;
        speaker->scriptControl = 0;
        speaker->substate = 0;
        speaker->substate2 = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Probably: as info2_SceneStepWait200 with the same speaker: 3 = when the helper
   reaches state 2, play cue 0xA7 and event 0x68, then wait 200 updates;
   4 = face 2 for 0x20 updates while 5 walks the speaker left; then face
   3 for 0xE6 updates while 6 walks it down, and remove it (state 3). */
void info2_SceneStepWalkDown(Obj *obj) {
    Obj *speaker = g_SceneSpeakerObjC;
    SPos pos;
    Obj *helper;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        /* fall through */
    case 1:
#ifdef VERSION_JP
        info2_SetOwnAnim(speaker, 8, 0);
        speaker->substate = 2;
        speaker->substate2 = 0;
        *(volatile s16 *)&speaker->dirFlags = speaker->hitFlag - 1;
        g_PlayerSubstate = 4;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerSubstate2 = 0;
        g_PlayerDirFlags = 4;
#else
        if (g_PlayerY < 0xC6) {
            if (g_PlayerXRef[1] < speaker->xRef->h.i) {
                speaker->dirFlags = 2;
            } else {
                speaker->dirFlags = 0;
            }
        } else {
            speaker->dirFlags = 3;
        }
        info2_SetDirAnimIfChangedA(speaker, 8, 0);
        speaker->substate = 2;
        speaker->substate2 = 0;
        g_PlayerSubstate = 4;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
#endif
        obj->substate2++;
        break;
    case 2:
        pos = *(SPos *)&speaker->x;
        speaker->parent = Text_CreateDefault(2, 0x21, &pos);
        obj->substate2++;
        /* fall through */
    case 3:
        helper = speaker->parent;
        if (helper->state == 2) {
            helper->state = 3;
            Audio_InvalidateAndRestart(0xA7, 1);
            Inventory_Add(0x68, 1, 1);
#ifdef VERSION_JP
            info2_SetOwnAnim(speaker, 0, 0);
#else
            speaker->dirFlags = 3;
            info2_SetDirAnimIfChangedA(speaker, 0, 0);
#endif
            obj->clut = 200;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->clut <= 0) {
            obj->clut = 0x20;
#ifdef VERSION_JP
            info2_SetOwnAnim(speaker, 6, 0);
#else
            speaker->dirFlags = 2;
            info2_SetDirAnimIfChangedA(speaker, 4, 0);
#endif
            obj->substate2++;
        }
        break;
    case 5:
        speaker->xRef->h.i--;
        if (--obj->clut <= 0) {
#ifdef VERSION_JP
            info2_SetOwnAnim(speaker, 7, 0);
#else
            speaker->dirFlags = 3;
            info2_SetDirAnimIfChangedA(speaker, 4, 0);
#endif
            obj->clut = 0xE6;
            obj->substate2++;
        }
        break;
    case 6:
        speaker->y.h.i++;
        if (--obj->clut <= 0) {
            speaker->state = 3;
            obj->substate2 = 9;
        }
        break;
    case 9:
        speaker->onFlaggedCell = 0;
        speaker->scriptControl = 0;
        speaker->substate = 0;
        speaker->substate2 = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_EvMousePigBag;
extern u8 g_Info2QuestTriggerA, g_Info2SceneFlagA, g_Info2NpcTalkedD, g_Info2AreaTriggerB;

/* Probably: idle step of the task. Picks the next step (unk5) from the
   pending event flags, clearing each one it takes; later flags override
   earlier ones. Some flags are read through the game state (offsets
   0x5B1, 0x5B4, 0x5BA, 0x66C, 0x68E) so their address is loaded once. */
void info2_SceneStepMultiFlag(Obj *obj) {
    if (g_EvMousePigBag == 0) {
        obj->substate = 9;
        obj->substate2 = 0;
    }
    if (g_PlayerBrightness == 1) {
        if (g_DeathFruitTalked != 0) {
            g_DeathFruitTalked = 0;
            obj->substate = 1;
            obj->substate2 = 0;
        }
        if (g_Info2QuestTriggerA != 0) {
            g_Info2QuestTriggerA = 0;
            obj->substate = 8;
            obj->substate2 = 0;
        }
    }
    if (g_PlayerBrightness == 3) {
        if (((u8 *)&g_GameState)[0x5B1] == 0) {
            ((u8 *)&g_GameState)[0x5B1] = 1;
            obj->substate = 2;
            obj->substate2 = 0;
        }
        if (g_Info2NpcTalkedA != 0) {
            g_Info2NpcTalkedA = 0;
            obj->substate = 2;
            obj->substate2 = 0;
        }
    }
    if (((u8 *)&g_GameState)[0x66C] != 0) {
        ((u8 *)&g_GameState)[0x66C] = 0;
        if (g_Info2SceneFlagA == 1) {
            g_Info2SceneFlagA++;
            g_EvMousePigBag = 2;
        }
        obj->substate = 10;
        obj->substate2 = 0;
    }
    if (g_PlayerBrightness == 0) {
        if (((u8 *)&g_GameState)[0x5B4] != 0) {
            ((u8 *)&g_GameState)[0x5B4] = 0;
            if (g_EvDrinkForGrownups == 2) {
                obj->substate = 6;
                obj->substate2 = 1;
            } else {
                obj->substate = 3;
                obj->substate2 = 0;
            }
        }
        if (((u8 *)&g_GameState)[0x5BA] != 0) {
            ((u8 *)&g_GameState)[0x5BA] = 0;
            obj->substate = 5;
            obj->substate2 = 0;
        }
        if (g_Info2NpcTalkedD != 0) {
            g_Info2NpcTalkedD = 0;
            obj->substate = 4;
            obj->substate2 = 0;
        }
        if (g_EvDrinkForGrownups == 1 && g_DrinkGrownupsCondA != 0 && g_DrinkGrownupsCondB != 0) {
            obj->substate = 6;
            obj->substate2 = 0;
        }
        if (((u8 *)&g_GameState)[0x68E] != 0) {
            ((u8 *)&g_GameState)[0x68E] = 0;
            obj->substate = 0xB;
            obj->substate2 = 0;
        }
        if (g_Info2AreaTriggerB != 0) {
            g_Info2AreaTriggerB = 0;
            obj->substate = 0xC;
            obj->substate2 = 0;
        }
    }
}

extern u8 g_Info2TwoSpeakerSeen;

/* Alternate two speakers, skipping the opening exchange on repeat visits. */
void info2_DialogueTwoSpeakersB(Obj *obj) {
    Obj *first = g_ScriptObjSlots[0];
    Obj *second = g_ScriptObjSlots[1];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        first->substate = 2;
        first->substate2 = 0;
        second->substate = 2;
        second->substate2 = 0;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1: {
        u8 *seen = &g_Info2TwoSpeakerSeen;

        g_HudHidden = 1;
        obj->substate2++;
        if (!*seen) {
            *seen = 1;
        } else {
            obj->substate2 = 11;
        }
        break;
    }
    case 2:
        pos = *(SPos *)&first->x;
        first->dirFlags = 3;
        first->parent = Text_CreateDefault(2, 19, &pos);
        info2_SetOwnAnim(first, 11, 0);
        info2_SetOwnAnim(second, 3, 0);
        obj->substate2++;
        break;
    case 3:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->dirFlags = 3;
            second->parent = Text_CreateDefault(2, 20, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            obj->substate2++;
        }
        break;
    case 4:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 21, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->dirFlags = 3;
            second->parent = Text_CreateDefault(2, 22, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            obj->substate2++;
        }
        break;
    case 6:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 23, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 7:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->dirFlags = 3;
            second->parent = Text_CreateDefault(2, 24, &pos);
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 11, 0);
            obj->substate2++;
        }
        break;
    case 8:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 25, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 9:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            info2_SetOwnAnim(first, 3, 0);
            obj->substate2++;
            if (g_EvPhoenixsFavorite != 255) {
                obj->clut = 200;
                Audio_StartUncachedEntry(0xAB, 0, 0);
            } else {
                obj->substate2 = 11;
            }
        }
        break;
    case 10:
        if (--obj->clut == 0) {
            obj->substate2++;
        }
        break;
    case 11:
        pos = *(SPos *)&second->x;
        second->dirFlags = 3;
        second->parent = Text_CreateDefault(2, 26, &pos);
        info2_SetOwnAnim(first, 3, 0);
        info2_SetOwnAnim(second, 11, 0);
        obj->substate2++;
        break;
    case 12:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 27, &pos);
            info2_SetOwnAnim(first, 11, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 13:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            info2_SetOwnAnim(first, 3, 0);
            info2_SetOwnAnim(second, 3, 0);
            obj->substate2 = 20;
        }
        break;
    case 20:
        first->onFlaggedCell = 0;
        second->onFlaggedCell = 0;
        first->substate = 0;
        first->substate2 = 0;
        second->substate = 0;
        second->substate2 = 0;
        g_Info2QuestTriggerA = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerActionId = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Waits until g_EvMousePigBag is clear and game-state byte 2 is set, then calls
   Audio_StartUncachedEntry(0x35, 0, 0) (probably plays a sound); then resets. */
void info2_WaitFlagStartAudio(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (g_EvMousePigBag == 0 && g_GameState.gameplayActive != 0) {
            Audio_StartUncachedEntry(0x35, 0, 0);
            obj->substate2++;
        }
        break;
    case 1:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}


/* Start an interaction, wait for the helper and restore player control. */
void info2_RunHelperInteraction(Obj *obj) {
    Obj *speaker = g_DialogSpeakerObj;
    SPos pos;
    Obj *helper;

    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        info2_SetOwnAnim(speaker, 8, 3);
        speaker->substate = 2;
        speaker->substate2 = 0;
        g_PlayerSubstate = 4;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        speaker->dirFlags = speaker->hitFlag - 1;
#else
        speaker->substate = 2;
        speaker->substate2 = 0;
        g_PlayerSubstate = 4;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        speaker->dirFlags = speaker->hitFlag - 1;
        info2_SetDirAnimIfChangedA(speaker, 8, 0);
#endif
        pos = *(SPos *)&speaker->x;
        speaker->parent = Text_CreateDefault(2, 53, &pos);
        obj->substate2++;
        break;
    case 1:
        helper = speaker->parent;
        if (helper->state == 2) {
            helper->state = 3;
            info2_SetOwnAnim(speaker, 3, 0);
            obj->substate2++;
        }
        break;
    case 2:
        obj->substate2 = 0;
        obj->substate = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerActionId = 0;
#ifndef VERSION_JP
        speaker->dirFlags = 3;
        info2_SetDirAnimIfChangedA(speaker, 0, 0);
#endif
        speaker->onFlaggedCell = 0;
        speaker->scriptControl = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        speaker->substate = 0;
        speaker->substate2 = 0;
        break;
    }
}

/* Step dispatcher by unk5; first moves flag g_Info2QuestStageA from 1 to 2 unless
   the map selection g_PlayerBrightness is 1. Step 9 is info2_WaitFlagStartAudio inlined. */
void info2_SceneDispatchC292(Obj *obj) {
    /* g_Info2QuestStageA, read through the game state so its address is loaded once. */
    if (g_PlayerBrightness != 1 && ((u8 *)&g_GameState)[0x5F2] == 1) {
        ((u8 *)&g_GameState)[0x5F2] = 2;
    }
    switch (obj->substate) {
    case 0:
        info2_SceneStepMultiFlag(obj);
        break;
    case 1:
        info2_DialogueTwoSpeakersA(obj);
        break;
    case 2:
        info2_DialogueItemExchange(obj);
        break;
    case 3:
        info2_DialogueWalkLeft(obj);
        break;
    case 4:
        info2_SceneStepA(obj);
        break;
    case 5:
        info2_SceneStepB(obj);
        break;
    case 6:
        info2_SceneStepC13D(obj);
        break;
    case 7:
        break;
    case 8:
        info2_DialogueTwoSpeakersB(obj);
        break;
    case 9:
        switch (obj->substate2) {
        case 0:
            if (g_EvMousePigBag == 0 && g_GameState.gameplayActive != 0) {
                Audio_StartUncachedEntry(0x35, 0, 0);
                obj->substate2++;
            }
            break;
        case 1:
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        break;
    case 10:
        info2_RunHelperInteraction(obj);
        break;
    case 11:
        info2_SceneStepWait200(obj);
        break;
    case 12:
        info2_SceneStepWalkDown(obj);
        break;
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void info2_TaskCloseA(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (info2_PopulateAreaActorsA), 1 = update, 2 = close, 3 = free
   (ObjPool10_Free). */
void info2_AreaTaskA(Obj *obj) {
    switch (obj->state) {
    case 0:
        info2_PopulateAreaActorsA(obj);
        obj->state++;
        break;
    case 1:
        info2_SceneDispatchC292(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

typedef struct {
    s16 id, character, base, animation;
    s16 param[4];
    s16 field10, field12, x, y, subtype, variant;
} Info2Spawn;

extern Info2Spawn *info2_spawnListB;
extern u8 g_Info2DialogueFlagC;

/* Spawn the actor list unless disabled, skipping slot one when its flag is set. */
void info2_PopulateAreaActorsB(Obj *owner) {
    /* Keep the parent and the active flag in saved registers across allocations. */
    register Obj *parent __asm__("s2") = owner;
    Info2Spawn *list = info2_spawnListB;
    Info2Spawn *p;
    void **slots;
    s16 i;
    register s32 active __asm__("s6");

    parent->state = 1;
    if (g_Info2DialogueFlagC) {
        parent->state = 3;
        return;
    }
    i = 0;
    p = list;
    if (p->id == 255) {
        goto done;
    }
    active = 1;
    slots = g_ScriptObjSlots;
    for (; (p = &list[i])->id != 255; i++) {
        Obj *obj;
        /* Bind only the final slot write so the null check can advance the index. */
        register Obj *saved __asm__("a0");

        if (i == active && g_FlagGotPipe) {
            continue;
        }
        obj = Actor_AllocEnemy();
        if (!obj) {
            continue;
        }
        /* Write the active flag before setting the kind. */
        do {
            obj->active = active;
        } while (0);
        obj->type = OBJ_ENEMY_STAGE_CONTROLLER;
        obj->drawMode = 13;
        obj->dirFlags = p->base;
        obj->subtype = p->subtype;
        obj->variant = p->variant;
        obj->depthLayer = p->id;
        obj->x.h.i = p->x;
        obj->y.h.i = p->y;
        obj->z.h.i = 0;
        obj->animSelect = p->animation;
        obj->workA = p->character;
        obj->workB = p->field12;
        obj->workC = p->field10;
        obj->animIndex = p->param[0];
        obj->animStartFrame = p->param[1];
        obj->limitX = p->param[2];
        obj->limitY = p->param[3];
        saved = obj;
        slots[i] = saved;
        saved->parent = parent;
    }
done:
    parent->substate = 1;
}
