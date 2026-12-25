# main_8002EBC4.c

The matched routines include sprite setup, object lifecycles, and
text object creation and list management.

## Functions

Functions are listed in address order.

| Addr | Purpose | Status |
|---|---|---|
| 8002EBC4 | Update the variant-0 sprite relative to its parent. | matched |
| 8002ED1C | Select the variant-1 sprite animation and place it relative to the player. | matched |
| 8002EF20 | Object state machine on +4 for a two-variant object (+3 = 0/1): 0 init anim (g_EffectAltAnim / g_EffectDefaultAnim), 1 run Obj_DispatchIfVisible then Obj_FollowParentOffset / Obj_FollowPlayerVariant1, 2 advance, 3 free. | matched |
| 8002F05C | Spawns a type-0x12 sprite child of `src` at integer (x, y, z), taking its frame/clut from g_CurrentEffect. | matched |
| 8002F138 | If g_ParasolEquipped is set, spawns a type-0x12 sprite at the player's position facing the same way (probably a shadow/effect). | matched |
| 8002F220 | Maintain the player-aligned sprite and select its height. | matched |
| 8002F404 | Object state machine on +4: 0 = place in front of the player (8 px toward its facing, 16 below) with anim g_FollowEffectAnims[type], 1 = animate (Obj_DispatchIfVisible/Anim_Tick) while +1 is set, 2 advance, 3 free. | matched |
| 8002F56C | Initialize and update the timed rising sprite. | matched |
| 8002F7C8 | Call the handler in g_EffectStateHandlers selected by state byte [3]. | matched |
| 8002F804 | Spawns a type-0x13 child sprite of `src` at its position; mode a1 == 0 uses clut (0x80,0x1F0) and texture sp_EffectTexSlot, otherwise frame 0x14 with texture sp_CommonEffectModel one layer in front of the player. | matched |
| 8002F948 | Clears g_PlayerInteractHit and runs the player's per-type routine (overlay code) selected by player type +2. Proposed name: `Player_RunTypeRoutine`. | matched |
| 8002FA24 | Process the timed text command stream and pause inputs. Proposed name: `Text_ProcessCommands`. | matched |
| 80030734 | Build the position list and return the text object allocated by Text_Create. | matched |
| 8003076C | Like Text_CreateAtPos but with a caller-supplied last argument. | matched |
| 800307AC | Wrapper: Text_Create(a0, a1, a2, 1, -1). | matched |
| 800307D4 | Wrapper: Text_Create(a0, a1, a2, 1, a3). | matched |
| 80030800 | Shared worker behind the 80030734/8003076C/800307AC/800307D4 wrappers. Proposed name: `Text_Create`. | matched |
| 80030A54 | Find or allocate a shared image slot and queue uploads on a miss. Proposed name: `ImageSlot_Acquire`. | matched |
| 80030E30 | Releases list a0: clears bit a0 in the owner mask of every slot it references (freeing slots whose mask drops to 0) and marks the list empty (-1). Proposed name: `ImageSlot_ReleaseList`. | matched |
| 80030EF8 | Position the text list, expire it, and release its slot ownership. | matched |
| 80031124 | Allocate and initialize the type-0x1C text object and list. Proposed name: `Text_AllocObject`. | matched |
| 80031628 | Walks the halfword command list a1 of the table at scratchpad sp_TextResTable and calls Text_AppendGlyphCommand for each entry; -1/-2 end, -3/-7 are skipped, -6 skips two more words. | matched |
| 800316EC | Appends command v to list o+0xCA: allocates a slot via ImageSlot_Acquire(list, v & 0xFFF) and records it with a position (type 0x4000: o+0xC2/0xC4 - 16, else the cursor o+0xCE/0xD0); except for type 0x6000 the cursor x advances by the slot's width. | matched |
| 80031868 | Pass the object to the stage-specific handler in info2. | matched |
| 80031908 | Initialize, animate, or release the rising sprite. | matched |
| 80031B18 | Timed object: 0 init (anim g_TimedEffectAnims[variant], timer = +0xB4), 1 wait the timer, then reload it from +0xB6 and run ObjList3_Push each frame until it expires again; 2 advance, 3 free. | matched |
| 80031C90 | Initialize and update the type-0x31 sprite. | matched |
| 80031F00 | Spawns an object of type 0x31 at (a0, a1, a2) (integer coords, stored as 16.16). | matched |
| 80031F88 | Update the type-0x32 sprite and place its child. | matched |
| 80032230 | Probably an object init: sets class/type 0x32, timers and flags, takes the model pointer from sp_CommonEffectModel and the per-variant data from g_BurstEmitterAnim[+0xAC], then calls Anim_ReloadCountdown. | matched |
| 800322A4 | Spawns a type-0x32 object with variant a0 at (a1, a2, a3); +0x20 is set per variant (0x10/0x18/0x20). | matched |
| 80032374 | Object init from g_EffectAnimSets[type] (type 9 uses entry 0): sets +0x1E, the texture data and anim pointer, then common sprite flags; advances state +4. | matched |
| 800324B4 | Object step on sub-state +6: 0 = init (anim data from g_EffectAnimTable[type][variant], copy player layer, priority 0x7F or 0x40 when g_PlayerOutfit == 3), 1 = run Anim_Tick and switch to state 2 when it finishes or +1 clears. | matched |
| 800325C0 | Follow the player and fade until the object timer expires. | matched |
| 800327D8 | Object that follows the player (state +6: 0 init with a 60-frame timer, 1 run): fades priority +0x6B in/out with the timer, then sticks to the player's position offset by facing. | matched |

