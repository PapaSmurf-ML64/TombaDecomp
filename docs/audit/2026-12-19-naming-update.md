# Naming update: re-review and new proposals (A1, 2026-12-19)

Second pass over the naming proposals after another round of matching (master at `e30a8ac`). It re-checks the 2026-12-14 proposals and the C1 revisions merged with #1276, then proposes names for functions documented since. As before, nothing is applied (AGENTS.md hard rule 6). The basis for each name is the function's current `docs/files` row. `probably` marks an inference to confirm first.

## Re-check of existing proposals

* All 110 main-executable and 144 overlay function addresses, and all 67 overlay globals, still exist in their module. The common-overlay functions live in `src/overlays/x00/x00_common.c`.
* No proposed name has been applied yet (`symbol_addrs.txt`, `src/`, `include/`).
* The 231 `Proposed name:` notes all survive. C1's merge renamed two (`Obj_DispatchIfVisible`, `common_DispatchIfVisible`), and the docs agree. Two descriptions were reworded (`func_80023168`, `func_8003A614`) and still fit their names.
* **Outdated statement (fixed here):** `2026-12-14-overlay-naming.md` said the `func_` addresses in the old split tables aren't real functions. The score-popup addresses among them (for example x00 `func_80116FFC`/`func_80117390`, x17 `func_801158DC`/`func_80115C70`) are now real C functions taking a `ScoreDisplay`, so they get names below. The other split-table entries should be rechecked the same way as their files are matched.

## Conventions

Unchanged from 2026-12-14. Recurring overlay roles share a suffix: `<ovl>_AreaUpdate` / `<ovl>_AreaExits`, `<ovl>_ScorePopupInit` / `<ovl>_ScorePopupUpdate` (eight overlays), `<ovl>_DrawSpriteParts`, `<ovl>_SegmentContact` / `<ovl>_SegmentAttach`, `<ovl>_MapBuildGrid` / `<ovl>_MapScroll`, `<ovl>_SubmitVisible`.

About 2,400 documented functions had no proposal. 177 fit the generic patterns already defined in the 2026-12-14 doc (`<ovl>_Nop_<addr>`, `_ObjClose_`, `_ObjLifecycle_`, `_PairHandler_`, `_CopyParentRot_`, `_UpdateWithParts_`). About 240 more fit four new patterns proposed here:

* "Spawn a type-0xNN object …" → `<ovl>_SpawnTypeNN` (add a suffix when one overlay has several spawners for the same type);
* "Run the hit/contact reaction …" → `<ovl>_HitReaction_<addr>`;
* "Initialize collision bounds, model and animation from the subtype table" and similar → `<ovl>_InitFromSubtype_<addr>`;
* "Select the animation and starting frame …" → `<ovl>_AnimSelect_<addr>`; "Run the object update" → `<ovl>_RunUpdate_<addr>`; "Advance the state and clear both substates" → `<ovl>_AdvanceState_<addr>`.

Individual names below cover every main-executable function whose row describes its behaviour (script ops included where the op is clear), plus overlay functions whose rows describe a specific mechanism. Overlay rows that say only "move", "rotate" or "update" are left for a pass with more context.

## Main executable

