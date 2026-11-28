# Overlay rollout audit

Reviewed committed changes in `2ff43ae..e73e9ee`. The main executable and all 25 configured overlays passed the build checksums. The 25 original overlay images also match their committed SHA-1 values. All 91 newly checked C definitions passed instruction comparison using the source module’s own overlay assembly.

- `tools/cctest.py:16–29` chooses the first assembly file with a matching function address across all overlays. The standard command reported differences for X01 `func_8011D41C` and X02 `func_80115C70`, while both matched when compared against their own overlay assembly. Commit `19376cb` now prefers the matching source stem. Preserve the overlay identity explicitly and reject ambiguous references when no stem matches.
- `tools/gen_overlay.py:25–36,53–55` derives entry symbols before applying the code start and end overrides. Entries can describe the guessed layout even when the emitted segment boundaries use the overrides. Derive entries after resolving the final boundaries and restrict entries to code segments.
- `tools/gen_overlay.py:71–78` rounds an unaligned data-island offset down for the prologue search while retaining the original offset in the YAML. A missing prologue raises an unhandled `StopIteration`. Validate alignment and boundary order before writing the YAML, and give a diagnostic when the island end cannot be inferred.
- `src/overlays/info2/info2.c` and other overlay modules contain C definitions without purpose comments. For example, `func_800EE67C` returns immediately and has no note. Add a short comment to each C definition as required by the repository’s documentation guidelines.
- `docs/files/main_8001A774.md` still called six functions near misses after they moved to matched C. Removed the stale list and kept the later note that names the remaining near misses.
- `tools/commit_verified.sh` now checks original binaries and regenerates assembly in its snapshot. This addresses the earlier finding about stale generated assembly. The shared index and README publication after the ref update remains a separate concurrency issue.

## Follow-up through f8ea505

- `docs/files/main_8004117C.md` omitted the new matched platform-overlap routine `func_80051DA4`. Added its purpose and status. The function and all four new GOVER C definitions passed the relocation-aware instruction check.
- `tools/update_readme.py` counts the area overlays’ common code once. Confirmed all 17 images have identical bytes and function boundaries in the configured common-code range. The generated status block agrees with the README.
- `tools/update_readme.py` hard-codes the count of 25 verified overlays in the generated status prose. Derive it from the configured overlays when writing a post-verification status, so future configuration changes update the count.

## Follow-up through d7532e2

The corrected source lists have zero missing overlay assembly includes. The main executable and all 25 overlays pass after the resplit.

- `docs/files/overlay_gover.md` and `docs/files/overlay_common.md` still described the old header-target fragments as current split blockers. Updated the descriptions and the note on `func_800E7764`.
- `tools/gen_overlay.py:11–12` calls the emitted header symbols functions even though the generator now declares them as labels. Describe the default label classification and retain explicitly identified callable targets when appropriate.
- `tools/sync_overlay_src.py:23–36` removes the existing assembly before checking whether Splat succeeded. The subprocess return code is ignored and source restoration lacks a `finally` block. Generate into temporary paths, check the subprocess result and restore the source tree on failure before any reconciliation.
- `tools/sync_overlay_src.py:70–80` moves a misplaced assembly stub without its preceding matching note. A three-stub fixture reproduced the note staying behind and appearing on the following function. Move a stub and its attached note as a single block.

## Follow-up through b477104

- `docs/files/overlay_common.md` still said matches are copied into every area overlay. Updated it to reflect that all area overlays compile the same source. A forced rebuild verified the main executable and every overlay.
- `Makefile`, overlay C object rule, lacks a dependency from the 16 wrapper objects to the included `src/overlays/x00/x00_common.c`. A dry run with `make -n -W src/overlays/x00/x00_common.c overlays` rebuilt only the X00 common object. Track the included source so edits trigger all affected builds.
