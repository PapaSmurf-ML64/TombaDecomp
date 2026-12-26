# Overlay `x13`

The overlay loads at `0x800E7388` and compiles the
[shared area module](overlay_common.md) through
`src/overlays/x13/x13_common.c`. The overlay data segment begins at
`0x80113D98`.

The local code in `src/overlays/x13/x13.c` begins at `0x80115304`.
All 13 local routines match. The tail data begins at
`0x80117448`, after the glyph helper.

Probably: `x13_display.c` begins at `x13_DispatchScriptRecordsIncludingProg`. Its first table,
`jtbl_8011528C`, needs a separate rodata alignment base. The exact
source boundary is inferred from the grouping of display routines.

| Function | Status | Purpose |
|---|---|---|
| `x13_UpdateAreaZeroRunTimed` | MATCH | Dispatch the area-zero state update. |
| `x13_ClampPlayerCoords` | MATCH | Copy and clamp the player coordinates. Proposed name: `x13_ClampPlayerCoords`. |
| `x13_RunAreaZeroUpdateClamp` | MATCH | Run the area-zero update or clamp player coordinates. |
| `x13_MovePlayerObjLandingRun` | MATCH | Update player and object motion. |
| `x13_ResolveHeaderPtr` | MATCH | Resolve a header-relative data pointer. Proposed name: `x13_ResolveHeaderPtr`. |
| `x13_InitSpritePosRelCam` | MATCH | Update a camera-relative sprite. |
| `x13_SetUpItemSubtypeUpdate` | MATCH | Select setup by subtype and update the object. |
| `x13_DispatchScriptRecordsIncludingProg` | MATCH | Dispatch the object lifecycle. |
| `x13_DrawScoreboard` | MATCH | Draw four sprite lists and four rows of numbers. Proposed name: `x13_DrawScoreboard`. |
| `x13_DrawSprite8x16` | MATCH | Submit an 8 × 16 sprite to ordering-table entry 5. Proposed name: `x13_DrawSprite8x16`. |
| `x13_DrawNumber` | MATCH | Draw a decimal number. Proposed name: `x13_DrawNumber`. |
| `x13_DrawUpThreeDigitsSeparator` | MATCH | Draw two values with a separator. |
| `x13_DrawGlyph` | MATCH | Draw a glyph using the indexed texture coordinates. Proposed name: `x13_DrawGlyph`. |

The six jump tables now belong to their four dispatch routines.
Refresh generated inputs with `python3 tools/sync_overlay_src.py x13`.

## Main-executable dispatch

When this overlay is loaded, `Area_DispatchSlot5` in
`src/main_8002B704.c` can enter its local code through
`x13_ClampPlayerCoords`. It selects that address when `g_Area` is zero.

## Function boundaries

The sizes in `overlays/x13_syms.txt` keep seven routines intact. The
previous split counted eleven internal boundaries as function entries.
Refresh an older checkout with `python3 tools/sync_overlay_src.py x13`.

## Coordinate clamps

`x13_ClampPlayerCoords` copies the full player X word from the buffer
pointed to by `g_PlayerXRef` into the buffer pointed to by object
offset `0x34`. It then compares the signed integer half of the
copy against the upper bound at object offset `0x2E` and the
lower bound at `0x2C`, in that order. If a bound is exceeded,
the routine writes that bound as a 16.16 value with a zero
fraction. An in-range copy keeps the original fractional bits.

The routine also copies the player's inline 16.16 Y word to
`sp_CamPosY32`. It compares the signed integer half against the
upper bound at object offset `0x32` and the lower bound at
`0x30`, again in that order. An out-of-range value is replaced
with the corresponding bound and a zero fraction.

## Area-dependent coordinate update

`x13_RunAreaZeroUpdateClamp` reads the unsigned area halfword
`g_Area`. A nonzero area uses the same X and Y clamps
as `x13_ClampPlayerCoords`. Area 0 calls `x13_UpdateAreaZeroRunTimed` with the
original object pointer.

