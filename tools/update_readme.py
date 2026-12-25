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


LIBRARY_DEFINITION = re.compile(
    r'^\w[\w \t*]*?\b([A-Za-z_]\w*)\s*\('
    r'(?:[^(){};]|\([^(){};]*\))*\)\s*\{', re.M)


def count(c, asmdir, definition=DEFINITION):
    with open(c) as source:
        src = re.sub(r'/\*.*?\*/|//[^\n]*', '', source.read(), flags=re.S)
    defined = set(definition.findall(src))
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
    """One row per overlay plus one for all shared area code."""
    groups = {}
    for c in sorted(glob.glob(os.path.join(ROOT, 'src', 'overlays', '*', '*.c'))):
        ovl = os.path.basename(os.path.dirname(c))
        seg = os.path.basename(c)[:-2]
        if seg.endswith('_common') and ovl != 'x00':
            continue
        counts = count(c, os.path.join(ROOT, 'asm', 'overlays', ovl, 'nonmatchings', seg))
        group = 'Shared area code' if seg.endswith('_common') else ovl
        groups.setdefault(group, []).append((seg, *counts))
    return [(name, *totals(rows)) for name, rows in groups.items()]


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


def progress_table(rows, heading, label):
    lines = [
        '<details>', f'<summary>{heading}</summary>', '',
        f'| {label} | C coverage | Functions matched | Bytes left |',
        '|---|---:|---:|---:|',
    ]
    for name, matched, functions, done, total in sorted(rows, key=lambda r: (r[3] - r[4], r[0])):
        lines.append(
            f'| {name} | {pct(done, total):.2f}% | '
            f'{matched:,} / {functions:,} | {total - done:,} |'
        )
    return lines + ['', '</details>']


def main_segments(root):
    config = (root / 'scus_942.36.yaml').read_text()
    segments = re.findall(r'^\s*- \[(0x[\da-fA-F]+), (\w+)(?:, ([^\]]+))?\]', config, re.M)
    for (offset, kind, name), (end, _, _) in zip(segments, segments[1:]):
        yield kind, name, int(end, 16) - int(offset, 16)


def psyq_progress(root, extra=False):
    """Count identified objects or the remaining ranges in the library area."""
    root = Path(root)
    groups = []
    contiguous = False
    for kind, name, length in main_segments(root):
        is_extra = name.startswith('psyq/extra/') or bool(re.fullmatch(r'asm_[0-9A-F]{8}', name))
        if (kind not in ('asm', 'c') or extra != is_extra
                or (not extra and not name.startswith('psyq/'))):
            contiguous = False
            continue
        # Adjacent C and assembly runs inside a gap form one original range.
        if not contiguous:
            groups.append([0, 0])
        contiguous = extra
        groups[-1][1] += length
        if kind == 'c':
            source = root / 'src' / (name + '.c')
            text = source.read_text()
            text = re.sub(r'/\*.*?\*/|//[^\n]*', '', text, flags=re.S)
            if re.search(r'\bINCLUDE_ASM\s*\(', text):
                # Only named C definitions earn credit in a mixed object.
                folder = root / 'asm/nonmatchings' / name
                _, _, matched, _ = count(source, folder, LIBRARY_DEFINITION)
                if matched >= length:
                    raise ValueError(f'Check mixed object sizes for {name}')
                groups[-1][0] += matched
            elif '{' in text:
                groups[-1][0] += length
    done = sum(matched == length for matched, length in groups)
    total = len(groups)
    size = sum(matched for matched, _ in groups)
    covered = sum(length for _, length in groups)
    return done, total, size, covered


def _c_source_complete(path, seen=None):
    """Return True if path (following local .c #includes) has C bodies and no INCLUDE_ASM."""
    path = Path(path).resolve()
    if seen is None:
        seen = set()
    if path in seen or not path.exists():
        return False
    seen.add(path)
    code = re.sub(r'/\*.*?\*/|//[^\n]*', '', path.read_text(), flags=re.S)
    if re.search(r'\bINCLUDE_ASM\s*\(', code):
        return False
    has_body = '{' in code
    for inc in re.findall(r'^\s*#\s*include\s*"([^"]+\.c)"', code, re.M):
        if not _c_source_complete(path.parent / inc, seen):
            return False
        has_body = True
    return has_body


