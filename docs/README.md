# Documentation

| Guide | Read it when |
|---|---|
| [../AGENTS.md](../AGENTS.md) | starting any agent session: start procedure, roles, hard rules |
| [RULES.md](RULES.md) | before your first commit: what may go in the repository, matching integrity, audit checklist |
| [MATCHING.md](MATCHING.md) | matching functions: the gate, tools, the loop, techniques, when to stop, the report |
| [STYLE.md](STYLE.md) | writing C in `src/` |
| [INTEGRATION.md](INTEGRATION.md) | coordinating: verifying and committing, merging branches, re-running splat, pushing |
| [WORKERS.md](WORKERS.md) | running local worker subagents in worktrees, the brief template, landing their commits |
| `files/<source>.md` | working on a module: what it does, its structs, each function's status |
| `audit/` | dated audit findings |

Code itself is documented inline: every decompiled function gets a short
comment saying what it does, and struct fields get names/comments as they
become understood (`unkXX` until then). Add a dated bullet to `MATCHING.md`
for each new compiler habit.

The agent guide structure (start procedure, hard rules, a single matching
brief with a gate, stop rules and a report format) was adapted from the
Conker: Live & Reloaded decompilation's contributor docs
(github.com/Carlsche/Conker-s-Live-and-Reloaded-Decomp), rewritten for this
project.


## Overlay verification

Run `make overlays` to check each overlay with a configuration in `overlays/`.
The target uses the generated linker scripts and compares each built binary
against the SHA-1 recorded in its YAML file. The command needs GNU awk for
symbol extraction. Run `make` separately to verify the main executable.

Overlay functions can share addresses across different images. Compare
individual instructions against the assembly under the corresponding
`asm/overlays/<name>/` directory and use the linked overlay checksum to
verify the complete image.