`x13_UpdateAreaZeroRunTimed` uses object byte 5 as the state. The six
targets in `jtbl_801151F8` lie inside the routine. Higher
state values return.

| State | Update |
|---|---|
| 0 | With `g_TransitionActive` set, run `Player_DecaySpeed24` and `Player_DecayOffset20AndClear` and clear the flag if their results share a set bit. With the flag clear, clear object byte 3 and advance the state. |
| 1 | Advance if `g_GameplayActive` is nonzero. Call `Camera_TrackPlayerX`, `Camera_TrackPlayerY`, `Obj_CopyPlayerCoordHi`, then `Player_MovementDispatch` on the object. Clear halfword `g_AreaEntry`. |
| 2 | Call the handler selected by object byte 3 from `g_AreaObjHandlers`. If `g_PlayerAreaFlag` equals 2, call `Player_ApproachAxisBy3(160)`. If the signed halfword at `0x1F800172` is then at least 80, set player bytes 1, 4, 5, and 6 to 0, 5, `0x41`, and 0, and advance the object state. |
| 3 | Load 45 into the object timer at `0x48`, clear `g_PlayerVelY2`, and advance. |
| 4 | Decrement the timer. When it becomes −1, set destination halfwords `g_NextStage`, `g_NextArea`, and `g_NextEntry` to 1, 4, and 4. Clear `g_CameraTransitionFlag`, set `g_AreaTransitionState` to 3, and advance. Run the state-5 update on every state-4 call. |
| 5 | Add `0x20` to the signed halfword at `g_PlayerVelY2`, limiting the result to `0x500`. Add the result times 256 to `sp_CamPosY32`. If `g_AreaTransitionState` equals 1, set task halfwords `0x4C` and `0x4E` to 7 and 0. |

## Player and object motion sequence

`x13_MovePlayerObjLandingRun` calls `Obj_DispatchIfVisible` before dispatching on
object byte 6. The eight entries of `jtbl_80115210` address
code in this routine. Higher substate values take the
shared return path.

| Substate | Progression |
|---|---|
| 0 | Wait until player bytes 4–6 equal 5, 4, and 3. Align the object and player in X, then place the player's integer Y 20 units above the object's. Call `common_SetHudAnimAndLatch(player, 0x2C, 0)` and `Anim_SetFromTableA8(obj, 1)`, load `0x500` into object halfword `0x82`, and advance. |
| 1 | Reduce signed halfword `0x82` by 8, with a minimum of `0x100`. Add its value times 256 to both 16.16 Y positions. Once object Y is at least the signed player halfword at `0xF2` minus 30, test `Coll_ProbeSideA(obj, x, y + 16)`. A nonzero low halfword result loads a timer of 30, advances the substate, and calls `Anim_SetFromTableA8(obj, 0)`. |
| 2 | Decrement the timer at `0x20`. Advance on −1. |
| 3 | Add half an integer unit to the player's 16.16 Y word. Test `Coll_ProbeSideA(player, x, y + 20)`. A nonzero low halfword result advances the substate and calls `Anim_SetFromTableA8(obj, 0)`. |
| 4 | Reload the object timer to 30, set player halfword `0x2E` to 1, and call `common_SetHudAnimAndLatch(player, 1, 0)`. Advance, clear `g_TransitionEventFlag`, and set object byte 0 to 2. |
| 5 | Call `Anim_Tick(player)`, decrement the player's integer X by one, and decrement the timer. On −1, reload 30, advance, set player halfword `0x2E` to 1, and call `common_SetHudAnimAndLatch(player, 0, 0)`. |
| 6 | Decrement the timer. On −1, advance, clear `g_PlayerControlMode`, and set player bytes 4–6 to 5, `0x65`, and 0. |
| 7 | Set object byte 4 to 3 when `g_AreaTransitionState` equals 1. |

## Local record and sprite lifecycle