def yaml_game_code(root, yaml_path, skip_common=False):
    """Count game code bytes matched in C for a regional splat YAML."""
    root = Path(root)
    text = Path(yaml_path).read_text()
    m = re.search(r'^\s*src_path:\s*(\S+)', text, re.M)
    src_dir = root / m.group(1) if m else root / 'src'
    entries = re.findall(
        r'^\s*- \[(0x[\da-fA-F]+)(?:,\s*([^,\]]+)(?:,\s*([^\]]+))?)?\]', text, re.M)
    matched = total = 0
    complete = True
    found = False
    for (off, kind, name), (end, _, _) in zip(entries, entries[1:]):
        kind = (kind or '').strip()
        name = (name or '').strip()
        if kind not in ('c', 'asm') or name == 'psyq_all' or name.startswith('psyq/'):
            continue
        is_common = name.endswith('_common') or '_effects_part' in name
        length = int(end, 16) - int(off, 16)
        found = True
        in_c = kind == 'c' and _c_source_complete(src_dir / (name + '.c'))
        if not in_c:
            complete = False
        if skip_common and is_common:
            continue
        total += length
        if in_c:
            matched += length
    return matched, total, found and complete


def regional_builds(root):
    """Summarize C build coverage across Japan and both European releases."""
    root = Path(root)
    jp_main = root / 'regions/jp/slps_011.44.yaml'
    eu_main = root / 'regions/eu0/main0.yaml'
    eu_boot_30 = root / 'regions/eu_boot/sces_013.30.yaml'
    eu_boot_31 = root / 'regions/eu_boot/sces_013.31.yaml'
    if not (jp_main.exists() and eu_main.exists()
            and eu_boot_30.exists() and eu_boot_31.exists()):
        return ''

    jp_ovls = sorted((root / 'regions/jp/overlays').glob('*.yaml'))
    eu_ovls = sorted((root / 'regions/eu0/overlays').glob('*.yaml'))

    def collect_set(main_yaml, ovl_yamls, slots=1, boot_yaml=None):
        matched = total = bins_done = bins_total = 0
        if boot_yaml is not None:
            bm, bt, bok = yaml_game_code(root, boot_yaml)
            matched += bm; total += bt
            bins_done += int(bok); bins_total += 1
        mm, mt, mok = yaml_game_code(root, main_yaml)
        matched += mm; total += mt
        bins_done += slots * int(mok); bins_total += slots
        for ovl in ovl_yamls:
            om, ot, ook = yaml_game_code(root, ovl, skip_common=(ovl.stem != 'x00'))
            matched += om; total += ot
            bins_done += slots * int(ook); bins_total += slots
        return matched, total, bins_done, bins_total

    rows = [
        ('Japan', 'SLPS_011.44', collect_set(jp_main, jp_ovls, slots=1)),
        ('Europe (En, Fr, De, It, Nl)', 'SCES_013.30',
         collect_set(eu_main, eu_ovls, slots=9, boot_yaml=eu_boot_30)),
        ('Europe (En, Es, Pt, Sv, Da)', 'SCES_013.31',
         collect_set(eu_main, eu_ovls, slots=9, boot_yaml=eu_boot_31)),
    ]
    all_done = all(m == t and bd == bt for _, _, (m, t, bd, bt) in rows)
    intro = (
        'All regional executables and overlays rebuild byte-for-byte from shared C sources '
        '(287 unique retail binaries across USA, Japan, and Europe). '
        if all_done else
        'Regional builds compile from shared C sources under `regions/`. '
    ) + 'Game code totals count shared area code once and exclude PsyQ library code.'
    lines = [
        '### Regional builds', '', intro, '',
        '| Release | Boot serial | C coverage | Game code bytes | Binaries in C |',
        '|---|---|---:|---:|---:|',
    ]
    for name, serial, (m, t, bd, bt) in rows:
        lines.append(
            f'| {name} | `{serial}` | {pct(m, t):.2f}% | {m:,} / {t:,} | {bd:,} / {bt:,} |'
        )
    lines.extend([
        '', 'Each European disc has a unique boot launcher plus 9 language slots '
        '(`MAIN0.EXE`–`MAIN8.EXE` and 25 overlays each, identical between `SCES_013.30` and `SCES_013.31`).',
        '', '[Disc preparation](docs/REGIONS.md) · '
        '[Comparison method and results](docs/REGION_FUNCTIONS.md) · '
        '[Regional PsyQ coverage](docs/files/psyq.md#regional-signatures)',
    ])
    return '\n'.join(lines)


