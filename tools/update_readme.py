#!/usr/bin/env python3
"""Update the status block in README.md with decompilation progress (same logic as progress.py)."""
import datetime, glob, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
README = os.path.join(ROOT, 'README.md')
BEGIN, END = '<!-- STATUS-BEGIN -->', '<!-- STATUS-END -->'


def count(c, asmdir):
    src = open(c).read()
    pending = set(re.findall(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\)', src))
    tn = tb = dn = db = 0
    for s in glob.glob(os.path.join(asmdir, '*.s')):
        m = re.search(r'nonmatching (\w+), 0x([0-9A-Fa-f]+)', open(s).read())
        if not m:
            continue
        size = int(m.group(2), 16)
        tn += 1; tb += size
        if m.group(1) not in pending:
            dn += 1; db += size
    return dn, tn, db, tb


def collect_overlays():
    """One row per overlay C file. The area overlays' common module is
    byte-identical in all 17 images, so only x00_common is counted."""
    rows = []
    for c in sorted(glob.glob(os.path.join(ROOT, 'src', 'overlays', '*', '*.c'))):
        ovl = os.path.basename(os.path.dirname(c)); seg = os.path.basename(c)[:-2]
        if seg.endswith('_common') and ovl != 'x00':
            continue
        name = 'area common (x00..x19)' if seg == 'x00_common' else seg
        rows.append((name,) + count(c, os.path.join(ROOT, 'asm', 'overlays', ovl, 'nonmatchings', seg)))
    return rows


def collect():
    rows = []
    for c in sorted(glob.glob(os.path.join(ROOT, 'src', '*.c'))):
        seg = os.path.basename(c)[:-2]
        rows.append((seg,) + count(c, os.path.join(ROOT, 'asm', 'nonmatchings', seg)))
    return rows



def pct(a, b):
    return 100 * a / max(b, 1)


def totals(rows):
    return tuple(sum(r[i] for r in rows) for i in range(1, 5))


def block(rows, orows):
    dn, tn, db, tb = totals(rows)
    on, ot, ob, obt = totals(orows)
    out = [BEGIN,
           f'Game code: **{dn}/{tn} functions**, **{db}/{tb} bytes ({pct(db, tb):.2f}%)** decompiled.',
           '',
           f'Overlays: **{on}/{ot} functions**, **{ob}/{obt} bytes ({pct(ob, obt):.2f}%)** decompiled '
           '(all 25 overlay images rebuild byte-identically).',
           '',
           f'Overall: **{pct(db + ob, tb + obt):.2f}%** of {tb + obt} bytes of game and overlay code.',
           '',
           '| File | Functions | Bytes |',
           '|------|-----------|-------|']
    for seg, a, b, c, d in rows:
        out.append(f'| `src/{seg}.c` | {a}/{b} | {pct(c, d):.2f}% |')
    out += ['', '| Overlay | Functions | Bytes |', '|---------|-----------|-------|']
    for seg, a, b, c, d in orows:
        out.append(f'| {seg} | {a}/{b} | {pct(c, d):.2f}% |')
    out += ['',
            'PsyQ 3.7 library code (~112 KB, 0x8005B38C onward) is identified by signature '
            'and excluded from the percentage.',
            '',
            f'_Last updated: {datetime.date.today().isoformat()}_',
            END]
    return '\n'.join(out)


def main():
    text = open(README).read()
    new = block(collect(), collect_overlays())
    if BEGIN in text and END in text:
        i = text.index(BEGIN); j = text.index(END) + len(END)
        text = text[:i] + new + text[j:]
    else:
        # insert after first paragraph following the title
        lines = text.split('\n')
        k = 0
        while k < len(lines) and (lines[k].startswith('#') or not lines[k].strip()):
            k += 1
        while k < len(lines) and lines[k].strip():
            k += 1
        lines[k:k] = ['', '## Status', '', new]
        text = '\n'.join(lines)
    tmp = README + '.tmp'
    with open(tmp, 'w') as f:
        f.write(text)
    os.replace(tmp, README)


if __name__ == '__main__':
    main()
