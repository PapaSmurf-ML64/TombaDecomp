#ifndef GLOBALS_H
#define GLOBALS_H

/* Globals used by more than one source file, declared once
   (docs/RULES.md, rule 5). Scratchpad globals are 0x1F800xxx. */
typedef struct {
    Fix32 x, y, z;
} PlayerPosition;

extern PlayerPosition g_SavedPlayerPos;

/* Shared retail library state. */
typedef struct {
    u16 count, pad2, mode, pad6, target, padA[3];
} RootCounter;

extern RootCounter *D_80097630;
extern u32 *D_8009762C;

typedef void (*EventHandler)(s16, s16, u8);
typedef void (*TrackHandler)(s16, s16);
extern void (*D_8009B6B0)(s16, s16, u8, u8);
extern EventHandler D_8009B6B4;
/* Array access keeps the pitch callback load after the cursor update. */
extern TrackHandler D_8009B6B8[];
extern EventHandler D_8009B6BC;
extern EventHandler D_8009B6C0;
extern EventHandler D_8009B6C4;
extern EventHandler D_8009B6C8;
extern EventHandler D_8009B6CC;
extern EventHandler D_8009B6D0;
extern EventHandler D_8009B6D4;
extern EventHandler D_8009B6D8;
extern EventHandler D_8009B6DC;
extern EventHandler D_8009B6E0;
extern EventHandler D_8009B6E4;
extern EventHandler D_8009B6E8;
extern TrackHandler D_8009B6EC;

extern void (*D_800A2820[32][16])(s16, s16, u8);
extern struct SeqTrack *D_800A2798[];
extern s16 D_800A3022, D_800A3024;
extern s32 D_800A15C8, D_8009C970;
extern u32 D_8009E46C;
extern s32 D_80097C70, D_80097C7C, D_80097CA4;
extern void (*volatile D_80097C80)(void);
extern u32 *D_80097CAC;
extern u32 *D_800A326C;
extern u32 D_800A3340, D_800A188C, D_800A302C, D_8009B69C;
extern u16 D_8009BC74;
extern u8 D_8009E4A8[], D_8009E48F;
extern u8 (*D_8009C9F4)[32];
extern s32 D_8009BC60;

extern s16 g_StageAreaCounts[];
extern u8 g_DrinkGrownupsCondA, g_DrinkGrownupsCondB;
extern u8 g_FlagInitState;
extern SprCell g_SpriteUVTable[];
extern u8 g_GemLevels[], g_BlueGemLevel, g_GreenGemLevel, g_GemExp[];
extern u8 g_FlagEndingHidden, g_TextSpeed;
extern void *g_MenuItemIconFrame;
extern void *g_ObjList3Buf[];
extern u8 g_HudGaugeCharge[];
extern u8 g_HudGaugeTimers[];
extern u8 g_CameraWork[];
extern void *x10_subtypeAnims[]; /* x10 */
extern u8 g_HudGaugeFlashTime[], g_HudGaugeFlashFrame[];
extern u8 g_EventFlags2[];
extern s32 sp_ProjXY, sp_ProjZ;
extern s16 sp_CamRotX, sp_CamDistZ;
extern s32 sp_ViewX32, sp_ViewY32, sp_ViewZ32, sp_ViewBiasX32, sp_ViewBiasY32, sp_CamOffsetY;
extern s32 sp_RenderTemp;
extern s32 sp_LoopIdx;
extern s16 sp_ScanIdx;
extern volatile s16 sp_VSyncTick;
extern s16 g_SinTable[]; /* Probably: sine table. */
extern u8 g_EventFlags[], g_EvTheFlowerTower, g_EvPlantFlowerGarden, g_EvTheCuteWitch;
extern u8 sp_MovieId;
extern u8 sp_GroundHitThisFrame;
extern u8 sp_MoviePlayFlag;
extern u16 g_InventoryTotal;
extern u16 *g_HudDigitAnims[], g_HudSprtFrame;
extern u8 g_HudGaugeSprites[];
extern s32 g_TimedEffectAnims[];
extern u8 g_EvFoodForFuel, g_EvWhatsUnderForest, g_EvBreakTheRustyDoor, g_EvINeedABomb;
extern s32 sp_DrawScale;
extern u8 *sp_CollisionMaps[];
extern s32 sp_ModelResTable;
extern u8 *sp_BigItemArchive;
extern u32 sp_AreaResTable[];
extern u32 sp_AuxSpriteModel2;
extern s32 sp_UiSpriteModels[];
extern u32 sp_StageModels[];
extern u8 g_Inv100YearOldKey, g_Inv1000YearOldKey, g_Inv10000YearOldKey, g_InvMillionYearOldKey;
extern u8 g_SacredFishActive, g_SacredFishSaved[], g_HungryMonkeyHintFlag, g_EquippedPants, g_EvAHungryMonkey, g_PlayerOutfit;
extern u8 g_PsychicFishActive, g_MouseFormActive;
extern u16 g_PlayerClutTable[][2], g_PantsClutTable[][2];
extern s16 g_WeaponMaxActive[];
extern u16 g_PlayerMoveSpeed;
extern u8 *g_GlyphPrimPtr;
extern u16 g_DualShockPads;
extern u16 g_PlayerClut2;
extern u8 g_PlayerSubtype;
extern void *sp_SubMenuCallback0;