## Text list lifetime

`Text_UpdateAndExpireList` takes the list index from the object's halfword at
`0xCA`. It sets a timer of 40 when the halfwords at `0xB6` and
`0xB4` equal 2 and 0 respectively, or 120 otherwise. State 1
copies the object's coordinates at `0xBE` and `0xC0` into the list
and submits the object through `ObjList3_Push`. It marks the list
state as −1 and advances when the decremented timer reaches zero
or the list is already marked −1.

State 2 releases ownership of the list's referenced slots. The
standalone release routine, `ImageSlot_ReleaseList`, uses the same ownership
rule. Each clears the list's bit in a slot's mask and marks the slot
ID as −1 only when the mask reaches zero. Both mark the list count
as −1 after releasing its slots. On the next state-3 update,
`Text_UpdateAndExpireList` returns the text object to the actor pool.

## Text command stream

`Text_AppendCommandStream` adds the signed halfword at resource offset 8 to
`sp_TextResTable` to find the offset table. The signed entry at the
requested index is relative to the table itself. The selected stream
contains signed halfwords. Commands −1 and −2 end the stream, −3 and
−7 skip just the command, and −6 skips the next two halfwords as well.

Other commands go to `Text_AppendGlyphCommand`. It reserves the next
entry by incrementing the list count, then uses the low 12 bits
as the item number in bank 0. It stores the returned slot ID
without testing for the allocator's −1 failure result. Bits in mask `0x7000` control the record position and
cursor advance. Type `0x4000` tags the stored slot ID and places the
record 16 units above and to the left of the coordinates at
`0xC2` and `0xC4`. Other types use the cursor. Only type
`0x6000` leaves the cursor X in place after appending a record.

## Type-0x12 sprite creation

Both constructors allocate through `Actor_AllocEffect`. On
success they mark the slot active, set kind `0x12`, use
the texture pointer at `sp_EffectTexSlot`, set bit `0x80` in
byte `0x1C`, and set byte `0x1D` to `0x4D`.

| Constructor | Variant | Position and appearance |
|---|---|---|
| `Effect_SpawnTwoVariantChild` | 0 | Convert the supplied integer coordinates to 16.16. Copy the source's halfword at `0x2E` and retain its pointer at `0x90`. Read the frame and CLUT halfwords from offsets 8 and 10 of the block at `g_CurrentEffect`. |
| `Player_SpawnShadowEffect` | 1 | Allocate only when `g_ParasolEquipped` is nonzero. Copy the player's 16.16 coordinates and low facing bit. Use frame zero and `GetClut(128, 499)`. |

`Obj_UpdateTwoVariantSprite` uses byte 3 as the variant selector in
lifecycle states 0 and 1. State 0 calls the corresponding
initializer, `Obj_InitAnim4C94` or `Obj_InitAnim4C8C`. State 1
calls `Obj_DispatchIfVisible` first, then dispatches to the
parent-relative or player-relative update below for
variants 0 and 1 respectively.

## Type-`0x13` sprite creation and dispatch

`Effect_SpawnSubtypeDispatchChild` calls `Actor_AllocEffect` and returns when the
pool has no free entry. On success it marks the object active,
copies the source's full 16.16 position and halfword `0x2E`,
and stores the source pointer at `0x90`. It stores the low
bytes of the mode and parameter at offsets 3 and `0x0C`, sets
bit 7 of byte `0x1C`, and writes `0x4D` to byte `0x1D`.

| Spawn mode | Halfword `0x1E` | Graphics word at `0x3C` | Bytes `0x0A`, `0x0D`, and `0x0F` |
|---|---|---|---|
| 0 | 0 | `sp_EffectTexSlot` | 8, `0x81`, and −7 |
| Nonzero | 20 | `sp_CommonEffectModel` | 2, 0, and the player's byte `0x0F` minus one |

Mode 0 also stores `GetClut(0x80, 0x1F0)` at offset 8.
`Obj_DispatchSubtype7C848` uses object byte 3 to index the handler array
at `g_EffectStateHandlers` and passes the object to that handler.

`Player_RunTypeRoutine` clears `g_PlayerInteractHit` before using the same
player callback selection described for text exit commands.
It reads the player type from byte 2.

## Variant-0 parent-relative update

`Obj_FollowParentOffset` calls `Obj_CullOffscreen(obj)` when byte 1 is
zero, then reads substate byte 5. Substate 0 advances to 1 and
runs the update immediately. Substate 1 runs the same update.
Higher values skip placement and animation.

