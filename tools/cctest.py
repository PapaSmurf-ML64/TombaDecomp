#!/usr/bin/env python3
"""Compile a C function with a candidate toolchain and compare it to the original.

Usage: cctest.py C_FILE FUNC [--gcc 2.7.2] [--aspsx 2.56] [--cflags "-O2 -G0"] [-v]

Relocated fields (HI16/LO16 immediates, J26 targets) are masked on both sides,
so symbol addresses don't need to be known yet.
"""
import argparse, os, re, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, 'expected', 'SCUS_942.36')
CROSS = 'mips64-linux-gnu-'


def original(func):
    """Return (words, reloc_masks) for FUNC from the split asm."""
    words, masks = [], []
    inside = False
    import glob
    cands = glob.glob(os.path.join(ROOT, 'asm', '**', f'{func}.s'), recursive=True) or \
        sorted(glob.glob(os.path.join(ROOT, 'asm', '**', '*.s'), recursive=True))
    for path in cands:
        for line in open(path):
            if line.startswith(f'glabel {func}'):
                inside = True
                continue
            if inside and line.startswith(f'endlabel {func}'):
                return words, masks
            if inside:
                m = re.match(r'\s*/\* [0-9A-F]+ [0-9A-F]+ ([0-9A-F]{8}) \*/\s+(\S+)\s*(.*)', line)
                if not m:
                    continue
                w = struct.unpack('<I', bytes.fromhex(m.group(1)))[0]
                ops = m.group(3)
                mask = 0xFFFFFFFF
                if '%hi(' in ops or '%lo(' in ops:
                    mask = 0xFFFF0000
                elif m.group(2) in ('jal', 'j') and not ops.startswith('.L'):
                    mask = 0xFC000000
                words.append(w)
                masks.append(mask)
    sys.exit(f'{func} not found in asm/')


def compile_c(cfile, gcc, aspsx, cflags, verbose):
    gdir = os.path.join(ROOT, 'tools', 'gcc', gcc)
    with tempfile.TemporaryDirectory() as td:
        i, s, ms, o = (os.path.join(td, n) for n in ('a.i', 'a.s', 'b.s', 'a.o'))
        subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I', os.path.join(ROOT, 'include'),
                        '-D_LANGUAGE_C', '-Dmips', '-D__GNUC__=2', cfile, '-o', i], check=True)
        subprocess.run([os.path.join(gdir, 'cc1'), '-quiet', *cflags.split(), i, '-o', s], check=True)
        with open(s) as fi, open(ms, 'w') as fo:
            subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'maspsx', 'maspsx.py'),
                            f'--aspsx-version={aspsx}', '--expand-div'], stdin=fi, stdout=fo, check=True)
        if verbose:
            print(open(ms).read())
        subprocess.run([CROSS + 'as', '-I', ROOT, '-EL', '-mabi=32', '-march=r3000', '-mtune=r3000',
                        '-no-pad-sections', '-G0', '-I', os.path.join(ROOT, 'include'), ms, '-o', o], check=True)
        dump = subprocess.run([CROSS + 'objdump', '-d', '-r', '-z', '--section=.text', o],
                              capture_output=True, text=True, check=True).stdout
    return dump


def parse_dump(dump, func):
    words, masks, inside = [], [], False
    for line in dump.splitlines():
        if re.match(rf'^[0-9a-f]+ <{re.escape(func)}>:', line):
            inside = True
            continue
        if inside and re.match(r'^[0-9a-f]+ <', line):
            break
        if not inside:
            continue
        m = re.match(r'\s+([0-9a-f]+):\s+([0-9a-f]{8})\s', line)
        if m:
            words.append(int(m.group(2), 16))
            masks.append(0xFFFFFFFF)
            continue
        r = re.match(r'\s+[0-9a-f]+: (R_MIPS_\w+)', line)
        if r and masks:
            masks[-1] = 0xFC000000 if r.group(1) == 'R_MIPS_26' else 0xFFFF0000
    # strip trailing alignment nops
    while words and words[-1] == 0 and len(words) > 2 and words[-2] != 0x03E00008:
        words.pop(); masks.pop()
    return words, masks


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cfile'); ap.add_argument('func')
    ap.add_argument('--gcc', default='2.7.2')
    ap.add_argument('--aspsx', default='2.56')
    ap.add_argument('--cflags', default='-O2 -G0')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    ow, om = original(a.func)
    while ow and ow[-1] == 0 and len(ow) > 2 and ow[-2] != 0x03E00008:
        ow.pop(); om.pop()
    cw, cm = parse_dump(compile_c(a.cfile, a.gcc, a.aspsx, a.cflags, a.v), a.func)
    n = max(len(ow), len(cw))
    bad = 0
    for k in range(n):
        o = ow[k] if k < len(ow) else None
        c = cw[k] if k < len(cw) else None
        mask = (om[k] if k < len(om) else 0xFFFFFFFF) & (cm[k] if k < len(cm) else 0xFFFFFFFF)
        ok = o is not None and c is not None and (o & mask) == (c & mask)
        bad += not ok
        if a.v or not ok:
            fo = f'{o:08X}' if o is not None else '--------'
            fc = f'{c:08X}' if c is not None else '--------'
            print(f'{k*4:4X}: {fo} {fc} {"" if ok else "<<"}')
    print(f'{a.func} gcc={a.gcc} aspsx={a.aspsx} flags="{a.cflags}": '
          f'{"MATCH" if not bad else f"{bad}/{n} words differ"}')
    sys.exit(1 if bad else 0)


main()
