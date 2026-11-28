#!/usr/bin/env python3
"""Update the status block in README.md with decompilation progress (same logic as progress.py)."""
import datetime, glob, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
README = os.path.join(ROOT, 'README.md')
BEGIN, END = '<!-- STATUS-BEGIN -->', '<!-- STATUS-END -->'


def collect():
    rows = []
    for c in sorted(glob.glob(os.path.join(ROOT, 'src', '*.c'))):
        seg = os.path.basename(c)[:-2]
        src = open(c).read()
        pending = set(re.findall(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\)', src))
        tn = tb = dn = db = 0
        for s in glob.glob(os.path.join(ROOT, 'asm', 'nonmatchings', seg, '*.s')):
            m = re.search(r'nonmatching (\w+), 0x([0-9A-Fa-f]+)', open(s).read())
            if not m:
                continue
            size = int(m.group(2), 16)
            tn += 1; tb += size
            if m.group(1) not in pending:
                dn += 1; db += size
        rows.append((seg, dn, tn, db, tb))
    return rows


def pct(a, b):
    return 100 * a / max(b, 1)


def block(rows):
    dn = sum(r[1] for r in rows); tn = sum(r[2] for r in rows)
    db = sum(r[3] for r in rows); tb = sum(r[4] for r in rows)
    out = [BEGIN,
           f'Game code: **{dn}/{tn} functions**, **{db}/{tb} bytes ({pct(db, tb):.2f}%)** decompiled.',
           '',
           '| File | Functions | Bytes |',
           '|------|-----------|-------|']
    for seg, a, b, c, d in rows:
        out.append(f'| `src/{seg}.c` | {a}/{b} | {pct(c, d):.2f}% |')
    out += ['',
            'PsyQ 3.7 library code (~112 KB, 0x8005B38C onward) is identified by signature '
            'and excluded from the percentage.',
            '',
            f'_Last updated: {datetime.date.today().isoformat()}_',
            END]
    return '\n'.join(out)


def main():
    text = open(README).read()
    new = block(collect())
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