extern u32 g_PlayTimeFrames;
extern u8 g_EvCivilizationMachine;
extern u8 g_EvFindCharles;
extern u8 g_AreaEnteredFlag;
extern u8 g_X17AreaEventFlagA;
extern u8 g_EvFamiliarMansion, g_Info3ToX00Trigger, g_InvKeyToOlPond;
extern u8 g_EvTheFamousDigger, g_EvMousePigBag, g_EvTakeOut, g_EvPreciousTreasureChest;
extern u8 g_X03ActorArrivalCount, g_DrinkForGrownupsSub, g_Info2TakeOutSubPhase, g_InvYansLunchBox;
extern u8 g_FlowerCollectBits[], g_LeafButterflySpawned;
extern u8 g_LeafButterflyHintCount, g_X10AreaFlagA, g_InvLeafButterfly;
extern u8 g_X00NpcProgressB, g_FlagAbility40Got, g_X00MonkeyIntroSeen, g_InventoryCounts[];
extern u8 g_X11EventPhase;
extern u16 sp_BtnConfirm;
extern u16 sp_BtnJump;
extern u16 sp_BtnCancel;
extern u16 sp_BtnMenu;
extern u8 sp_SubMenuState;
extern u8 g_RawPadBuf[];
extern void **sp_ObjList1, **sp_ObjList3, **sp_ObjList6, **sp_ObjList1Saved, **sp_ObjList3Saved, **sp_ObjList6Saved;
extern s16 sp_ObjList6Count, sp_ObjList1Count, sp_ObjList2Count, sp_ObjList3Count, sp_ObjList1SavedCount, sp_ObjList3SavedCount, sp_ObjList6SavedCount;
extern u8 sp_ContactFlag;
extern s16 *g_PlayerAnim;
extern u8 sp_AreaExitRequest;
extern u8 g_ItemDescIds[];
extern s16 g_SinTable256[];
extern s16 sp_CamRotY;
extern s16 sp_CamPosX;
extern s16 sp_CamPosZ;
extern u8 sp_ContactBlocked;
extern s16 sp_ViewY[];
extern s32 g_CamScrollMode;
extern s16 g_CamBoundMinX, g_CamBoundMaxX;
extern s16 g_CamBoundMaxY;

typedef struct { s16 count, state, x, y; } ListHdrA;
typedef struct { s16 id; u16 mask; u8 x, y, advance, height, flags, attr; } SlotA;
extern ListHdrA g_TextListHeaders[];
extern SlotA g_ImageSlots[];
extern s32 sp_TextResTable[];

