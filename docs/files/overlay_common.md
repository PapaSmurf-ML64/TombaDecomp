# Area-overlay common module (x00_common)

All 17 area overlays start with the same engine module (code 0x800E7764-0x80113D98).
Work happens in `src/overlays/x00/x00_common.c`; matches are copied to the others.

## Structures / globals
- `OvlObj` (include/agentO_obj.h): actor view. 0x06 sub-state, 0x0A state,
  0x10/0x14/0x18 x/y/z as `Fix32` (16.16, `.h.i` = integer half), 0x20 timer,
  0x24 anim pointer, 0x2E flags (bit0 = facing), 0x40/0x44 point at an x coordinate,
  0x80/0x82 velocity (8.8), 0xB0/0xB2 table indices.
- `OvlGameState` = D_8009BCA0 (0xC/0xE probably wind/scroll, 0x21 spawn counter).
- Player D_800A5398 accessed as an `OvlObj` (needed for matching scheduling).
- D_8009B698: pointer to a u8 block (HUD/status?), fields 0x2, 0x8, 0xE, 0x2C.

## Function status
Matched: func_800EDC80, func_800ED788, func_800EE7C0, func_800F41C8, func_800F41FC,
func_800FA3F4, func_800FA774, func_80111C40, func_801139AC, func_8010254C,
func_80110DA0, func_800F73FC, func_80113C20, func_80113CB8, func_80108C70,
func_800EDB40 (plus func_800ECF6C, func_80113010 earlier).

Many tiny "functions" (func_800EEB44.., func_800EB3A0.., func_800E9308..,
func_800E9CB8..) are splat mis-splits: jump-table case fragments of a larger
function. They cannot be decompiled until the split is fixed.

## Matching notes
- Player position reads must go through the D_800A5398 struct, not D_800A53A8
  scalars, or GCC hoists the loads.
- Spawn helpers (func_80113C20/CB8) need K&R definitions with `u8 id` and
  `s16 z` to get the original argument register order.
- `s32 x = p->h.i; p->h.i = flag ? x - 12 : x + 12;` gives the lh + delay-slot form.
