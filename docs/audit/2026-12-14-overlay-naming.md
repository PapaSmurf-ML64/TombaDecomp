# Overlay naming proposals (A1, 2026-12-14)

Proposed names for overlay functions. Nothing here has been applied (AGENTS.md hard rule 6). Each name is based on the function's existing row in `docs/files/overlay_<name>.md`. `probably` marks an inference to confirm before applying. Companion to [2026-12-14-naming.md](2026-12-14-naming.md) (main executable).

## Conventions

* Overlays reuse load addresses, so every name carries the overlay prefix: `x04_SpawnAtPlayer`, `gover_InitCamera`.
* Functions repeated across overlays share a suffix, so the pattern is easy to grep: `<ovl>_RandomByCameraDist`, `<ovl>_PushOutOfCell`, `<ovl>_MapTask`, `<ovl>_PlaceAtRotatedOffset`.
* Generic stubs get pattern names instead of individual proposals:
  * "Return immediately" → `<ovl>_Nop_<addr>`;
  * "Set the object state to 3" → `<ovl>_ObjClose_<addr>`;
  * "Initialize, advance or release the object" → `<ovl>_ObjLifecycle_<addr>`;
  * "Run the object-pair handler" / "Clear the scratch counter on a successful object-pair check" → `<ovl>_PairHandler_<addr>` / `<ovl>_PairCheckClear_<addr>`;
  * "Copy the parent's low rotation byte" → `<ovl>_CopyParentRot_<addr>`;
  * "Update the subtype-zero object and propagate its substate to both child parts" → `<ovl>_UpdateWithParts_<addr>`.
  The address suffix stays until the callers show what each one is for.
