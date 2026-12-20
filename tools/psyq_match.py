#!/usr/bin/env python3
"""Match PsyQ library object signatures against a PS-X EXE.

Usage: psyq_match.py EXE SIGDIR [--version V [--dump | --coverage | --us-map]]
Scores each PsyQ version by matched objects; --dump prints per-object hits for one version.
"""
import argparse, csv, json, os, re, sys
from pathlib import Path

def load(exe):
    d = Path(exe).read_bytes()
    return d[0x800:]

def to_re(sig):
    parts = []
    for t in sig.split():
        parts.append(b'.' if t == '??' else re.escape(bytes([int(t, 16)])))
    return re.compile(b''.join(parts), re.S)

def aligned_hits(pattern, body):
    """A preceding unaligned hit must not hide an overlapping aligned one."""
    offset = 0
    while (hit := pattern.search(body, offset)) is not None:
        if hit.start() % 4 == 0:
            yield hit.start()
        offset = (hit.start() // 4 + 1) * 4


def scan(body, vdir):
    hits = {}
    for fn in sorted(os.listdir(vdir)):
        if not fn.endswith('.json'): continue
        lib = fn[:-5]
        for obj in json.loads((Path(vdir) / fn).read_text()):
            sig = obj.get('sig', '').strip()
            if len(sig.split()) < 16: continue
            ms = list(aligned_hits(to_re(sig), body))
            if ms:
                hits[(lib, obj['name'])] = (ms, obj)
    return hits

def coverage(hits):
    """Count each covered byte once, excluding objects with multiple locations."""
    intervals = sorted((ms[0], ms[0] + len(obj['sig'].split()))
                       for ms, obj in hits.values() if len(ms) == 1)
    end = covered = 0
    for lo, hi in intervals:
        covered += max(0, hi - max(end, lo))
        end = max(end, hi)
    return len(intervals), len(hits) - len(intervals), covered


def object_rows(config, reference, body, hits):
    """Map the identified US objects to single-location hits in a second EXE."""
    by_name = {}
    for (lib, name), (locations, obj) in hits.items():
        key = f"psyq/{lib.split('.')[0].lower()}/{name.split('.')[0].lower()}"
        if key in by_name:
            raise ValueError(f'duplicate object name {key}')
        by_name[key] = locations, len(obj['sig'].split())
    parts = re.findall(r'^\s*- \[(0x[\da-fA-F]+), (\w+)(?:, ([^\]]+))?\]', config, re.M)
    for (offset, kind, name), (end, _, _) in zip(parts, parts[1:]):
        if not name.startswith('psyq/') or name.startswith('psyq/extra/'):
            continue
        start = int(offset, 16)
        size = int(end, 16) - start
        if start < 0x800 or size <= 0 or start + size > len(reference):
            raise ValueError(f'invalid reference range for {name}')
        offsets, length = by_name.get(name, ([], 0))
        target = ''
        if not offsets:
            status = 'absent'
        elif len(offsets) != 1:
            status = 'ambiguous'
        elif length != size:
            status = 'size_difference'
        else:
            pos = offsets[0]
            target = pos + 0x800
            status = 'exact' if body[pos:pos+size] == reference[start:start+size] else 'signature_only'
        yield name, kind, start, size, status, len(offsets), target


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe', type=Path)
    parser.add_argument('sigdir', type=Path)
    parser.add_argument('--version')
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--dump', action='store_true')
    mode.add_argument('--coverage', action='store_true')
    mode.add_argument('--us-map', action='store_true',
                      help='write a CSV for the configured US PsyQ 3.7 objects')
    args = parser.parse_args()
    if args.us_map and args.version != '370':
        parser.error('--us-map requires --version 370')
    if (args.coverage or args.dump) and not args.version:
        parser.error('choose --version for this report')
    body = load(args.exe)
    if not args.version:
        for directory in sorted(args.sigdir.iterdir()):
            if directory.is_dir() and directory.name.isdigit():
                hits = scan(body, directory)
                count, repeated, size = coverage(hits)
                print(f'{directory.name:>5}: {len(hits):4d} objects, {size:7d} distinct bytes '
                      f'({count} single-location, {repeated} repeated)')
        return

    hits = scan(body, args.sigdir / args.version)
    if args.us_map:
        root = Path(__file__).resolve().parents[1]
        config = (root / 'scus_942.36.yaml').read_text()
        reference = (root / 'expected/SCUS_942.36').read_bytes()
        writer = csv.writer(sys.stdout)
        writer.writerow(['object', 'us_segment', 'us_offset', 'size', 'status', 'hits', 'target_offset'])
        writer.writerows(object_rows(config, reference, body, hits))
    elif args.coverage:
        unique, repeated, covered = coverage(hits)
        print(f'{args.exe.name} {args.version}: {unique} single-location signatures, '
              f'{repeated} repeated, {covered} distinct bytes covered')
    else:
        for (lib, name), (ms, obj) in sorted(hits.items(), key=lambda x: x[1][0][0]):
            labels = ','.join(l['name'] for l in obj['labels'] if not re.match(r'(loc|text|data)_', l['name']))
            for offset in ms:
                print(f"{0x80010000+offset:08X} {len(obj['sig'].split()):6d} {lib}:{name} {labels}")


def symbols(exe, vdir, text_lo, text_hi):
    """Yield (addr, name) for unique, in-text object matches."""
    body = load(exe)
    out = {}
    for (lib, objn), (ms, obj) in scan(body, vdir).items():
        if len(ms) != 1: continue
        base = 0x80010000 + ms[0]
        if not (text_lo <= base < text_hi): continue
        for l in obj['labels']:
            if re.match(r'(loc|text|data|bss)_', l['name']): continue
            out[base + l['offset']] = (l['name'], lib, objn)
    return out


if __name__ == '__main__':
    main()
