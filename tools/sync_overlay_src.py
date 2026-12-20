#!/usr/bin/env python3
"""Re-split overlays and reconcile their C files with splat's function list.

Usage: sync_overlay_src.py [NAME...]   (default: every overlays/*.yaml)

For each overlay C file:
- functions splat no longer produces lose their INCLUDE_ASM line (and a
  NONMATCHING note directly above it); a decompiled body for a vanished
  function is reported and left for a human to resolve;
- functions splat now produces but the file lacks get an INCLUDE_ASM line,
  inserted in address order;
- decompiled C for existing functions is never touched.
"""
import glob, os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# Matches ANSI and K&R definitions (K&R parameter declarations sit between
# the parameter list and the opening brace).
FUNC_DEF = re.compile(r'^\w[\w\s\*]*?\b(func_[0-9A-F]{8})\s*\([^)]*\)\s*(?:[^;{()]*;\s*)*\{', re.M)


def split(name):
    """Fresh split with the overlay's sources moved aside (splat's asm output
    depends on whether the C file exists)."""
    src = os.path.join(ROOT, 'src', 'overlays', name)
    keep = src + '.keep'
    if os.path.isdir(src):
        shutil.move(src, keep)
    shutil.rmtree(os.path.join(ROOT, 'asm', 'overlays', name), ignore_errors=True)
    subprocess.run([os.path.join(ROOT, '.venv', 'bin', 'python'), '-m', 'splat', 'split',
                    f'overlays/{name}.yaml'], cwd=ROOT, capture_output=True)
    fresh = {}
    for c in glob.glob(os.path.join(src, '*.c')):
        fresh[os.path.basename(c)] = open(c).read()
    shutil.rmtree(src, ignore_errors=True)
    if os.path.isdir(keep):
        shutil.move(keep, src)
    return fresh


def reconcile(path, fresh_text, seg_asm):
    have = {os.path.basename(p)[:-2] for p in glob.glob(os.path.join(seg_asm, '*.s'))}
    if not os.path.exists(path):
        open(path, 'w').write(fresh_text)
        return 0, 0, []
    src = open(path).read()
    if re.search(r'^#include "\.\./x00/x00_(?:(?:effects|contact|movement)_)?common\.c"', src, re.M):
        return 0, 0, []                  # shares x00's common-module source
    removed = 0

    def drop(m):
        nonlocal removed
        if m.group(2) in have:
            return m.group(0)
        removed += 1
        return ''
    src = re.sub(r'(/\* NONMATCHING[^\n]*\*/\n)?INCLUDE_ASM\("[^"]+", (\w+)\);\n\n?', drop, src)
    present = set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\)', src)) | set(FUNC_DEF.findall(src))
    orphans = [f for f in FUNC_DEF.findall(src) if f not in have]
    # Standalone rodata belongs at a specific point in the C file. Its
    # address is unrelated to where an INCLUDE_ASM stub would go.
    present.update(re.findall(r'INCLUDE_RODATA\("[^"]+", (\w+)\)', src))
    missing = sorted(have - present)
    asm_dir = re.search(r'INCLUDE_ASM\("([^"]+)"', fresh_text).group(1)
    stub_re = re.compile(r'^INCLUDE_ASM\("[^"]+", (func_[0-9A-F]{8})\);\n\n?', re.M)

    def entries(text):
        """(position, address) of every stub and real definition, file order.
        Prototypes/declarations are not entries."""
        out = [(m.start(), int(m.group(1)[5:], 16)) for m in stub_re.finditer(text)]
        out += [(text.rfind('\n', 0, m.start()) + 1, int(m.group(1)[5:], 16))
                for m in FUNC_DEF.finditer(text)]
        return sorted(out)

    # Stubs that sit out of address order (e.g. inserted among declarations)
    # are taken out and re-inserted like missing ones.
    misplaced = []
    while True:
        ents = entries(src)
        bad = None
        for (p0, a0), (p1, a1) in zip(ents, ents[1:]):
            if a1 < a0:
                bad = p1 if stub_re.match(src, p1) else (p0 if stub_re.match(src, p0) else None)
                break
        if bad is None:
            break
        m = stub_re.match(src, bad)
        misplaced.append(m.group(1))
        src = src[:m.start()] + src[m.end():]
    for f in sorted(set(missing) | set(misplaced)):
        line = f'INCLUDE_ASM("{asm_dir}", {f});\n\n'
        addr = int(f[5:], 16)
        later = [p for p, a in entries(src) if a > addr]
        if later:
            # insert before the definition's leading comment block, if any
            pos = later[0]
            while True:
                prev = src.rfind('\n', 0, pos - 1) + 1
                if pos > 0 and src[prev:pos].lstrip().startswith(('/*', '*', ' *')):
                    pos = prev
                else:
                    break
            src = src[:pos] + line + src[pos:]
        else:
            src = src.rstrip('\n') + '\n\n' + line
    open(path, 'w').write(src)
    return removed, len(missing) + len(misplaced), orphans


def main():
    names = sys.argv[1:] or [os.path.basename(y)[:-5] for y in sorted(glob.glob(os.path.join(ROOT, 'overlays', '*.yaml')))]
    for name in names:
        fresh = split(name)
        for fname, text in sorted(fresh.items()):
            seg = fname[:-2]
            path = os.path.join(ROOT, 'src', 'overlays', name, fname)
            os.makedirs(os.path.dirname(path), exist_ok=True)
            r, a, orphans = reconcile(path, text, os.path.join(ROOT, 'asm', 'overlays', name, 'nonmatchings', seg))
            note = f'  ORPHAN C BODIES: {orphans}' if orphans else ''
            if r or a or orphans:
                print(f'{name}/{fname}: -{r} stale, +{a} new{note}')


main()
