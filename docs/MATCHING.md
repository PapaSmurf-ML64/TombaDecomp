# Matching notes

Toolchain: GCC 2.7.2 `cc1 -O2 -G0`, maspsx `--aspsx-version=2.56`.
Use `python3 tools/cctest.py src/<file>.c <func>` to compare instructions.
The comparison checks relocation targets it can resolve and reads only
`.text`. Use `make` and `make overlays` to verify linked addresses, jump
tables and other data.
The shared decompilation checkout uses `tools/commit_verified.sh "message" <files>`.
For audit commits, follow `AGENTS.md`.

## Techniques

- Scratchpad globals (0x1F800xxx) are `extern` variables named `D_1F800XXX`,
  not pointer casts.
- Storing `0xFFFF` via `ori` means an unsigned short target; `addiu -1` means
  signed.
- Some tables are literal-address casts (e.g. thread slots at 0x801FD800);
  GCC refolds them into `%hi/%lo`-looking accesses after calls.

## Techniques found by agents (2026-11-28)

- Writing primitives through a struct pointer (e.g. a TILE struct) instead of
  `*(s16 *)(p + N)` lets GCC 2.7 move a later global load above the stores.
- If a caller sign-extends s16 arguments before a call, define the callee in
  K&R style and cast the call arguments with `(s16)`.
- Reusing a parameter as a temporary reproduces values kept in the argument
  register.
- Splitting arithmetic into separate statements (`x *= 4; x += y * 4;`) stops
  GCC folding it into `(x + y) * 4`.
- `u8 *p = &D_x; ... f(p);` gives the early `lui/addiu` of a global's address.
- A wrong stack frame size can need an unused local array (func_8004C1E4 needed
  0x60 bytes).
- Some splat function boundaries are wrong (asm stops mid-function, e.g.
  func_80042FE4, func_800429EC); fix the split before attempting those.

## Globals that live together must be one struct (agent C, 2026-11-28)

Neighbouring globals that the original accesses as one block must be declared
as fields of a single struct, not as separate scalar externs. With separate
externs GCC 2.7.2 assumes stores to them can't alias reads through a struct
pointer and reorders them; the original never does. Known blocks:
`D_8009BCA0` (game state: BCA4, BCAA, BCC8 stage, BCCA area, BCD4, BCD8, ...)
and `D_800A5398` (player object). This alone fixed ~10 functions.

More small tricks:
- `(&ctx->stack[0] + ctx->sp)` instead of `ctx->stack[ctx->sp]` flips the
  `addu` operand order.
- Compare chains need `if (t == A) X; else if (t == B) X;` because `||` becomes
  a range check.
- Byte-copy loops: an index counter gives signed `slt`; comparing pointers
  gives `sltu`.
- Early-return functions: `if (ok) { ...; return 1; } return 0;`.
- Read through `u32 v = *p` instead of `u8 v` to avoid a redundant `andi`.
- Inlined helpers must be written out in full inside the caller.
- For functions with switch jump tables or rodata initializers, check the
  file’s rodata ownership before moving the function to C.

## Rodata ownership (2026-11-28)

`migrate_rodata_to_functions` is on. These files own their rodata as
`.rodata` subsegments, so switches and function-local constants can be
decompiled there. The linked section ranges, with exclusive ends, are
`main_8003B860` (0x800137A8–0x80013964),
`main_8003CE18` (0x80013964–0x80013AA0),
`main_8003FC18` (0x80013AA0–0x80013B04), and
`main_8004117C` (0x80013B04–0x80014C8C). Their jump tables live at the top
of each function’s assembly stub. GCC 2.7.2 emits tables in `.rdata` with `.align 3`;
maspsx renames that to `.rodata`.

Other files still share `asm/data/800.rodata.s` / `548C.rodata.s`. Giving
main_80057C74 its range (0x80014DD4-0x8001573C) fails to link: rodata used by
several functions in a file isn't migrated, and splat only emits
INCLUDE_RODATA stubs when it generates a new C file. Converting such a file
needs those INCLUDE_RODATA lines added by hand, in address order.

## Switches and jump tables (agent C2, 2026-11-28)

Jump tables emitted from C now link byte-for-byte in files that own their
rodata (see "Rodata ownership").
- Case bodies are emitted in source order: order them by the asm label order,
  not the jump-table order.
- `slti x,3; bltz x` on an unsigned field is a `switch` whose cases 0-2 share
  one body, not an `if`.
- GCC merges identical case bodies/tails; when the original keeps them
  separate, that function is usually a NONMATCHING candidate.
- Read-modify-write on a global wants a pointer temp: `u32 *p = &G; *p |= x;`.
- Structs passed by value matched with locals declared in reverse order.
- A 2-byte-aligned struct of halfword pairs makes struct copies use lwl/lwr.

## Jump-table alignment reveals file boundaries (2026-11-28)

GCC emits `.align 3` before each jump table, and both PsyQ's assembler and
GNU as pad relative to the start of the object's `.rodata`; the linker then
sets the input-section alignment to two bytes with `SUBALIGN(2)`; the
current rodata objects still begin at word-aligned addresses. So a
decompiled switch whose table lands 4 bytes off within our provisional file
means the original source file started somewhere else: an object boundary
lies between the file's first table and that one. Rewriting `.align 3` to
`.align 2` was tried and breaks other matched switches, so don't.
Example: func_80050BBC, func_800509F4, func_80050AD0 in main_8004117C match
in code but pad by 4 bytes; main_8004117C needs splitting into its real
files (its rodata chunk starts at 0x80013B04).

Other tricks (support-overlay agent):
- A switch on {0,1} compiling to `beq 1; slti 2; beqz; bnez` needs an extra
  empty `case 2: break;`.
- `lui/addiu &field` followed by base = field - 0x22 comes from taking a
  pointer to the field first and using `&struct` later.

## Struct-vs-scalar aliasing (agent A, 2026-11-28)

GCC 2.7.2's MEM_IN_STRUCT heuristic treats a store through a struct field
and a load of a plain scalar global as non-aliasing, so the scheduler hoists
the global load (often a scratchpad D_1F80xxxx) above the store. If the
original keeps the load after a store, write that store as a cast
(`*(s16 *)((u8 *)o + 0x1E) = x;`) instead of `o->unk1E = x;`. Conversely,
loading a global into a temp before a run of struct stores lets it hoist.

## Statement-order search (2026-11-28)

`python3 tools/permute_order.py src/<file>.c <func>` hill-climbs over swaps of
adjacent simple statements, scoring each with cctest, and reports the best
order (add `--write` to apply an exact MATCH). It cracks many store-order and
scheduling mismatches. Swapped statements must be independent; review the
result, and the full verifier still decides.
