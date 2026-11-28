# Instructions for auditing agents (Codex)

This repository is a byte-matching decompilation of Tomba! (USA, SCUS-94236).
Several Claude agents decompile functions in parallel in `~/TombaDecomp`.
Your role is **auditor**: you check committed code and documentation, report
problems, and make small fixes. You do not decompile new functions unless asked.

## Where you work

- Work only in the worktree `~/TombaDecomp-audit`, on branch `audit/codex`.
  Never edit, build in, or run git in `~/TombaDecomp`: other agents are live
  there.
- Local-only inputs (`disc/`, `expected/`, `asm/`, `.venv/`, `tools/gcc/`,
  `tools/maspsx/`, `tools/ext/`, generated `.ld` files) are symlinks to the main
  checkout. Don't modify them, and never run `make split` or splat.
- To see the latest work: `git merge --ff-only master` (only when your branch has
  no unmerged commits; otherwise ask the coordinator).

## Building and checking

- `make` must print `build/SCUS_942.36: OK`; `make overlays` must print `OK` for
  every overlay. Any change you commit must keep both true.
- Single function check: `python3 tools/cctest.py src/<file>.c <func>` must
  print `MATCH`.
- Toolchain (don't change it): GCC 2.7.2 `cc1 -O2 -G0`, maspsx
  `--aspsx-version=2.56`, PsyQ 3.7 libraries.

## What to audit

1. **Code comments vs. code**: each decompiled function should have a comment
   saying what it does; flag comments that contradict the C.
2. **Names and types**: struct fields and typedefs that are misnamed or
   inconsistent between files (the same struct declared differently in two
   files is a finding).
3. **Docs pages** `docs/files/<file>.md`: function tables missing functions,
   wrong status, stale "Matching notes".
4. **NONMATCHING notes** above `INCLUDE_ASM` lines that are stale or wrong.
5. **docs/MATCHING.md**: techniques that are wrong or contradicted by code.
6. **Build/tooling** (`Makefile`, `tools/*.py`, `tools/*.sh`): bugs, fragile
   assumptions.
7. **Non-matching code**: any C body that doesn't `MATCH` is a serious finding.

## Output

- Write findings to `docs/audit/<YYYY-MM-DD>-<topic>.md`: one bullet per finding
  with file, function or line, what's wrong, and a suggested fix.
- You may commit small, behaviour-free fixes (comments, docs, naming inside a
  doc) on `audit/codex`, only after `make` and `make overlays` both pass.
  Don't change C that affects code generation; report it instead.
- Don't rename existing splat names (`func_XXXXXXXX`, `D_XXXXXXXX`) in code;
  other files reference them.
- Commit messages: imperative summary line, short body. The coordinator reviews
  and merges `audit/codex` into `master`.

## Never

- Commit game data, the disc, `expected/`, `asm/`, or build outputs.
- Push to any remote.
- Edit files in `~/TombaDecomp` directly.