* Splat split fragments (the `func_` continuations listed in each page's split tables) aren't real functions. They get no name: the fix is to merge the split. Update 2026-12-19: some addresses that were in those tables, such as the score-popup pairs, turned out to be real functions. [2026-12-19-naming-update.md](2026-12-19-naming-update.md) names them. Recheck each remaining entry before treating it as a fragment.
* The info3, dspsub2, x06 and x17 pages were locked by matching agents (#1028, #1023, #1030, #1033) when this was written. Their proposals are here only, not in their `docs/files` pages.

## Functions

| Overlay | Current | Proposed | Confidence | Basis |
|---|---|---|---|---|
| common | func_800ED5BC | `common_StageHook` | probably | Stage-dependent hook (stage 0 / 9). |
| common | func_800ED734 | `common_ResetHudAndMotion` | probably | Resets HUD counters and motion state. |
| common | func_800EE7F0 | `common_SetFacingFromPad` | probably | Sets facing bit from pad input. |
| common | func_800EEA38 | `common_DirFlagsFromPad` | probably | Direction flags from pad and facing. |
| common | func_800F6298 | `common_PlaceOnCircle` | probably | Places actor on a circle around its origin. |
| common | func_800FB464 | `common_SyncHealthOrGameOver` | probably | Mirrors counter 0x98; at <= 0 triggers game over. |
| common | func_8010300C | `common_AttachAboveCurrentObj` | probably | Sits 0x70 above the current object. |
| common | func_8011023C | `common_AccelerateTowardFacing` | probably | Accelerates speed toward facing. |
| common | func_80111870 | `common_DebrisFall` | probably | Falling debris until it hits ground. |
| common | func_80111BB4 | `common_ClearStateAndVelY` | certain | Purpose in docs/files table. |
| common | func_80111C48 | `common_DispatchIfVisible` | certain | Thin wrapper around func_80022E44. Revised in re-review: was `common_AnimUpdate`. |
| common | func_80112AEC | `common_AnimTick` | certain | Thin wrapper around func_80022A50. |
| dspsub2 | func_800E7ACC | `dspsub2_CardReadFile` | certain | Reads a file with 3 retries. |
| dspsub2 | func_800E7CF0 | `dspsub2_CardWaitEvent` | certain | Waits for one of four card events. |
| dspsub2 | func_800E7D74 | `dspsub2_CardClearEvents` | certain | Purpose in docs/files table. |
| dspsub2 | func_800E9C54 | `dspsub2_WriteChecksum` | certain | Writes XOR checksum. |
| dspsub2 | func_800E9C94 | `dspsub2_VerifyChecksum` | certain | Purpose in docs/files table. |
| dspsub2 | func_800EA448 | `dspsub2_DrawYesNoPrompt` | probably | Purpose in docs/files table. |
| dspsub2 | func_800EBF1C | `dspsub2_DrawMessage` | certain | Purpose in docs/files table. |
| dspsub3 | func_800EB6A8 | `dspsub3_CursorInput` | certain | Purpose in docs/files table. |
| dspsub3 | func_800E8D68 | `dspsub3_DrawMenuEntries` | certain | Purpose in docs/files table. |
| dspsub3 | func_800E8F5C | `dspsub3_DrawDigits` | certain | Purpose in docs/files table. |
| dspsub3 | func_800EA180 | `dspsub3_DrawPageNumbers` | certain | Purpose in docs/files table. |
| dspsub3 | func_800EA3A0 | `dspsub3_DrawSlotPercent` | certain | Purpose in docs/files table. |
| dspsub | func_800E7B1C | `dspsub_RestorePlayerSettings` | certain | Purpose in docs/files table. |
| dspsub | func_800E8E10 | `dspsub_DrawMenuEntries` | certain | Same as dspsub3 func_800E8D68. |
| dspsub | func_800E9004 | `dspsub_DrawDigits` | certain | Purpose in docs/files table. |
| dspsub | func_800EA228 | `dspsub_DrawPageNumbers` | certain | Purpose in docs/files table. |
| dspsub | func_800EA448 | `dspsub_DrawSlotPercent` | certain | Purpose in docs/files table. |
| dspsub | func_800EB648 | `dspsub_MenuInit` | certain | Loads menu image, installs tables, resets cursor. |
| dspsub | func_800EBCE0 | `dspsub_ListNavigate` | certain | Purpose in docs/files table. |
| dspsub | func_800EFA10 | `dspsub_DrawSquare8` | certain | Purpose in docs/files table. |
| dspsub | func_800EFEEC | `dspsub_OpenStageMessage` | certain | Purpose in docs/files table. |
| dspsub | func_800EFFF8 | `dspsub_OpenIndexedMessage` | certain | Purpose in docs/files table. |
| gover | func_800E73A4 | `gover_InitCamera` | certain | Purpose in docs/files table. |
| gover | func_800E74F4 | `gover_InitLighting` | certain | Purpose in docs/files table. |
| gover | func_800E7658 | `gover_LetterHop` | certain | Purpose in docs/files table. |
| gover | func_800E7764 | `gover_LetterUpdate` | certain | Purpose in docs/files table. |
| gover | func_800E7B00 | `gover_DrawLetters` | certain | Purpose in docs/files table. |
| gover | func_800E7CDC | `gover_Mode0` | certain | Overlay entry, mode 0. |
| gover | func_800E7E68 | `gover_Mode1` | certain | Overlay entry, mode 1. |
| info2 | func_800E9880 | `info2_PadMove` | certain | Purpose in docs/files table. |
| info2 | func_800ED05C | `info2_PushOutOfCell` | certain | Purpose in docs/files table. |
| info2 | func_800E9794 | `info2_DirFromPad` | probably | Purpose in docs/files table. |
| info2 | func_800EBD48 | `info2_MapLoad` | certain | Map screen setup. |
| info2 | func_800ECB64 | `info2_MapTask` | certain | Purpose in docs/files table. |
| info2 | func_800EDAC8 | `info2_ObjTask` | certain | Purpose in docs/files table. |
| info2 | func_800EDCC4 | `info2_AnimSubState` | certain | Purpose in docs/files table. |
| info2 | func_800FB844 | `info2_RunDialogue` | certain | Purpose in docs/files table. |
| info2 | func_800FC294 | `info2_ScriptedWalkA` | certain | Purpose in docs/files table. |
| info2 | func_800FC3C0 | `info2_ScriptedWalkB` | certain | Purpose in docs/files table. |
| info2 | func_800ECEEC | `info2_CheckPlayerContacts` | certain | Purpose in docs/files table. |
| info3 | func_800EB728 | `info3_PushOutOfCell` | certain | Same as info2 func_800ED05C. |
| info3 | func_800EBFE8 | `info3_PatrolVertical` | certain | Purpose in docs/files table. |
| info3 | func_800EC1E0 | `info3_PatrolHorizontal` | certain | Purpose in docs/files table. |
| info3 | func_800EB218 | `info3_MapTask` | certain | Purpose in docs/files table. |
| info3 | func_800ED48C | `info3_ObjTask` | certain | Same as info2 func_800EDAC8. |
| info3 | func_800EB5B8 | `info3_CheckPlayerContacts` | certain | Purpose in docs/files table. |
| info | func_800EB978 | `info_PushOutOfCell` | certain | Purpose in docs/files table. |
| info | func_800EBD5C | `info_MapCellFlag` | certain | Map cell flag check. |
| info | func_800EA694 | `info_MapLoad` | certain | Same as info2 func_800EBD48. |
| info | func_800EB450 | `info_MapTask` | certain | Purpose in docs/files table. |
| info | func_800ED1D4 | `info_SpawnChild19` | certain | Spawns type 0x19 child. |
| info | func_800EB804 | `info_CheckPlayerContacts` | certain | Purpose in docs/files table. |
| info | func_800E8384 | `info_PadMove` | certain | Purpose in docs/files table. |
| optsub00 | func_800E7D5C | `optsub00_InstallHandlers` | certain | Purpose in docs/files table. |
| optsub00 | func_800E7DA4 | `optsub00_ResetTitleBounce` | certain | Purpose in docs/files table. |
| optsub00 | func_800E7DDC | `optsub00_DrawTitle` | certain | Purpose in docs/files table. |
| optsub00 | func_800E7EB0 | `optsub00_RedrawPage0` | certain | Purpose in docs/files table. |
| optsub00 | func_800E7EFC | `optsub00_RedrawPage1` | probably | Purpose in docs/files table. |
| optsub00 | func_800E7F40 | `optsub00_RedrawPage2` | probably | Purpose in docs/files table. |
| optsub00 | func_800E8160 | `optsub00_DrawRowHighlight` | certain | Purpose in docs/files table. |
| optsub00 | func_800E83EC | `optsub00_DrawOptionRows` | certain | Purpose in docs/files table. |
| optsub00 | func_800E8A24 | `optsub00_DrawSignedOffset` | certain | Purpose in docs/files table. |
| optsub00 | func_800E90CC | `optsub00_DrawPaletteQuad` | certain | Purpose in docs/files table. |
| x00 | func_8011C554 | `x00_FlagsStepTo80` | certain | Purpose in docs/files table. |
| x00 | func_80126A64 | `x00_RandomByCameraDist` | certain | Same pattern in x03/x04. |
| x00 | func_801188D4 | `x00_SpawnType8` | certain | Purpose in docs/files table. |
| x00 | func_80120DAC | `x00_SpawnType44` | certain | Purpose in docs/files table. |
| x00 | func_8012298C | `x00_SpawnEffect7` | certain | Purpose in docs/files table. |
| x00 | func_80135708 | `x00_PlayerReachedThreshold` | certain | Purpose in docs/files table. |
| x01 | func_8012154C | `x01_PlaceAtRotatedOffset` | certain | Purpose in docs/files table. |
| x01 | func_801170C0 | `x01_PlaceRelativeToParent` | certain | Purpose in docs/files table. |
| x01 | func_8011C5B4 | `x01_NegateTableAngle` | certain | Purpose in docs/files table. |
| x01 | func_80118534 | `x01_SpawnType1F` | certain | Purpose in docs/files table. |
| x01 | func_801186AC | `x01_SpawnType2D` | certain | Purpose in docs/files table. |
| x01 | func_80123188 | `x01_SpawnItem19` | certain | Purpose in docs/files table. |
| x01 | func_8011702C | `x01_AccelerateUp` | certain | Purpose in docs/files table. |
| x01 | func_80135DE4 | `x01_AmbientSound` | certain | Purpose in docs/files table. |
| x02 | func_801156A8 | `x02_AreaExits` | certain | Purpose in docs/files table. |
| x02 | func_80119268 | `x02_SpawnType31` | certain | Purpose in docs/files table. |
| x02 | func_80117378 | `x02_RandomInteraction` | certain | Purpose in docs/files table. |
| x03 | func_8011FC48 | `x03_RandomByCameraDist` | certain | Purpose in docs/files table. |
| x03 | func_80132A58 | `x03_PlayerTrigger` | certain | Purpose in docs/files table. |
| x04 | func_8011F28C | `x04_RandomByCameraDist` | certain | Purpose in docs/files table. |
| x04 | func_8011CB48 | `x04_ImageSequence` | certain | Purpose in docs/files table. |
| x04 | func_8012672C | `x04_GetProgressBit` | certain | Purpose in docs/files table. |
| x04 | func_80126760 | `x04_SetProgressBit` | certain | Purpose in docs/files table. |
| x04 | func_8012A638 | `x04_SpawnAtPlayer` | certain | Purpose in docs/files table. |
| x05 | func_80115234 | `x05_AreaUpdate` | certain | Purpose in docs/files table. |
| x05 | func_801164F4 | `x05_ObjLifecycle` | certain | Purpose in docs/files table. |
| x06 | func_8011590C | `x06_NpcUpdate` | certain | Purpose in docs/files table. |
| x06 | func_80117654 | `x06_SpawnType56List` | certain | Purpose in docs/files table. |
| x06 | func_8011A2D4 | `x06_ResolveModelPtr` | certain | Purpose in docs/files table. |
| x06 | func_8011AE68 | `x06_DrawSprite8` | certain | Purpose in docs/files table. |
| x06 | func_8011AFF0 | `x06_DrawEventHud` | certain | Purpose in docs/files table. |
| x06 | func_8011C0BC | `x06_DrawCounterDigits` | certain | Purpose in docs/files table. |
| x06 | func_8011D6A8 | `x06_ClassifyThreshold` | certain | Purpose in docs/files table. |
| x08 | func_801151F8 | `x08_AreaUpdate` | probably | Main dispatches here for areas 1 and 3. |
| x09 | func_80119D54 | `x09_RotationSequence` | certain | Purpose in docs/files table. |
| x09 | func_801167B4 | `x09_InitObjMatrix` | certain | Purpose in docs/files table. |
| x09 | func_80117C60 | `x09_SpawnType26` | certain | Purpose in docs/files table. |
| x09 | func_8011F5C4 | `x09_SubmitModelPrims` | certain | Purpose in docs/files table. |
| x09 | func_8011907C | `x09_PathAdvance` | certain | Purpose in docs/files table. |
| x09 | func_80128214 | `x09_Patrol` | certain | Purpose in docs/files table. |
| x10 | func_8011AFCC | `x10_PlaceAtRotatedOffset` | certain | Purpose in docs/files table. |
| x10 | func_80119530 | `x10_PlaceRelativeToParent` | certain | Purpose in docs/files table. |
| x10 | func_8012DBE8 | `x10_ResetEntrance` | certain | Purpose in docs/files table. |
| x11 | func_80115310 | `x11_AreaExits` | certain | Purpose in docs/files table. |
| x11 | func_80115EA8 | `x11_LaunchItem` | certain | Purpose in docs/files table. |
| x11 | func_80118CBC | `x11_SpawnList` | certain | Purpose in docs/files table. |
| x13 | func_80115584 | `x13_ClampPlayerCoords` | certain | Purpose in docs/files table. |
| x13 | func_80115A30 | `x13_ResolveHeaderPtr` | certain | Purpose in docs/files table. |
| x13 | func_80116D04 | `x13_DrawScoreboard` | probably | Four sprite lists and four rows of numbers. |
| x13 | func_80116E9C | `x13_DrawSprite8x16` | certain | Purpose in docs/files table. |
| x13 | func_80116F60 | `x13_DrawNumber` | certain | Purpose in docs/files table. |
| x13 | func_80117378 | `x13_DrawGlyph` | certain | Purpose in docs/files table. |
| x14 | func_8011CC3C | `x14_IsInCameraBounds` | certain | Purpose in docs/files table. |
| x14 | func_8011EB94 | `x14_PlayAreaSound` | certain | Purpose in docs/files table. |
| x14 | func_8011EBCC | `x14_PlayAreaSound2` | certain | Purpose in docs/files table. |
| x14 | func_80115F60 | `x14_SpawnType15Child` | certain | Purpose in docs/files table. |
| x14 | func_8011781C | `x14_SpawnType61` | certain | Purpose in docs/files table. |
| x14 | func_801229DC | `x14_SpawnType4BChild` | certain | Purpose in docs/files table. |
| x14 | func_80123D14 | `x14_RandomByCameraDist` | certain | Purpose in docs/files table. |
| x16 | func_801152D8 | `x16_AreaExits` | certain | Purpose in docs/files table. |
| x16 | func_8011585C | `x16_PlayerOverlaps` | certain | Purpose in docs/files table. |
| x16 | func_801162D8 | `x16_SpawnList1` | certain | Purpose in docs/files table. |
| x16 | func_80116578 | `x16_SpawnList2` | certain | Purpose in docs/files table. |
| x17 | func_80117FBC | `x17_SpawnActorList` | certain | Purpose in docs/files table. |
| x17 | func_80116BB4 | `x17_WalkLeft` | certain | Purpose in docs/files table. |
| x18 | func_80115628 | `x18_AreaExits` | certain | Purpose in docs/files table. |
| x18 | func_801164FC | `x18_SpawnList1` | certain | Purpose in docs/files table. |
| x18 | func_801167D4 | `x18_SpawnList2` | certain | Purpose in docs/files table. |
| x18 | func_80115A40 | `x18_ScrollSprite` | certain | Purpose in docs/files table. |

## Coordinator review

All 144 proposals refer to routines in their stated overlays. The overlay
prefixes distinguish routines that share a load address. The 15 entries
marked `probably` remain tentative. The labels are documentation aids.
Keep splat names unchanged in the source and configuration under rule 6.
