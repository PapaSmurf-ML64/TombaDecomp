#!/usr/bin/env python3
"""Generate overlays/<name>.yaml (+ <name>_syms.txt) for a Tomba overlay image.

Usage: gen_overlay.py NAME [--code-start OFF] [--code-end OFF] [--force]

All Tomba overlays load at 0x800E7388. Layout heuristics (override with flags):
- header: leading words that are small ids or pointers into the image; code
  starts at the first word that is neither.
- code end: the first `jr $ra` + delay slot after the last function prologue
  (`addiu $sp, $sp, -N`).
- every header pointer into the code range is declared as a function, since
  the header is the overlay's entry table (needed to link; they are labels, not function starts).
"""
import argparse, hashlib, os, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VRAM = 0x800E7388
TEMPLATE = open(os.path.join(ROOT, 'overlays', 'gover.yaml')).read()


def words(d):
    return [struct.unpack_from('<I', d, o)[0] for o in range(0, len(d) - 3, 4)]


def layout(d):
    w = words(d)
    lo, hi = VRAM, VRAM + len(d)
    i = 0
    while i < len(w) and (w[i] < 0x1000 or lo <= w[i] < hi):
        i += 1
    code_start = i * 4
    entries = sorted({x for x in w[:i] if lo + code_start <= x < hi and x % 4 == 0})
    prologues = [k for k, x in enumerate(w) if x >> 16 == 0x27BD and x & 0x8000]
    last = prologues[-1] if prologues else i
    end = next((k for k in range(last, len(w)) if w[k] == 0x03E00008), len(w) - 2)
    code_end = (end + 2) * 4
    return code_start, code_end, entries


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('name')
    ap.add_argument('--code-start', type=lambda s: int(s, 0))
    ap.add_argument('--code-end', type=lambda s: int(s, 0))
    ap.add_argument('--force', action='store_true')
    ap.add_argument('--data-island', type=lambda s: int(s, 0),
                    help='offset where a data block starts inside the code range; '
                         'it ends at the next function prologue (area overlays: 0x2CA10)')
    a = ap.parse_args()
    base = a.name.lower()
    img = os.path.join(ROOT, 'expected', 'overlays', a.name.upper() + '.BIN')
    d = open(img, 'rb').read()
    cs, ce, entries = layout(d)
    cs = a.code_start if a.code_start is not None else cs
    ce = a.code_end if a.code_end is not None else ce
    yml = os.path.join(ROOT, 'overlays', base + '.yaml')
    if os.path.exists(yml) and not a.force:
        sys.exit(f'{yml} exists (use --force)')
    t = TEMPLATE
    t = t.replace('name: GOVER', f'name: {a.name.upper()}')
    t = t.replace(t.split('\n')[1], f'sha1: {hashlib.sha1(d).hexdigest()}')
    t = t.replace('gover', base).replace('GOVER.BIN', a.name.upper() + '.BIN')
    subs = [f'      - [0x0, rodata, header]'] if cs else []
    head, _, _ = t.partition('segments:\n')
    head = head + 'segments:\n'
    def seg(name, start, subs_):
        return (f'  - name: {name}\n    type: code\n    align: 4\n    start: 0x{start:X}\n'
                f'    vram: 0x{VRAM + start:X}\n    subsegments:\n' +
                ''.join(f'      - {x}\n' for x in subs_))
    hdr = ['[0x0, rodata, header]'] if cs else []
    if a.data_island:
        w = words(d)
        k = a.data_island // 4
        end = next(j for j in range(k, len(w)) if w[j] >> 16 == 0x27BD and w[j] & 0x8000) * 4
        body = seg(f'{base}_common', 0, hdr + [f'[0x{cs:X}, c, {base}_common]'])
        body += seg(f'{base}_data', a.data_island, [f'[0x{a.data_island:X}, data, {base}_data]'])
        area = [f'[0x{end:X}, c, {base}]'] + ([f'[0x{ce:X}, data, tail]'] if ce < len(d) else [])
        body += seg(base, end, area)
    else:
        body = seg(base, 0, hdr + [f'[0x{cs:X}, c, {base}]'] +
                   ([f'[0x{ce:X}, data, tail]'] if ce < len(d) else []))
    t = head + body + f'  - [0x{len(d):X}]\n'
    open(yml, 'w').write(t)
    with open(os.path.join(ROOT, 'overlays', base + '_syms.txt'), 'w') as f:
        for e in entries:
            # Header pointers are jump-table targets inside functions, not
            # function starts: declare them as global labels so splat keeps
            # the containing functions whole.
            f.write(f'func_{e:08X} = 0x{e:08X}; // type:label\n')
    print(f'{a.name}: size 0x{len(d):X} header 0x{cs:X} code 0x{cs:X}-0x{ce:X} '
          f'tail 0x{len(d) - ce:X} entries {len(entries)}')


main()
