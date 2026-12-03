# Overlay `x14`

Area overlay. Its own code is in `src/overlays/x14/x14.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_8011C384` | Choose the contact reaction and clear the script state before dispatch. |
| `func_8011C0B0` | Choose the scripted or normal reaction after contact. |
| `func_801168F0` | Initialize the sprite and update its animation and triggered substate. |
| `func_80119FEC` | Set the sprite bounds and animation, then update or release it. |
| `func_80116210` | Initialize and animate the sprite at its parent-relative offset. |
| `func_8011CC3C` | Check whether the point is inside the camera bounds. |
| `func_80115BF0` | Run the object update. |
| `func_80117390` | Return immediately. |
| `func_8011EB94` | Play the sound selected by the current area. |
| `func_8011EBCC` | Play the sound selected by the current area using the second table. |
| `func_8011C334` | Run the hit reaction and clear the scratch counter on overlap. |
| `func_8011BEE4` | Run the contact reaction and reset the second object on a hit. |
| `func_8011C1A8` | Trigger the nonzero-subtype object on contact and update the first object when allowed. |
| `func_80115FEC` | Spawn a child at the parent position with its substate and a lower draw priority. |
| `func_80115F60` | Spawn a type 0x15 child carrying the parent state and position. |
| `func_80118960` | Initialize, update, or release the object according to its state. |
| `func_8011BB50` | Start the hit reaction and orient the first object toward the second. |
| `func_8011781C` | Spawn a type-0x61 object near the camera position. |
| `func_8011C270` | Start the hit reaction and reset both objects’ substates. |
| `func_8011BC04` | Apply the hit reaction to the object selected by the second object’s subtype. |
| `func_801229DC` | Spawn a type-0x4B object eight units to the side of its parent. |
| `func_80116A60` | Set up the scaled sprite, activate it, or release it. |
| `func_80116B14` | Set up the subtype animation, update it, or release the sprite. |
| `func_80115C10` | Run the four movement update routines for the object. |

All other functions in this file are still `INCLUDE_ASM`.
