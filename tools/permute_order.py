#!/usr/bin/env python3
"""Search statement orders inside one function to fix scheduling mismatches.

Usage: permute_order.py C_FILE FUNC [--rounds N] [--write]

Hill-climbs over swaps of adjacent *simple* statements (single-line
assignments or calls ending in ';' at the same indentation, not control
flow) inside FUNC's body, scoring each candidate with tools/cctest.py
(number of differing words, relocation targets included). Works on a
temporary copy; with --write it updates C_FILE only if an exact MATCH is
found. Statement order changes semantics only when the statements depend on
each other, so review any result: a MATCH under cctest plus the full
tools/commit_verified.sh check is required anyway.
"""
import argparse, os, re, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CONTROL = re.compile(r'^\s*(if|else|for|while|do|switch|case|default|return|break|continue|goto|\}|\{)\b')


def score(path, func):
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'cctest.py'), path, func],
                       capture_output=True, text=True, cwd=ROOT)
    last = (r.stdout.strip().splitlines() or ['error'])[-1]
    if last.endswith('MATCH'):
        return 0
    m = re.search(r'(\d+)/\d+ words differ', last)
    return int(m.group(1)) if m else 10**6


def body_range(lines, func):
    start = next((i for i, l in enumerate(lines)
                  if re.match(rf'^\w[\w\s\*]*?\b{func}\s*\(', l) and not l.rstrip().endswith(';')), None)
    if start is None:
        sys.exit(f'{func}: definition not found')
    depth, opened = 0, False
    for i in range(start, len(lines)):
        depth += lines[i].count('{') - lines[i].count('}')
        opened |= '{' in lines[i]
        if opened and depth == 0:
            return start, i
    sys.exit(f'{func}: unbalanced braces')


def simple(l):
    s = l.strip()
    return s.endswith(';') and not CONTROL.match(l) and not s.startswith(('/*', '//')) \
        and s.count(';') == 1 and not re.match(r'^(static|extern|register|const|[us](8|16|32)\b|int\b|char\b|short\b|void\b)', s)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cfile'); ap.add_argument('func')
    ap.add_argument('--rounds', type=int, default=6)
    ap.add_argument('--write', action='store_true')
    a = ap.parse_args()
    with tempfile.TemporaryDirectory(dir=os.path.dirname(os.path.abspath(a.cfile))) as td:
        work = os.path.join(td, os.path.basename(a.cfile))
        shutil.copy(a.cfile, work)
        lines = open(work).read().split('\n')
        best = score(work, a.func)
        print(f'start: {best} words differ')
        for rnd in range(a.rounds):
            improved = False
            s, e = body_range(lines, a.func)
            for i in range(s + 1, e - 1):
                if best == 0:
                    break
                l1, l2 = lines[i], lines[i + 1]
                if not (simple(l1) and simple(l2)):
                    continue
                if len(l1) - len(l1.lstrip()) != len(l2) - len(l2.lstrip()):
                    continue
                lines[i], lines[i + 1] = l2, l1
                open(work, 'w').write('\n'.join(lines))
                sc = score(work, a.func)
                if sc < best:
                    best, improved = sc, True
                    print(f'round {rnd}: swap lines {i + 1}/{i + 2} -> {sc}')
                else:
                    lines[i], lines[i + 1] = l1, l2
            if best == 0 or not improved:
                break
        open(work, 'w').write('\n'.join(lines))
        print('MATCH' if best == 0 else f'best: {best} words differ')
        if best == 0 and a.write:
            shutil.copy(work, a.cfile)
            print(f'wrote {a.cfile}')
        elif best == 0:
            print('re-run with --write to apply')


main()