The update reads the parent pointer at `0x90`, copies the low
three bits of the parent's halfword at `0x2E` to the child's
halfword at the same offset, and indexes `jtbl_80010628` with
that value.

| Low three bits | Word at `0x88` | Word at `0x8C` |
|---|---|---|
| 0, 2 | `0x40` | `0xE0` |
| 1, 3 | `0x40` | `0x20` |
| 4 | `0x60` | 0 |
| 5 | `0x20` | 0 |
| 6 | `0x80` | `0x20` |
| 7 | 0 | `0xE0` |

Both coordinate offsets use the signed halfword at `0x88`
and a scale of 8. The X offset comes from `Math_CosScale`
and the Y offset comes from `Math_SinScale`. The child
adds each to the corresponding parent integer coordinate and
copies the parent's integer Z. If `Anim_Tick(obj)`
returns nonzero, the child sets lifecycle byte 4 to 2 and
clears substate byte 5.

## Variant-1 player-relative update

`Obj_FollowPlayerVariant1` copies `g_PlayerInView` to object byte 1 and
clears the angle word at `0x8C` before selecting animation.
Each path loads the selected animation word into offset
`0x24` and calls `Anim_ReloadCountdown(obj)`.

| Player condition | Animation source | Angle at `0x8C` |
|---|---|---|
| `g_PlayerSubstate` is 2, signed `g_PlayerVelY2` is at least −199, and `g_PlayerGroundState` is nonzero | `g_EffectDefaultAnim` | Copy `g_PlayerRotZ` if `g_PlayerVelY2` is positive and the first halfword through `g_PlayerAnim` is `0x47`. |
| `g_PlayerSubstate` is 4 and signed `g_PlayerVelY2` is at least −199 | `g_EffectDefaultAnim` | Copy `g_PlayerRotZ` if `g_PlayerVelY2` is positive. |
| Other | `D_80014C90` | Add 32 to `g_PlayerRotZ` when bit 0 of `g_PlayerDirFlags` is clear or subtract 32 when it is set. Keep the low eight bits. |

The update copies the player's integer X and Z and sets Y to
the player's integer Y plus 4. The final value of object byte
`0xF` is `g_PlayerDepth` plus a table offset. The first
halfword through `g_PlayerAnim` indexes the signed-byte table
at `g_PlayerFrameToPose`. That result selects the offset byte in
`g_PlayerPoseDepthOffsets` with a stride of four. If `g_PlayerParasolFlag` is
zero, the update sets lifecycle byte 4 to 3.

## Player-aligned sprite in `Obj_TrackPlayerHeight`

State 0 runs only when substate byte 5 is zero. It puts the
address of `g_FollowPlayerAnim` at object offset `0x24`, calls
`Anim_ReloadCountdown`, copies the player's inline integer X and Z,
and sets state 1 with substate 0.

State 1 calls `Obj_DispatchIfVisible(obj)` before reading substate 5.
Substate 0 advances to 1 and updates the position immediately.
Substate 1 continues updating the position. Higher substates
skip placement. The update copies X and Z through the player
and object coordinate buffer pointers, and copies the low
facing bit of `g_PlayerDirFlags` to object halfword `0x2E`.

Both states choose an absolute integer Y of −240 when the
signed player Y is below −241 and the signed player X read
through `g_PlayerXRef` is at least 243. Otherwise Y is −40.
State 0 has one earlier override: Y is −36 when the halfword
at `g_PlayerState` equals `0x0405`.

State 2 advances to 3, which calls `Actor_FreeEffect(obj)`.
Higher lifecycle states return.

## Player-relative animation in `Obj_UpdateFrontSprite`

State 0 initializes the sprite only if substate byte 5 is zero.
It copies the integer halves of the player's position with an
X offset of +8 when the facing bit is set or −8 when it is clear,
and a Y offset of +16. The fractional halves are preserved.

State 1 calls `Obj_DispatchIfVisible` before checking byte 1. If byte 1
is nonzero, substate 0 increments byte 5 and falls through to
substate 1. Both process animation on that update. A nonzero
return from `Anim_Tick` advances to state 2. State 2 advances
to state 3, which calls `Actor_FreeEffect`.

## Timed rising sprite in `Obj_UpdateRisingOscSprite`

State 0 requires substate byte 5 to be zero. It selects an
animation word from `g_FollowEffectAnims` using the sum of object
bytes 3 and `0xC`, stores it at `0x24`, and calls
`Anim_ReloadCountdown`. It takes the player's integer X and Z,
sets integer Y to the player's Y minus 8, and sets byte
`0xF` to `g_PlayerDepth` minus one. It enters state 1 with
substate 0.

State 1 calls `Obj_DispatchIfVisible` and then updates the sprite
only if object byte 1 is nonzero. Substate 0 loads a
200-update timer at `0x20`, clears phase word `0x84`,
and uses parameter byte `0xC` to select initial motion
fields through `jtbl_80010648` for values 0–5. It advances
to substate 1 and performs that update immediately.

