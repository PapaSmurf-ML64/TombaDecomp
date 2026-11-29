# Standards audit (2026-11-29)

Checked all source and docs at `97710d1` against the rules in `AGENTS.md`, `docs/RULES.md`, `docs/STYLE.md` and `docs/MATCHING.md`. After the fixes below, `make` prints `build/SCUS_942.36: OK` and `make overlays` prints `OK` for all 25 overlays.

## Checked and passing

- **Every C body matches.** `tools/cctest.py` on all 678 C functions: 677 `MATCH`. The other, `src/main_80016A18.c` `func_80017E44` (1/42 words), is the known `cctest.py` false mismatch on a signed `R_MIPS_LO16` addend (`2026-11-28-verification-tooling.md`); the linked image matches.
- **No forbidden files tracked**: no `asm/`, `expected/`, disc, binaries, toolchain or build output; no file over 1 MB; no assembly listings in docs or sources.
- **No banned patterns** in `src/`: no `//` comments, tabs, decompiler leftovers, `#pragma`, inline `asm` or `.word`.
- **No module page claims a function is matched while it is still `INCLUDE_ASM`.**
- **Every NONMATCHING note sits directly above its `INCLUDE_ASM`.**

## Fixed in this audit (no code-generation change)

- **Purpose comments (STYLE, Comments).** 44 C functions had none: 41 empty functions (now `/* Return immediately. */`), `func_80017EEC` (main_80016A18) and `func_800442FC` (main_8004117C). `func_80052350` (main_8004117C) had its comment separated by a blank line and an unmarked "probably"; moved and rewritten with `Probably:`.
- **Single-line NONMATCHING notes (RULES rule 7).** Joined the three two-line notes above `func_800509F4`, `func_80050AD0` and `func_80050BBC` in `src/main_8004117C.c`.
- **Literal addresses need a comment (RULES rule 2).** Commented the fixed buffers at 0x80124000 (`func_800EB218`, info3), 0x801FD800 (`THREAD_SLOTS`, main_80016A18) and 0x801FB000 / 0x801FBE00 (main_80033964).
- **Tricks need a reason (RULES rule 3).** Explained the `volatile` pad reads of `D_8009C9D8` at its declaration in `x00_common.c` (14 uses) and `info2.c` (1 use).
- **Module pages (audit checklist 4).** 137 matched functions were missing from their pages: added an "Other matched functions" table, built from the source comments, to `overlay_common.md` (75), `overlay_info2.md` (45), `overlay_optsub00.md` (6), `overlay_info.md` (5), `overlay_info3.md` (4) and `overlay_dspsub2.md` (2). Created pages for the 12 area overlays with C and no page (`overlay_x00`, `x01`, `x02`, `x03`, `x04`, `x05`, `x10`, `x11`, `x14`, `x16`, `x17`, `x18`).

## Open findings (need code-generation changes, not made)

RULES rule 5: one declaration per thing. Each conflict below was matched with its file's own type, so unifying them needs `cctest.py`, `make` and `make overlays` after each change, by a matching or tooling assignment.

- **Return type `void` where the function returns a value**: `func_8001FFE8` (void in main_80033964, main_8003CE18, main_8003FC18, main_8004117C, x00_common; s32 in main_8001A774, main_80022C08), `func_80020058` (void in x00_common), `func_800200EC` (void in x00_common), `func_80022E44` (s32 in main_8003CE18, void elsewhere), `func_80043AB0` (void in x00_common, s16 in main_8004117C), `func_800307AC` and `func_800307D4` (void in main_8002EBC4, object pointers elsewhere). Fix: shared prototypes in a header with the real return type.
- **Return width**: `func_8002293C`, `func_8002296C`, `func_8002299C`, `func_800229CC` (s16 in x00_common and info, s32 in main files), `func_8002331C` (s16 vs s32), `func_80022570` (u16 vs u32, already in `2026-11-28-code-and-documentation.md`). Fix: decide from the callees' own C and share one prototype.
- **Object allocator return types**: `func_80018248`, `func_80018354`, `func_800183E4`, `func_80018474`, `func_80018694` return `u8 *`, `void *`, `SObj *`, `OvlObj *` or `SpawnObj *` depending on the file. Fix: one shared object type, or `void *` in a shared prototype with casts at call sites.
- **Signedness of globals**: `D_1F80016A` (s16/u16), `D_1F800176`, `D_1F8001F4`, `D_800A53AE`, `D_8009C618` (s8/u8), `D_8009BCEC` (s32/u32), `D_1F8002C8`, `D_1F8002D8` (s32/u32). Fix: pick the type the majority of matched code needs; expect some functions to need a cast.
- **Width of globals**: `D_1F8001F8` (u16 in main_80032934, u8 in x00_common), `D_8009BCC8` (s32 in main_8002B704 and x00_common for packed stage/area compares, u16 elsewhere). Fix: `D_8009BCC8` belongs in the shared game-state struct (MATCHING.md, "Globals that live together"); check `D_1F8001F8` against both uses.
- **Struct-typed globals declared several ways**: `D_800A5398` (9 types, already in `2026-11-28-declarations-and-rodata.md`), `D_8009BCA0` (4), `D_1F8001D4` (4), `D_1F8001E0`, `D_1F800164`, `D_1F8000C0`, `D_800A5970`, `D_800A53D8`, `D_8007E6E4`, `D_8009E640`, `D_800B0770`, `D_800B078C`. Fix: shared headers per structure, starting with the player and game-state blocks.
