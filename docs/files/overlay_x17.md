# Overlay `x17`

Area overlay. Its own code is in `src/overlays/x17/x17.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80116520` | Select the object's animation and starting frame. |
| `func_8011740C` | Select an animation from the second table and set its starting frame. |
| `func_80117688` | Advance the animation or run the secondary state handler. |
| `func_8011792C` | Return immediately. |
| `func_80117BC4` | Set the object's state to 3. |
| `func_80117E80` | Clear a byte in D_8009B698 when the player value is in range and the flag is clear. |
| `func_80117ED0` | Set the object's state to 3. |
| `func_80117EDC` | Initialize the object, apply its range check, advance or release it. |
| `func_80118A90` | Set the object's state to 3. |
| `func_80118A9C` | Manage the object list through initialization, update and release. |

All other functions in this file are still `INCLUDE_ASM`.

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

## Matching notes

- `func_80117FBC` remains in assembly. The best spawn-loop candidate differed in 100 of 141 words.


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

## Confirmed assembly splits

| Routine start | Internal splits | Evidence |
|---|---|---|
| `func_80117364` | `func_80117390`, `func_801173FC` | The opening dispatch branches into the middle fragment. The final fragment finishes restoring the original frame. |
| `func_80117460` | `func_8011767C` | The fragment begins in the preceding return's delay slot and includes a second return path. |
| `func_80117BD0` | `func_80117C4C` | The state handler jumps to this fragment to restore the frame and return. |

Two other boundaries fall in jump delay slots. The jump at the
end of `func_8011546C` continues through the first instruction of
`func_801155A8`. The indirect jump at the end of `func_80116FFC`
likewise uses the first instruction at `func_8011700C` as its delay
slot.
