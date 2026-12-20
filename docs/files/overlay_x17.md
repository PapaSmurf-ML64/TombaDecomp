# Overlay `x17`

The overlay shares [area code](overlay_common.md) with the other stages.
Its local files keep each group of switch tables aligned relative to
the start of its own object file.

| Source under `src/overlays/x17/` | First function | First switch table |
|---|---|---|
| `x17.c` | `func_8011546C` | `jtbl_801151F8` |
| `x17_score.c` | `func_801158DC` | `jtbl_8011522C` |
| `x17_event.c` | `func_80116068` | `jtbl_80115248` |
| `x17_spawn.c` | `func_80117C5C` | `jtbl_801152DC` |

Refresh existing generated files with `python3 tools/sync_overlay_src.py x17`.

## Matched functions

| Function | What it does |
|---|---|
| `func_8011546C` | Check area exits and scroll the camera through a scripted transition. Proposed name: `x17_AreaExits`. |
| `func_801158DC` | Animate the score digits and release the display slot. Proposed name: `x17_ScorePopupUpdate`. |
| `func_80115C70` | Reserve a display slot and prepare six decimal digits. Proposed name: `x17_ScorePopupInit`. |
| `func_80116068` | Select sprite settings for 14 subtypes and position the sprite relative to the camera. |
| `func_80116520` | Select the object's animation and starting frame. |
| `func_80116574` | Start an interaction on contact or process the pending event. |
| `func_8011685C` | Run interaction 0x26 or 0x23 and restore the actor and player. |
| `func_80116BB4` | Move left and switch player state after 60 updates. |
| `func_80116D3C` | Start a scripted interaction on contact and restore the actor and player afterward. |
| `func_80116FD4` | Dispatch the actor interactions and handle a 300-update player state change. |
| `func_801171EC` | Initialize the actor and check the release flag. |
| `func_80117364` | Dispatch actor initialization, update and release. |
| `func_8011740C` | Select an animation from the second table and set its starting frame. |
| `func_80117460` | Select an interaction by subtype and restore the facing afterward. |
| `func_80117680` | Return immediately. |
| `func_80117688` | Advance the animation or run the secondary state handler. |
| `func_801176D8` | Initialize the second actor type and choose its starting substate. |
| `func_8011784C` | Dispatch the second actor type through its lifecycle. |
| `func_8011792C` | Return immediately. |
| `func_80117934` | Shake the camera, switch player animations and move the player right. Proposed name: `x17_CameraShake`. |
| `func_80117BC4` | Set the object's state to 3. |
| `func_80117BD0` | Run the task update in state 1 and release in state 3. |
| `func_80117C5C` | Spawn actors and check whether linked actors should be released. |
| `func_80117E80` | Clear a byte in D_8009B698 when the player value is in range and the flag is clear. |
| `func_80117ED0` | Set the object's state to 3. |
| `func_80117EDC` | Initialize the object, apply its range check, advance or release it. |
| `func_80117FBC` | Spawn a list of actors and register type-0x32 actors in script slots. |
| `func_801181F0` | Coordinate player movement, movie playback and two actors’ interactions. |
| `func_80118A90` | Set the object's state to 3. |
| `func_80118A9C` | Manage the object list through initialization, update and release. |

All 30 local functions are matched.

## Area transitions

`func_8011546C` checks exits for areas 1 through 5. The first time
the area 1 camera depth exceeds 180, the task enters a scripted camera
move and sets `D_8009C369`. Later crossings request exit 1 directly.
In area 2 the exit depends on the player's horizontal range and depth.

## Sprite updates

`func_80116068` saves the initial X and Y before selecting the animation.
In area 5 it waits for `D_8009C159` to reach 0xFF. Subtypes 6 and 10
then switch animation before normal playback begins on the next update.
Other areas advance the animation immediately.

## Range check and task release

`func_80117E80` and the state-1 path of `func_80117EDC` clear byte
`0x1E` of `D_8009B698` when the player's unsigned horizontal
coordinate is in `[0x100, 0x190)` and `D_8009C33E` is zero.
`func_80117EDC` calls its initializer in state 0 before incrementing
the state byte.

The list task at `func_80118A9C` calls `func_80117FBC` first, then
sets state 3 if `D_8009C124 == 0xFF`. The check occurs after
initialization. State 1 calls the list update at `func_801181F0`.
Both tasks use state 2 to request release and call `func_8001891C`
on a state-3 update.

## Object list

`func_80117FBC` walks 28-byte records at `D_80118DA8` until the first
halfword equals 0xFF. Bit 7 selects type 0x1A. Otherwise it spawns
type 0x32, writes its pointer into `D_8009E640` at the record index,
and links it to the list task. A failed allocation skips only that entry.
When `D_8009C1A2` is set, type 0x32 subtypes 0 and 1 start at X 100
and 160 respectively with the flags at 0x2E cleared.