extern u8 g_TransitionActive;
extern u8 g_EvWiseMan100, g_EvClearTheFog, g_EvUnbreakableWire;
extern void (*g_AreaObjHandlers[])(Obj *);
extern u8 g_EvWhoAreYou, g_EvSaveTheDwarves;
extern u8 g_PlayerIdleAnim[], g_PlayerLandAnim[], g_PlayerSlideAnim[];
extern s8 g_PlayerFrameToPose[];
extern void *g_FollowDefaultAnim;
extern Obj *g_HeldObj;
extern Obj *g_LinkedObj;
extern u8 *g_CurrentEffect;
extern u8 g_PlayerTempFlags[], g_FogClearPhase, g_KeepBgmOnEntry;
extern u8 g_CameraTransitionFlag, g_HudHidden;
extern s32 g_PlayerRotZ;
extern Obj *g_PlayerParent;
extern s16 g_PlayerTimer;
extern u8 g_EvStormyPigBag;
extern u8 g_EvSmile, g_EvSmallKeyHole, g_PlayerScriptFlagB;
extern u8 g_EvWheresBabyMouse, g_EvRoadToBaccusLake, g_BaccusRoadNpcState;
extern u8 g_EvPeachFlowerGas;
extern u8 g_EvPhoenixsFavorite;
extern u8 g_FlagThiefItemCount, g_X00BananasFlag;
extern u8 g_EvWheredTheLightsGo, g_LeafButterflyReadyFlag, g_PlayerScriptFlagA;
extern u8 *sp_StageAnimData;
extern u8 g_EvDeathFruitJuice, g_DeathFruitCount[];
extern u8 g_Info2CharStopTarget[2];
extern u8 g_Info2SceneFlagC, g_Info2SpeakerFlagB;
extern u8 g_EvReadySetGo, g_ReadySetGoStarted;
extern u8 g_EvLargeKeyHole, g_EvWhenWindDiesDown, g_InvBigKey, g_PlayerScriptFlagC;
extern u8 g_Info2NpcDialogPhase;
extern u8 g_Info2CharAnimOffset;
extern u8 g_Info2CharStopCur[2], g_Info2CharProgressA;
extern u8 g_Info2SpeakerFlagA;
extern u8 g_X04ToX09Trigger;
extern u8 g_X10CameraEventPhase;
extern u8 g_MainEventPhaseB, g_PlayerSubstate3;
extern u8 g_EvPaintingOfBigKey, g_EvBreakTheMagicEgg, g_EvTreeOfKnowledgeKnows, g_EvFiveGoldenItems, g_X04EventFlagA;
extern u8 g_EvPowerUpForTools, g_EvTenMathBeads;
extern u8 g_EvSomethingsCookin, g_EvLeafButterflies, g_EvWhereBarrelRolls, g_InfoCarriedItemState, g_X01EventProgressA, g_FlagDirtyMirrorState, g_LeafButterflyDelivered;
extern u8 g_X00IntroNpcMsgStep;
extern u8 *g_StageMapScripts[];
extern u8 g_ScreenFadeAlpha;
extern s16 g_PlayerInvincTimer;
extern Obj *g_PlayerThrownObj;
extern u8 g_EvHideAndGoSeek, g_EvICantSwim, g_EvStopTheFight, g_EvMasterOfTheSkies, g_BucketEquipped;
extern u8 g_EvDrinkForGrownups, g_X01EventPhaseB, g_InvSmallKey;
extern u8 g_EvWeNeedPower;
extern u8 g_EvSlot61, g_EvSlot62;
extern u8 g_EvLetsRideTheRaft;
extern u8 g_EvBeginnersDwarfLang, g_EvWhatsUnderwater;
extern u8 g_EvSevenFriends, g_PlayerCarryTimer;
extern u8 g_Info2DialogClearCount, g_EvilPigsDefeated;
extern s16 g_ScreenOffsetX, g_ScreenOffsetY, g_RumbleEnabled;
/* Preserve reset-store ordering in the x02 transition handler. */
extern volatile u8 g_BgColorR0, g_BgColorG0, g_BgColorB0, g_BgColorR1, g_BgColorG1, g_BgColorB1;
typedef struct { s16 active; char pad[0x8A]; } ScorePopupSlot;
extern ScorePopupSlot g_ScorePopupPool[];
extern void *g_Pool214Stack[];
extern u8 g_ItemUseActive, g_ActiveItemId;
extern s16 g_WindVelX, g_WindVelY;
extern u16 g_NextStage, g_NextArea, g_NextEntry;
extern u8 sp_ScreenFlashFlag;
extern u8 sp_LoadedAreaEntry;
extern u8 sp_PlayerMenuLock;
extern u8 g_X01BarrierCleared;
extern u8 g_Info2Entry2Flag;
extern u8 g_EvMonsterHunt, g_EvCantStopCrying, g_DeathFruitTalked, g_Info2NpcTalkedA;
extern u8 g_Info2NpcTalkedD, g_Info2QuestStageA, g_Info2QuestTriggerA, g_Info2SceneFlagA;
extern u8 x14_areaMovieIds[]; /* x14 */
extern volatile u16 g_PadHeldPrev;
extern volatile u16 g_CardMenuCmd;
extern u8 g_HudGaugeFlashFrame1;
extern u8 g_PoolEC[4][0xEC];
extern u16 sp_PadPrev, g_Pad1PrevRaw;
extern u8 g_PadAnalogFlag;
extern s16 *g_PlayerZRef;
extern u16 g_PlayerBoxHalfW, g_PlayerBoxHalfH;
extern s16 g_PlayerBoxW, g_PlayerBoxH;
extern u16 g_PlayerDirFlags;
extern u8 g_PlayerHitFlag, g_PlayerBrightness;
extern u8 g_PlayerCamLock;
extern u8 g_GameplayActive;
extern s16 g_PlayerX; /* player x */
extern s16 sp_CameraY, sp_CameraZ;
extern void (*g_InfoObjHandlers[])(Obj *);
extern u8 g_InputLocked, g_EventLocked, g_FadeMode, g_CutsceneStage;
extern s32 g_CamTargetOffset, sp_CamTargetY, sp_CamTargetX;
extern u8 *sp_ModelFile; /* loaded model file: count, then offsets */
extern s16 g_CosTable256[];
extern u8 g_ItemHandlerIds[];
extern void (*g_ItemCollectHandlers[])(Obj *);
extern u16 sp_ViewBottom;
extern s16 sp_ScanCount; /* scratch counter, also cleared as a hit flag */
extern s16 sp_ObjList4SavedCount;
extern void **sp_ObjList4Saved;
extern s16 sp_ContactOffset;
extern Obj *sp_ContactObj;
extern s16 sp_FadeLevel;
extern u8 sp_MainState, sp_LoadReady, sp_PauseFlag, sp_ResetFlag;
extern volatile u16 sp_VSyncCount;
extern u16 sp_DebugPaused, sp_FrameTime;
extern s32 sp_LoaderRingWrite;
extern s32 sp_LoaderRingRead;
extern u8 g_CameraLocked;
extern s32 g_AdventurePoints;
extern u8 g_HudHealth, g_MaxHealth;
extern u8 g_PauseMenuMode[], g_MenuItemList[];
extern u8 g_InvDashingPants, g_InvFlashPants, g_InvJumpingPants;
extern u8 g_InvBunkFlower, g_InvMathBead1[];
extern s16 g_MotocrossTime1st, g_MotocrossTime2nd, g_MotocrossTime3rd;
extern u8 g_PlayerGroundState, g_PlayerContactState;
extern u8 g_SoundMode;
extern s16 g_ControlScheme;
extern u32 g_NextVitalityAP;
extern u8 g_EvLookAndSee, g_FlagFlowerSeedsUsed, g_FlagHealingHerbsUsed, g_FlagKnowledgeFruitUsed, g_FlagSeaweedUsed;
extern u8 g_FlagYanLunchBoxActive, g_MushroomEffect, g_PlayerParasolFlag, g_PlayerJewelAura, g_PlayerJewelItem;
extern u8 common_slopeRotTable[];
extern u8 g_FlowerGardenCount;
extern u8 g_StreamRingBuf[];
extern u8 *sp_SmallItemArchive;
extern s16 sp_VisListCount;
extern void **sp_VisList;
extern s16 sp_GroundSlope;
extern volatile u16 sp_GroundAttr; /* Ground attribute under the last tested point. */
extern u16 sp_GroundSurface;
extern volatile u32 sp_CommonSpriteModel;
extern u32 sp_StageSpriteModels[];
extern u32 sp_ExtraSpriteModels[];
extern s32 sp_AreaSpriteModels[];
extern u8 g_ParasolEquipped;
extern u8 g_TearJarEquipped;
extern u8 g_TransitionEventFlag;
extern u8 *g_HudGaugeSpritePtr;
extern u16 g_InventoryDirtyFlags;
extern u8 g_SaveHeaderMarker, g_SavePlayFlag, g_LastSaveSlot;
extern u8 g_EquippedWeapon;
extern u8 g_X02AreaFlagA;
extern u8 g_X02SwitchFlags[];
extern s32 g_LoadWaitFrames;
extern u16 g_RawPad1Buttons;
extern u8 g_StageLayoutActive;
extern u8 g_SpawnedType1FCount; /* g_GameState.spawnCount */
extern u8 g_MaxHealthStep; /* maximum health increment */
extern u8 *g_ScriptBytecode; /* current script bytecode */
extern void *g_SeqDataAddrs[];
extern u16 sp_PadPressed; /* buttons pressed */
extern volatile u16 g_PadHeld[]; /* held buttons, reloaded for each test */
extern volatile s16 g_Pad2RawButtons, g_Pad2HeldPrev;
extern u16 sp_FadeTarget;
extern u16 g_StageOffset; /* stage offset added before dispatch */
extern u8 *g_HudHeartAnimPtr;
extern s16 sp_CameraX; /* camera x */
extern s16 sp_ViewLeft;
extern s16 sp_CurBufIdx;
extern s16 g_PlayerY; /* player y */
extern s16 g_PlayerZ; /* player z */
extern u8 g_MoveTableBounceC[], g_MoveTableBounceJ[];
extern s8 g_PlayerControlMode;
extern u32 g_AbilityFlags;
extern s32 sp_TexSlots[];
extern u16 *sp_CollRecords; /* collision record stream */
extern u32 sp_CommonEffectModel;
extern u16 sp_FrameCount;
extern u8 g_HudState[]; /* 0x68-byte block, cleared by HudState_Clear */
extern u8 *g_ItemDescs[]; /* item descriptors */
extern void *g_ScriptObjSlots[]; /* object slot table, 64 entries */
extern s16 *g_PlayerXRef; /* player +0x40 */
extern u8 g_ActorPool[][0xD4]; /* object pool, 0xD4-byte objects */
extern u8 *sp_NextPrim; /* next free primitive */
extern u8 *sp_CurFrameBuffer; /* frame buffer being built (FrameBuffer *); its ordering table starts at +0x10 */