| Parameter byte | Scale at `0x7C` | Halfword at `0x7E` | Phase increment at `0x88` |
|---|---|---|---|
| 0 | 16 | `-0x100` | 1 |
| 1 | 14 | `-0x140` | 2 |
| 2 | 18 | `-0x180` | 1 |
| 3 | 17 | `-0x200` | 1 |
| 4 | 15 | `-0x220` | 2 |
| 5 | 16 | `-0x240` | 1 |

Parameters 6 and above preserve these fields while still
initializing the phase and timer. The position update in
this routine uses a fixed Y step and never reads `0x7E`.

The update advances phase `0x84` by the word at `0x88`
modulo 256. It passes the phase and signed halfword `0x7C`
to `Math_CosScale` and writes the result as integer X
through the pointer at `0x40`. It subtracts one integer
unit from the 16.16 Y word on every update. The timer
decrements after each update and reaching zero selects
state 2. State 2 advances to 3, which calls
`Actor_FreeEffect(obj)`.

## Text command timing in `Text_ProcessCommands`

Lifecycle state 0 clears halfword `0xC8` and substate byte 5
and advances to state 1. State 2 returns. State 3 releases
the object through `Actor_FreeEffect`. Higher states return.

State 1 increments the halfword at `0x22` and resets it to
zero when the signed result reaches 60. When the signed
halfword at `0xC6` differs from −1, it sets `g_HudFlashTimer`
to 4 in stage 6 or 120 in other stages.

In substate 0, intersecting the input halfwords at
`0x1F8001FC` and `0x1F8003C6` forces the delay at
`0x20` to 1 if the intersection is nonzero. The routine
then decrements the delay. At zero, it reloads the delay
from `0xB4`, reads a halfword from the command pointer at
`0x94`, and advances that pointer by two bytes. The signed
commands −14 through −1 select `jtbl_80010660` using the
command plus 14 as the index. Other values use the separate
command path.

### Inline text entry append

The default command path and command −12 in `Text_ProcessCommands`
append an entry directly. The routine increments the list count
before calling `ImageSlot_Acquire` with the list index, the command's
low twelve bits, and bank 0. The old count indexes the entry.
The routine uses the slot allocator's return value even when it
is −1.

- Type `0x4000` (from mask `0x7000`) ORs the slot with
  `0xC000` and uses width minus 16 and height minus 16 for
  the entry coordinates.
- Other types OR the slot with `0x8000` and use the cursor
  halfwords at `0xCE` and `0xD0`.
- The palette value comes from `GetClut(0x150, text ID + 0x1F0)`.
  The cursor advances by slot byte 6 except for type `0x6000`.
  Type `0x5000` sets the active delay to 1, as does a nonzero
  intersection of the two input halfwords.

Unless halfword `0xC6` is −1, each append decrements the sound
countdown at `0xCC`. At zero it calls `Sound_Play(11, value)`
with the unsigned halfword from `0xC6` and reloads the
countdown to 3. It then returns to the common delay decrement.

### Text control operands

`Text_ProcessCommands` advances the command pointer at `0x94`
past each consumed operand halfword. These commands return to
the delay decrement and can process the next command in the
same update when they set the delay to 1.

| Command | Operands | Effect |
|---|---|---|
| −14 | One halfword | Copy its low byte to `g_PlayerInteractHit`. |
| −11 | None | Set halfword `0xB8` to 1. |
| −10 | Two signed halfwords | Add them to the coordinates at `0xBE` and `0xC0` respectively. |
| −9 | One halfword | Store it in `0xC8` (the palette/text index) and set the delay to 1. |
| −8 | Two halfwords | Store them at `0xC6` and `0xB6`, replacing 8 with `0xFFFF` for the latter. Set `g_PlayerInteractHit` to 1. |
| −7 | One halfword | Use it as the next delay instead of forcing a one-tick delay. |
| −6 | Two unsigned halfwords | Replace the dimensions at `0xC2` and `0xC4`, reset cursor halfwords to 8 and 6, and adjust the origin as described below. |
| −5 | None | Release the text list indexed by `0xCA` through `ImageSlot_ReleaseList`, reset its count to 0, and reset cursor halfwords `0xCE` and `0xD0` to 8 and 6. |
| −4 | None | Select substate 1. If the delay reload at `0xB4` is 2, assign 180 to the active delay. |
| −3 | None | Set cursor X to 8 and add 13 to cursor Y. |

All listed commands except −7 and −4 set the delay to 1.
Command −4 uses the existing active delay when `0xB4` differs
from 2. It returns to the common decrement on the command's
current update.

Command −6 adds half the old width and subtracts half the new
width from the X origin at `0xBE`. Both unsigned widths are
halved separately and rounded down. It adds the old height
and subtracts the new height from the Y origin at `0xC0`.
The stored offsets at `0xBA` and `0xBC` are negative half
the new width and negative new height minus 48, respectively.
Origin and offset writes retain the low 16 bits.

### Text exit and retry commands

