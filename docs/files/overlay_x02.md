# Overlay `x02`

Area overlay. Its own code is in `src/overlays/x02/x02.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80115C70` | Return immediately. |
| `func_801166F0` | Check player overlap while the event is active and the player can interact. |
| `func_80116994` | Start the area transition on contact and advance its timed phases. |
| `func_8011703C` | Change the animation and starting frame when needed. |
| `func_80118340` | Start the subtype animation and advance once the event flag changes. |
| `func_801183D8` | Wait for the timer, then move vertically and signal the linked object. |
| `func_80118A60` | Spawn object 0x5F when the progress and event flags allow it. |
| `func_80118AD8` | Lock player control for the progress event, then restore it after the timer. |
| `func_80118C58` | Set the object's state to 3. |
| `func_80118C64` | Manage the progress object through spawning, updating, and removal. |
| `func_8011B944` | Set the object's state to 3. |
| `func_8011B950` | Dispatch initialization, update, state advance and release. |
| `func_80119268` | Spawn a type 0x31 object and offset its position using the frame counter. |
| `func_801184C8` | Advance the object through event flags, animation, and vertical motion. |

All other functions in this file are still `INCLUDE_ASM`.
