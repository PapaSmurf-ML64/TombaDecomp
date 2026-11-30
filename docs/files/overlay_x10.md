# Overlay `x10`

Area overlay. Its own code is in `src/overlays/x10/x10.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80115E38` | Run the object update. |
| `func_801173FC` | Return immediately. |
| `func_80119528` | Return immediately. |
| `func_80119530` | Position the object relative to its parent. |
| `func_8011D208` | Set the event flag when the object-pair check succeeds. |
| `func_8011D23C` | Run the object-pair handler. |
| `func_801203D4` | Clear the scratch counter when the object-pair check succeeds. |
| `func_80120708` | Return immediately. |
| `func_80121390` | Copy the parent’s low rotation byte into the object. |
| `func_80121E4C` | Copy the parent’s low rotation byte into the object. |
| `func_8012C4DC` | Run the update for subtype 0 in area 0. |
| `func_8012C8E4` | Return immediately. |
| `func_8012C8EC` | Set the object state to 3. |
| `func_8012C990` | Return immediately. |
| `func_8012CB6C` | Set the object state to 3. |
| `func_8012D7A8` | Set the object state to 3. |
| `func_8012DCF4` | Set the object state to 3. |
| `func_8012DE84` | Advance the state and clear both substates. |
| `func_8012DE9C` | Enter substate 1 when the progress flag is clear. |
| `func_8012E058` | Set the object state to 3. |
| `func_8012E1EC` | Return immediately. |
| `func_8012E1F4` | Set the object state to 3. |

All other functions in this file are still `INCLUDE_ASM`.
