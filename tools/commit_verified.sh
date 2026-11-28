#!/usr/bin/env bash
# Verify and commit specific files, safe to run from several agents at once.
#
# Usage: tools/commit_verified.sh "commit message" FILE...
#
# 1. Snapshots the given files (working-tree contents right now).
# 2. Builds HEAD + those files in a private copy (.verify-<pid>/) and checks
#    the full executable still matches byte-for-byte. Exits 1 if not.
# 3. Regenerates the README status block from that verified tree.
# 4. Commits the snapshot contents + README using a private index, and moves
#    the branch only if HEAD hasn't changed meanwhile (else retries on the
#    new HEAD). The shared working tree and other agents' edits are untouched.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"
msg=$1; shift
(($#)) || { echo "usage: $0 MESSAGE FILE..." >&2; exit 2; }

SNAP=$ROOT/.verify-$$
FILES=$SNAP.files
trap 'rm -rf "$SNAP" "$FILES"' EXIT
mkdir -p "$FILES"
for f in "$@"; do mkdir -p "$FILES/$(dirname "$f")"; cp "$f" "$FILES/$f"; done

branch=$(git symbolic-ref HEAD)
for attempt in 1 2 3 4 5; do
    head=$(git rev-parse HEAD)
    rm -rf "$SNAP"; mkdir -p "$SNAP"
    rsync -a --exclude build --exclude '.verify*' --exclude .git --exclude disc \
          --exclude src --exclude README.md --exclude docs ./ "$SNAP/"
    git archive "$head" | tar -x -C "$SNAP"           # tracked files at HEAD
    cp -r "$FILES/." "$SNAP/"                          # + the snapshot files
    if ! { make -C "$SNAP" -j8 && { ! ls "$SNAP"/overlays/*.yaml >/dev/null 2>&1 || make -C "$SNAP" -j8 overlays; }; } >"$SNAP.log" 2>&1; then
        tail -5 "$SNAP.log"; rm -f "$SNAP.log"
        echo "VERIFY FAILED: main executable or an overlay does not match; nothing committed" >&2
        exit 1
    fi
    rm -f "$SNAP.log"
    (cd "$SNAP" && python3 tools/update_readme.py >/dev/null)

    idx=$SNAP/index
    GIT_INDEX_FILE=$idx git read-tree "$head"
    for f in "$@" README.md; do
        mode=100644; [ -x "$SNAP/$f" ] && mode=100755
        GIT_INDEX_FILE=$idx git update-index --add --cacheinfo \
            "$mode,$(git hash-object -w "$SNAP/$f"),$f"
    done
    tree=$(GIT_INDEX_FILE=$idx git write-tree)
    if [ "$tree" = "$(git rev-parse "$head^{tree}")" ]; then
        echo "no changes to commit"; exit 0
    fi
    commit=$(git commit-tree "$tree" -p "$head" -m "$msg

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>")
    if git update-ref "$branch" "$commit" "$head" 2>/dev/null; then
        # Keep the shared index in step for these paths (retry on lock).
        for f in "$@" README.md; do
            for _ in 1 2 3 4 5; do
                git update-index --add --cacheinfo \
                    "$(git ls-tree "$commit" -- "$f" | cut -d' ' -f1),$(git rev-parse "$commit:$f"),$f" 2>/dev/null && break
                sleep 1
            done
        done
        cp "$SNAP/README.md" README.md.tmp.$$ && mv -f README.md.tmp.$$ README.md
        echo "COMMITTED $(git rev-parse --short "$commit"): $(grep -o 'Game code:.*' "$SNAP/README.md" | head -1)"
        exit 0
    fi
    echo "HEAD moved; retrying on the new HEAD ($attempt)" >&2
done
echo "gave up after repeated HEAD races" >&2
exit 1
