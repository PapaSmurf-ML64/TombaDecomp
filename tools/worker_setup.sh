#!/usr/bin/env bash
# Make a git worktree of this repository buildable: link the local-only
# inputs from the main checkout, generate assembly with splat, and run the
# full gate once.
#
# Usage (from inside the worktree): tools/worker_setup.sh [--no-build]
#
# Links expected/, tools/gcc, tools/maspsx and .venv to the main checkout's
# copies (set those up first; see README "Setup"). Nothing here writes to the
# main checkout. Safe to run again: existing links are kept and assembly is
# regenerated.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
WT=$(git rev-parse --show-toplevel)
MAIN=$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")
cd "$WT"
[ "$WT" != "$MAIN" ] || { echo "worker_setup: run this inside a worktree, not the main checkout" >&2; exit 2; }

for p in expected tools/gcc tools/maspsx .venv; do
    [ -e "$MAIN/$p" ] || { echo "worker_setup: $MAIN/$p is missing; set up the main checkout first" >&2; exit 1; }
    [ -e "$p" ] || ln -s "$MAIN/$p" "$p"
done
if [ -e "$MAIN/disc" ] && [ ! -e disc ]; then
    ln -s "$MAIN/disc" disc
fi

# splat's output depends on whether the C files exist: split with src/ aside.
mv src src.keep
trap '[ -d src.keep ] && { rm -rf src; mv src.keep src; }' EXIT
.venv/bin/python -m splat split scus_942.36.yaml >/dev/null
rm -rf src; mv src.keep src
trap - EXIT
python3 tools/sync_overlay_src.py
if [ -n "$(git status --porcelain -- src)" ]; then
    echo "worker_setup: the overlay split changed src/ (splat config and sources disagree); tell the coordinator" >&2
    git status --short -- src >&2
fi

[ "${1:-}" = --no-build ] && { echo "worker_setup: ready (not built)"; exit 0; }
"$HERE/mk" all overlays
echo "worker_setup: ready"
