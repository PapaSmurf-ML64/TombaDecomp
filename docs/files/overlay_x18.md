# Overlay `x18`

Area overlay. Its own code is in `src/overlays/x18/x18.c` and `x18_event.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80115628` | Run the current callback and select exits in areas 1 and 2 from player coordinates and progress. Proposed name: `x18_AreaExits`. |
| `func_801158CC` | Resolve the second table offset in area 1. |
| `func_801158F8` | Initialize a sprite and subtract camera offsets from its saved position each frame. |
| `func_801164FC` | Spawn objects from a list of 28-byte records and assign the parent to type 0x32 objects. Proposed name: `x18_SpawnList1`. |
| `func_80116728` | Return immediately. |
| `func_80115EA8` | Change the animation and starting frame when the animation index changes. |
| `func_8011629C` | Run the secondary handler while the substate is zero. |
| `func_801162CC` | Load subtype configuration and close the object if its progress flag is unset. |
| `func_80116444` | Dispatch initialization, animation, state advance and removal. |
| `func_80116730` | Set the object's state to 3. |
| `func_8011673C` | Initialize the object, advance its state or release it. |
| `func_801167D4` | Spawn the second list of type-0x32 actors. Proposed name: `x18_SpawnList2`. |
| `func_80116A9C` | Change the animation using the second table. |
| `func_801169AC` | Initialize the task and set two progress flags, advance its closing state, or free it. |
| `func_801178DC` | Sequence messages 6, 8, 9 and 7, wait for two animations and restore facing. |
| `func_8011764C` | Run message 5 and restore facing and animation during cleanup. |
| `func_80119388` | Select an interaction from contact or a pending event. |
| `func_80119504` | Initialize subtype collision bounds, animation and layer. |
| `func_80115A40` | Initialize the sprite, then move it horizontally and wrap its position. Proposed name: `x18_ScrollSprite`. |
| `func_80118824` | Start the interaction and its helper, wait for the helper to finish, then restore the original facing. |
| `func_80117FD4` | Run the interaction and finish it once the helper or timer completes. |
| `func_80118264` | Run the interaction and choose the ending delay from the progress flag. |
| `func_80115BF0` | Advance the rotation phase when the object is in range. |
| `func_80115D20` | Update the paired objects and synchronize their rotation phases. |
| `func_80115F2C` | Select dialogue by variant, then restore player control and facing. |
| `func_80116B20` | Run messages 0 and 14 with a delay after each. |
| `func_80116F88` | Run messages 2 and 3, then wait before restoring the interaction. |
| `func_801172FC` | Select message 3 or 4 and run a timed event after message 4. |
| `func_8011852C` | Run message 12, trigger a timed event and restore facing and control. |
| `func_80118A8C` | Record six event flags and choose a message for the first missing one. Proposed name: `x18_PickMissingFlagMsg`. |
| `func_8011967C` | Initialize the object and dispatch interactions by substate. |

All local routines now match. In state 99 of `func_801178DC`, the cleanup
reads the previous animation after clearing the interaction flags and
before clearing `D_1F8001C6`. The scalar load in `x18RestoreAnimation`
keeps that order.

## Object lists

Both lists use `SpawnRecord`. In `func_801164FC`, checking the sentinel
before assigning the flag pointer and the constant, then advancing the
index in a `for` loop, reproduces the register allocation with ordinary
C locals.

`func_801164FC` reads the list at `D_8011986C` until the flags halfword
equals `0xFF`. Bit 7 selects type `0x1A` from `Actor_AllocType4`. The other
entries use type `0x32` from `Actor_AllocType2` and copy the animation fields
and parent pointer. The type `0x32` path checks `unkBA` outside the
allocation success test, so it can read through a null pointer if the
pool is exhausted. When `unkBA` is 1, the object goes to state 2 if
`D_8009C1A9` differs from 1 or the byte at offset `0x19F` from it is set.

`func_801167D4` reads the list at `D_801198A8`. Both branches spawn
type 0x32. Bit 7 chooses the allocator. Entries with that bit clear
copy animation fields and link to the parent. Failed allocations skip
the entry.

## Interaction selection

