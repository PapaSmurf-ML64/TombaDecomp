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

# --- Anti-cheat checks -------------------------------------------------
# Agents may only commit decomp sources, their own headers, and docs.
# Anything else (tools, Makefile, configs, checksums...) needs COORDINATOR=1.
if [ "${COORDINATOR:-0}" != 1 ]; then
    for f in "$@"; do
        case "$f" in
            src/*.c|src/overlays/*/*.c|include/agent[A-Z]*_*.h|docs/*) ;;
            *) echo "REJECTED: $f is outside the agent allowlist (src/, include/agentX_*.h, docs/)" >&2; exit 1 ;;
        esac
    done
fi
# Decompiled C must be real C: no inline asm, no smuggled .include, no
# redefining INCLUDE_ASM, no including assembly files.
for f in "$@"; do
    case "$f" in *.c|*.h) ;; *) continue ;; esac
    if grep -nE '__asm__|\basm[[:space:]]*\(|\basm[[:space:]]+(volatile|goto)|GLOBAL_ASM|\.include|#[[:space:]]*include[[:space:]]*"[^"]*\.(s|inc|S)"|#[[:space:]]*(define|undef)[[:space:]]+INCLUDE_(ASM|RODATA)|\.(word|byte|half|incbin)[[:space:]]' "$f"; then
        echo "REJECTED: $f contains inline assembly or an asm-inclusion trick" >&2
        exit 1
    fi
done
# -----------------------------------------------------------------------

SNAP=$ROOT/.verify-$$
FILES=$SNAP.files
trap 'rm -rf "$SNAP" "$FILES"' EXIT
mkdir -p "$FILES"
for f in "$@"; do mkdir -p "$FILES/$(dirname "$f")"; cp "$f" "$FILES/$f"; done

(cd "$FILES" && python3 "$ROOT/tools/check_no_inline.py" "$@")

branch=$(git symbolic-ref HEAD)
for attempt in 1 2 3 4 5; do
    head=$(git rev-parse HEAD)
    rm -rf "$SNAP"; mkdir -p "$SNAP"
    # Only untracked tool inputs come from the live tree; never asm/ or
    # generated files, which an agent could have edited.
    rsync -a --exclude build --exclude '.verify*' --exclude .git --exclude disc \
          --exclude src --exclude README.md --exclude docs --exclude asm \
          --exclude '*.ld' --exclude '*_auto.txt' --exclude 'overlays/*.yaml' \
          --exclude 'overlays/*_syms.txt' ./ "$SNAP/"
    git archive "$head" | tar -x -C "$SNAP"           # tracked files at HEAD
    cp -r "$FILES/." "$SNAP/"                          # + the snapshot files
    # The original binaries must be the real ones (hashes come from HEAD).
    (cd "$SNAP" && sha1sum -c --quiet <(sed 's#build/SCUS_942.36#expected/SCUS_942.36#' checksum.sha1)) || {
        echo "REJECTED: expected/SCUS_942.36 does not match the committed checksum" >&2; exit 1; }
    for y in "$SNAP"/overlays/*.yaml; do
        [ -e "$y" ] || continue
        want=$(sed -n 's/^sha1: //p' "$y"); tgt=$(sed -n 's/^  target_path: //p' "$y")
        [ "$(sha1sum "$SNAP/$tgt" | cut -d' ' -f1)" = "$want" ] || {
            echo "REJECTED: $tgt does not match its committed sha1" >&2; exit 1; }
    done
    # Regenerate all assembly from the original binaries with splat.
    # splat's asm output depends on whether src/*.c already exists, so split
    # with the sources moved aside, then restore them.
    mv "$SNAP/src" "$SNAP/src.keep"
    if ! (cd "$SNAP" && .venv/bin/python -m splat split scus_942.36.yaml >/dev/null 2>&1 &&
          for y in overlays/*.yaml; do [ -e "$y" ] || continue
              .venv/bin/python -m splat split "$y" >/dev/null 2>&1 || exit 1; done); then
        echo "VERIFY FAILED: splat could not regenerate assembly" >&2; exit 1
    fi
    rm -rf "$SNAP/src"; mv "$SNAP/src.keep" "$SNAP/src"
    if ! { make -C "$SNAP" -j8 && { ! ls "$SNAP"/overlays/*.yaml >/dev/null 2>&1 || make -C "$SNAP" -j8 overlays; }; } >"$SNAP.log" 2>&1; then
        grep -m8 -E "Error|error:|undefined|multiple|FAILED" "$SNAP.log" || tail -5 "$SNAP.log"; rm -f "$SNAP.log"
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