/* Thread/task slot (0x70 bytes); sp_CurThread points to the current one. */
typedef struct STask {
    u16 state;      /* 0x00: state; 0x10 = paused flag */
    s16 sleep;      /* 0x02: sleep countdown */
    s32 thread;     /* 0x04: BIOS thread handle */
    s32 stack;      /* 0x08: thread stack pointer */
    s32 result;     /* 0x0C: exit result */
    s32 gp;         /* 0x10: thread GP */
    u8 pad14[0x36];
    u16 mode;       /* 0x4A: dispatch mode */
    u16 exitRequest;/* 0x4C: probably exit requested */
    u16 step;       /* 0x4E: step */
    u8 pad50[0x20];
} STask;
extern STask *sp_CurThread;
extern s32 sp_CameraX32, sp_CameraY32, sp_CameraZ32;
extern s16 sp_PendingThreadMode, sp_PendingThreadStep;

/* GTE matrix (PsyQ MATRIX). */
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} GteMatrix;

typedef struct {
    GteMatrix light;  /* 0x1F800118 */
    GteMatrix color;  /* 0x1F800138 */
    u8 back[4];         /* 0x1F800158 */
    s16 ang[3];         /* 0x1F80015C */
} GoverLight;

extern GoverLight sp_GoverLight;
extern FrameBuffer g_FrameBuffers[2];
extern Blk32 sp_BaseCamMatrix;
extern u8 g_PlayerInteractHit;

