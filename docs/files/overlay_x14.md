# Overlay `x14`

Area overlay. Its own code is in `src/overlays/x14/x14.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80115BF0` | Run the object update. |
| `func_80117390` | Return immediately. |
| `func_8011EB94` | Play the sound selected by the current area. |
| `func_8011EBCC` | Play the sound selected by the current area using the second table. |

All other functions in this file are still `INCLUDE_ASM`.
