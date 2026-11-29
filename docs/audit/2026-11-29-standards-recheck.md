# Standards re-audit (2026-11-29)

Re-ran the checks of `2026-11-29-standards.md` on `39e1bb7`, after the declaration fixes and the `Obj` merge. After the fixes below, `make` prints `build/SCUS_942.36: OK` and `make overlays` prints `OK` for all 25 overlays.

## Checked and passing

- **Every C body matches**: 678 C functions, all `MATCH` (apart from the known `func_80017E44` `cctest.py` false mismatch, `2026-11-28-verification-tooling.md`).
- **Purpose comments**: every C function has one directly above it.
- **NONMATCHING notes**: all single-line and directly above their `INCLUDE_ASM`.
- **Banned patterns**: no `//` comments, tabs, decompiler leftovers, `#pragma` or inline asm (the `__asm__` in `include/include_asm.h` is the `INCLUDE_ASM` mechanism).
- **Globals and return types**: no global declared with two types, no function with two return types.
- **Module pages**: every C function is listed on its page; no stale references to the removed headers or `PLAYER_AS`.
- **Tracked files**: nothing from `asm/`, `expected/`, the disc, the toolchain or the build.
- **Compiler warnings**: none.

## Fixed in this audit

- **Parameter types differed between declarations (RULES rule 5).** The first audit compared only return types. One prototype each in `include/functions.h` now: `func_800229FC`, `func_80022A24` (`s16 n`, `x00_common` had `s32`), `func_80022874`, `func_800224FC` (`u8, s16, s16, s16`, as defined; two files had `s32` x 4), `func_8004F24C` (`s16, s32`; dspsub2 had `s32, s32`), and `void *` object parameters for the asm-only `func_80018780`, `func_800188D0`, `func_80018D40`, `func_80018C40`, `func_8004C258`, `func_80025C14`, `func_80024AEC`. `func_80022A50` stays an unprototyped declaration because info2 calls it with no arguments (the object is still in `a0`); the header says so. `func_800188D0` and `func_80024AEC` now take `void *` and convert inside. Call sites that passed raw `u8 *` objects cast to `Obj *`; five casts to `u8 *` that only served the old prototype were removed.
- **Struct defined in two files (RULES rule 5).** `Frame8` (main_8001A774, main_80022C08) moved to `common.h`; `SBoxAttr` (info, info2) to `agentS_obj.h`; `D3Ctx` (dspsub, dspsub3) to the new `include/dspsub_ctx.h`.
- **Literal addresses (RULES rule 2).** The thread-slot loop bound `0x801FD950` is now `&THREAD_SLOTS[3]`, and the three bare `0x801FB000` arguments in main_80033964 use a commented `TEXLOAD_BUF` define.

## Left as is

- **`PoolObj`** (main_80016A18) stays a separate struct: the pool allocator clears the first words of a free slot (`s32 unk0..unkC`), a different view from `Obj`'s byte fields, used only there.
- **Lowercase "probably"** appears 57 times inside comment sentences. It still marks the inference; rule 6 asks for `Probably:` at the start of a guessed description, which new comments follow.