/* Scratchpad matrices: sp_WorkMatrix scratch/local, sp_WorkMatrix2 and
   sp_BaseModelMatrix helpers, sp_ViewCam the view (camera) matrix followed by
   the camera's 16.16 position/angle halves. */
typedef struct {
    GteMatrix mat;
    s16 h[12];      /* 0x20 */
} SViewCam;
extern GteMatrix sp_WorkMatrix;
extern GteMatrix sp_WorkMatrix2;
extern GteMatrix sp_BaseModelMatrix;
extern SViewCam sp_ViewCam;

/* Game state block at 0x8009BCA0 (union of every field the code uses). */
typedef struct SGameState {
    u8 paused;        /* 8009BCA0 */
    u8 cameraLocked;        /* 8009BCA1 */
    u8 gameplayActive;        /* 8009BCA2 */
    u8 pad3;
    u8 cameraTransitionFlag;        /* 8009BCA4 */
    u8 pad5;
    u8 hudHidden;        /* 8009BCA6 */
    u8 inputLocked;        /* 8009BCA7 */
    u8 itemUseActive;        /* 8009BCA8 */
    u8 activeItemId;        /* 8009BCA9 */
    u8 eventLock;   /* 0x0A / 8009BCAA: probably pause / event lock */
    u8 padB;
    s16 windX;      /* 0x0C / 8009BCAC: probably wind/scroll x */
    s16 windY;      /* 0x0E / 8009BCAE: probably wind/scroll y */
    u8 pad10[0x20 - 0x10];
    u8 bossIntroFlag;
    u8 spawnCount;  /* 0x21 / 8009BCC1: spawned-object counter */
    u8 pad22[0x28 - 0x22];
    u16 stage;      /* 0x28 / 8009BCC8: stage number */
    u16 area;       /* 0x2A / 8009BCCA: area within the stage */
    u8 depthLayerCur;       /* 8009BCCC */
    u8 pad2D[0x34 - 0x2D];
    s32 adventurePoints;      /* 8009BCD4 */
    u8 hudHealth;       /* 8009BCD8 */
    u8 healthMax;   /* 0x39 / 8009BCD9: max health */
    u8 pad3A[3];
    u8 areaTransitionState;       /* 8009BCDD */
    u8 screenFadeAlpha;       /* 8009BCDE */
    u8 pad3F[0x4A - 0x3F];
    u16 areaEntry;      /* 8009BCEA */
    u8 pad4C[0x58 - 0x4C];
    u8 playerOutfit;       /* 8009BCF8 */
    u8 pad59[0x460 - 0x59];
    u8 gemLevels[4], gemExp[4];
    u8 pad468[2];
    u8 transitionActive;      /* 8009C10A */
    u8 pad46B[0x484 - 0x46B];
    u8 evWhatIsThis;      /* 8009C124 */
    u8 pad485[0x576 - 0x485];
    u8 flagDirtyMirrorState;      /* 8009C216 */
    u8 pad577[0x5BF - 0x577];
    u8 bucketEquipped, parasolEquipped;
    u8 pad5C1[0x6C0 - 0x5C1];
    u8 tearJarEquipped;
    u8 pad6C1[2];
    u8 sacredFishActive;
    u8 pad6C4[0x6CE - 0x6C4];
    u8 psychicFishActive;
    u8 pad6CF[0x758 - 0x6CF];
    u8 savedPants;
    u8 pad759;
    u8 x01SwitchFlags[2];   /* 8009C3FA */
    u8 pad75C[0x796 - 0x75C];
    u8 invNavyEvilPigBag;      /* 8009C436 */
    u8 pad797[0x86C - 0x797];
    u8 menuItemList[0x100];
    u16 inventoryTotal, inventoryDirtyFlags;
    u8 pad970[0x978 - 0x970];
    s8 lockMode;    /* 0x978 / 8009C618: 3 = probably vertical-lock mode */
    u8 mushroomEffect;
    u8 equippedWeapon;
    u8 equippedPants;
    u8 pad97C[0x98B - 0x97C];
    u8 evilPigsDefeated;      /* 8009C62B */
} SGameState;
extern SGameState g_GameState;
extern u32 g_ActiveTargetObj;
extern s32 g_PopupEffectActive;
extern u16 g_Stage; /* stage number (g_GameState.stage); *(s32 *)&g_Stage compares stage and area (g_Area) together */
extern u8 g_DepthLayerCur;
extern u16 g_Area; /* area within stage */
extern u16 g_VisitedAreaMasks[];

