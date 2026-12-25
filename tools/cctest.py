#!/usr/bin/env python3
"""Compile a C function with a candidate toolchain and compare it to the original.

Usage: cctest.py C_FILE FUNC [--gcc 2.7.2] [--aspsx 2.56] [--cflags "-O2 -G0"] [-v]

Relocated fields (HI16/LO16 immediates, J26 targets) are masked for the word
comparison, but what each relocation points to is checked separately: both
sides are resolved to an address (from D_/func_/jtbl_XXXXXXXX names plus any
offset) or, for named library symbols, compared by name. Referring to the
wrong global or the wrong struct offset is therefore a mismatch.
"""
import argparse, os, re, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, 'expected', 'SCUS_942.36')
CROSS = 'mips64-linux-gnu-'


ADDR_RE = re.compile(r'([0-9A-Fa-f]{8})$')


SYM_MAP = {}


def load_symfile(paths):
    for path in paths:
        if not os.path.exists(path):
            continue
        with open(path) as f:
            for line in f:
                m = re.match(r'\s*(?:PROVIDE\(\s*)?(\w+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*\)?\s*;', line)
                if m:
                    SYM_MAP[m.group(1)] = int(m.group(2), 0)


def sym_value(name, off=0):
    """Address for a splat-style symbol name, else the name itself."""
    if name in SYM_MAP:
        return (SYM_MAP[name] + off) & 0xFFFFFFFF
    m = ADDR_RE.search(name)
    return (int(m.group(1), 16) + off) & 0xFFFFFFFF if m else name


def orig_target(mnem, ops):
    m = re.search(r'%(hi|lo)\(([\w.$]+)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)', ops)
    if m:
        return m.group(1), sym_value(m.group(2), int(m.group(3), 0) if m.group(3) else 0)
    m = re.search(r'\((0x[0-9A-Fa-f]+) >> 16\)', ops)
    if m:
        return 'hi', int(m.group(1), 16)
    m = re.search(r'\((0x[0-9A-Fa-f]+) & 0xFFFF\)', ops)
    if m:
        return 'lo', int(m.group(1), 16)
    if mnem in ('jal', 'j') and not ops.startswith('.L'):
        return 'j', sym_value(ops.strip())
    return None


def original(func, cfile=None, asm_dir=None):
    """Return (words, reloc_masks, targets) for FUNC from the split asm."""
    words, masks, targets = [], [], []
    import glob
    base = os.path.join(ROOT, asm_dir) if asm_dir else os.path.join(ROOT, 'asm')
    cands = glob.glob(os.path.join(base, '**', f'{func}.s'), recursive=True)
    if not asm_dir:
        reg_prefix = os.path.join(ROOT, 'asm', 'regions') + os.sep
        cands = [p for p in cands if not p.startswith(reg_prefix)]
    if cfile and len(cands) > 1:
        stem = os.path.splitext(os.path.basename(cfile))[0]
        cands.sort(key=lambda p: f'/{stem}/' not in p)
    if not cands:
        all_s = sorted(glob.glob(os.path.join(base, '**', '*.s'), recursive=True))
        if not asm_dir:
            reg_prefix = os.path.join(ROOT, 'asm', 'regions') + os.sep
            all_s = [p for p in all_s if not p.startswith(reg_prefix)]
        cands = all_s
    else:
        cands = cands[:1]
    for path in cands:
        inside = False
        with open(path) as source:
            lines = source.readlines()
        for line in lines:
            if line.rstrip() == f'glabel {func}':
                inside = True
                continue
            if inside and line.rstrip() == f'endlabel {func}':
                return words, masks, targets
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
                targets.append(orig_target(m.group(2), ops))
    sys.exit(f'{func} not found in asm/')


def require_definition(lines, func):
    """Check before the assembler can fill in an INCLUDE_ASM stub."""
    label = re.compile(rf'\s*{re.escape(func)}:')
    if not any(label.match(line) for line in lines):
        sys.exit(f'{func}: no compiler definition. Check for an INCLUDE_ASM stub or a wrong source file.')


def is_reorder_src(cfile):
    cfg = os.path.join(ROOT, 'config', 'reorder_srcs.txt')
    if not os.path.exists(cfg):
        return False
    rel = os.path.relpath(os.path.abspath(cfile), ROOT)
    for line in open(cfg):
        s = line.strip()
        if s and not s.startswith('#') and s == rel:
            return True
    return False


def compile_c(cfile, func, gcc, aspsx, cflags, verbose, reorder=False, defines=()):
    gdir = os.path.join(ROOT, 'tools', 'gcc', gcc)
    with tempfile.TemporaryDirectory() as td:
        i, s, ms, o = (os.path.join(td, n) for n in ('a.i', 'a.s', 'b.s', 'a.o'))
        cpp_cmd = ['cpp', '-P', '-undef', '-nostdinc', '-I', os.path.join(ROOT, 'include'),
                   '-D_LANGUAGE_C', '-Dmips', '-D__GNUC__=2']
        for d in defines:
            cpp_cmd.append(f'-D{d}')
        cpp_cmd.extend([cfile, '-o', i])
        subprocess.run(cpp_cmd, check=True)
        subprocess.run([os.path.join(gdir, 'cc1'), '-quiet', *cflags.split(), i, '-o', s], check=True)
        with open(s) as fi, open(ms, 'w') as fo:
            if reorder:
                subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'as_reorder.py')],
                               stdin=fi, stdout=fo, check=True)
            else:
                subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'maspsx', 'maspsx.py'),
                                f'--aspsx-version={aspsx}', '--expand-div'], stdin=fi, stdout=fo, check=True)
        with open(ms) as output:
            require_definition(output, func)
            if verbose:
                output.seek(0)
                print(output.read())
        subprocess.run([CROSS + 'as', '-I', ROOT, '-EL', '-mabi=32', '-march=r3000', '-mtune=r3000',
                        '-no-pad-sections', '-G0', '-I', os.path.join(ROOT, 'include'), ms, '-o', o], check=True)
        dump = subprocess.run([CROSS + 'objdump', '-d', '-r', '-z', '--section=.text', o],
                              capture_output=True, text=True, check=True).stdout
    return dump


