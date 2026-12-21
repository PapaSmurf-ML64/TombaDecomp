# Matching brief

How to turn an `INCLUDE_ASM` function into matching C, from picking it to the report. Toolchain: GCC 2.7.2 `cc1 -O2 -G0`, maspsx `--aspsx-version=2.56`, PsyQ 3.7 libraries. Rules for what may be committed: [RULES.md](RULES.md).

For clean-room matches of identified retail PsyQ objects, also read [PsyQ matching](files/psyq.md). Use the same gate and report library progress separately.

## 1. What a match is, and the gate

A function is matched when all of these hold, run by you on the current tree:

| Check | Must print |
|---|---|
| `python3 tools/cctest.py src/<file>.c <func>` | `MATCH` |
| `make` | `build/SCUS_942.36: OK` |
| `make overlays` | `OK` for every overlay (25 today) |

`cctest.py` compiles one function and compares its instructions and resolvable relocation targets with splat's assembly. It checks that the compiler emitted the requested function before the assembler can fill in an `INCLUDE_ASM` stub. If it reports no compiler definition, check the source file and confirm your replacement is active. It reads only `.text`, so it can't see a wrong jump table, rodata constant or linked address: the two `make` checks are the verdict. "It looks the same" counts for nothing.

**Final check** before you report or hand over: `cctest.py` on every function you changed, then `make` and `make overlays`. If the build was already failing before your change, report the exact error and the base commit instead of claiming anything.

## 2. Tools

All run from the repository root.

| Step | Command | Gives |
|---|---|---|
| compare | `python3 tools/cctest.py src/<file>.c <func>` | `MATCH`, or how many words differ. For overlays it prefers the assembly of the same overlay, since overlays reuse addresses. |
| permute | `python3 tools/permute_order.py src/<file>.c <func> [--write]` | Searches orders of simple adjacent statements for scheduling near-misses. Review any result: reordering is safe only for independent statements. |
| read | `asm/nonmatchings/<file>/<func>.s`, `asm/overlays/<ovl>/nonmatchings/<file>/<func>.s` | Retail assembly. Local only: never copy it anywhere. |
| find | `grep -rn func_XXXXXXXX src asm` | Callers, callees, and whether they are C yet. |
| build | `make`, `make overlays` | Whole-image checksums (the gate). |
| progress | `python3 tools/progress.py` | US game, executable, overlay and library totals as in the README. Use `--main` for the executable alone. |
| commit (coordinator) | `tools/commit_verified.sh "message" FILE...` | Builds HEAD plus the files in a private copy, regenerates the README block, commits. See [INTEGRATION.md](INTEGRATION.md). |

## 3. One function, start to finish

Deepest callees first: a caller is easier once its callees are C and their prototypes are known.