/* GTE short vector (PsyQ SVECTOR); sp_GteVecIn/68 are scratch vectors. */
typedef struct {
    s16 x, y, z, pad;
} GteSVec;
extern GteSVec sp_GteVecIn;
extern GteSVec sp_GteVecOut;
extern s32 sp_CamPosY32;
extern s16 sp_CamPosY;
extern u8 g_CardMenuState[]; /* 0x70-byte block, cleared by CardMenu_Clear */
extern u8 g_Pool6C[]; /* pool of 10 entries of 0x6C bytes */
extern u8 g_ModelList[]; /* model list (ModelList in main_8004117C), 0x16C bytes */
extern s16 g_PlayerHealth; /* player health (g_Player + 0x98) */
extern s16 g_PlayerPrevHealth; /* g_Player + 0x9A */

/* Player object (0x178 bytes; the shared Obj layout covers its first 0xF8). */
extern u8 *g_PlayerWork;
extern Obj g_Player;
extern u8 g_PlayerDepth; /* player draw priority */
extern s16 g_PlayerGrappleAngle;
typedef struct { s8 frame, layer, angle, distance; } PlayerFrameOffset;
extern PlayerFrameOffset g_PlayerFrameOffsets[];
extern void *x03_actorAnimA; /* x03 */
extern u8 g_PlayerInView;
extern u8 g_PlayerType; /* player type */
extern u8 g_PlayerState, g_PlayerSubstate, g_PlayerSubstate2; /* player offsets 4 through 6 */
extern u8 g_PlayerActionId, g_PlayerStatusFlags;
extern u8 g_InfoType25Disabled[];
extern u8 g_PlayerAreaFlag, g_PlayerAltClutFlag;
extern s32 g_PlayerY32; /* g_Player.y.w */
extern s16 g_PlayerVelX2;
extern s16 g_CommonAnimBounds[][4];
extern s16 g_PlayerVelY2;
extern s16 g_DispEnv0ScreenX, g_DispEnv0ScreenY, g_DispEnv0ScreenW, g_DispEnv0ScreenH;
extern s16 g_DispEnv1ScreenX, g_DispEnv1ScreenY, g_DispEnv1ScreenW, g_DispEnv1ScreenH;
extern u8 g_PlayerLives;
extern u16 g_AreaEntry;
extern Obj *g_StageTaskObj;
extern s16 g_MoveTableBounceI[];
extern Pair16 g_MoveTableBounceD[];
extern Pair16 g_MoveTableBounceB[];
extern Pair16 g_MoveTableBounceM[], g_MoveTableBounceN[];
extern u8 g_MoveTableBounceG[], g_MoveTableBounceH[], g_MoveTableBounceE[], g_MoveTableBounceL[];
extern u8 g_MoveTableBounceK[];
extern u16 g_LoadedStage, g_LoadedArea, g_LoadedEntry;
extern u8 g_VisitedStageMask;
extern s16 D_80090DBC[];
extern volatile u32 D_800974D4;
extern s32 g_PlayerAttachObj;
extern s32 g_CamPitchOffset;
extern s16 g_CamBoundMinY;
extern u8 g_ModelBlendBuf[];
extern u8 *sp_StageMesh0, *sp_StageMesh1, *sp_StageMesh2;