`x13_ResolveHeaderPtr` sets byte 3 of its first argument to 1.
It reads the word at offset 4 of its second argument as a
relative offset from that argument and stores the resolved
pointer at offset 4 of its first argument.

For subtype 1, binding the width local to `v1` lets GCC reuse it for
the activation flag after both width stores.

`x13_SetUpItemSubtypeUpdate` dispatches on object byte 4 using a switch.
State 0 selects setup by
object byte 3. Subtype 0 waits when `g_ItemUseActive` is
nonzero and `g_ActiveItemId` differs from `0x7E`. When both
the flag and expected value are present, it clears
`g_ItemUseActive` and selects graphics parameters by stage.
Subtype 1 uses its own graphics setup. In state 1 the
routine calls `Obj_DispatchIfVisible(obj)` and calls
`Anim_Tick(obj)` only when the first call returns nonzero.

State 2 releases the object directly for nonzero subtypes.
For subtype 0 it first calls `Audio_InvalidateAndRestart(0x77, 0)`.
The stage selects index 0 for stage 0, index 1 for stages
4 and 12, or index 2 for stage 10. At that index the
routine writes 9 to `g_GemLevels`, 60 to `g_GemExp`
and `g_HudGaugeCharge`, 1 to `g_HudGaugeFlashFrame`, and 30 to
`g_HudGaugeFlashTime`. It advances the object to state 3 and
releases it on the same call. State 3 calls
`Actor_FreeItem(obj)`, the common release path.

## Record-driven object update

`x13_DispatchScriptRecordsIncludingProg` selects the lifecycle state from object byte
4. State 0 clears halfwords `0xB4`, `0xB6`, and `0x20`,
clears byte 5 and `g_FlagEndingHidden`, sets byte 0 to 2, and
advances to state 1. State 2 advances to state 3. State 3
calls `Actor_FreeEnemy(obj)`. Higher states return.

State 1 uses the unsigned halfword at `0xB4` to select a
record list from `x13_spawnList` and the unsigned halfword at
`0xB6` to select a four-byte record. The record's first
signed halfword selects an operation from the 18 entries of
`jtbl_8011528C`. Values outside 0–17 return. Operation 8
also returns without advancing the record.

Operation 0 writes 2, 0, and 0 to halfwords `0x4A`,
`0x4C`, and `0x4E` of the task pointed to by scratchpad
word `0x1F8001D4`. Operation 1 copies the low byte of the
record's second halfword into `g_FlagEndingHidden` and advances
the record. Operation 2 loads the record's second halfword
into the timer at `0x20` if the timer is zero on entry.
Otherwise it decrements the timer. When the decrement
reaches zero, it clears object byte 5 and advances the
record.

The following operations advance the record once their
stated condition is met.

| Operation | Update |
|---|---|
| 4 | Call `Text_CreateAtPos` with 2, the record's signed second halfword, and the signed X and Y halfwords selected by the low nibble of `g_FlagEndingHidden` from the interleaved table at `x13_endingTextPosX` and `x13_endingTextPosY`. Store the returned pointer at object offset `0x90`. |
| 5 | Wait for byte 4 of the object at offset `0x90` to reach at least 2, then increment that byte. |
| 6 | Call `Audio_StartUncachedEntry` with the signed record argument and two zeroes. |
| 7 | Call `Audio_InvalidateAndRestart` with the signed record argument and zero. |
| 9 | Increment `g_PlayerX` and set `g_AreaTransitionState` to 3. |
| 10 | Increment `g_PlayerX` on every call. When `g_AreaTransitionState` is 1, set player bytes 4–6 to 5, `0x40`, and 0, and clear player byte 1. |
| 11 | Set `g_AreaTransitionState` to 4. |
| 12 | Wait for `g_AreaTransitionState` to reach zero. |
| 13 | Set scratchpad bytes at `0x1F8001CC` and `0x1F8001CD` to 1 and 20, and the halfword at `0x1F8001C6` to 2. Call `Seq_PrepareStage(0)` followed by `Thread_Open(1, D_8001F1C0)`. |
| 14 | Call `Seq_StartStageDefault()`. |

