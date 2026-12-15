# Integration

For the coordinator: taking agents' work into `master`, keeping generated inputs fresh, and publishing.

## Verify and commit

* Agents' source changes: `tools/commit_verified.sh "message" FILE...` from the shared checkout. It builds HEAD plus those files in a private copy, regenerates the README progress block from that copy, and commits only if the executable still matches. Files outside `src/`, agent headers and `docs/` need `COORDINATOR=1`.
* The helper writes a fixed co-author trailer. Check that it names the right model, or commit by hand.
* By hand: `tools/cctest.py` for each changed function, then `make` and `make overlays`, then `python3 tools/update_readme.py`, review `git status` and the staged diff, commit.

## Branches from other agents

* Review the branch's diff against `master`; run the gate on the merged result, not just the branch.
* Merge, then regenerate the README block (branches usually carry stale progress numbers) and commit it.
* Delete the branch locally and on `origin` once it is in `master`, and prune any worktree it used.

## Generated inputs

`asm/`, the splat `.ld` files and `undefined_*_auto.txt` are generated and gitignored. Re-split when matched C references a symbol splat's assembly never did (the link reports an undefined `D_` symbol), or after a splat config change.

* Re-split only when no other agent is working in the checkout.
* Move `src/` aside while splitting (splat's output depends on whether the C files exist):
  `mv src src.keep && .venv/bin/python -m splat split scus_942.36.yaml; rm -rf src; mv src.keep src`
* Overlays: `python3 tools/sync_overlay_src.py` (re-splits each overlay with its sources aside and adds or removes `INCLUDE_ASM` lines to match).
* Then run `make` and `make overlays`. The Makefile tracks generated assembly by source file, including the shared x00 module. If a copied split preserved old timestamps, force a rebuild of the affected module with a command such as `make -W src/main_8001A774.c` before checking the overlays.

## Publishing

* Push `master` only when the user asks. If `origin/master` has moved, fetch it, merge, rerun the gate, then push; never force-push.
