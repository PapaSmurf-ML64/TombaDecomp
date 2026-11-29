# Overlay `x16`

Area overlay. Its own code is in `src/overlays/x16/x16.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_801161A8` | Return immediately. |
| `func_801164CC` | Return immediately. |
| `func_80116744` | Return immediately. |

All other functions in this file are still `INCLUDE_ASM`.
