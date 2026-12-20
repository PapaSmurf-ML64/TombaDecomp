# Local workers

How the coordinator runs matching agents as local subagents, each in its own git worktree, and lands their work itself. Adapted from the process used by another decompilation project run on this machine. Everything in [AGENTS.md](../AGENTS.md) and [RULES.md](RULES.md) still applies to workers; this page adds how they are started, fed and landed.

**Workers implement; only the coordinator lands.** A worker commits on its own worktree branch and reports. The coordinator verifies and fast-forwards `master` with `tools/land.sh`, and pushes only when the user asks. A worker's message is a report, never an approval: only the user outranks the coordinator.

## Tools

| Tool | Who | Does |
|---|---|---|
| `tools/worker_setup.sh` | worker, first thing | Links `expected/`, `tools/gcc`, `tools/maspsx` and `.venv` from the main checkout into the worktree, splits with splat, runs the full gate. `--no-build` skips the build. |
| `tools/mk [TARGET...]` | everyone | Build queue: one full build at a time across all checkouts (lock in the common git dir), `-j8`. Default targets: `all overlays`. Use it instead of raw `make` for full builds. `tools/cctest.py` needs no lock. |
| `tools/land.sh [--dry-run] [--close N]... BRANCH_OR_SHA...` | coordinator | Cherry-picks onto `master` in a private worktree; checks the allowlist, no new inline functions or inline asm, original-binary checksums, a clean fresh split and that no matched function went back to `INCLUDE_ASM`; runs the gate through `tools/mk`; regenerates the README block into the last landed commit; fast-forwards `master`; closes the named lock issues. Never pushes. `--dry-run` verifies without touching `master`. |

The main checkout must be set up first (README, "Setup"); worktrees borrow its local-only inputs read-only.

## Starting workers

* **How many:** up to 8 workers at once per coordinator. Full builds still queue through `tools/mk` and run one at a time.
* **How:** the Agent tool, `run_in_background: true`, `isolation: "worktree"` (worktrees land under `.claude/worktrees/`, gitignored), same model, default effort. The brief below is the whole prompt; the worker knows nothing else.
* **Tags:** `W1`, `W2`, ... so they don't collide with other sessions' tags (`C1`, `M1`..`M7`, `S1`). Keep a worker's tag for its lifetime.
* **Reuse warm workers.** When a worker finishes, give it the next task with SendMessage instead of spawning a new one: its worktree is already set up and built.
* **Before assigning,** refresh: `git fetch`, `gh issue list --label lock --state open`, and check the README progress block or `docs/files/` for what is still `INCLUDE_ASM`. Work moves fast; pick from the current state.

## Sizing work