REGION_START = '<!-- REGIONS-BEGIN -->'
REGION_STOP = '<!-- REGIONS-END -->'


def regional_progress(maps, count):
    """Require all 19 maps. An EU row gives the range across slots, never a sum."""
    methods = set()
    reference = None
    statuses = {'exact_unique', 'exact_ambiguous', 'candidate_unique',
                'candidate_ambiguous', 'absent', 'unavailable'}
    releases = []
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
            functions = {(r['us_file'], int(r['us_offset'])) for r in rows}
            if len(rows) != count or len(functions) != count:
                raise ValueError(f'{path} does not cover {count} distinct US functions')
            if reference is None:
                reference = functions
            elif functions != reference:
                raise ValueError(f'{path} covers a different set of US functions')
            if any(r['status'] not in statuses for r in rows):
                raise ValueError(f'{path} has an unknown comparison status')
            methods.update(r.get('method', 'default') for r in rows)
            totals.append(tuple(sum(r['status'] == status for r in rows)
                                for status in ('exact_unique', 'candidate_unique')))
        exact, candidates = map(span, zip(*totals))
        releases.append(f'| {name} | `{serial}` | {exact} / {count:,} | {candidates} | {overlays} |')
    if methods == {'relocations'}:
        method = 'Candidates differ only in address fields marked by US linker relocations.'
    elif methods == {'default'}:
        method = 'Candidates allow changes to addresses.'
    else:
        raise ValueError('regional maps must use one consistent comparison method')
    lines = [
        REGION_START, '<details>',
        '<summary>US function-body scan (Japan and Europe)</summary>', '',
        f'These scans locate US function bodies in regional files. {method}',
        '',
        '| Release | Boot serial | Unique exact hits | Unique candidates | Overlays scanned |',
        '|---|---|---:|---:|---:|',
    ]
    lines.extend(releases)
    lines.extend([
        '', 'European function counts apply to each of nine sets per disc. Each set has one main program '
        'and 25 overlays.', '', '</details>',
        REGION_STOP,
    ])
    return '\n'.join(lines)


def span(values):
    lo, hi = min(values), max(values)
    return f'{lo:,}' if lo == hi else f'{lo:,}–{hi:,}'


def summary_rows(rows, orows):
    main = totals(rows)
    overlays = totals(orows)
    overall = tuple(a + b for a, b in zip(main, overlays))
    return (
        ('Game total', overall, 'functions'),
        ('Main executable', main, 'functions'),
        ('Overlays', overlays, 'functions'),
        ('PsyQ 3.7', psyq_progress(ROOT), 'objects'),
        ('Other library code', psyq_progress(ROOT, extra=True), 'ranges'),
    )


def block(rows, orows, regions=''):
    out = [
        BEGIN, '### US build', '',
        'The executable and all 25 overlays rebuild byte-for-byte. Coverage measures bytes '
        'matched in C. The game total counts shared area code once and excludes both library rows.', '',
        '| Scope | C coverage | Bytes matched | Completed | Remaining |',
        '|---|---:|---:|---:|---:|',
    ]
    labels = {'Game total': '**Game total**', 'PsyQ 3.7': '[PsyQ 3.7](docs/files/psyq.md)'}
    for label, counts, unit in summary_rows(rows, orows):
        label = labels.get(label, label)
        done, count, size, total = counts
        out.append(
            f'| {label} | {pct(size, total):.2f}% | {size:,} / {total:,} | '
            f'{done:,} / {count:,} {unit} | {count - done:,} |'
        )
    out.append('')
    reg_builds = regional_builds(ROOT)
    if reg_builds:
        out += [reg_builds, '']
    files = [(f'`src/{name}.c`', *counts) for name, *counts in rows]
    overlay_files = [(name, *counts) for name, *counts in orows]
    out += progress_table(files, 'US executable by source file', 'Source file')
    out += ['']
    out += progress_table(overlay_files, 'US overlays and shared code', 'Overlay')
    if regions:
        out += ['', regions]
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
        existing = text[text.index(REGION_START):text.index(REGION_STOP) + len(REGION_STOP)]
        if 'Regional C builds are unverified.' not in existing:
            regions = existing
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