Commands −1, −2, and −13 clear `g_PlayerInteractHit` and run the same
player callback selection. Player byte `g_PlayerType` selects
`info_SetModeDirAnim`, `info2_SetModeDirAnim`, or `func_800E8758`
for values 1, 2, or 3. Each receives the player pointer,
zero, and signed halfword `g_PlayerDirFlags`. Value 0 calls
`func_800EDDDC(player, 0, 0)` only in stage 9. Higher
values skip the callback.

| Command | Changes to the text object |
|---|---|
| −1 | Release the list indexed by `0xCA`, set delay reload `0xB4` to 0, and select lifecycle state 2. |
| −2 | Release the list indexed by `0xCA`, set delay reload `0xB4` to 1, and select lifecycle state 3. |
| −13 | Rewind the command pointer by two bytes so the next fetch reads −13 again. |

All three set the active delay to 2 and return through the
common decrement on the current update. The lifecycle
changes for −1 and −2 take effect on the next call.

### Text pause substate

Substate 1 in `Text_ProcessCommands` waits for an input or delay
condition before clearing byte 5 to resume command fetching.
When halfword `0xB8` is zero, the delay reload at `0xB4`
selects the condition:

| Delay reload | Condition and action |
|---|---|
| 2 | Decrement the active delay at `0x20`. If it reaches zero or the input halfwords at `0x1F8001FC` and `0x1F8003C6` intersect, set the active delay to 1 and clear byte 5. |
| 3 or 6 | Clear byte 5 when the input halfwords intersect. |
| Other | Keep waiting. |

When `0xB8` is nonzero, the routine checks two input bits
in order. If scratchpad byte `0x1F8001BA` is zero and input
bit `0x4000` is set, it calls `Sound_Play(10, 10)` and
`Task_SaveSubstatesAndTransition(4)`, releases the list at index `0xCA`,
selects lifecycle state 2, and clears byte 5. This path
sets the delay reload to zero and the active delay to 2.
It then checks input bit `0x2000` regardless of that path.
If this bit is set, it calls `Sound_Play(27, 28)`,
sets the active delay to 1, and clears byte 5.

### Text projection and expiry

At the end of the active update, `Text_ProcessCommands` projects a
world-space anchor when object halfword `0x2E` is nonzero.
It takes the low halfwords of position words `0x30`, `0x34`,
and `0x38`, rotates them with the camera matrix, and adds
the camera translation. The GTE perspective transform uses
`gte_ldv0`, `gte_rtps`, and `gte_stsxy` from `include/gte_macros.h`.
The projected X and Y become the
object's integer X and Y, with integer Z cleared. It adds
offsets `0xBA` and `0xBC` to the projected X and Y to obtain
the text origin. Objects with zero `0x2E` use their existing
origin.

The routine first raises each signed origin component to
at least 8. It then checks the right and bottom edges against
312 and 216 respectively. If the low halfword of the margin
(bound minus origin minus dimension) is negative when read
as signed, it sets that origin component to the bound minus
the dimension. For an oversized box, this second adjustment
can override the earlier minimum.

The final origin goes to the list record's X and Y halfwords
even when its count is −1. When the count differs from −1,
the routine sets object byte 1 and calls `ObjList3_Push`.
Only after that step does it check the optional lifetime at
`0xD2`. The sentinel −1 disables it. Otherwise it decrements
the lifetime and releases the list at exactly zero, clears
`g_PlayerInteractHit`, runs the player callback selection used by
command −2, and assigns lifecycle state 3.

## Text object allocation

`Text_Create` scans the four eight-byte records beginning
at `g_TextListHeaders` in index order. A record is available when
its first halfword is −1. The routine calls `Actor_AllocEffect`
only for an available record and continues the scan if that
call returns null. Exhausting the scan returns null.

On success it sets the record's first halfword to zero and
stores the record index at object halfword `0xCA`. The
object is active with kind `0x1A`, and it stores the low
byte of the first argument at `0x0C` and the low halfword
of the fifth argument at `0xD2`. The active command delay
at `0x20` starts at 1.

The fourth argument's low halfword selects which coordinate
fields receive the third argument's data:

| Selector | Coordinate initialization |
|---|---|
| Zero | Read signed halfwords at input offsets 2 and 6 as integer X and Y, convert to 16.16, and store at object offsets `0x10` and `0x14`. Clear the Z word at `0x18`. |
| Nonzero | Sign-extend the input halfwords at offsets 2, 6, and 10 into object words `0x30`, `0x34`, and `0x38`. |

The routine also stores the selector itself at halfword
`0x2E`. Each wrapper forwards the text group and entry index
as its first two arguments.

| Wrapper | Position input | Selector | Value stored at `0xD2` | Return |
|---|---|---|---|---|
| `Text_CreateAtPos` | Separate X and Y | 0 | −1 | Object pointer or null |
| `Text_CreateAtPosWithArg` | Separate X and Y | 0 | Fifth argument | Void |
| `Text_CreateDefault` | Caller-provided position pointer | 1 | −1 | Object pointer or null |
| `Text_CreateWithArg` | Caller-provided position pointer | 1 | Fourth argument | Object pointer or null |