extern u16 sp_VSyncTarget, sp_DrawSyncEnable;
extern u8 D_8007FA71[];
extern s32 D_800977DC, D_800977E4, D_800977E8, D_800977EC;
extern u32 D_800977E0, D_800977F0;
extern volatile s32 D_800977F8;
extern s32 D_80097800, D_80097804;
extern volatile s16 D_800977FC, D_800977FE;
extern volatile u32 D_80097808, D_8009780C;
extern s32 D_80097C40, D_80097C44, D_80097C64, D_80097CA8;
extern volatile u16 *D_80097C48;
extern u32 D_80097CB0[];
extern u32 D_800A15D0, D_800A15CC, D_8009CA08, D_8009BC7C;
extern void (*D_8009C85C)(void), (*D_8009C860)(void);

/* Timer setup uses both the sequence state base and individual field symbols. */
typedef struct {
    s32 rate, manual;
    DataCallback tick, old;
    u8 vblank, half, index;
} TickState;
extern TickState D_80097614;
extern s32 D_80097618;
extern u8 D_80097624, D_80097625, D_80097626;

extern u16 D_800A3344, D_800A3346, D_8009B690, D_8009B692;
extern u8 D_8009BC80[];
extern s16 D_8009C8FC;
extern s16 D_8009C964;
extern u8 (*D_8009C868[])[16], (*D_8009C9E0)[16];
extern void *D_8009C8B8[], *D_8009C9EC;
extern int (*D_80090C98)(const char *, ...);
extern ReadyCallback D_80095FEC, D_80095FF0;
extern u8 D_80095FFC, D_8009600C, D_8009600D;
extern u16 D_80097C60;
extern s32 D_80097C78;
/* Keep callback clears ordered before DMA callback removal. */
extern volatile DataCallback D_80097C84;
extern volatile u16 D_8009C948[];
extern DataCallback D_80097620;
extern u16 D_8009E4BC[];
extern s16 D_8009E49E[], D_8009B756[];
extern u8 D_8009CA00;

