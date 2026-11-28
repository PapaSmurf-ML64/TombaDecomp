#!/usr/bin/env bash
# Snapshot the working tree, find which modified src/*.c files keep the build
# byte-matching (each alone on top of HEAD, then all passing files together),
# and stage exactly the snapshot contents of those files without touching the
# live working tree (agents may be editing it).
#
# Usage: tools/verify_commit.sh        -> stages passing files, prints summary
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
SNAP=$ROOT/.verify
cd "$ROOT"

rm -rf "$SNAP"; mkdir -p "$SNAP"
# Snapshot everything needed to build (ignored inputs included), minus outputs.
rsync -a --exclude build --exclude .verify --exclude .git --exclude disc ./ "$SNAP/"

mapfile -t changed < <(git status --porcelain -- src | awk '{print $2}')
pass=()

# Keep pristine snapshot copies of the changed files.
rm -rf "$SNAP.files"; mkdir -p "$SNAP.files/src"
for f in "${changed[@]}"; do cp "$SNAP/$f" "$SNAP.files/$f"; done

try() { # build HEAD src plus the given snapshot files
    rm -rf "$SNAP/build" "$SNAP/src"
    git archive HEAD src | tar -x -C "$SNAP"
    for f in "$@"; do cp "$SNAP.files/$f" "$SNAP/$f"; done
    make -C "$SNAP" -j16 >/dev/null 2>&1
}

for f in "${changed[@]}"; do
    if try "$f"; then pass+=("$f"); echo "PASS $f"; else echo "FAIL $f"; fi
done

if ((${#pass[@]})) && try "${pass[@]}"; then
    for f in "${pass[@]}"; do
        git update-index --add --cacheinfo "100644,$(git hash-object -w "$SNAP.files/$f"),$f"
    done
    echo "staged ${#pass[@]} file(s); combined build matches"
else
    echo "nothing staged"
fi