For separate X and Y, the wrappers build a temporary layout
with X at byte offset 2, Y at 6, and zero at 10. The
pointer forms use those same offsets in the supplied position
record. For example, `x10` passes an actor's inline
16.16 position to `Text_CreateDefault`, which reads the integer
halfword of each coordinate.

### Text entry lookup and layout defaults

`Text_Create` takes the text block base from the word at
`sp_TextResTable`. It reads the unsigned halfword at block offset
`0x10 + 2 * first_argument`, adds the second argument, and
stores the low halfword of the sum as the text ID at object
offset `0xC8`. To resolve the command pointer, it adds the
unsigned halfword at block offset 8 to the block base. The
result is the text offset table. The unsigned text ID
indexes that halfword table, and the selected offset is
relative to the table itself. The command pointer goes to
object offset `0x94`.

The initial width and height at `0xC2` and `0xC4` are
256 and 48. The offsets at `0xBA` and `0xBC` are −128
and −96. The routine adds them to the input X and Y
halfwords to obtain the origin at `0xBE` and `0xC0`
and initializes the cursor at `0xCE` and `0xD0` to
8 and 6.

Byte `g_TextSpeed` selects delay reload values 6, 3, and 2
for modes 0, 1, and 2 respectively. Higher modes preserve
the preexisting halfword at `0xB4`.

### Text slot selection and ownership

`ImageSlot_Acquire(list, item, bank)` looks up the low 16 bits of
`(bank << 12) | (item & 0xFFF)` in the first halfword of
each of the 60 ten-byte records at `g_ImageSlots`. It returns
the first matching slot and sets the list's ownership bit in
the slot's halfword at offset 2. An existing match takes
priority over free slots encountered earlier in the scan.

On a miss, the function uses the last slot it saw whose key
was −1. It returns −1 if no free slot was found. For a new
slot it sets the same owner bit, then reads the source block
pointer from the bank-indexed scratchpad table at
`0x1F800398`. The unsigned halfword at block offset
`0x90 + 2 * item` gives the source record's offset from
the block base. The lookup uses the full item argument,
while the cache key uses only its low twelve bits.

The list release routine `ImageSlot_ReleaseList` clears that owner
bit and resets the slot key to −1 once the owner mask reaches
zero. Both that routine and state 2 of `Text_UpdateAndExpireList` use the
stored signed entry ID directly as the slot index. Their release
loops do not clear the `0x4000` tag applied by the append routine
or test for an allocation failure ID. The append routine also
indexes the slot by the returned ID when advancing cursor X.

#### Small-image upload

On a cache miss, `ImageSlot_Acquire` reads four unsigned halfwords
from the source record. The first two supply width and height.
The third and fourth contribute their low bytes to slot offsets
6 and 9. The routine also stores the low byte of the height at
slot offset 7 and clears slot byte 8.

For a signed width-times-height product below 27, the routine
builds a `SetDrawLoad` packet at the primitive cursor stored at
`0x1F800164`. The rectangle takes X and Y from slot bytes 4 and
5. Image data begins eight bytes into the source record. For a
positive product, it copies that many halfwords into the packet
starting at offset `0x10`. The packet is linked at offset 4 of
the current build buffer's ordering table, and the primitive
cursor advances by `0x44`.

#### Split-image upload

When the signed product is at least 27, the routine emits two
`SetDrawLoad` packets of the original width and half the original
height rounded down. Both use the slot's X coordinate. The
second packet starts one packet height below the first and
copies the next group of source halfwords. An odd height leaves
the final source row outside both uploads.

Each packet is linked at the head of the same ordering-table
entry, so the second becomes the head and links back to the first.
The primitive cursor advances by `0x44` for each packet.

## Type-`0x1C` text allocation

`Text_AllocObject` sets `g_TextSlotIdx` to `0xFF` and scans
text-list records 2, 1, and 0 in that order. It selects the
first record whose count is −1 and stores its index in
`g_TextSlotIdx` and the record's second halfword. If none is
available, it returns null before attempting object allocation.

Mode 1 calls `Sound_PlayGetChannel(12)` before allocation. Modes 2
and 3 use the first argument to select a table from
`g_CmdPairTable`, then select a two-byte entry by current stage.
If that entry's first byte is `0xFF`, they use the same
stage index in `g_StageCmdPairs`. Other modes use the first
argument as a byte offset from the current stage's pointer
in `g_StageCmdEntries`.

The routine then calls `Actor_AllocEffect`. On success, it marks
the object active with kind `0x1C` and saves the low halves
of the first two arguments at `0xB4` and `0xB6`.

The list index also sets the initial integer Y coordinate to
`180 - (3 - index) * 20`. The initial integer X is 160.
Height is 20. Width comes from `g_TextWidthTable` indexed by the
first argument, plus 96 in mode 0 or 120 in mode 1. Modes 2
and 3 use `g_TextBoxWidths` plus 16. Other modes retain the width
already in the object. The origin takes the initial integer X
minus half the unsigned width, rounded down, and the initial
integer Y unchanged. The cursor starts at (8, 6).