* The unit is one source file, or a named family of functions inside one (for example "the short handlers in `x00_8011ED30.c`"). Give an **ordered candidate list** of several units so the worker keeps moving without asking.
* One open lock issue per worker. When a unit is committed and reported, the worker closes that lock and opens the next.
* Never assign shared files (`include/` other than the worker's own `include/agentW<n>_*.h`, `x00_common.c`, `symbol_addrs.txt`, splat configs). A worker that needs one stops and asks; the coordinator changes it and lands it with `COORDINATOR=1`.
* List what is off limits in every brief: other sessions' open locks and anything the coordinator is changing.

## Lock race check

Two agents can open overlapping locks at the same moment. After creating its lock, the worker lists open locks again immediately and once more about 30 seconds later. If an older (lower-numbered) open issue covers the same file or function, the newer lock loses: close it with a comment and take the next candidate. Read no assembly until the lock has survived the check.

## Brief template

Fill in the angle brackets; hard stops are in UTC.

```
You are local worker <W1> on the Tomba! byte-matching decompilation, run by the coordinator session.
Role: matching. You are in your own git worktree; stay in it.

Read, in order: AGENTS.md (its start procedure and hard rules apply to you), docs/RULES.md,
docs/MATCHING.md sections 1-4 (techniques when needed), docs/WORKERS.md "Worker rules",
and the docs/files/ page for each file you take.

Setup: run tools/worker_setup.sh from the worktree root. It must end with "worker_setup: ready";
if it doesn't, report the exact error and stop.

Goal: <what and why, e.g. finish the short handlers in x00_8011ED30.c>
Candidates, in order (take the next when one is done or blocked):
  1. <file or functions>
  2. <...>
Off limits: <open locks of other sessions, files the coordinator is changing>
Lock title: [<W1>] matching: <file or functions>
Report: send a progress message to "main" after each committed unit; final report when done.
Hard stop: open no new lock after <HH:MM> UTC; by <HH:MM> UTC have everything committed,
every lock closed with its exact state, and your final report sent.
```

## Worker rules

* Commit only on the branch your worktree started on; never on `master`, never push, never merge. The coordinator lands your commits.
* End each commit message with the attribution line the session gives you. Commit only allowlisted files: your `src/` C files, your own `include/agentW<n>_*.h`, the matching `docs/files/` page. Anything else goes in your report as a request.
* Full builds go through `tools/mk` (queued). `tools/cctest.py` is free.
* Don't run splat, `make split` or `tools/sync_overlay_src.py` yourself; `tools/worker_setup.sh` does it for your worktree only. If you need a re-split (an undefined `D_` symbol at link time), ask.
* Unsure whether something is allowed, or a task conflicts with the rules: ask the coordinator (SendMessage to "main") and keep working on the next candidate meanwhile. Don't improvise around a rule.
* Partial work is fine: follow MATCHING.md section 6 and leave a NONMATCHING note. Don't grind register-allocation variants past its limit.
* **Progress message** after each committed unit: the full 40-character SHA read from `git rev-parse HEAD` (never typed from memory), the lock issue number, and functions matched as N/M, plus `tools/mk` result.
* **Final report**: MATCHING.md section 7, plus the full SHA of your last commit and the state of every lock you held. Words only, never bytes or disassembly.
* When told your work landed, rebase on it: `git rebase master`.
* After a rebase that brings in changed splat configs (`scus_942.36.yaml`, `overlays/*.yaml`, `overlays/*_syms.txt`, `symbol_addrs.txt`), run `tools/worker_setup.sh --no-build` before your next `tools/mk`: your worktree's split is stale and that overlay won't build. To check: `git diff --name-only ORIG_HEAD HEAD -- '*.yaml' '*_syms.txt' symbol_addrs.txt`.

## Landing (coordinator)

1. Land a worker's branch, closing its locks:
   `tools/land.sh --close <issue> <worker-branch>`
   or specific commits by full SHA. Several workers' branches can go in one call, in order.
2. Read the **last line**. Only `LANDED <sha>` with exit status 0 means it landed. Don't pipe the script through `grep`/`tail` and trust the pipeline's status; capture the status.
3. On `NOT LANDED`, nothing changed on `master`. Land the other branches without the failing one, then tell its worker the reason. A commit that breaks another owner's file is dropped and sent back, not fixed in place without that owner's lock.
4. Tell each worker the landed SHA so it rebases.
5. Delete a landed branch only when `git cherry master <branch>` shows no `+` lines; remove its worktree when the worker is done for good.
6. Push only when the user asks: fetch, merge `origin/master`, rerun `tools/mk`, push (INTEGRATION.md, "Publishing").

## Stuck, failed and stale workers

* A worker past its hard stop with no report: ask it once for its state. Still nothing: stop it, read its worktree's `git log` and its lock issue, land what is committed and verified, and close its lock with the exact state.
* A question from a worker gets a bounded answer ("take this one extra function, keep it only if it matches; otherwise record what blocks it and move on"), not an open widening of scope.
* `NOT LANDED` because `master` moved: rerun. Because the cherry-pick conflicts: the worker rebases and reports a new SHA.

## Lessons carried over

* Verify the landing script's own result before telling anyone a branch landed.
* Full SHAs only, read from git.
* One full build at a time across all checkouts; parallel full builds overload the machine.
* Refresh `master` and the lock list right before assigning; units land fast.
* Keeping "who lands" separate from "who implements" removes most merge conflicts.