def parse_dump(dump, func):
    words, masks, relocs, inside = [], [], [], False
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
            relocs.append(None)
            continue
        r = re.match(r'\s+[0-9a-f]+: (R_MIPS_\w+)\s+(\S+)', line)
        if r and masks:
            masks[-1] = 0xFC000000 if r.group(1) == 'R_MIPS_26' else 0xFFFF0000
            relocs[-1] = (r.group(1), r.group(2))
    # strip trailing alignment nops
    while words and words[-1] == 0 and len(words) > 2 and words[-2] != 0x03E00008:
        words.pop(); masks.pop(); relocs.pop()
    return words, masks, compiled_targets(words, relocs)


def compiled_targets(words, relocs):
    """Resolve each relocation to ('hi'|'lo'|'j', address-or-name) using REL addends."""
    out = [None] * len(words)
    for k, r in enumerate(relocs):
        if not r:
            continue
        kind, sym = r
        if sym.startswith('.'):          # section-relative (local labels, jump tables)
            continue
        imm = words[k] & 0xFFFF
        lo_add = imm - 0x10000 if imm & 0x8000 else imm
        if kind == 'R_MIPS_26':
            out[k] = ('j', sym_value(sym))
        elif kind == 'R_MIPS_LO16':
            out[k] = ('lo', sym_value(sym, lo_add))
        elif kind == 'R_MIPS_HI16':
            # full REL addend = (hi_imm << 16) + low addend of the paired LO16
            pair = next((j for j in range(k + 1, len(relocs))
                         if relocs[j] and relocs[j] == ('R_MIPS_LO16', sym)), None)
            low = 0
            if pair is not None:
                li = words[pair] & 0xFFFF
                low = li - 0x10000 if li & 0x8000 else li
            out[k] = ('hi', sym_value(sym, (imm << 16) + low))
    return out


def same_target(o, c):
    if o is None or c is None:
        return True                       # nothing to compare on one side
    if o[0] != c[0]:
        return False
    ov, cv = o[1], c[1]
    if isinstance(ov, int) and isinstance(cv, int):
        if o[0] == 'hi':
            return ((ov + 0x8000) >> 16) & 0xFFFF == ((cv + 0x8000) >> 16) & 0xFFFF
        return ov == cv if o[0] == 'j' else (ov & 0xFFFFFFFF) == (cv & 0xFFFFFFFF)
    return ov == cv


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cfile'); ap.add_argument('func')
    ap.add_argument('--gcc', default='2.7.2')
    ap.add_argument('--aspsx', default='2.56')
    ap.add_argument('--cflags', default='-O2 -G0')
    ap.add_argument('--reorder', action='store_true')
    ap.add_argument('--asm-dir', default=None)
    ap.add_argument('--symfile', action='append', default=[])
    ap.add_argument('-D', '--define', action='append', default=[])
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    load_symfile([os.path.join(ROOT, 'config', 'scratchpad_syms.ld')])
    if a.symfile:
        load_symfile(a.symfile)
    else:
        default_syms = [
            os.path.join(ROOT, 'symbol_addrs.txt'),
            os.path.join(ROOT, 'config', 'main_ovl_syms.txt'),
        ]
        m_ovl = re.search(r'(?:^|/)src/overlays/([^/]+)/', a.cfile.replace(os.sep, '/'))
        if m_ovl:
            default_syms.append(os.path.join(ROOT, 'overlays', f'{m_ovl.group(1)}_syms.txt'))
        load_symfile(default_syms)
    reorder = a.reorder or is_reorder_src(a.cfile)
    ow, om, ot = original(a.func, a.cfile, asm_dir=a.asm_dir)
    while ow and ow[-1] == 0 and len(ow) > 2 and ow[-2] != 0x03E00008:
        ow.pop(); om.pop(); ot.pop()
    cw, cm, ct = parse_dump(compile_c(a.cfile, a.func, a.gcc, a.aspsx, a.cflags, a.v,
                                      reorder=reorder, defines=a.define), a.func)
    n = max(len(ow), len(cw))
    bad = 0
    for k in range(n):
        o = ow[k] if k < len(ow) else None
        c = cw[k] if k < len(cw) else None
        mask = (om[k] if k < len(om) else 0xFFFFFFFF) & (cm[k] if k < len(cm) else 0xFFFFFFFF)
        ok = o is not None and c is not None and (o & mask) == (c & mask)
        tok = ok and same_target(ot[k] if k < len(ot) else None, ct[k] if k < len(ct) else None)
        bad += not tok
        if a.v or not tok:
            fo = f'{o:08X}' if o is not None else '--------'
            fc = f'{c:08X}' if c is not None else '--------'
            why = '' if tok else ('<<' if not ok else f'<< target {ot[k]} vs {ct[k]}')
            print(f'{k*4:4X}: {fo} {fc} {why}')
    print(f'{a.func} gcc={a.gcc} aspsx={a.aspsx} flags="{a.cflags}": '
          f'{"MATCH" if not bad else f"{bad}/{n} words differ"}')
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