`func_80119388` prioritizes contact over pending events. On contact,
the progress flags select mode 1 through 7 or 9. Without contact,
the task consumes the pending event even when no mode changes.
Event 0x99 can select mode 8, while 8 and 0x66 through 0x6A can
select mode 10. Each mode change clears the substate.

## Dialogue completion

`func_8011764C` starts message 5 on contact and selects animation 4.
When the linked object reaches state 2 it requests release and moves
to cleanup. Substate 8 also enters cleanup on timer expiry. Cleanup
restores animation 1 and the original facing.


`func_80117FD4` and `func_80118264` start on contact in substate 0.
Both save the current facing, use the low bit of the contact byte as
the temporary facing, and select animation 4. They store the dialogue
helper in `unk90` and animate while waiting for its state to reach 2.

- `func_80117FD4` opens message 10. On helper completion it sets the
  helper's state to 3, selects animation 1, and enters cleanup
  substate 9.
- `func_80118264` opens message 11. On helper completion it sets the
  helper's state to 3 and selects animation 1. It enters substate 8
  with a timer of 4 updates, or 200 updates and a cue when
  `D_8009C190` is zero. Substate 8 enters cleanup when the
  decremented timer reaches zero or below.

Cleanup clears the interaction flags, restores the saved facing and
player state, and resets the object's contact and substates.

## Horizontal sprite wrap

`func_80115A40` selects sprite data from `D_8011BDFC[unkC]` in
state 0. In state 1 it submits the sprite through `ObjList3_Push`
before checking `unk5`. Substate 0 copies four pairs of table
values into object offsets `0xB4` through `0xD0`, clearing the
third halfword of each group, then leaves movement to substate 1.

Each moving update adds `0xC000` to the 16.16 X coordinate. When
the integer half exceeds 480, it resets that half to −120 and
keeps the fractional half. State 2 is idle and state 3 releases
the object through `Actor_FreeType3`.

## Switch tables

The first switch table, `jtbl_801151F8`, belongs to `x18.c`. The other
eight start at `jtbl_8011520C` and migrate with their routines in
`x18_event.c`. The separate file keeps the compiler's table alignment
relative to the start of the second group. Four labels inside these tables
come from shared area code and have explicit owners in `x18_syms.txt`.

## Function boundaries

There are 31 local routines. The return from `func_80115BF0` precedes
the independent entry `func_80115D20`. The second file starts with
`func_80115EA8`. See `overlays/x18_syms.txt` for explicit boundaries.
Refresh an older checkout with `python3 tools/sync_overlay_src.py x18`.
The table records where the former split interrupted each routine.

| Routine start | Former internal splits | Evidence |
|---|---|---|
| `func_801158CC` | `func_801158DC` | The area comparison and its delay slot belong to one routine with a shared return. |
| `func_80115BF0` | `func_80115C70`, `func_80115D0C` | The first split interrupts coordinate arithmetic. The second separates a flag load from its test. |
| `func_80116B20` | `func_80116C78` | The split separates argument setup from the helper call. |
| `func_80116F88` | `func_80116FFC`, `func_8011700C`, `func_801172E8` | The first two splits cross position-record setup. The last interrupts stack restoration. |
| `func_801172FC` | `func_80117390`, `func_801173FC` | The fragments continue interaction flag and table index setup, then return together. |
| `func_801178DC` | Sequence messages 6, 8, 9 and 7, wait for two animations and restore facing. |
| `func_8011764C` | `func_8011767C`, `func_80117790`, `func_801178B8` | The boundaries interrupt state dispatch, an unaligned load, and interaction cleanup. |
| `func_80115F2C` | `func_801160A0` | The opening fragment branches past the split. The continuation restores its stack frame. |
| `func_801167D4` | `func_80116814` | The opening fragment branches to a target in the continuation, which uses the saved object pointer and restores the frame. |
| `func_801178DC` | `func_80117C4C`, `func_80117C60` | The splits interrupt the animation table lookup and the branch that follows it. The last fragment contains the shared return. |
| `func_80119388` | `func_80119404` | A progress check branches into the continuation, which contains the return. |
| `func_8011967C` | `func_80119798` | The opening task dispatch jumps to the common return in the continuation. |