Operations 3, 15, and 16 use object byte 5 as a
two-step substate. Each clears the substate when it
advances the record.

| Operation | First step | Second step |
|---|---|---|
| 3 | Wait for player bytes 4 and 5 to equal 5 and `0x65`. Set `g_GameplayActive` and `g_InputLocked` to 1, load the timer at `0x20` with 1, and advance to step 2. | Decrement the timer. At zero, set player bytes 4–6 to 5, `0x64`, and 0, set `g_PlayerDirFlags` to 1, and call `common_SetHudAnimAndLatch(player, 0, 0)`. |
| 15 | Clear `g_PlayerDirFlags`, call `common_SetHudAnimAndLatch(player, 1, 0)`, and advance to step 2. | Increment `g_PlayerX` until its signed value reaches 261. Set `g_PlayerDirFlags` to 1 and call `common_SetHudAnimAndLatch(player, 0, 0)`. |
| 16 | Clear `g_PlayerDirFlags`, call `common_SetHudAnimAndLatch(player, 1, 0)`, and advance to step 2. | Increment `g_PlayerX` until its signed value reaches 331, then advance the record. |

Operation 17 dispatches on byte 5 through the 12 entries
of `jtbl_801152D4`. In substate 0, it derives two display
values from `g_PlayTimeFrames`. It also counts the nonzero
entries and the entries equal to `0xFF` in the 256-byte
table at `g_EventFlags`, skipping index `0x12` in both
counts. It stores the resulting values in the four words
from `x13_playTimeHours` through `x13_eventsCleared`. The same call
advances the substate and draws the values with
`x13_DrawScoreboard`.

The operation 17 sequence continues as follows. Each
creation call uses `Text_CreateAtPos(3, index, 160, 160)`,
stores the returned pointer at object offset `0x90`, and
loads the timer at `0x20` with 360. The wait substates
decrement that timer and proceed when it reaches zero or
when byte 7 of the created object equals 1.

| Substate | Update |
|---|---|
| 1 | Redraw the values and wait for any bit in mask `0x6008` to be set in the scratchpad halfword at `0x1F8001FC`. If `g_EvTheFlowerTower`, `g_EvPlantFlowerGarden`, and `g_EvTheCuteWitch` are all `0xFF` and `g_EndingBonusFlag` is nonzero, set `g_AreaTransitionState` to 3 and go to substate 11. Otherwise load the timer with 1 and go to substate 2. |
| 2 | If `g_EvTheFlowerTower` is `0xFF`, skip to substate 4. Otherwise create index 0 and enter substate 3. |
| 3 | Wait, then go to substate 9 with a timer of 1 if `g_EvPlantFlowerGarden` and `g_EvTheCuteWitch` equal `0xFF` and `g_EndingBonusFlag` is nonzero. Otherwise set byte 4 of the created object to 3 and advance to substate 4. |
| 4 | If `g_EvPlantFlowerGarden` is `0xFF`, skip to substate 6. Otherwise create index 1 and enter substate 5. |
| 5 | Wait, then go to substate 9 with a timer of 1 if `g_EndingBonusFlag` is nonzero and `g_EvTheCuteWitch` is `0xFF`. Otherwise set byte 4 of the created object to 3 and advance to substate 6. |
| 6 | If `g_EndingBonusFlag` is nonzero, skip to substate 8. Otherwise create index 2 and enter substate 7. |
| 7 | Wait. If `g_EvTheCuteWitch` is `0xFF`, enter substate 9 with a timer of 1. Otherwise set byte 4 of the created object to 3 and advance to substate 8. |
| 8 | Create index 3 if `g_EvTheCuteWitch` differs from `0xFF`, or load the timer with 1 if it equals `0xFF`. Enter substate 9. |
| 9 | Wait, set byte 7 of the object at offset `0x90` to 1, set `g_AreaTransitionState` to 3, and advance. |
| 10 | Advance the record when `g_AreaTransitionState` equals 1. |
| 11 | Redraw the values and advance the record when `g_AreaTransitionState` equals 1. |

