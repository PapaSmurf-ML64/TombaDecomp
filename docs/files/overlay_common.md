# Area-overlay common module (x00_common)

All 17 area overlays start with the same engine module (code 0x800E7764-0x80113D98).
The other 16 area overlays include `src/overlays/x00/x00_common.c` directly.
The progress table counts this common code once.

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

Session 2 (agent O, 2026-11-28) added ~65 more matches (see `git log`).
Split leftovers still truncated: func_800E9C34, func_800EB6D8, func_800EB728, func_800EC5B8.
NONMATCHING (notes in source): func_800ED87C, func_800ED7B4, func_800EDD9C,
func_800EDE44, func_800EDCA8, func_800FE3D4, func_8010DC68, func_8011068C,
func_8011070C, func_800FB4EC. Blocked by local rodata: func_800EEF64.

The overlay resplit converted header jump-table targets to labels where
there is no independent call, so many former case fragments now appear
inside the containing functions.

## Matching notes
- Player position reads must go through the D_800A5398 struct, not D_800A53A8
  scalars, or GCC hoists the loads.
- Spawn helpers (func_80113C20/CB8) need K&R definitions with `u8 id` and
  `s16 z` to get the original argument register order.
- `s32 x = p->h.i; p->h.i = flag ? x - 12 : x + 12;` gives the lh + delay-slot form.

## Matching notes (session 2)
- `D_8009B698` block: 0x2C = requested HUD/animation id, 0x2E = current id
  (0xFFFF = invalid), 0x8 = busy/flag byte, 0x20/0x28/0x2A shorts.
- Pad input `D_8009C9D8` is re-read for every test: use a `volatile u16 *pad`.
  Order of declaring `f` and `pad` changes register allocation.
- `func_800EDEBC`: the duplicated `sh` comes from storing 0x2C twice
  (an inlined func_800EDDDC body).
- Multi-way pad tests match when each leaf assigns `o->unk2E` directly
  (cross-jumping) rather than through a temporary.
- Many "x = tbl[i]; o->unk6 = N" pairs need the 0x8C store BEFORE the state
  store; a permutation search over statement order finds these quickly.
- Scratchpad words with no linker symbol (0x1F8001A4, 0x1F80027E) break the
  overlay link even though cctest matches; index `D_1F800000[]` instead.
- Byte-distance stepping functions (ED87C/ED7B4) and speed-from-input
  functions (1068C/1070C) keep extra register copies that GCC won't reproduce.

## Session 3 (2026-11-28)
Matched: func_800FB04C, func_800FB38C, func_80112708, func_800EAFC4, func_80104118,
func_800F5A44, func_80112D04, func_800ED4EC, func_800EFEBC, func_80104E34,
func_80112DDC, func_800EE3BC, func_80104028, func_800EAC50, func_800F198C,
func_8010C5D0, func_800FA5E0, func_800EB954, func_800F6188.
NONMATCHING: func_800EF6D4 (return value reg), func_8010E5A4 (inlined helper with
empty 0x10 frame), func_8010E678 (unkC1*4 recomputed in original).
- Pad reads can be written `*(volatile u16 *)&D_8009C9D8` inline (re-materialises the
  address after stores instead of hoisting it).
- `lhu` + `bltz` on a u16 field = `switch` (GCC keeps the sign test); 0-12/13 tables.
- A `switch` whose cases share bodies still needs separate identical bodies to get the
  original compare tree (func_800FA5E0).
- 12-byte x/y/z copies via lwl/lwr: copy a halfword-pair struct (`OvlPos16`).
- Empty extra 0x10 frame: unused `s32 unused[4]` local (func_80112DDC).
- D_8009BCC8 (stage+area) compared as one word: separate `extern s32 D_8009BCC8`.
- Statement-order permutation search (/tmp script) solved EAC50 and EB954.
- OvlObj gained unk1C, unk1E, unk2C, unk3C, unk5C, unk68, unkB8; OvlGameState unk7.
