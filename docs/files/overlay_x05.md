# Overlay `x05`

Area overlay. Its own code is in `src/overlays/x05/x05.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80115234` | Dispatch the area update and advance at the camera threshold. Proposed name: `x05_AreaUpdate`. |
| `func_80115330` | Initialize the subtype animation and update its position relative to the camera. |
| `func_801154F8` | Initialize the object at a progress count of six or more, then animate it. |
| `func_80115604` | Choose a contact helper and run the follow-up animation or release the player. |
| `func_801159E0` | Spawn a helper on trigger and restore saved flags when it finishes. |
| `func_80115B40` | Choose one of three contact helpers by mode and progress. |
| `func_80115CDC` | Choose one of four contact helpers by mode and progress. |
| `func_80115E94` | Select a helper by the event flag and set the flag when it finishes. |
| `func_80116048` | Run helper `0x62` and conditionally play a cue on completion. |
| `func_801161C8` | Dispatch by mode and run the contact sequence directly for mode 3. |
| `func_801163A0` | Load subtype configuration and start the selected animation. |
| `func_801164F4` | Dispatch object initialization, animation, state advance and removal. Proposed name: `x05_ObjLifecycle`. |
| `func_8011659C` | Spawn a record list and two additional contact objects. |
| `func_80116968` | Return immediately. |
| `func_80116970` | Set the object's state to 3. |
| `func_8011697C` | Spawn dependent objects, advance state or release the object. |

All 16 functions match. Both jump tables now belong to x05 rodata. Refresh generated inputs with `python3 tools/sync_overlay_src.py x05`.

## Contact helpers

`func_801159E0` and `func_80115E94` start a helper at the object's
position when contact is set. Both save `unk2E` at offset `0xBC`
and use the low contact bit as the temporary facing. The first
starts helper `0x33`. The second starts `0x65` while `D_8009C370`
is clear and `0x66` once it is set.

Both wait for the helper to reach state 2 before moving it to state 3
and restoring the saved facing. On the first completion of the second
handler, it calls `Inventory_Add(0x41, 1, 1)` before setting
`D_8009C370`. Both handlers clear the contact and interaction state.
They restore the player to state 1 only when `g_GameState.unk7` is clear.

`func_80116048` follows
the same contact lifecycle with helper `0x62`. When the helper
reaches state 2, the routine marks it for release by setting its
state to 3. If `D_8009C17F` is clear, it calls
`Audio_StartUncachedEntry(0x73, 0, 0)` before clearing the interaction state.

## Subtype setup and task release

`func_801163A0` takes bounds and model selection from the
`D_80116A14` row indexed by `unk3`. It takes the animation from
the same row using `unkB4` and initializes its first frame through
`Anim_ReloadCountdown`. It sets bit 7 of `unk1C`, clears `unk8C`,
`unkD`, and `unkF`, and advances the object state.

`func_801164F4` uses that setup in state 0. Its active state calls
`Obj_DispatchIfVisible` before `func_801161C8`, and state 3 releases the
object through `Actor_FreeType2`. The dependent-object task,
`func_8011697C`, calls the initializer `func_8011659C`
in state 0, leaves state 1 idle, and releases through
`ObjPool10_Free` in state 3. Both use state 2 to advance to state 3.

## Dependent object initialization

`func_8011659C` uses `D_8009C255` to select a record list from
`D_80116E18`. Each record is `0x1C` bytes. A first halfword of
`0xFF` ends the list. The initializer skips a record whose halfword
at `0x0E` equals 3 when `D_8009C442` is clear.

A set bit `0x80` in the first halfword selects `Actor_AllocType4` and
object type `0x1A`. The other records use `Actor_AllocType2` and type
`0x32`, copy the update selector at record offset `0x0E` to object
offset `0xBA`, and store the owner pointer at `0x90`. Both object
types get their position and facing from the record. A failed
allocation skips that record and continues with the next one.

After the list, the initializer attempts two more type `0x32`
allocations with fixed placements. The first uses update selector 5
and starts in state 2 if `D_8009C146` is clear. The second uses
selector 6 and starts in state 2 if `D_8009C174` is clear or
`D_8009C370` is set. For both fixed objects and type `0x32` objects
from the list, bit `0x10` of `D_8009C62B` adds 2 to object byte
`0x03` and subtracts 12 from integer Y.

## Subtype update dispatch

`func_801161C8` reads the unsigned halfword at object offset `0xBA`
and uses values 0 through 6 to index `jtbl_80115218`.

| Value | Update |
|---|---|
| 0 | Call `func_80115604`. |
| 1 | Call `func_80115B40`. |
| 2 | Call `func_80115CDC`. |
| 3 | Run the contact sequence below. |
| 4 | Return. |
| 5 | Call `func_80116048`. |
| 6 | Call `func_80115E94`. |
| 7 or above | Return. |

Value 3 runs the same contact sequence as `func_801159E0`.
Nonzero contact starts helper `0x33`, sets `D_8009C618` to 2,
and puts the player in state 5. The object waits for the helper
in step 1, then restores the facing and clears its contact and step.

## Matching notes

- In `func_80115604`, the shared exit labels preserve the common facing store. Step 6 reads the saved flags before clearing `D_1F8001C6`. In mode 2, missing either progress flag leaves step 0 active even though contact still locks the player.

- In `func_80115330`, writing the integer X half through a scalar pointer keeps the camera Y read after the X update.
- In `func_80115E94`, a local pointer preserves the event flag address across the call. An explicit idle case in `func_8011697C` preserves the retail switch dispatch.

## Function boundaries

The 16 local routines use the sizes in `overlays/x05_syms.txt`.
Refresh an older checkout with `python3 tools/sync_overlay_src.py x05`.
The table records where the former split interrupted each routine.

| Routine start | Former internal split | Evidence |
|---|---|---|
| `func_80115B40` | `func_80115C70` | The continuation updates the object state and returns through the frame set up by the first fragment. |
| `func_80115CDC` | `func_80115D0C` | Branches within the first fragment reach the continuation, which uses the saved object pointer and restores the frame. |
| `func_80116048` | `func_801160A0` | The split interrupts construction of a local position record. The latter fragment contains the shared return. |
| `func_8011659C` | `func_80116814` | The continuation finishes object initialization and restores the first fragment's frame. |
| `func_80115234` | `func_80115274` | The continuation consumes the preceding fragment's state comparison value and restores its frame. |
| `func_801154F8` | `func_801155A8` | The split interrupts object field setup. The second fragment continues with the saved object pointer and returns through the same frame. |
| `func_80115604` | `func_80115608`, `func_801158DC` | The first entry only allocates the frame. The next saves registers into it, and the last completes a pending global store before reaching the return. |
