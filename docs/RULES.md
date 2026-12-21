# Repository rules

Read these before your first commit. Anyone may *read* anything (the disc, splat's assembly, decompiler output, emulator traces). What goes *into the repository* is our own work.

## Never commit

| What | Instead |
|---|---|
| Game files: the disc image, `SCUS_942.36`, overlay binaries, `expected/`, extracted assets, screenshots | Tools read each person's own copy at build time. |
| Retail bytes in any form: `asm/`, disassembly listings, hex dumps, objdump or `cctest.py` diff output | Describe the code in words. In reports, paste only status lines (`MATCH`, `35/68 words differ`, `build/SCUS_942.36: OK`). |
| Raw decompiler output (Ghidra/m2c C pasted as is) | Rewrite it into readable C that matches. |
| SDK and toolchain files: PsyQ libraries and headers, GCC/maspsx binaries (`tools/gcc/`, `tools/maspsx/`, `tools/ext/`) | Everyone installs them locally. Signatures may identify library objects. Independently written C derived from the retail executable may be matched under `src/psyq/` and tracked separately. Never copy SDK source, headers, objects or signature contents. |
| Build output and local state: `build/`, `.venv/`, `.verify-*`, agent scratch files | — |
| Leaked source | Don't use it for anything in this project. |

`.gitignore` covers the usual paths, but review `git status` and the staged list before every commit.

## Fine to commit

* Hand-written C in `src/` that compiles to the retail code.
* Facts: addresses, sizes, offsets, constants, struct layouts, names, what a function does.
* Our own tools, reading game files only at run time; tool tests use invented data.

## Matching integrity

Code must match because it *is* the code, not because it copies it.

* **No forced inlining.** Do not use `always_inline`, `__forceinline` or equivalent directives in source files or headers. Prefer ordinary functions or write the logic in the caller. Plain `inline` is allowed when needed, but avoid it where possible.

1. **No assembly as a shortcut.** Unmatched functions stay as `INCLUDE_ASM` stubs. No inline `asm()`, `.word` or byte arrays in place of code. **Exception:** clean-room PlayStation GTE (`COP2`) hardware instruction macros defined exclusively in `include/gte_macros.h` (for `lwc2`/`swc2`/`mfc2`/`mtc2`/`cfc2`/`ctc2` and GTE `cop2` opcodes that GCC 2.7.2 cannot emit from plain C). Inline `asm()` remains forbidden in all `.c` files and all other headers.
2. **Globals by symbol.** Use `extern` symbols (`D_800A39D0`, `D_1F80016A`) for globals and scratchpad. A literal address is fine only for a fixed buffer or table that has no symbol in the original (for example the 0x80124000 map buffer in `func_800EB218` or the thread slots at 0x801FD800); say so in a comment.
3. **Tricks need a reason.** Code shaped only to steer GCC (an unused local array for frame size, `volatile` to keep repeated loads, a temporary reused for register choice) gets a short comment saying why. Prefer the struct and type fixes in [MATCHING.md](MATCHING.md) first. GCC local register bindings on C variables are allowed with a comment explaining the allocation difference. The binding may only name a register. Rule 1 still forbids inline assembly instructions.
4. **No per-file compiler settings.** The flags are project-wide (`-O2 -G0`); don't add `#pragma` or per-file Makefile overrides. **Exception:** specific `src/psyq/extra/` library files listed in `config/reorder_srcs.txt` that were proven to be assembled in MIPS reorder mode rather than `aspsx 2.56` (`maspsx`) may bypass `maspsx` via `tools/as_reorder.py`. Any other file that looks compiled differently is a finding to report.
5. **One declaration per thing.** The same struct or global declared differently in two files is a bug. Functions called from more than one file are declared in `include/functions.h`, shared globals and their types in `include/globals.h` (both included by `common.h`); use those instead of adding a local copy.
6. **No made-up meaning.** Names and comments describe what the code does. Mark inferences with `Probably:`; leave unknown fields as `unkXX`.
7. **NONMATCHING notes sit directly above the `INCLUDE_ASM` they describe** (`/* NONMATCHING notes: ... */`). In overlay files they must be a single line: `tools/sync_overlay_src.py` moves and deletes a note together with its stub only then. Prefer one line in main-executable files too.

## Audit checklist

Auditors check committed work against these, and write one bullet per finding (file, function or line, what's wrong, suggested fix) in `docs/audit/<YYYY-MM-DD>-<topic>.md`:

1. Every C body still prints `MATCH` in `tools/cctest.py`. A body that doesn't is a serious finding.
2. Each decompiled function has a purpose comment that agrees with the C.
3. Structs, typedefs and externs agree across files (rule 5).
4. `docs/files/<file>.md` tables list every function with the right status; matching notes aren't stale.
5. NONMATCHING notes are current and follow rule 7.
6. `docs/MATCHING.md` techniques aren't contradicted by the code.
7. `Makefile` and `tools/` don't hide failures or depend on stale generated inputs.

## AI agents

Agents follow these rules and [AGENTS.md](../AGENTS.md). Whoever runs an agent is responsible for what it commits.