`func_801181F0` controls the actors in the first two script slots.
The sequence begins when `D_8009C1A2` is clear and `D_8009BCA2` is set.
After the player moves left and back, the task requests movie 12.
State 12 sets `D_8009C159` to 0xFF, enabling the area 5 sprite changes,
and falls through to state 13. Both actors move left together, then the
first moves another 16 units. The first actor starts interactions 0x20
and 0x23, followed by 0x26 and 0x27 for the second actor. State 99
restores the player and requests release of the list task.

## Scripted interaction

`func_80116D3C` starts on a nonzero contact byte and saves the flags
at 0x2E before selecting the new facing bit. It increments `D_8009C35F`
only when setting `D_8009C349` for the first time. When the linked
object reaches state 2, the actor resets its animation. The next
substate advances to 9 when the decremented timer is nonzero.
Substate 9 restores the flags and returns the player to state 1.

## Animation selection

`func_80116520` reads animations from `D_80118CE0` and
`func_8011740C` reads them from `D_80118CEC`. Both index the row
by object subtype and then index its animation array by the request.
They replace `unk24` with the selected base pointer on every call
before applying the signed frame offset via `func_80022A24`.
A repeated request therefore selects the requested frame from
the animation base again.

`func_80117688` advances animation through `func_80022A50` in
substate 0 and calls `func_80117460` in substate 1. Other
values of `unk5` leave the animation alone.

## Actor setup and interactions

`func_801171EC` and `func_801176D8` use 12-byte records starting at
`D_80118CD8` and `D_80118CE4`. The last word of each record points to
the animation table. The first routine requests release when `unkBA`
is zero and `D_8009C155` is 0xFF. The second starts in substate 1
when `D_8009C182` is nonzero.

`func_80116574` starts interaction 0x2C on contact. Otherwise it
consumes a pending event and selects mode 3 for event 60 when
`D_8009C172` is 1. `func_80116BB4` moves the actor left by two units
per update, continuing after the player changes state.

`func_80117460` starts interaction 0x23 for subtype 0 and 0x27 for
subtype 1. It waits for the linked object's state to reach 2, then
marks it for release and restores the actor on the following update.

`func_80117C5C` uses the same record format as `func_80117FBC`.
It reads the list at `D_80118D50` and links type 0x32 actors to
their parent. For actors with `unkBA` equal to one, it sets state 2
if `D_8009C1A9` differs from one or `D_8009C349` is nonzero.

## Digit display

`func_801158DC` updates each visible digit's upper and lower edges using
a separate velocity and acceleration for each. The seventh record follows
18 pairs of offsets, then waits 30 updates before the task releases the slot.

`func_80115C70` passes the value to `func_80029548` before checking
the eight slots at `D_800A3348` in descending index order. Each slot
has seven 20-byte records. The first six represent decimal digits.
The function suppresses leading zeros and staggers the visible
digits by four updates. The seventh record follows the last visible
digit in the delay sequence. The value also selects a palette row
using thresholds of 1,000, 10,000, 20,000 and 50,000.

## Function boundaries

The 30 local routines use the sizes in `overlays/x17_syms.txt`.
The table records where the former split interrupted each routine.

| Routine start | Former internal splits | Evidence |
|---|---|---|
| `func_80115C70` | `func_80115D0C` | Both early exits target the second fragment. |
| `func_80116068` | `func_801160A0` | State dispatch continues into the second fragment. |
| `func_80116574` | `func_80116814` | The second fragment completes an animation change and restores the frame. |
| `func_80116BB4` | `func_80116C78` | Substate dispatch targets the second fragment. |
| `func_801171EC` | `func_801172E8` | The second fragment completes the animation lookup and restores the frame. |
| `func_801176D8` | `func_80117790` | The second fragment continues the subtype lookup. |
| `func_8011784C` | `func_801178B8` | State 1 and the common return share the first fragment’s stack frame. |
| `func_80117364` | `func_80117390`, `func_801173FC` | The opening dispatch branches into the middle fragment. The final fragment finishes restoring the original frame. |
| `func_80117460` | `func_8011767C` | The return delay slot belongs to this routine. The next entry starts at `func_80117680`. |
| `func_80117BD0` | `func_80117C4C` | The state handler jumps to this fragment to restore the frame and return. |
| `func_8011546C` | `func_801155A8`, `func_80115608` | The first boundary falls in a jump delay slot. The same stack frame spans both boundaries. |
| `func_80116FD4` | `func_80116FFC`, `func_8011700C` | An indirect jump uses the first instruction at the second boundary as its delay slot. |
| `func_80117C5C` | `func_80117C60` | The prologue continues after the first instruction. |
