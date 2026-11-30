# Overlay `x11`

Area overlay. Its own code is in `src/overlays/x11/x11.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80118CB4` | Return immediately. |
| `func_80118E60` | Return immediately. |
| `func_80118E68` | Set the object's state to 3. |
| `func_80118E74` | Initialize the task, advance its closing state, or free it. |

All other functions in this file are still `INCLUDE_ASM`.
