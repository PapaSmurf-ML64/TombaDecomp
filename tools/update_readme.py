#!/usr/bin/env python3
"""Update the status block in README.md with decompilation progress (same logic as progress.py)."""
import argparse, csv, datetime, glob, os, re
from pathlib import Path

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
README = os.path.join(ROOT, 'README.md')
BEGIN, END = '<!-- STATUS-BEGIN -->', '<!-- STATUS-END -->'


# A split can leave old .s files behind. Count only functions owned by
# this source. Accept nested callback parameters, K&R parameter declarations
# and a macro that supplies the body (e.g. POOL208_ALLOC).
DEFINITION = re.compile(
    r'^\w[\w \t*]*?\b(func_[0-9A-F]{8})\s*\('
    r'(?:[^(){};]|\([^(){};]*\))*\)\s*'
    r'(?:(?:[^;{}()]+;\s*)*\{|[A-Z_]\w*\([^;{}()]*\)\s*$)', re.M)


def count(c, asmdir):
    with open(c) as source:
        src = re.sub(r'/\*.*?\*/|//[^\n]*', '', source.read(), flags=re.S)
    defined = set(DEFINITION.findall(src))
    pending = set(re.findall(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\)', src))
    tn = tb = dn = db = 0
    for s in glob.glob(os.path.join(asmdir, '*.s')):
        with open(s) as asm:
            m = re.search(r'nonmatching (\w+), 0x([0-9A-Fa-f]+)', asm.read())
        if not m or (m.group(1) not in pending and m.group(1) not in defined):
            continue
        size = int(m.group(2), 16)
        tn += 1; tb += size
        if m.group(1) not in pending:
            dn += 1; db += size
    return dn, tn, db, tb


def collect_overlays():
    """Count the shared area units once, grouped under x00."""
    rows = []
    common = []
    for c in sorted(glob.glob(os.path.join(ROOT, 'src', 'overlays', '*', '*.c'))):
        ovl = os.path.basename(os.path.dirname(c))
        seg = os.path.basename(c)[:-2]
        if seg.endswith('_common') and ovl != 'x00':
            continue
        counts = count(c, os.path.join(ROOT, 'asm', 'overlays', ovl, 'nonmatchings', seg))
        if seg.endswith('_common'):
            common.append(counts)
        else:
            rows.append((seg,) + counts)
    if common:
        rows.append(('area common (x00..x19)',) + tuple(map(sum, zip(*common))))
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


def progress_bar(done, total):
    width = 20
    ratio = done / max(total, 1)
    filled = round(ratio * width)
    if done < total:
        filled = min(filled, width - 1)
    return f'`{"█" * filled}{"░" * (width - filled)}` {pct(done, total):.2f}%'


def progress_table(rows, heading, label):
    lines = [
        f'### {heading}',
        '',
        f'| {label} | Matched code | Functions | Bytes left |',
        '|---|---|---:|---:|',
    ]
    for name, matched, functions, done, total in sorted(rows, key=lambda row: -row[4]):
        lines.append(
            f'| {name} | {progress_bar(done, total)} | '
            f'{matched:,} / {functions:,} | {total - done:,} |'
        )
    return lines


def psyq_progress(root):
    """Count complete identified objects, including their alignment padding."""
    root = Path(root)
    config = (root / 'scus_942.36.yaml').read_text()
    segments = re.findall(r'^\s*- \[(0x[\da-fA-F]+), (\w+)(?:, ([^\]]+))?\]', config, re.M)
    done = total = size = covered = 0
    for (offset, kind, name), (end, _, _) in zip(segments, segments[1:]):
        if not name.startswith('psyq/'):
            continue
        length = int(end, 16) - int(offset, 16)
        total += 1
        covered += length
        if kind == 'c':
            text = (root / 'src' / (name + '.c')).read_text()
            text = re.sub(r'/\*.*?\*/|//[^\n]*', '', text, flags=re.S)
            if not re.search(r'\bINCLUDE_ASM\s*\(', text) and '{' in text:
                done += 1
                size += length
    return done, total, size, covered


REGION_START = '<!-- REGIONS-BEGIN -->'
REGION_STOP = '<!-- REGIONS-END -->'


def regional_progress(maps, count):
    """Require all 19 maps. An EU row gives the range across slots, never a sum."""
    lines = [
        REGION_START, '### Japanese and European release progress', '',
        'Each release is compared with the same US game functions. Exact hits are unique '
        'byte sequences. Candidates allow address changes. Regional builds have yet to be verified.',
        '',
        '| Release | Boot serial | Unique exact hits | Additional unique candidates | Overlays scanned |',
        '|---|---|---:|---:|---:|',
    ]
    for name, serial, overlays in (
        ('Japan', 'SLPS_011.44', 24),
        ('Europe (En, Fr, De, It, Nl)', 'SCES_013.30', 225),
        ('Europe (En, Es, Pt, Sv, Da)', 'SCES_013.31', 225),
    ):
        totals = []
        for suffix in ([''] if overlays == 24 else [f'-slot{i}' for i in range(9)]):
            path = maps / f'{serial}{suffix}.csv'
            with path.open(newline='') as file:
                rows = list(csv.DictReader(file))
            if len(rows) != count or len({(r['us_file'], r['us_offset']) for r in rows}) != count:
                raise ValueError(f'{path} does not cover {count} distinct US functions')
            totals.append(tuple(sum(r['status'] == status for r in rows)
                                for status in ('exact_unique', 'candidate_unique')))
        exact, candidates = map(span, zip(*totals))
        lines.append(f'| {name} | `{serial}` | {exact} / {count:,} | {candidates} | {overlays} |')
    lines.extend([
        '', 'European hits are per numbered main executable and its 25 overlays. '
        'Each disc has nine sets. [Disc preparation](docs/REGIONS.md) · '
        '[Comparison method and results](docs/REGION_FUNCTIONS.md) · '
        '[Regional PsyQ coverage](docs/files/psyq.md#regional-signatures)',
        REGION_STOP,
    ])
    return '\n'.join(lines)


def span(values):
    lo, hi = min(values), max(values)
    return f'{lo:,}' if lo == hi else f'{lo:,}–{hi:,}'


def block(rows, orows, regions=''):
    main = totals(rows)
    overlays = totals(orows)
    overall = tuple(a + b for a, b in zip(main, overlays))
    matched, functions, done, total = overall
    lib_done, lib_total, lib_size, lib_bytes = psyq_progress(ROOT)
    out = [
        BEGIN,
        f'![Code matched](https://img.shields.io/badge/code-{pct(done, total):.2f}%25-blue) '
        f'![Functions matched](https://img.shields.io/badge/functions-{matched}%2F{functions}-blue)',
        '',
        '| Scope | Matched code | Bytes matched | Functions matched |',
        '|---|---|---:|---:|',
    ]
    for label, (fn, total_fn, size, total_size) in (
        ('Overall', overall), ('Main executable', main), ('Overlays', overlays),
    ):
        out.append(
            f'| **{label}** | {progress_bar(size, total_size)} | '
            f'{size:,} / {total_size:,} | {fn:,} / {total_fn:,} |'
        )
    out += [
        '',
        'Game progress counts shared area-overlay code once. Library progress is separate.',
        '',
        '| Retail library | C coverage | Bytes in complete C objects | Objects matched |',
        '|---|---|---:|---:|',
        f'| [PsyQ 3.7](docs/files/psyq.md) | {progress_bar(lib_size, lib_bytes)} | '
        f'{lib_size:,} / {lib_bytes:,} | {lib_done:,} / {lib_total:,} |',
        '',
        'All 25 configured overlay images rebuild byte-identically.',
        '',
    ]
    if regions:
        out += [regions, '']
    files = [(f'`src/{name}.c`', *counts) for name, *counts in rows]
    overlay_files = [(f'`{name}`', *counts) for name, *counts in orows]
    out += progress_table(files, 'Main executable by file', 'File')
    out += ['']
    out += progress_table(overlay_files, 'Progress by overlay', 'Overlay')
    out += ['', f'_Last updated: {datetime.date.today().isoformat()}_', END]
    return '\n'.join(out)


def main():
    text = open(README).read()
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--region-maps', type=Path, help='refresh the regional table from all 19 CSV maps')
    args = parser.parse_args()
    rows, overlays = collect(), collect_overlays()
    regions = ''
    if args.region_maps:
        regions = regional_progress(args.region_maps, totals(rows)[1] + totals(overlays)[1])
    elif REGION_START in text:
        regions = text[text.index(REGION_START):text.index(REGION_STOP) + len(REGION_STOP)]
    new = block(rows, overlays, regions)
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