extern u16 *D_8009764C;
extern u16 D_8009B694, D_8009B696;
extern s16 D_8009B74C[];
extern s16 D_8009B74E[][26], D_8009B764[][26], D_8009B770[][26];
extern u8 D_8009B763[][52];
extern s32 D_8009BC64;
extern s16 D_8009BC68, D_8009BC6A;
extern s16 D_8009C990;
extern u16 D_8009E4B8[];
extern u16 D_8009E4BE[], D_8009E4C0[], D_8009E4C2[];
extern u8 D_8009EB50;
extern s16 D_800A32B0, D_8009E4A2;
extern u32 D_800A3300[];

extern volatile u32 *D_80097570;

/* TILE primitive staged in scratchpad 0x1F800000 and copied to the
   primitive buffer. The original addresses it by literal pointer. */
typedef struct STile {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} STile;
#define SCR ((STile *)0x1F800000)

/* Sprite packets and source positions used by startup and options. */
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} OptTag;

typedef struct {
    OptTag tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} OptSprite;

typedef struct {
    s16 x, y;
    u8 u, v;
    s16 w, h, page, clutX, clutY;
} OptPosition;

/* One image and its position in a text object's display list. */
typedef struct {
    s16 id;
    u16 clut;
    s16 x, y;
} ListEntA;
extern ListEntA g_TextDisplayLists[][0x80];

#endif