| Address | Module | Proposed | Confidence | Basis |
|---|---|---|---|---|
| 80017418 | 80016A18 | `Thread_SaveEntryAfterDrawSync` | certain | Save the thread entry point and current GP after DrawSync. |
| 80017AE0 | 80016A18 | `Game_ResetWorkState` | certain | Reset work state and initialize decimal digits |
| 80017CCC | 80016A18 | `ObjPool10_Init` | certain | Init pool 0x1F800210: 10 objects of 0x3C bytes at D_800A55C8. |
| 80017D70 | 80016A18 | `PoolEC_Init` | certain | Init pool 0x1F800204 (4 x 0xEC, type 1). |
| 80017F1C | 80016A18 | `Pool8C_Init` | certain | Init pool 0x1F800220 and mark the 8 D_800A3348 entries (0x8C bytes each) unused. |
| 80017FB8 | 80016A18 | `PoolD4b_Init` | probably | Init pool 0x1F80020C (45 x 0xD4, type 8). |
| 800180C4 | 80016A18 | `Block38B8_Clear` | certain | Clear D_800A38B8 (0x84 bytes). |
| 8001811C | 80016A18 | `ObjPool10_ResetWithLists` | certain | Clear the 10-entry object pool and initialize both free lists. |
| 80018248 | 80016A18 | `PoolEC_Alloc` | certain | Allocate from pool 0x1F800204; sets up the double-buffered pointer pair at +0x40/+0x44. |
| 80018594 | 80016A18 | `PoolD4b_Alloc` | probably | Allocate from pool 0x1F80020C (double-buffered pointers like func_80018248). |
| 80018694 | 80016A18 | `ObjPool10_Alloc` | certain | Allocate from pool 0x1F800210 (returns NULL when empty). |
| 800186E0 | 80016A18 | `PoolEC_Free` | certain | Free object back to pool 0x1F800204. |
| 8001872C | 80016A18 | `Actor_FreeType2` | probably | Clear the actor and return it to the actor pool. |
| 80018780 | 80016A18 | `Actor_FreeType3` | probably | Clear the actor and return it to the actor pool. |
| 800187D4 | 80016A18 | `Actor_FreeType4` | probably | Clear the actor and return it to the actor pool. |
| 8001887C | 80016A18 | `Actor_FreeType5` | probably | Clear the actor and return it to the actor pool. |
| 80018828 | 80016A18 | `PoolD4b_Free` | probably | Free object back to pool 0x1F80020C. |
| 8001891C | 80016A18 | `ObjPool10_Free` | certain | Free object back to pool 0x1F800210. |
| 80018BC8 | 80016A18 | `ObjList1_Push` | certain | Push an object onto the list at `D_1F800218` and increment `D_1F800244`. |
| 80018C04 | 80016A18 | `ObjList2_Push` | certain | Push an object onto the list at `D_1F80021C` and increment `D_1F800246`. |
| 80018C40 | 80016A18 | `ObjList3_Push` | certain | Push an object onto the list at `D_1F800220` and increment `D_1F80024A` if the count is below 86. |
| 80018C8C | 80016A18 | `ObjList4_Push` | certain | Push an object onto the list at `D_1F800224` and increment `D_1F80024C`. |
| 80018CC8 | 80016A18 | `ObjList7_Push` | probably | Push an object onto the list at `D_1F800230` and increment `D_1F800242`. |
| 80018D04 | 80016A18 | `ObjList5_Push` | certain | Push an object onto the list at `D_1F800228` and increment `D_1F800248`. |
| 80018D40 | 80016A18 | `ObjList6_Push` | probably | Push an object onto the list at `D_1F80022C` and increment `D_1F800240`. |
| 80018E58 | 80016A18 | `Gfx_BuildSpriteUVTable` | certain | Build a 48-cell sprite UV table (15 cells of 4x24 per row starting at v=0x9E). |
| 800191E0 | 80016A18 | `Startup_TaskLoop` | certain | Run the startup task state loop |
| 8001964C | 80016A18 | `Startup_SubmitSprites` | certain | Submit startup sprite and draw-mode packets |
| 80019844 | 80016A18 | `Startup_RouteTask` | certain | Route the replacement startup task |
| 800199B8 | 80016A18 | `Startup_IntroMovie` | certain | Run the intro movie and timed screen |
| 80019E68 | 80016A18 | `Title_MenuUpdate` | certain | Animate title menu selection and handle input |
| 8001A328 | 80016A18 | `Title_OptionsMenu` | certain | Run the options menu and reload startup resources |
| 8001A51C | 80016A18 | `Startup_FrameDispatch` | certain | Reset display and task state, read input and dispatch one state per frame. |
| 8001A774 | 8001A774 | `PostTitle_Route` | certain | Route the post-title state 2 updates. |
| 8001A9F0 | 8001A774 | `Game_InitialLoad` | certain | Run the initial load and playback sequence. |
| 8001AD58 | 8001A774 | `Stage_AreaSelector` | probably | Handle the stage and area selector and route its result. |
| 8001B2B4 | 8001A774 | `Game_Mode1Init` | certain | Initialize game mode 1 and route the restart or exit. |
| 8001B5A8 | 8001A774 | `Game_Mode1Frame` | certain | Process the mode 1 shortcut and update the frame. |
| 8001B780 | 8001A774 | `Game_Mode2Init` | certain | Initialize game mode 2 and handle its held-button exit. |
| 8001B944 | 8001A774 | `Game_Mode2Frame` | certain | Handle the menu request and update the mode 2 frame. |
| 8001BB1C | 8001A774 | `Menu_SaveBackground` | certain | Save two VRAM regions and the background color around a menu overlay. |
| 8001BF90 | 8001A774 | `Menu_OverlayUpdate` | certain | Update and draw the active menu overlay and handle its exit status. |
| 8001C104 | 8001A774 | `Info_RunTask` | certain | Run the info task with a kind-5 actor. |
| 8001C2E8 | 8001A774 | `Info_Frame` | certain | Run one frame of info, including its script update. |
| 8001C434 | 8001A774 | `Info2_RunTask` | certain | Run the info2 task with a kind-10 actor. |
| 8001C618 | 8001A774 | `Info2_Frame` | certain | Run one frame of info2. |
| 8001C75C | 8001A774 | `Info3_RunTask` | certain | Run the info3 task with a kind-13 actor. |
| 8001C940 | 8001A774 | `Info3_Frame` | certain | Run one frame of info3. |
| 8001CB54 | 8001A774 | `Stage_RemapArea` | certain | Remap the stage and area. |
| 8001CFCC | 8001A774 | `Stage_LoadDestination` | certain | Load a destination and select the transition step. |
| 8001D6C0 | 8001A774 | `Pause_MenuUpdate` | certain | Handle pause menu input and confirmation dialogs. |
| 8001DFD4 | 8001A774 | `ActorPool_Dispatch` | certain | Dispatch active actors by class and type across all 200 slots. |
| 8001E3EC | 8001A774 | `Stage_CreateAreaObjects` | certain | Create objects from the selected stage and area table. |
| 8001EA40 | 8001A774 | `SpriteCache_Acquire` | certain | Reuse a sprite cache cell or upload four strips into the last free cell. |
| 8001ECD8 | 8001A774 | `Hud_DrawDigits` | probably | Display up to eight decimal digits using one object per digit. |
| 8001EFE8 | 8001A774 | `Movie_AcquireFrame` | certain | Acquire a streamed movie frame and prepare decoder input. |
| 8001F4D4 | 8001A774 | `Movie_UploadStrip` | certain | Upload a decoded strip and schedule the next decoder output. |
| 8001FAE4 | 8001A774 | `Sound_StartQueued` | certain | Start the queued sound if its voice priority permits, with note and volume overrides. |
| 8001FFE8 | 8001A774 | `Sound_PlayGetChannel` | certain | Play the sound and return its allocated channel. |
| 800200EC | 8001A774 | `Sound_Play2` | certain | Like func_80020058 with commands 0x8100 / 0x800. |
| 80020434 | 8001A774 | `Sound_KeyOn` | certain | Key on the voice allocated for sound id using its table entry (pitch from D_1F8003A8). |
| 800204E0 | 8001A774 | `Sound_KeyOnNote` | certain | Like func_80020434 but with an explicit note. |
| 80020778 | 8001A774 | `Seq_StartStage` | certain | Start the stage sequence with adjusted volume and reverb. |
| 80020AF0 | 8001A774 | `Seq_ReplacePrimary` | certain | Replace the primary sequence and remember its playback volume. |
| 80020C00 | 8001A774 | `Seq_PrepareStage` | certain | Prepare stage sequence playback, or stop and close the active sequence. |
| 80020CB0 | 8001A774 | `Seq_RestoreVolume` | certain | Restore the stage-adjusted volume of the active sequence. |
| 80020DDC | 8001A774 | `Seq_PlaySecondary` | certain | Play a secondary sequence and close the primary one for entry 1. |
| 80021B84 | 8001A774 | `Loader_RingAppend` | certain | Append (y,x) to the 128-entry ring buffer D_8009E748. |
| 80021BC4 | 8001A774 | `SoundBank_Load` | certain | Load sound bank entry i. |
| 80021CC8 | 8001A774 | `SoundBank_LoadHeader` | certain | Load sound bank header and sub-bank, remember addresses. |
| 80021D70 | 8001A774 | `Loader_PublishEntries` | certain | Walk resource descriptors and publish queue entries. |
| 800223A0 | 8001A774 | `Loader_QueueSound` | certain | Queue sound data entry i and save the resulting destination cursor. |
| 800224FC | 8001A774 | `Effect_Spawn` | certain | Spawn a type-3 effect actor with kind a and position (b,c,d). |
| 800225B0 | 8001A774 | `Obj_MoveByTable` | certain | Move actor X and Y by velocity table entry i. |
| 800227A4 | 8001A774 | `Obj_SetVelocityFromAngle2` | certain | Set actor velocity (0x80/0x82) from angle/speed. |
| 8002280C | 8001A774 | `Obj_SetVelocity2FromAngle` | certain | Set actor velocity (0x7C/0x7E) from angle/speed. |
| 800228D8 | 8001A774 | `Obj_ApplyVelocity2` | certain | Apply velocity (0x7C, 0x7E) to actor position. |
| 800229FC | 8001A774 | `Anim_ReloadCountdown` | certain | Reload the animation countdown from the current frame. |
| 80022A24 | 8001A774 | `Anim_Step` | certain | Step the animation pointer by n entries and reload the countdown. |
| 80022C08 | 80022C08 | `Obj_DispatchIfVisibleMargin` | certain | Dispatch a visible object using a variable camera margin. |
| 80022D3C | 80022C08 | `Obj_DispatchIfVisibleX` | certain | Dispatch using only the horizontal camera bounds and margin. |
| 80022F6C | 80022C08 | `Obj_IsVisible` | certain | Test whether the active object lies within the camera window. |
| 800230BC | 80022C08 | `Obj_CullOffscreenWide` | certain | Mark active objects outside the expanded camera bounds for removal. |
| 800233B8 | 80022C08 | `Obj_AssignAxisPointers` | certain | Assign movement and depth pointers for the player, camera and three object pools. |
| 80023608 | 80022C08 | `StageFlags_Get` | certain | Return the selected flag mask for the current stage. |
| 8002367C | 80022C08 | `StageFlags_Set` | certain | Set the selected flag for the current stage. |
| 800236F4 | 80022C08 | `StageFlags_Test` | certain | Test a flag after summing the area counts of earlier stages. |
| 80023794 | 80022C08 | `AreaFlags_Set` | certain | Set the current area flag, using the next word for numbers at least 32. |
| 80023AA4 | 80022C08 | `Text_DrawGlyphs8` | certain | Draw eight-pixel glyphs and a texture page command within the packet buffer limit. |
| 80023CE0 | 80022C08 | `Gfx_DrawCheckerboard` | certain | Draw a seven-by-six checkerboard of alternating sprites. |
| 80024008 | 80022C08 | `Menu_DrawScaledRect` | certain | Scale a textured menu rectangle and prepend it to the ordering table. |
| 800243E8 | 80022C08 | `Player_SetEntryPosition` | certain | Set the player entry coordinates and movement axes, then mark the area. |
| 800246B0 | 80022C08 | `Camera_InitArea` | certain | Set the camera axes and area bounds, clamp its starting position and update the view. |
| 80025E74 | 80022C08 | `Gte_ProjectClipTriangles` | certain | Project and clip triangles. Requires GTE instructions. |
| 80027A30 | 80022C08 | `Model_ApplyVertexDeltas` | certain | Subtract scaled vertex deltas from eight counted groups of triangles and quadrilaterals. |
| 800287F8 | 80022C08 | `Pad_AxisToDirection` | certain | Replace an axis sample with a magnitude from 0 to 3 and return a direction mask. |
| 800288C4 | 80022C08 | `Pad_AnalogToButtons` | certain | Analog direction conversion and button transitions. Two horizontal range subtractions still use a different re |
| 80028A74 | 80022C08 | `Pad_StartVibration` | probably | Start timed controller output if enabled and idle. |
| 80028B34 | 80022C08 | `Pad_UpdateVibration` | probably | Advance the controller output handshake and count down its duration. |
| 80028D70 | 80022C08 | `Pad_ReadButtons` | certain | Read controller buttons and use extreme analog positions when no directions are held. |
| 80028EF4 | 80022C08 | `Hud_Init` | certain | Activate the display block and initialize health, resources and three byte arrays. |
| 8002907C | 80022C08 | `Hud_UpdateGauges` | certain | Animate health changes and update the three item gauges. The preceding INCLUDE_RODATA keeps the controller set |
| 80029548 | 80022C08 | `Score_Update` | certain | Apply score thresholds and unpack the low eight decimal digits. |
| 80029788 | 80022C08 | `Inventory_Add` | certain | Check the quantity limit, add to the item count or prepend a new item, and return the quantity. |
| 80029944 | 80022C08 | `Inventory_Remove` | certain | Subtract a quantity or remove the item entirely for amount −1. Return −1 if absent. |
| 80029A84 | 80022C08 | `Health_Refill` | certain | Raise the health counter up to its cap, save overflow at the lower cap, and mirror the result. |
| 80029B20 | 80022C08 | `Health_RaiseMax` | probably | Add D_8009C3E8 to a counter (capped at 16), play sound 10 and mirror the value; returns D_8009BCD8. |
| 80029BD8 | 80022C08 | `Event_TryStart` | certain | Try to start an event with param b/c; returns 1 if started. |
| 80029CDC | 80022C08 | `Camera_TurnQuarter` | certain | Interpolate camera position and turn through a quarter circle. |
| 8002A0A0 | 80022C08 | `Camera_SetMatrix` | certain | Set up the camera matrix and translation. The matrix and input vector arguments are prepared in reverse order  |
| 8002A480 | 80022C08 | `Camera_TrackPlayerY` | certain | Track the player vertically outside the camera window and clamp to the limits. |
| 8002A798 | 80022C08 | `Camera_TrackPlayerX` | certain | Track horizontal movement with an offset determined by player facing. |
| 8002A9FC | 80022C08 | `Camera_ApproachX` | certain | Accelerate toward the horizontal target and mark contact at the left or right limit. |
| 8002ABC0 | 80022C08 | `Camera_ApproachY` | certain | Approach the vertical target, clamp to limits and mark contact. |
| 8002AD74 | 80022C08 | `Camera_AdvanceY` | certain | Advance the vertical camera through two speed limits and flag upper bound contact. |
| 8002B6A8 | 80022C08 | `Camera_ClampY` | certain | Clamp the camera’s vertical offset to the supplied height limits. |
| 8002B704 | 8002B704 | `Player_MovementSetup` | certain | Movement setup |
| 8002BB9C | 8002B704 | `Player_MovementDispatch` | certain | Movement state dispatch |
| 8002C7D8 | 8002B704 | `Camera_UpdateAndClamp` | certain | Camera update and clamp |
| 8002D4C8 | 8002B704 | `Area_Dispatch6` | certain | Six-area dispatcher |
| 8002DB3C | 8002B704 | `PoolD4b_Update` | probably | Runs the update handler D_8007C68C[type] for each active entry of D_800B0B88 (45 entries of 0xD4 bytes). Byte  |
| 8002F948 | 8002EBC4 | `Player_RunTypeRoutine` | certain | Clears D_8009C377 and runs the player's per-type routine (overlay code) selected by player type +2. |
| 8002FA24 | 8002EBC4 | `Text_ProcessCommands` | certain | Process the timed text command stream and pause inputs. |
| 80030800 | 8002EBC4 | `Text_Create` | certain | Shared worker behind the 80030734/8003076C/800307AC/800307D4 wrappers. |
| 80030A54 | 8002EBC4 | `ImageSlot_Acquire` | certain | Find or allocate a shared image slot and queue uploads on a miss. |
| 80030E30 | 8002EBC4 | `ImageSlot_ReleaseList` | certain | Releases list a0: clears bit a0 in the owner mask of every slot it references (freeing slots whose mask drops  |
| 80031124 | 8002EBC4 | `Text_AllocObject` | certain | Allocate and initialize the type-0x1C text object and list. |
| 80033488 | 80032934 | `Actor_SpawnGroups` | certain | Spawn actor groups |
| 8003473C | 8003473C | `Player_SelectAnimTable` | certain | Select the player animation table by object mode and direction. Modes 0 and 1 use tables starting at D_8001104 |
| 80036618 | 8003473C | `Obj_PickNearestInAngle` | certain | Sort nearby active objects by descending Y and select the first within the angle window. |
| 80036F98 | 8003473C | `Thrown_Update` | certain | Manage launch, flight, return to the player and two charge levels of a thrown object. |
| 80034C14 | 8003473C | `Thrown_Swing` | certain | Swing the thrown object, apply terrain effects on impact and continue the return arc before charging. |
| 80036A8C | 8003473C | `Thrown_Flight` | certain | Thrown object flight step. Use an unsigned flag load and a signed index into the angle table. |
| 8003887C | 8003473C | `Thrown_LandOrCatch` | certain | Thrown pickup landing and catch check. Separate locals preserve the two scratchpad reads. |
| 80038AC0 | 8003473C | `Thrown_SwingCharge` | probably | Swing the object outward, update its trail, return to the player and handle two charge levels. |
| 8003A10C | 8003473C | `Obj_RidePlatform` | certain | Ride a moving platform: follow linked object 0x90, move self + player. |
| 8003A8A8 | 8003473C | `Lz_FillRun` | certain | Write 1 to 255 copies of a byte, returning the next output address. Other counts leave the output untouched. |
| 8003B26C | 8003473C | `Archive_LoadEntry` | certain | Unpack an archive entry and load its contents from the staging buffer. |
| 8003B5D8 | 8003473C | `ScriptOp_Assign` | certain | Assign a script variable from another variable or an immediate value. |
| 8003B68C | 8003473C | `ScriptOp_Swap` | certain | Swap two indexed script variables and advance past both operands |
| 8003B6E4 | 8003473C | `ScriptOp_Random` | certain | Script op: store a 16-bit pseudorandom value from func_80022570 in vars[operand]. |
| 8003B750 | 8003473C | `ScriptOp_Args` | certain | Script op ARGS: fetch n operands into unk1190.. (func_8003B510 inlined). |
| 8003C78C | 8003B860 | `Stage_SelectEntryEvent` | certain | Choose stage/area entry event via func_80021BC4(0xF, n); sets D_8009CA04. |
| 8003C9D4 | 8003B860 | `Script_TickStageEntry` | certain | Tick the stage-entry script in the areas that support it. |
| 8003D2A8 | 8003CE18 | `ScriptOp_SetMode` | certain | Script op SET MODE for object[var0] (modes 0..9, path attach in 4/8). |
| 8003E330 | 8003CE18 | `ScriptOp_AddHealth` | probably | Script op: add var0 to player unk98 clamped to game state unk39 (probably health/max); var0 = 1 if already ful |
| 8003E3E8 | 8003CE18 | `ScriptOp_Nop` | certain | Script op: no-op (just advance pc). |
| 8003F1D4 | 8003CE18 | `PoolEC_Update` | certain | Run the 4 entries of D_800B07D8 (0xEC bytes each) through handler table D_8007D6A4 by type byte [2]. |
| 8003F3D4 | 8003CE18 | `Item_DropUpdate` | certain | Set up the dropped item, update motion and release it after animation. |
| 8003F78C | 8003CE18 | `Item_Bounce` | certain | Bounce/fall of a dropped object. |
| 8003FC18 | 8003FC18 | `Obj_SpawnFromDesc` | certain | object spawner switch (SpawnDesc) |
| 8003FDD4 | 8003FC18 | `Item_InitFromDesc` | certain | item init from ItemDesc (CLUT/texture/size) |
| 80040268 | 8003FC18 | `Item_ApplyHealth` | certain | Apply the health pickup and mirror the capped health to the HUD. |
| 80040718 | 8003FC18 | `Item_RaiseMaxHealth` | certain | max-hp up (+D_8009C3E8, cap 16) |
| 8004117C | 8004117C | `Item_Update` | certain | Check item availability, apply motion and terrain contact, and dispatch the type callback. |
| 80041940 | 8004117C | `Obj_SpawnWithVelocity` | certain | Spawn a positioned object and set its velocity for the requested mode. |
| 80042654 | 8004117C | `Coll_SelectStrip` | certain | Select a collision strip by stage, area and depth, then find the X column. |
| 8004339C | 8004117C | `Coll_SnapToGround` | certain | Adjust object Y to the first accepted ground span and record contact. |
| 80045570 | 8004117C | `Coll_TestBlocking` | certain | Test a point against flat or sloped blocking surfaces at or above its height. |
| 800459E0 | 8004117C | `Gte_ProjectObject` | certain | Project an object position and return its screen coordinates and depth on success. |
| 80045AF8 | 8004117C | `Gfx_IsQuadOnScreen` | certain | quad on-screen test |
| 80045C54 | 8004117C | `Gfx_SetPolyFT4` | certain | POLY_FT4 setup |
| 80045D0C | 80045D0C | `Render_SelectMode` | certain | Select the render mode and update the scale for eligible stage and area combinations. |
| 80045EFC | 80045D0C | `Render_DispatchObjects` | certain | Filter inactive and hidden objects, then dispatch by draw mode. |
| 80046264 | 80045D0C | `Render_Frame` | certain | Run the frame's drawing passes and select the fade and stage effects. |
| 8004BDE4 | 80045D0C | `Text_DrawList` | certain | Draw a text list with per-entry palettes and forward the rectangle parameters. |
| 8004C258 | 80045D0C | `Gfx_DrawWindow` | certain | Draw a window with an optional pointer, textured borders and a solid interior. |
| 8004DD14 | 80045D0C | `DrawQueue_SaveOrReplay` | certain | Save and drain the drawing queue or replay the saved queue. |
| 8004FD28 | 80045D0C | `Gfx_PolarQuad` | certain | polar -> 4 points (rotated quad) |
| 8004FE24 | 80045D0C | `Gfx_UpdateTrail` | certain | Update or clear two trail quads using the saved angles and origins. |
| 80051488 | 80045D0C | `Coll_ClassifyBox` | certain | Classify a box contact by the axis of least overlap. |
| 800509F4 | 80045D0C | `Contact_MapReaction` | certain | Map the fourteen contact kinds to reaction codes 0 through 7. |
| 80053DA0 | 80045D0C | `Contact_ScanSources` | certain | Scan active source objects against targets selected by the source kind. |
| 80055BA0 | 80045D0C | `Contact_RunPlayerPasses` | certain | Load player frame bounds and run the object contact passes. |
| 80056E00 | 80045D0C | `Contact_ScanPairs` | certain | Scan queued object pairs and dispatch contact handlers by target kind. |
| 8005788C | 8005788C | `Obj_DispatchOverlay` | certain | Dispatch an object to its overlay handler by stage, area and subtype. |
| 8005A184 | 80057C74 | `Area_InitObjects` | certain | Initialize area objects and refresh the object pools when the area changes. |
| 8005A508 | 80057C74 | `Stage_RespawnPlacedObjects` | probably | Probably (re)spawns the stage's placed objects: first the area list D_8007F0C8[stage][area & 7] unconditionall |
| 8005AA98 | 80057C74 | `Obj_AllocPlaced` | certain | Placed-object allocation |
| 8005AF70 | 80057C74 | `Stage_TransitionParams` | certain | Transition parameter states |

## Overlays

| Overlay | Current | Proposed | Confidence | Basis |
|---|---|---|---|---|
| dspsub | func_800E7D58 | `dspsub_ApplyItemEffect` | certain | Apply item effects, including preset changes, travel and healing, and return the menu transition. |
| dspsub | func_800E91F0 | `dspsub_DrawMenuFrames` | certain | Draw menu frames according to mode and selected row. |
| dspsub | func_800E96A8 | `dspsub_DrawEntryPage` | certain | Draw an entry page with a green selection highlight. |
| dspsub | func_800E9C0C | `dspsub_DrawItemIconPage` | certain | Draw one page of item icons with selection and item-specific marker flags. |
| dspsub | func_800E9FA8 | `dspsub_DrawItemNames` | certain | Draw item names and counts for flagged items. |
| dspsub | func_800EA5F4 | `dspsub_DrawFrameSprites` | certain | Draw frame parts as sprites. Palette bit 15 controls transparency. |
| dspsub | func_800EA7E8 | `dspsub_DrawFrameQuads` | certain | Draw frame parts as textured quads. Palette bit 7 controls transparency. |
| dspsub | func_800EAA60 | `dspsub_DrawItemIcon` | certain | Draw the item icon, optional marker and selection highlight. |
| dspsub | func_800EAF70 | `dspsub_DrawGlyphStream` | certain | Draw the menu glyph stream with optional line breaks. |
| dspsub | func_800EB1EC | `dspsub_DrawColumns` | certain | Draw up to two menu columns with green tiles behind selected rows. |
| dspsub | func_800EB7BC | `dspsub_CursorMove` | certain | Move between menu rows and columns and play cursor tones. |
| dspsub | func_800EC148 | `dspsub_SubmenuUpdate` | certain | Start on row six and process submenu selections and exits. |
| dspsub | func_800ED494 | `dspsub_MapMarkerInit` | certain | Initialize the map marker at the adjusted midpoint of the current link and record both message indices. |
| dspsub | func_800ED8D0 | `dspsub_MapViewClamp` | certain | Project an object, then adjust and clamp the menu view. Requires inline GTE projection. |
| dspsub | func_800EDAC4 | `dspsub_MapMode` | certain | Map mode: save the view, set up the map objects, then step the marker between linked area points with the pad. |
| dspsub | func_800EE650 | `dspsub_TextUpdate` | certain | Process timed text commands and draw the active menu list. |
| dspsub | func_800EEBBC | `dspsub_MenuUpdate` | certain | Initialize the menu, repeat held directions and dispatch to the current mode. |
| dspsub | func_800EEE84 | `dspsub_DrawScreen` | certain | Draw the status, item, progress or map screen according to the active mode. |
| dspsub2 | func_800E7594 | `dspsub2_CardPoll` | certain | Poll card status and load the selected card when needed. |
| dspsub2 | func_800E7714 | `dspsub2_CardScanFiles` | certain | Scan card files and assign unused save numbers. |
| dspsub2 | func_800E7B98 | `dspsub2_CardWriteFile` | certain | Create or write a card file in up to three attempts. |
| dspsub2 | func_800E7ECC | `dspsub2_SaveLoadConfirm` | certain | Sort and select files, confirm the operation and save or load a card block. |
| dspsub2 | func_800E8EB8 | `dspsub2_CardSlotDispatch` | certain | Poll the card slots and dispatch the file list or formatting prompt. |
| dspsub2 | func_800E9438 | `dspsub2_SaveLoadInput` | certain | Apply directional repeat and return the save or load menu result. |
| dspsub2 | func_800E954C | `dspsub2_BuildSaveBlock` | certain | Build the card block with a title, palette, icon frames and save data. |
| dspsub2 | func_800E9CDC | `dspsub2_DrawBackground` | certain | Draw the background sprite list, one ordering table layer and texture page per entry. |
| dspsub2 | func_800E9EF8 | `dspsub2_DrawSaveScreen` | certain | Draw the save/load screen: background, mode label, message prompt and the visible file list. |
| dspsub2 | func_800EAD70 | `dspsub2_DrawPromptWindow` | certain | Draw a prompt window with an optional marker and footer. |
| dspsub2 | func_800EB0DC | `dspsub2_DrawString` | certain | Draw the text string in `D_800F5D48`; codes -7 to -1 are controls (-6 skips three halfwords, -3 is a line brea |
| dspsub2 | func_800EB87C | `dspsub2_DrawPlayTime` | certain | Draw the elapsed hours and minutes, suppressing leading zeroes in the hour field. |
| dspsub2 | func_800EBC44 | `dspsub2_DrawTwoDigits` | certain | Draw two digits with an optional leading zero. |
| dspsub3 | func_800EAEC8 | `dspsub3_DrawGlyphStream` | certain | Render the menu glyph stream and handle optional line breaks. |
| dspsub3 | func_800EB144 | `dspsub3_DrawColumns` | certain | Draw both active columns and highlight each selected row. |
| dspsub3 | func_800EB5A0 | `dspsub3_MenuInit` | certain | Upload the menu image, install eight table pointers and reset the cursor. |
| dspsub3 | func_800E7B8C | `dspsub3_RestoreSettings` | certain | Restore saved menu settings and refresh the player preset. |
| dspsub3 | func_800E7CB0 | `dspsub3_ApplyItemEffect` | certain | Apply item effects and return a menu transition. |
| dspsub3 | func_800EBAD4 | `dspsub3_InventoryUpdate` | certain | Navigate inventory pages, cycle sort order, check item use, select destinations and show messages. |
| dspsub3 | func_800EC96C | `dspsub3_TextUpdate` | certain | Process timed menu text commands and draw the active list. |
| dspsub3 | func_800ECED8 | `dspsub3_MenuUpdate` | certain | Initialize the menu, apply directional repeat and update its state. |
| info | func_800EB180 | `info_MapBuildGrid` | certain | Build a 12-by-10 grid of map indices at the current scroll position. |
| info | func_800EB328 | `info_MapScroll` | certain | Update scroll offsets, upload both map textures and select brightness. |
| info | func_800EA3A4 | `info_MapMarker` | certain | Two-part map marker sprite with brightness unk6B (info2 func_800EBA58 is the same code). |
| info | func_800EA7A8 | `info_MapCopyLayer` | certain | Copy one map texture layer into a buffer (info2 func_800EBE5C is the same code). |
| info | func_800EBAA8 | `info_MapResolveSlope` | certain | Resolve a slope or edge at a signed map index and retry after a type 9 push. |
| info2 | func_800EC8A4 | `info2_MapBuildGrid` | certain | Build the 12-by-10 grid of map indices for the current scroll position. |
| info2 | func_800ECA4C | `info2_MapScroll` | certain | Update the scroll offsets, upload both map textures and select brightness from the player selector. |
| info2 | func_800FB468 | `info2_TwoSpeakerDialogue` | certain | Alternate two speakers through five messages and restore control. |
| info3 | func_800EB858 | `info3_MapResolveSlope` | certain | Resolve a slope or edge at an unsigned map index, sampling again after a type 9 push. |
| info3 | func_800ECAF4 | `info3_TalkSequence` | certain | Talk sequence: take player control, start the facing animation, spawn the dialogue, wait for it to close, play |
| info3 | func_800ECE6C | `info3_PlatformTask` | certain | Moving platform task: animate or follow the path selected by `unkB8` until map contact starts the talk sequenc |
| info3 | func_800E9ED0 | `info3_PlayerTask` | certain | Player task: save the pad state, apply the fallback preset for variants 1 and 2, reset an out-of-range `D_8009 |
| optsub00 | func_800E75CC | `optsub00_MainMenu` | certain | Handle the main menu, skip the unavailable row and redraw the selected step. |
| optsub00 | func_800E8B6C | `optsub00_DrawGlyphs` | certain | Place glyph sprites and their draw mode on the requested layer. |
| x00 | func_80116064 | `x00_AreaUpdate` | certain | Select area callbacks and update camera, event and exit states. |
| x00 | func_80117390 | `x00_ScorePopupInit` | certain | Allocate a display slot, split the value into digits and stagger their animation delays. |
| x00 | func_80116FFC | `x00_ScorePopupUpdate` | certain | Animate six digits and the trailing display element, then release the display slot. |
| x00 | func_80116A28 | `x00_AppendModelColumns` | certain | Append visible model columns. In areas four and five the all-parts path leaves the append range unset. |
| x00 | func_801205CC | `x00_CycleVertexColors` | certain | Cycle four vertex colors per primitive using a grouped palette table. |
| x00 | func_80123314 | `x00_DrawSpriteParts` | certain | Draw scaled, rotated sprite parts and mirror them according to facing. |
| x00 | func_801341A0 | `x00_InteractionScript` | certain | Run the interaction script for movement, dialogue, fades and health recovery. |
| x00 | func_8012FA34 | `x00_UploadTexture` | certain | Clear a VRAM slot and upload the selected texture and palette. |
| x00 | func_8012FEF4 | `x00_PatrolEnemy` | probably | Patrol, check for the player and return to the starting position while snapping to nearby depth lanes. |
| x00 | func_8011B2B8 | `x00_ChainSwing` | certain | Start a two-axis swing on tip contact and reduce the amplitudes as the links rotate. |
| x00 | func_8011DFB8 | `x00_ChainRotate` | certain | Rotate linked objects from pitch and roll sequences and set the event flag after contact. |
| x01 | func_80115CE0 | `x01_AreaUpdate` | certain | Run the area callback, check exits and manage timed player transitions. |
| x01 | func_8011767C | `x01_ScorePopupInit` | certain | Allocate a display slot and set up the visible digits and palette. |
| x01 | func_801172E8 | `x01_ScorePopupUpdate` | certain | Animate six digits and a trailing element, then release the display slot. |
| x01 | func_801246E4 | `x01_SegmentContact` | certain | Test contact against a rotated segment and set the hit direction and strength. |
| x01 | func_801263AC | `x01_SegmentAttach` | certain | Test attachment to a rotating segment and save the offsets on contact. |
| x01 | func_80120174 | `x01_ScrollWrap` | certain | Scroll horizontally and wrap the camera-relative height. |
| x02 | func_801187FC | `x02_AreaFade` | certain | Copy the area color to both buffers and advance the fade in steps of eight. |
| x02 | func_801179D4 | `x02_CommandList` | certain | Run the movement, dialogue, fade and health recovery command list. |
| x03 | func_801167E4 | `x03_AreaUpdate` | certain | Run area callbacks and manage exits and player transitions. |
| x03 | func_80117C4C | `x03_ScorePopupInit` | certain | Set up visible score digits in a free display slot. |
| x03 | func_801178B8 | `x03_ScorePopupUpdate` | certain | Animate six digits and the trailing display element, then release the slot. |
| x03 | func_8011DF10 | `x03_DrawSpriteParts` | certain | Scale, rotate and mirror the parts of a sprite before submitting visible quads. |
| x03 | func_801162C4 | `x03_HeightProfile` | certain | Interpolate the vertical limit along each area's horizontal profile. |
| x03 | func_801175D4 | `x03_CyclePalettes` | certain | Advance seven independent palette sequences every eight ticks. |
| x03 | func_80118148 | `x03_PathSelect` | certain | Choose the sprite path, starting height and depth. |
| x03 | func_8011828C | `x03_PathMove` | certain | Move along the chosen path and restart the sprite out of view. |
| x03 | func_8012D124 | `x03_Patrol` | certain | Patrol within horizontal limits, turn on contact and alternate action choices. |
| x04 | func_8011608C | `x04_AreaExits` | certain | Select area exits, align turns and move the player between levels. |
| x04 | func_80119798 | `x04_ScorePopupInit` | certain | Allocate a display slot, choose its palette and set up the visible digits. |
| x04 | func_80119404 | `x04_ScorePopupUpdate` | certain | Animate the six digits and trailing element, then release the slot. |
| x04 | func_80117A70 | `x04_ViewCorners` | certain | Build four view-plane corners relative to the camera. |
| x04 | func_80117F4C | `x04_AppendVisible` | certain | Append visible entries in camera order up to the 88-pointer limit. |
| x04 | func_80118464 | `x04_DrawModels` | certain | Draw models according to area and camera position and select their texture updates. |
| x04 | func_80118998 | `x04_ScrollQuads` | certain | Scroll two groups of textured quads and undo the first group’s offset in state 2. |
| x04 | func_80118D54 | `x04_ScrollPolys` | certain | Scroll four groups of triangles and quads every five ticks and restore their U coordinates. |
| x04 | func_8011DCE0 | `x04_SubmitVisible` | certain | Check depth from −180 through 450, scale the camera bounds and submit visible objects by draw type. |
| x04 | func_8011F084 | `x04_ProbeGround` | certain | Probe the ground, clamp the signed slope and update the surface and rotation fields. |
| x04 | func_8012791C | `x04_EventSequence` | certain | Run events 4 through 9, controlling the player’s position and rotation between events. |
| x06 | func_8011545C | `x06_CameraMoveY` | certain | Move the camera vertically and clamp its speed outside the tracking band. |
| x06 | func_801155A4 | `x06_CameraRotate` | certain | Rotate the view and update the camera translation. |
| x06 | func_801160A0 | `x06_ScorePopupInit` | certain | Reserve a score display slot and lay out the digits and trailing element. |
| x06 | func_80115D0C | `x06_ScorePopupUpdate` | certain | Animate six score digits and their trailing element, then release the slot. |
| x06 | func_80116A00 | `x06_RaceCountdown` | probably | Run the countdown, display the finish time or handle retry and exit. |
| x06 | func_8011712C | `x06_ClockDigit` | certain | Display a timed glyph or a clock digit and release it after the countdown. |
| x06 | func_80117740 | `x06_PathAdvanceSegment` | certain | Advance past empty or spent segments and update the path angles and height difference. |
| x06 | func_80117840 | `x06_PathAddSpeed` | certain | Add signed speed to path progress and handle segment crossings in either direction. |
| x06 | func_80117B60 | `x06_PathSpeedInput` | certain | Apply the path speed command or adjust speed and rotation from held buttons. |
| x06 | func_80118C40 | `x06_CourseFollow` | certain | Follow the course, handle jumps and update the player and camera angles. |
| x06 | func_8011B084 | `x06_DrawLiveTime` | certain | Draw the live time label, separators and five digits. |
| x06 | func_8011B7F0 | `x06_DrawTargetTime` | certain | Draw the threshold time label, separators and five digits. |
| x06 | func_8011C234 | `x06_DrawSpriteParts` | certain | Draw visible sprite parts at their original size with optional mirroring. |
| x06 | func_8011C824 | `x06_DrawSpritePartsRotated` | certain | Rotate each visible sprite part and mirror the corners according to facing. |
| x06 | func_8011CF38 | `x06_DrawSpritePartsScaled` | certain | Scale the part offsets and dimensions before rotating each corner. |
| x06 | func_8011DF14 | `x06_SubmitVisible` | certain | Test camera-relative bounds and submit visible objects by draw type. |
| x09 | func_801155C8 | `x09_Area0Update` | certain | Area 0 update: wait for the flag, start the area, then run the subtype handler and the camera-position trigger |
| x09 | func_801158F0 | `x09_AreaUpdate` | certain | Update for the other areas: run the subtype callback, then per area drive the camera locks, the scroll offsets |
| x09 | func_8011B65C | `x09_EventMusic` | certain | Wait for the trigger, start or stop the event music by play time, then lock player control for a while. |
| x09 | func_8011B91C | `x09_EventController` | certain | Event controller: set up unless already done, run the event steps or copy the parent's state, wake six parts,  |
| x09 | func_80117790 | `x09_ScorePopupInit` | certain | Set up the digits of a popup number in a free display slot (same as x06 `func_801160A0`). Probably: a score po |
| x09 | func_80116814 | `x09_ApplyParentMatrix` | certain | Rotate a local offset by the parent matrix, add the parent position and record X and Y movement. |
| x09 | func_8011919C | `x09_PathPlace` | certain | Set the object and player positions from the active path segment. |
| x09 | func_801192AC | `x09_PathMove` | certain | Move the object and player along the path by mode, then turn the object and the `D_800A38B8` angles toward the |
| x09 | func_8011E584 | `x09_DrawSpriteParts` | certain | Rotate and mirror the sprite parts, apply object color and submit visible textured quads. |
| x09 | func_80115F20 | `x09_CameraArea6` | certain | Set the camera offsets once, then rotate the view and set the camera translation (area 6). |
| x10 | func_80115930 | `x10_AreaExits` | certain | Run the current area callback and select an exit from the camera and player state. |
| x10 | func_8011700C | `x10_ScorePopupInit` | certain | Set up the visible digits in a free display slot. Probably: a score popup. |
| x10 | func_80116C78 | `x10_ScorePopupUpdate` | certain | Animate the six digits and the trailing display element, then release the slot. |
| x10 | func_8011E37C | `x10_SegmentContact` | certain | Check contact against a rotated segment and adjust the response direction and strength. |
| x10 | func_8011DCB0 | `x10_SegmentAttach` | certain | Check the projected point against the rotating segment and save attachment offsets for states 8 and 9. |
| x10 | func_8012ABE0 | `x10_PaletteFlash` | certain | Save the palette and alternate it with the next four rows twelve times. |
| x10 | func_8012AD64 | `x10_DialogueSequence` | certain | Run dialogues 4 through 7 and move out and back between messages. |
| x10 | func_8012DD00 | `x10_EntranceClamp` | certain | Set the entrance height and camera offsets, then clamp the player until release. |
| x14 | func_8011570C | `x14_AreaUpdate` | certain | Dispatch area updates, run the transition sequence and shake the camera in area seven. |
| x14 | func_80115C50 | `x14_UploadPalette` | certain | Upload a 16-color palette to one of four VRAM rows. |
| x14 | func_8011AB74 | `x14_DrawSpriteParts` | certain | Scale and rotate the parts of a sprite, mirror by facing and draw with the original texture colors. |
| x14 | func_8012104C | `x14_SplitInSix` | certain | Split into six children and move each one with intermittent drawing. |
| x17 | func_8011546C | `x17_AreaExits` | certain | Check area exits and scroll the camera through a scripted transition. |
| x17 | func_80115C70 | `x17_ScorePopupInit` | certain | Reserve a display slot and prepare six decimal digits. |
| x17 | func_801158DC | `x17_ScorePopupUpdate` | certain | Animate the score digits and release the display slot. |
| x17 | func_80117934 | `x17_CameraShake` | certain | Shake the camera, switch player animations and move the player right. |
| x18 | func_80118A8C | `x18_PickMissingFlagMsg` | certain | Record six event flags and choose a message for the first missing one. |

## Globals

Main-executable globals whose comments now give a meaning (overlay globals: no new ones documented since #1042).

| Current | Proposed | Confidence | Basis |
|---|---|---|---|
| D_8009C974 | `g_ScriptCode` | certain | "current script bytecode". |
| D_1F800278 | `sp_CollStream` | certain | "collision record stream pointer". |
| D_1F800282 | `sp_GroundAttr` | certain | "Ground attribute under the last tested point". |
| D_8009C3E8 | `g_MaxHealthStep` | certain | "max-hp increment". |
| D_1F8001E4 | `sp_DrawFrameBuffer` | certain | "buffer being drawn this frame" (pairs with `sp_CurFrameBuffer`). |
| D_800A3D08 | `g_Pool6C` | certain | 10 entries of 0x6C bytes; distinct from the 0x3C-byte `ObjPool10` at `D_800A55C8`. |
| D_800A53AE | `g_PlayerY` | certain | "player y" (pairs with `g_PlayerX`). |
| D_800A53B2 | `g_PlayerZ` | certain | "player z". |

The other `D_800A53xx`/`D_800A54xx` externs (`D_800A539A`, `D_800A53A7`, `D_800A53AC`, `D_800A53C8`, `D_800A5420` and so on) are direct views of fields of the player object `D_800A5398`. Name them as `g_Player` fields (see the struct proposal) rather than as separate globals.

## Findings for the coordinator

1. **Duplicate declarations (RULES.md rule 5).** `D_800A53A7` is declared in `include/globals.h` and again in nine source files (x03 ×3, x10 ×2, x18, main_8003473C and others). `D_800A53AC` is declared in globals.h and again in `x01_80137888.c`. `D_8009C974` (main_8003B860, main_8003473C), `D_8009C3E8` (main_8003FC18, main_80022C08), `D_800A539A` (main_800340FC, main_80045D0C), `D_1F800278` (main_8004117C, x09_event) and `D_8009BCC1` (x01, x10) are declared in more than one source file and in no shared header. Removing same-type local copies doesn't change code, but several of these files are under matching locks, so this is left to the coordinator.
2. **Stale `Obj` 0x01 comment.** `include/obj.h` still describes 0x01 as "set to 1 before func_80018C40". The C now shows the visibility dispatch sets it for every list (see the struct proposal's `inView`). Comment fix in a shared header, for the coordinator.

## Applying

Same as the 2026-12-14 docs: symbol names through `symbol_addrs.txt` and the overlay symbol lists plus splat, then one rename commit, then `make` and `make overlays`.
