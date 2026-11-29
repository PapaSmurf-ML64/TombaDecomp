# Contributing agents

TombaDecomp is a byte-matching C decompilation of *Tomba!* (USA, SCUS-94236) for the PlayStation. The same workflow applies to every model, agent program, and human contributor. If your program reads a different instruction file by default, load this file at the start of the session.

## Start a task

1. Identify your role, assigned files or symbols, and base commit. Use a unique agent tag for the session. Record your model family if the exact version is unavailable.
2. Coordinate ownership with the maintainer or the active session before editing. One agent owns a source file or shared header at a time. Agents can work in parallel on disjoint files. Assign the shared area-overlay source `src/overlays/x00/x00_common.c` and its common headers as shared dependencies. The other 16 area overlays include that source.
3. Work in your assigned worktree and on your task branch. Use a private build directory and private scratch files. Treat another worktree’s source, generated assembly, and linker scripts as read-only. If your task uses symlinked inputs, keep the links and their targets intact.
4. Read [docs/MATCHING.md](docs/MATCHING.md) for matching work and the relevant module notes under [docs/files](docs/files). For setup, see [README.md](README.md) and [docs/README.md](docs/README.md).
5. Before resuming after a handoff, check the branch, working-tree diff, and last verification result. Continue from the recorded checkpoint and flag overlapping edits before syncing.

Assignment and handoff can use the coordinator’s prompt or an existing issue. Record the agent tag, role, worktree, branch, base revision, and scope so another session can pick up the work. Reserve any newly needed shared file with the coordinator before editing it.

## Roles

| Role | Work | Handoff |
|---|---|---|
| Matching | Convert assigned `INCLUDE_ASM` routines to readable C. Keep changes small and scoped. | Give the symbol and result for each attempt. Include useful near-match notes above remaining assembly stubs. |
| Audit and research | Check committed code, declarations, layout, comments, matching claims, and tooling. Document proposed names with evidence. | Write findings in `docs/audit/YYYY-MM-DD-topic.md` with the file, function or line, evidence, and suggested fix. An audit assignment permits behavior-free corrections. Code generation changes require a matching or tooling assignment. |
| Tooling and configuration | Work on assigned build, generator, split, or synchronization changes. | Explain dependencies, test results, and effects on other worktrees or generated inputs. Coordinate these changes with the maintainer. |
| Coordinator | Assign work, resolve overlap, prepare generated inputs, review results, and integrate verified commits. | Run the integration checks and publish changes to `master` when authorized. |

The existing local audit worktree is `~/TombaDecomp-audit` on `audit/codex`. Its branch name is historical and the audit role is available to any model. Audit agents work there or in another explicitly assigned audit worktree. They do not edit, build in, or run Git commands from the live `~/TombaDecomp` checkout. Sync only from the audit worktree. Use a fast-forward when possible and coordinate a rebase or merge when the audit branch has unpublished or unmerged commits.

## Matching and verification

- Use GCC 2.7.2 with `-O2 -G0`, maspsx with `--aspsx-version=2.56`, and the existing PsyQ 3.7 setup. Keep the toolchain, reference binaries, and checksum expectations stable during an attempt.
- From the worktree root, compare each changed function with `python3 tools/cctest.py path/to/source.c func_XXXXXXXX`. For overlays, ensure the assembly reference belongs to the same overlay and module because different overlays can reuse an address. Treat `MATCH` as an instruction check and verify the linked image separately.
- Run `make` and `make overlays` on the proposed snapshot. Require `build/SCUS_942.36: OK` and `OK` for every configured overlay. Only report a match after the relevant checks have passed. If generated inputs are stale or checks disagree, record the exact failure and base commit. Keep alternate linker or compiler runs labeled as diagnostics.
- Run Splat or an overlay resplit only in an isolated checkout with private generated inputs and as part of an assigned setup or split task. The linked audit worktree uses shared inputs and never runs `make split` or Splat.
- The coordinator can use `tools/commit_verified.sh` with an explicit file list in a suitably prepared checkout. It snapshots the proposed files, validates the original images and regenerates assembly, checks the builds, then creates a commit. It is a commit operation. The current helper has a fixed co-author trailer, so use it only with correct attribution or have the coordinator handle commit creation.
- Regenerate the README progress block with `python3 tools/update_readme.py` from the verified snapshot when matched totals change. Keep the counts and checksum claims tied to that snapshot.

## Repository boundaries

- Preserve existing Splat identifiers such as `func_XXXXXXXX` and `D_XXXXXXXX`. Add established meanings and proposed names to comments or docs. Keep a short purpose comment on each new C function and mark inferences as such.
- Use C for matched implementations. Keep unresolved routines in their existing `INCLUDE_ASM` stubs. Leave original instructions and retail bytes in local generated inputs and avoid inline assembly or data directives as matching shortcuts.
- Keep disc images, retail assets, `expected/`, generated `asm/` and linker inputs, compiler binaries, build output, credentials, and local agent state outside commits. Review the staged path list and diff before committing. Ignore rules cover ordinary staging and do not establish what is safe to publish.
- Commit only assigned files to the task branch with an imperative summary. Coordinate changes to shared headers, symbols, configuration, tools, and verification rules. Leave `master` integration and remote pushes to the coordinator unless the user explicitly authorizes them.

## Handoff

Report the branch and commit or uncommitted paths, each function’s symbol and status, verification commands and outcomes, remaining blockers, and any shared files the coordinator should review. Record the actual agent tag and model when known. Keep the report useful to a contributor who has never seen the session.
