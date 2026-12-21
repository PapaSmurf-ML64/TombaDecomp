#!/usr/bin/env bash
# Coordinator only: verify worker commits and fast-forward master to them.
#
# Usage: tools/land.sh [--dry-run] [--close ISSUE]... COMMIT_OR_BRANCH...
#
#   COMMIT     a full 40-character SHA (short SHAs are refused: workers must
#              read them from git, not from memory)
#   BRANCH     a local branch; its commits not yet on HEAD are taken, oldest first
#   --close N  close lock issue N with a "landed" comment once master moves
#   --dry-run  verify only: leave master and the issues alone
#
# Run it from the main checkout, on master. It never pushes.
#
# 1. Makes a private worktree at HEAD (.verify-land-<pid>/) and cherry-picks
#    the commits there, in the order given.
# 2. Refuses files outside the agent allowlist (src/ C files, agent headers,
#    docs/) unless COORDINATOR=1, and C that smuggles in assembly.
# 3. Checks the original binaries against the committed checksums, splits
#    fresh with splat, and requires the split to leave src/ unchanged.
# 4. Lost-match check: refuses if any function that was C at HEAD is back to
#    INCLUDE_ASM (the checksums alone can't see that).
# 5. Runs the full gate (make, make overlays) through the build queue.
# 6. Regenerates the README progress block and folds it into the last
#    landed commit (no separate progress commit),
#    then `git merge --ff-only` in the main checkout.
#
# The last line is "LANDED <sha>" (or "VERIFIED <sha>" for --dry-run; exit 0) or "NOT LANDED: <reason>" (exit 1).
# Check both before telling anyone it landed; don't pipe this into grep/tail
# and trust the pipeline's status.
set -uo pipefail
MAIN=$(git rev-parse --show-toplevel)
cd "$MAIN"
fail() { echo "NOT LANDED: $*"; exit 1; }

[ "$MAIN" = "$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")" ] \
    || fail "run this from the main checkout, not a worktree"
[ "$(git symbolic-ref --short HEAD 2>/dev/null)" = master ] || fail "the main checkout is not on master"
git diff --cached --quiet || fail "the main checkout has staged changes"

close=() picks=() dry=0
while (($#)); do
    case "$1" in
        --close) close+=("$2"); shift 2 ;;
        --dry-run) dry=1; shift ;;
        *) picks+=("$1"); shift ;;
    esac