1. **Pick** within your assignment: look-alikes of functions already matched (overlays often repeat a main-executable or another overlay's function with different globals, for example info3 `func_800ED48C` and info2 `func_800EDAC8`); then small leaf functions; then near-misses with a NONMATCHING note.
2. **Read** the assembly and the neighbouring C in the same file. Note argument registers, what survives across calls, the stack frame size, and which globals are reached through one base register (a sign they are one struct, section 5).
3. **Write C** in place of the `INCLUDE_ASM` line, with a one-line purpose comment above it. Use the file's existing types, shared headers, and `func_`/`D_` names from `symbol_addrs.txt`.
4. **Compare** with `cctest.py`. Iterate: types and signedness first, then struct layout, then statement order and temporaries (section 5).
5. **Build** with `make` and `make overlays` once it prints `MATCH`. A new symbol that splat's assembly never referenced may need splat re-run by the coordinator before the link finds it.
6. **Record** the function's row in `docs/files/<file>.md`.

## 4. Declarations, names and types

* Reuse existing declarations. Prototypes for functions used by more than one file live in `include/functions.h`, shared globals and their structs in `include/globals.h`; both come in through `common.h`. Two files declaring the same thing differently is a bug ([RULES.md](RULES.md), rule 5).
* If a file needs a different view of a shared global, cast at the use (`(Foo *)D_x`, `*(s32 *)&D_8009BCC8`) rather than redeclaring it; casts don't change the generated code. Game objects, including the player `D_800A5398`, are one struct, `Obj` in `include/obj.h`; a file that needs a field with the other signedness reads it through an explicit view (`*(s16 *)&o->unk2E`).
* Explicit casts at a call site reproduce argument conversions that a different local prototype used to give (for example `(u8)` before a trig helper's `s16` angle).
* Keep splat names (`func_`, `D_`, `jtbl_`); put meanings in comments. Unknown fields stay `unkXX` with their offset.
* A symbol your C needs is added to `symbol_addrs.txt` with its size (`// size:0x18`) if it is missing.

## 5. Techniques

- 2026-12-14 (M1). In `optsub00` function `func_800E73C0`, putting the sprite code assignment in a single-pass `do { ... } while (0)` keeps its load ahead of the packet length store. This matched without binding the local to a register.

- Scratchpad globals (0x1F800xxx) are `extern` variables named `D_1F800XXX`,
  not pointer casts.
- Storing `0xFFFF` via `ori` means an unsigned short target; `addiu -1` means
  signed.
- Some tables are literal-address casts (e.g. thread slots at 0x801FD800);
  GCC refolds them into `%hi/%lo`-looking accesses after calls.

### Techniques found by agents (2026-11-28)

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

### Globals that live together must be one struct (agent C, 2026-11-28)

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
- Prefer writing inlined logic directly in the caller. If repeated logic needs a shared helper, try an ordinary function first. Use plain `inline` sparingly and never force inlining.
- For functions with switch jump tables or rodata initializers, check the
  file’s rodata ownership before moving the function to C.

### Rodata ownership (2026-11-28)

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

### Switches and jump tables (agent C2, 2026-11-28)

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

### Jump-table alignment reveals file boundaries (2026-11-28)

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

### Struct-vs-scalar aliasing (agent A, 2026-11-28)

GCC 2.7.2's MEM_IN_STRUCT heuristic treats a store through a struct field
and a load of a plain scalar global as non-aliasing, so the scheduler hoists
the global load (often a scratchpad D_1F80xxxx) above the store. If the
original keeps the load after a store, write that store as a cast
(`*(s16 *)((u8 *)o + 0x1E) = x;`) instead of `o->unk1E = x;`. Conversely,
loading a global into a temp before a run of struct stores lets it hoist.

### Statement-order search (2026-11-28)

`python3 tools/permute_order.py src/<file>.c <func>` hill-climbs over swaps of
adjacent simple statements, scoring each with cctest, and reports the best
order (add `--write` to apply an exact MATCH). It cracks many store-order and
scheduling mismatches. Swapped statements must be independent; review the
result, and the full verifier still decides.

### Techniques found by workers W1-W3 (2026-12-14)

From the dspsub, x09 and info2 work:
- **Odd-length jump tables end a file.** Each table is 8-aligned from its
  object's rodata start, so where the tables sit back to back, one with an
  odd word count must be its file's last table, and the table after it
  starts a new file. This found eight files inside one provisional info2 file.
- **Global struct fields and hoisting.** A field access on a global struct
  loads the struct's address into a register, and loop optimisation may
  hoist it. An `lui/addiu` base hoisted out of a loop, with sibling fields at
  small offsets, means the original declared a struct starting at that
  address. Accessing it through a cast pointer at that address,
  `((T *)&D_x)->field`, reproduces the hoist.
- **Global flags as game-state bytes.** A flag whose address the original
  loads once and reuses is a field of `D_8009BCA0`: read or write it as a
  byte at its game-state offset rather than as its own `D_` extern.
- **Prototypes for `s16` returns.** Calling an `INCLUDE_ASM` function that
  returns `s16` needs an explicit `s16` prototype; with an implicit-int
  declaration the caller drops the shift that tests the result.
- **Shifts and multiplies differ.** On an `s16`, `x << 3` and `x * 8` give
  different shift sequences.
- **Reloading a global pointer.** When the original reloads a global pointer
  partway through a run of stores, a second local initialized from the same
  global after the first store reproduces the reload.
- **Operand order in `&`.** The order of the two globals in `a & b` picks
  which one is loaded first.
- **Conditional arguments.** `f(c ? A : B)` gives the original's "default in
  the delay slot, then override" form; separate `if`/`else` calls get
  cross-jumped with other cases' calls.
- **Branch sense.** Putting the special case in the fallthrough, the "not
  equal" branch first, or testing the negated condition fixes the branch
  polarity and block order.
- **Search loops and the frame.** A `while` search loop with `break` can leave
  16 bytes of unused stack frame; a `goto` loop that loads its invariants
  first gives the right frame.
- **Unsigned loads and compares.** Use `(u16)` or `(u32)` casts wherever the
  original loads or compares unsigned (`lhu`, `sltu`).
- **Uninitialized locals.** When the original reads a local it never set,
  leave it unset in the C too, with a comment.

### Local register bindings (C1, 2026-12-14)

Try the correct field widths, lifetimes and expression order first. If only
register allocation still differs, a GCC local register binding can keep a
C variable in the required register. See `func_80022F6C` for an example.
Explain the specific allocation difference in a short comment. Keep the
computation in C and check the lifetime across calls. Recheck the function,
affected callers and the complete build. The attempt limit still applies.

### Load order and signed arithmetic (M1, M5, M6, 2026-12-14)

- **Sorting a local pointer array.** In info2 `func_800EC588`, the expression
  `*(Obj **)((u32)list + (i << 2))` keeps the stack base first in the
  address calculation. Use ordinary indexing for the swap. With signed
  halfword indices and heights, `candidate > y` schedules the height load
  earlier than `y < candidate`. See `ORDER_ENTRY` in `info2_800EBE5C.c`.
- **Reversing a signed speed.** In x03 `func_8011A124`, `speed *= -1`
  preserved a signed halfword load that changed with `speed = -speed`.
  Try both forms when the only difference is load signedness.
- **Keeping digits across sprite calls.** In x06 `func_8011B084` and
  `func_8011B7F0`, computing both digits into `s16` locals before either
  sprite call avoided spills. See `drawTimePair` in `x06_sprite.c`.

### Basic-block merge barriers and `jump2` collapse (C2, M8–M12, 2026-12-21)

- **Identical-arm `if/else` barriers.** In GCC 2.7.2 (`-O2`), `jump2` runs
  after `cse2`, `combine`, `global`, and `sched2`, and collapses redundant
  identical-arm branches (`if (cond) { x = expr; } else { x = expr; }`) to zero
  extra instructions. Putting an identical-arm branch around a stack-address
  setup (`x10` `func_801252D4`) stops `combine` from folding `&local` into a
  later call argument; placing them around UV/palette updates (`main_80045D0C`
  `func_8004C258`) gives a `sched2` barrier without `volatile` or phantom
  zero-extend insns; adding an identical-arm test of a live variable
  (`psyq/libsnd/cc_6` `_SsContDataEntry`) bumps its `global.c` `n_refs` priority
  to fix callee-saved register order.
- **Blocking `cse2` constant folding without blocking `combine`.** Guarding a
  contradictory override behind a flag cleared in `cse1` and folded in `cse2`
  stops `cse2` at the merge label before folding a loop-hoisted `s16` shift to
  a constant; post-`cse2` `jump_optimize` then deletes the dead branch and
  label before `combine` runs, so `combine` still drops the halfword
  sign-extension (`main_8003473C` `func_80036618`).
- **Non-volatile read for `reorg` delay-slot hoisting.** Reading a hardware
  register through a non-volatile pointer while keeping the store volatile lets
  `reorg` hoist and deduplicate a branch-arm shift into the branch delay slot
  (`psyq/libcd/c_011` `dma_execute`).

## 6. When to stop

| Situation | Do |
|---|---|
| About 20 honest variants without progress | Stop. Put the `INCLUDE_ASM` back and add a one-line NONMATCHING note above it saying, in words, what still differs and how many words. Move on. |
| The C changes the function's size, or `make` fails after a `MATCH` | Your change shifted something: fix it or revert it before anything else. |
| It needs a jump table or rodata in a file that doesn't own its rodata | Check "Rodata ownership" above; report it if the file isn't migrated. |
| Splat's function boundary is wrong (asm stops mid-function, or a jump table split into fake functions) | Report it; the split must be fixed by the coordinator first. |
| It needs a shared header change or another owner's file | Report it to the coordinator; don't add a local copy. |
| It only matches with an assembly shortcut or a hard-coded address the original doesn't have | It doesn't match: keep the stub. |
| A function that matched before stops matching after your change | Your change caused it: undo or fix it. |

## 7. How to report

Words only, never bytes or disassembly:

* the base commit, your assignment, and the final check commands with their results;
* per function: name, `MATCH` or the remaining difference (`N/M words differ`, what differs);
* symbols you added to `symbol_addrs.txt`, shared declarations you needed;
* new compiler habits, one verified line each (for section 5);
* findings outside your scope: wrong splits, conflicting declarations, tool problems.

