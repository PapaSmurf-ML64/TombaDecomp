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

## Matching notes

- `func_80115330` remains in assembly. The best candidate differed in 73 of 114 words.
- `func_801161C8` needs its jump table migrated from the overlay data segment.
- Several stubs split live routines, including the boundaries at `func_80115274`, `func_801155A8`, `func_80115608`, `func_80115C70`, `func_80115D0C`, `func_801160A0` and `func_80116814`.
- In `func_80115E94`, a local pointer preserves the event flag address across the call. An explicit idle case in `func_8011697C` preserves the retail switch dispatch.
