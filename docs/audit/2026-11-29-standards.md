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

## Declaration conflicts (resolved 2026-11-29)

The RULES rule 5 findings above were fixed in commits `30bc199`..`f50f303` and the player-object commit after them. A rescan (type synonyms such as `short`/`s16` normalized, multi-name `extern` lines included) finds no function or global declared with two different types.

- **Functions**: one prototype each in `include/functions.h`. Definitions now return what callers use: `func_80022570` `u16`, the trig helpers `s16 (s16, s16)`, `func_800307AC`/`func_800307D4` return the spawned object (`void *`). Explicit casts at three call sites keep the original argument conversions (`func_80104028`, `func_8010C5D0`), and `func_800349DC` uses `s16` locals.
- **Globals**: one declaration each in `include/globals.h`, with casts at uses that need another view. Merged struct views: `STask` (thread slot, also replacing `ThreadSlot`), `GteMatrix`/`SViewCam` (scratchpad matrices), `GteSVec`, `SGameState` (game-state block), and `SVec2` in `common.h`. A hard-coded `0x1F8001D4` access in `main_8001A774` now uses the symbol.
- **Player object** `D_800A5398`: one `u8[0x178]` declaration; files read it through their own struct with `#define PLAYER PLAYER_AS(type)`.

**Object structs merged.** The game-object views (`ObjA`, `ScriptObj`, `OvlObj`, `SObj`, `SPlayer`, `Unk800A5398`, `GoverObj`, `Actor`, `ItemObj`, `ItemInitObj`, `SpawnObj`) are now one `Obj` in `include/obj.h`, with `Fix32` positions; `D_800A5398` is `extern Obj` and the `PLAYER_AS` views are gone. Uses moved to the shared fields (`x.w` / `x.h.i`, `unk40->h.i`, `unk69`, `unk6C`..`unk72`), and where a file needs the other signedness of a field it reads through an explicit view (`*(s16 *)&o->unk2E` in main_8002EBC4, `unkB4`/`unkB6` in three x00_common functions). The 0xA0 word (`model` in gover) is read through a cast because the bytes `unkA2`/`unkA3` share it. `agentA_obj.h` and `agentO_obj.h` became empty and were removed.

Every C function still prints `MATCH` (678, with the known `func_80017E44` false mismatch); `make` and `make overlays` pass.