For modes 2 and 3, the selected two-byte entry supplies a
group index and an entry offset. The routine adds the entry
offset to the text block's group base halfword. Other modes
take the entry offset from the stage-specific byte in
`g_StageCmdEntries` and the group from `g_StageCmdOffsets`. A stage-specific
byte of `0xFF` instead uses the group and offset pair in
`g_StageCmdPairs`. The resulting text ID is stored at `0xC8`.

### Initial command stream

`Text_AllocObject` resolves the text ID using the signed table
offset at text block offset 8 and the signed entry offset in
that table. It reads halfwords until −1 or −2. At the terminator,
modes 0 and 3 append the auxiliary list selected by
`Text_AppendCommandStream(obj, 2)`.

Command −12 toggles whether the scan skips commands, except
in mode 1. While skipping, the scan still recognizes −12 and
the terminators. During normal processing, −8 stores the next
halfword at object offset `0xC6`, −6 skips two operands and
adjusts the origin, and −5 sets the cursor to the origin plus
8 on each axis. Commands −7, −4, and −3 are ignored. Remaining
values go to `Text_AppendGlyphCommand` for placement.

## Stage-specific overlay call

`Info2_DispatchStageObj` reads the unsigned stage halfword at
`g_Stage`. Stages 5–19 use `jtbl_800106C8`, indexed by
stage minus 5. The selected info2 routine receives the object pointer.

| Stage | Overlay routine |
|---|---|
| 5 | `info2_CharTaskSelectA` |
| 8 | `info2_CharTaskDraw` |
| 11 | `info2_CharTaskSelectB` |
| 16 | `info2_CharTaskB` |
| 17 | `info2_CharTaskC` |
| 19 | `info2_CharTaskD` |

All other stage values return without calling an overlay routine.

## Rising sprite in `Effect_UpdateRisingSprite`

State 0 selects graphics halfword `0x1E` as `0xA5` for
graph types 1 and 2 or `0x35` otherwise. The palette comes
from `GetClut(0x160, byte_0x0C + 0x1F1)`. It takes the
initial coordinates from scratchpad halfwords `sp_CameraX`,
`sp_CameraY`, and `sp_CameraZ`. X becomes a 16.16 anchor
at `0x30`, Y is written to its integer halfword, and Z goes
to the integer halfword through the pointer at `0x44`.
It starts the tick timer at 1 and the lifetime at 128.

On every state-1 update the object sets byte 1 to 1 and
runs `ObjList3_Push` before applying motion. The tick timer
reloads to 1 at zero and decrements the lifetime. The last
update still applies motion after advancing to state 2.
The angular phase at `0xB6` advances by 8 modulo 256.
The X word through the pointer at `0x40` becomes the anchor
plus the result of `Math_SinTableScale(phase, 16)` scaled to 16.16.
The Y word adds signed velocity halfword `0x82` times 16.
State 2 advances to state 3, which calls `Actor_FreeEffect`.

## Timed object submission in `Effect_UpdateTimedSprite`

State 0 uses object byte `0x0C` to select animation data from
`g_TimedEffectAnims` and copies the word at `sp_CommonEffectModel` to object
offset `0x3C`. After calling `Anim_ReloadCountdown`, it clears substate
byte 5 and loads the first countdown at `0x20` from the signed
halfword at `0xB4`.

State 1, substate 0 waits for the decremented timer to equal zero.
It then reloads the timer from halfword `0xB6` and advances
the substate. Submission begins on the next update. Substate 1
decrements the second countdown, sets byte 1 to 1, and calls
`ObjList3_Push` on every update, including the expiry update
when it advances to lifecycle state 2. State 2 advances to 3,
which calls `Actor_FreeEffect`. Both countdowns compare against
exactly zero after decrementing.

## Type-`0x31` update in `Effect_UpdateRandomBurst`

State 0 uses object byte 3 to select initialization. Subtype 0
runs only when the frame counter at `0x1F8001F8` plus the object
loop index at `0x1F800198` is odd. It decrements halfword
`0x20` and selects state 3 if the signed result is −1. Otherwise
it attempts to allocate a child through `Actor_AllocEffect`. A
failed allocation leaves the decremented timer in place.
Subtype 1 initializes the object itself as an active state-1
sprite. Higher subtypes skip initialization.

Both initialized sprites use the animation word from
`g_BurstEffectAnim` and the model word from `0x1F8002D8`, followed by
`Anim_ReloadCountdown`. State 1 calls `Obj_DispatchIfVisible` and
`Anim_Tick`, entering state 3 when the second call returns
nonzero. State 3 calls `Actor_FreeEffect`. State 2 returns.

On successful child allocation, a single call to `Rand`
supplies both the direction and distance. Bits 4–7 select the
same index in two signed halfword tables, with indices spaced
16 entries apart. Bit 0 selects a multiplier of 2048 when clear
or 4096 when set. The routine multiplies the entries from
`g_CosTable256` and `g_SinTable` by that multiplier and shifts
each signed product right by four to get the X and Y offsets.

