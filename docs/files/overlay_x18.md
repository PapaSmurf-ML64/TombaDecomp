# Overlay `x18`

Area overlay. Its own code is in `src/overlays/x18/x18.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_8011629C` | Call `func_80115F2C` when the object substate is zero. |
| `func_80116728` | Return immediately. |
| `func_80116730` | Set the object state to 3. |

All other functions in this file are still `INCLUDE_ASM`.
