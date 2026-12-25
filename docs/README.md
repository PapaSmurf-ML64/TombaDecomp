# Documentation

| Guide | Read it when |
|---|---|
| [../AGENTS.md](../AGENTS.md) | contributor & agent guidelines, hard rules |
| [RULES.md](RULES.md) | before your first commit: what may go in the repository, matching integrity |
| [MATCHING.md](MATCHING.md) | matching functions: the gate, tools, compiler techniques |
| [STYLE.md](STYLE.md) | writing C in `src/` |
| [REGIONS.md](REGIONS.md) | extracting and verifying Japanese and European discs |
| [REGION_FUNCTIONS.md](REGION_FUNCTIONS.md) | cross-region function comparison methodology |
| `files/<source>.md` | module reference: what it does, its structs, and functions |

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