The child starts with the parent's full 16.16 coordinates. X
and Z are copied through the coordinate pointers at `0x40`
and `0x44`, and Y is copied from inline word `0x14`.
Only X and Y receive the offsets.

## Type-`0x32` lifecycle in `Effect_UpdateBurstEmitter`

In state 0, subtype 0 uses the same odd frame-plus-slot check
as `Effect_UpdateRandomBurst`. On eligible updates it decrements the timer
at `0x20`. A result of −1 selects state 3. Otherwise it attempts
to allocate a child. A successful child enters state 1 and runs
`Effect_InitBurstEmitter` after positioning. Subtype 1 enters state 1 and
runs `Effect_InitBurstEmitter` on the original object. Higher subtypes
skip initialization.

State 1 calls `Obj_DispatchIfVisible(obj)`, then adds `0x200` to the
word at `0x64` if the halfword at `0xAC` is 1. It calls
`Anim_Tick(obj)` and selects state 3 on a nonzero result.
State 2 returns. State 3 calls `Actor_FreeEffect(obj)`.

### Type-`0x32` child placement

As in `Effect_UpdateRandomBurst`, the child copies the parent's 16.16
coordinates and uses bits 4–7 of the first random value to select
the signed X and Y table entries. The parent parameter at byte
`0xC` sets the scale and initial child variant.

| Parent parameter | Scale if random bit 0 is clear / set | Child variant at `0xAC` |
|---|---|---|
| 0 | 2048 / 4096 | 0 |
| 1 | 3072 / 6144 | Bit 0 from a second random call |
| 2 | 4096 / 8192 | 1 |
| 3 and above | 0 / 1 | Retains its previous value before initialization |

For parameters 0–2, variant 0 clears byte `0xA`. Variant 1
sets that byte to 1 and writes `0x1800` to word `0x64`.
The signed table products are shifted right by four before
being added to X and Y. Z is copied without an offset.

## Player-following sprite fades

`Effect_FollowPlayerFade` and `Effect_FollowPlayerFade60` select animation data, call
`Anim_ReloadCountdown`, and initialize the countdown in substate 0. Both
run substate 1 on that same call. Substate 1 advances animation,
decrements the countdown, and copies the player's byte 1.

| Routine | Initial countdown | Decremented timer above this threshold adds 8 to byte `0x6B` if below `0x7F` | Fade step from the threshold through zero |
|---|---|---|---|
| `Effect_FollowPlayerFade` | 180 | 60 | Subtract 2 from nonzero byte `0x6B`. |
| `Effect_FollowPlayerFade60` | 60 | 32 | Subtract 8 from nonzero byte `0x6B`. |

The arithmetic writes back to a byte without saturation. The
object advances to lifecycle state 2 and clears byte `0x6B`
only when the decremented timer is negative. On that update,
`Effect_FollowPlayerFade` also sets player byte 0 to 3 if `g_PlayerInvincTimer`
is positive or 1 otherwise, and sets `g_PlayerJewelAura` to 3.

Both update placement even on the expiry tick. They offset
player X by +4 when bit 0 of the player's `0x2E` is set,
or −4 when clear, subtract 8 from player Y, and copy player
Z. `Effect_FollowPlayerFade60` always writes the player's byte `0x0F`
minus one to the object's corresponding byte. `Effect_FollowPlayerFade`
uses plus one for variant 0, minus one for variant 1, and
keeps the existing byte for other variants.

## Common sprite initialization and animation

`Effect_InitFromTable7D2E8` selects a record from `g_EffectAnimSets` using
object byte 3. The record supplies halfword `0x1E`, an index
into `sp_TexSlots` for the word at `0x3C`, and a table of
animation pointers. Object byte `0x0C` indexes this animation
table. When byte 3 is 9, the routine uses record 0 and
animation entry 0. It calls `Anim_ReloadCountdown`, sets bytes
`0x0A`, `0x0D`, and `0x0F` to 13, `0x80`, and −7, clears
the rotation at `0x8C` and byte `0x6B`, sets bit 7 of byte
`0x1C`, and advances the lifecycle state in byte 4.

In substate 0, `Effect_StepFromTable7D2F0` uses the record and animation
indices from bytes 3 and `0x0C` directly. It calls
`Anim_ReloadCountdown`, copies player byte 1 and player byte
`0x0F` minus one to the corresponding object fields, and
sets byte `0x6B` to `0x40` when `g_PlayerOutfit` equals 3 or
`0x7F` otherwise. It advances byte 6 and returns. In substate 1
it calls `Anim_Tick`. A nonzero result or zero object
byte 1 after the call sets lifecycle state 2 and clears bytes
5 and 6.

## Switch tables

Five switch tables from `Obj_FollowParentOffset` through `Info2_DispatchStageObj` now belong to this module. Refresh existing generated files using the main split procedure in `README.md` before matching them.