## Sprite list drawing

`x13_DrawScoreboard` visits the six-byte records in
`x13_scoreboardRow0`, `x13_scoreboardRow1`, `x13_scoreboardRow2`, and
`x13_scoreboardRow3`, in that order. Each list ends when its
first signed halfword is −1. The routine submits every
preceding record through `x13_DrawSprite8x16`.

Each record supplies the sprite's X and Y halfwords and
its two texture-coordinate bytes. The helper emits an
8 × 16 sprite at the primitive cursor, with RGB components
of 128, palette field `0x7812`, and semitransparency disabled.
It inserts the packet at ordering-table entry 5 and advances
the cursor by 20 bytes.

After the lists, `x13_DrawScoreboard` calls the numeric drawing
helpers with X fixed at 192. It draws `g_AdventurePoints` at Y 60,
passes its first and second arguments together at Y 92,
and draws its third and fourth arguments at Y 124 and 156.
It finishes by calling `Gfx_AddDrawMode(14, 5)`.

## Camera-relative sprite lifecycle

`x13_InitSpritePosRelCam` selects
the lifecycle state from object byte 4. State 0 advances
the state, sets integer Z to 200, and saves the signed
integer X and Y from offsets `0x12` and `0x16` in words
`0x30` and `0x34`. It uses byte 3 to index the 12 entries
of `jtbl_80115230` for subtype-specific graphics setup.
All setup paths call `Anim_ReloadCountdown(obj)`.

State 1 returns immediately when `g_FlagEndingHidden` is
`0xFF`. Otherwise it sets byte 1 to 1 and computes the
display coordinates by subtracting scratchpad halfwords
`0x1F800176` and `0x1F800186` from the saved X and Y
words. It writes the low halves of those results to
`0x12` and `0x16` before calling `ObjList3_Push(obj)`.
It then reads the low nibble of `g_FlagEndingHidden` and uses
subtypes 1–11 to index `jtbl_80115260`. The common update
calls `Anim_Tick(obj)`.

State 2 advances to state 3, which calls
`Actor_FreeEffect(obj)`. Higher state values return.

### Decimal drawing

`x13_DrawNumber` takes a value followed by the initial X and Y coordinates.
It uses signed division to compute the decimal places and walks eight
digit slots, from the ten-millions place to the units place.

For nonnegative values in that range, the loop skips leading
zeros without moving X. It always draws the units place, so
a value of zero still produces one digit. Once it starts
drawing, each digit uses the current X and the same Y in
`x13_DrawGlyph`. Each drawn digit advances X by eight.

### Paired values

`x13_DrawUpThreeDigitsSeparator` draws two values on the same row using
`x13_DrawGlyph`. The first value uses its three lowest decimal
places. Leading hundreds and tens zeroes are skipped, but the
units place is always drawn. The next glyph uses index 10 as a
separator. The routine then draws the
second value's tens and units places, including a leading zero
when the second value is below 10. The routine advances X
by eight for each emitted glyph.

### Glyph sprite helper

`x13_DrawGlyph` takes a glyph index followed by X and Y. It
uses the index to select a four-byte entry from the table at
`0x80117454` and takes the low byte of each halfword as a
texture coordinate. It emits an 8 × 16 sprite with RGB
components of 128, palette field `0x7812`, and
semitransparency disabled. It inserts the packet at
ordering-table entry 5 and advances the primitive cursor by
20 bytes.

The generated labels at `0x80117390` and `0x801173FC`
continue the same leaf routine. The former begins writing
the packet at the cursor loaded by the entry point, and
the latter completes the ordering-table insertion and
returns to the caller.
