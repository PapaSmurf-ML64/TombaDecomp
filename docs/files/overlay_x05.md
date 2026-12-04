# Overlay `x05`

Area overlay. Its own code is in `src/overlays/x05/x05.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_801159E0` | Spawn a helper on trigger and restore saved flags when it finishes. |
| `func_80115E94` | Select a helper by the event flag and set the flag when it finishes. |
| `func_801163A0` | Load subtype configuration and start the selected animation. |
| `func_801164F4` | Dispatch object initialization, animation, state advance and removal. |
| `func_80116968` | Return immediately. |
| `func_80116970` | Set the object's state to 3. |
| `func_8011697C` | Spawn dependent objects, advance state or release the object. |

All other functions in this file are still `INCLUDE_ASM`.

## Contact helpers

`func_801159E0` and `func_80115E94` start a helper at the object's
position when contact is set. Both save `unk2E` at offset `0xBC`
and use the low contact bit as the temporary facing. The first
starts helper `0x33`. The second starts `0x65` while `D_8009C370`
is clear and `0x66` once it is set.

Both wait for the helper to reach state 2 before moving it to state 3
and restoring the saved facing. On the first completion of the second
handler, it calls `func_80029788(0x41, 1, 1)` before setting
`D_8009C370`. Both handlers clear the contact and interaction state.
They restore the player to state 1 only when `D_8009BCA0.unk7` is clear.

## Matching notes

- `func_80115330` remains in assembly. The best candidate differed in 73 of 114 words.
- `func_801161C8` needs its jump table migrated from the overlay data segment.
- Several stubs split live routines, including the boundaries at `func_80115274`, `func_801155A8`, `func_80115608`, `func_80115C70`, `func_80115D0C`, `func_801160A0` and `func_80116814`.
- In `func_80115E94`, a local pointer preserves the event flag address across the call. An explicit idle case in `func_8011697C` preserves the retail switch dispatch.