done
((${#picks[@]})) || { sed -n '2,14p' "$0"; exit 2; }

base=$(git rev-parse HEAD)
commits=()
for a in "${picks[@]}"; do
    if git show-ref --verify --quiet "refs/heads/$a"; then
        mapfile -t -O "${#commits[@]}" commits < <(git rev-list --reverse --no-merges "$base..$a")
    elif [[ "$a" =~ ^[0-9a-f]{40}$ ]] && git cat-file -e "$a^{commit}" 2>/dev/null; then
        commits+=("$a")
    else
        fail "$a is neither a local branch nor a full SHA of a known commit"
    fi
done
((${#commits[@]})) || fail "nothing to land: every commit is already on master"

TMP=$MAIN/.verify-land-$$
cleanup() { git worktree remove --force "$TMP" >/dev/null 2>&1; rm -rf "$TMP"; }
trap cleanup EXIT
git worktree add --quiet --detach "$TMP" "$base" || fail "could not create $TMP"
cd "$TMP"

for c in "${commits[@]}"; do
    git cherry-pick --allow-empty -x "$c" >/dev/null 2>&1 || {
        git cherry-pick --abort >/dev/null 2>&1
        fail "$c does not apply on master ($(git log -1 --format=%s "$c")); the worker should rebase"; }
done

mapfile -t changed < <(git diff --name-only "$base" HEAD)
python3 tools/check_no_inline.py || fail "forced inlining check failed"
if [ "${COORDINATOR:-0}" != 1 ]; then
    for f in "${changed[@]}"; do
        case "$f" in
            src/*.c|src/overlays/*/*.c|include/agent[A-Z]*_*.h|docs/*) ;;
            *) fail "$f is outside the agent allowlist (set COORDINATOR=1 to land it anyway)" ;;
        esac
    done
fi
for f in "${changed[@]}"; do
    case "$f" in include/gte_macros.h) continue ;; *.c|*.h) ;; *) continue ;; esac
    [ -e "$f" ] || continue
    # GCC register bindings (`register s32 x asm("s6");`, or `__asm__`) are C, not inline
    # assembly: matched code uses them, so those lines are exempt.
    if sed -E 's/\bregister\b[^;]*\b(asm|__asm__)[[:space:]]*\("\$?[a-z0-9]+"\)//g' "$f" \
        | grep -nE '__asm__|\basm[[:space:]]*\(|\basm[[:space:]]+(volatile|goto)|GLOBAL_ASM|\.include|#[[:space:]]*include[[:space:]]*"[^"]*\.(s|inc|S)"|#[[:space:]]*(define|undef)[[:space:]]+INCLUDE_(ASM|RODATA)|\.(word|byte|half|incbin)[[:space:]]'; then
        fail "$f contains inline assembly or an asm-inclusion trick"
    fi
done

# Generated inputs come from the original binaries, which must be the real ones.
"$MAIN/tools/worker_setup.sh" --no-build >"$TMP.setup.log" 2>&1 || {
    tail -5 "$TMP.setup.log"; rm -f "$TMP.setup.log"; fail "splat could not regenerate assembly"; }
rm -f "$TMP.setup.log"
sha1sum -c --quiet <(sed 's#build/SCUS_942.36#expected/SCUS_942.36#' checksum.sha1) \
    || fail "expected/SCUS_942.36 does not match the committed checksum"
for y in overlays/*.yaml; do
    want=$(sed -n 's/^sha1: //p' "$y"); tgt=$(sed -n 's/^  target_path: //p' "$y")
    [ "$(sha1sum "$tgt" | cut -d' ' -f1)" = "$want" ] || fail "$tgt does not match its committed sha1"
done
[ -z "$(git status --porcelain -- src)" ] || fail "a fresh split changes src/ (sources and splat configs disagree)"

# A matched function going back to INCLUDE_ASM still builds byte-identically.
asm_funcs() { grep -ohE 'INCLUDE_ASM\("[^"]*", *[A-Za-z0-9_]+\)' -r "$@" --include='*.c' | sed -E 's/.*, *([A-Za-z0-9_]+)\)/\1/' | sort -u; }
lost=$(comm -13 <(git archive "$base" src | tar -x -O --wildcards '*.c' | grep -oE 'INCLUDE_ASM\("[^"]*", *[A-Za-z0-9_]+\)' | sed -E 's/.*, *([A-Za-z0-9_]+)\)/\1/' | sort -u) <(asm_funcs src))
[ -z "$lost" ] || fail "functions that were C on master are INCLUDE_ASM again: $(echo $lost)"

"$MAIN/tools/mk" all overlays >"$TMP.build.log" 2>&1 || {
    grep -m8 -E 'Error|error:|undefined|multiple|FAILED' "$TMP.build.log" || tail -5 "$TMP.build.log"
    rm -f "$TMP.build.log"; fail "the main executable or an overlay does not match"; }
ok=$(grep -c ': OK$' "$TMP.build.log"); rm -f "$TMP.build.log"

python3 tools/update_readme.py >/dev/null
if ! git diff --quiet -- README.md; then
    # Fold the refreshed block into the last landed commit: it is a fresh
    # cherry-pick that nothing has published yet.
    git commit --quiet --amend --no-edit -- README.md || fail "could not add the README update"
fi
landed=$(git rev-parse HEAD)
if ((dry)); then echo "VERIFIED $landed (dry run: master unchanged)"; exit 0; fi

cd "$MAIN"
git merge --quiet --ff-only "$landed" \
    || fail "master moved or the main checkout has local edits in these files; verified commit $landed was not merged, rerun"

for n in "${close[@]}"; do
    gh issue close "$n" --comment "Landed on master in $landed (${#commits[@]} commit(s); make and make overlays: $ok images OK). Not pushed yet." >/dev/null \
        || echo "warning: could not close issue $n" >&2
done
echo "LANDED $landed"
