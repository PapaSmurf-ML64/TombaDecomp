#!/usr/bin/env python3
"""Build, split, verify, and cctest regional targets (eu0..eu8, jp)."""
import argparse
import hashlib
import os
import pathlib
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import eu_slots
import update_readme

CROSS = "mips64-linux-gnu-"
ASFLAGS = ["-EL", "-mabi=32", "-march=r3000", "-mtune=r3000", "-no-pad-sections", "-G0", "-Iinclude"]
CPPFLAGS = ["-P", "-undef", "-nostdinc", "-Iinclude", "-D_LANGUAGE_C", "-Dmips", "-D__GNUC__=2"]


def region_meta(reg):
    if reg == "jp":
        return {"basename": "slps_011.44", "bin": "SLPS_011.44", "ovl_vram": 0x800E9AF8, "defines": ["VERSION_JP"]}
    m = re.fullmatch(r"eu([0-8])", reg)
    if m:
        slot = int(m.group(1))
        vrams = [0x800E7B28, 0x800E7B40, 0x800E7B60, 0x800E7B58, 0x800E7B50,
                 0x800E7B50, 0x800E7B50, 0x800E7B30, 0x800E7B50]
        return {"basename": f"main{slot}", "bin": f"MAIN{slot}", "ovl_vram": vrams[slot],
                "defines": ["VERSION_EU", f"VERSION_EU_SLOT_{slot}"]}
    raise ValueError(f"unknown region {reg}")


def load_reorder_srcs():
    cfg = ROOT / "config" / "reorder_srcs.txt"
    if not cfg.exists():
        return set()
    return {l.strip() for l in cfg.read_text().splitlines() if l.strip() and not l.strip().startswith("#")}


def ensure_scratchpad_syms():
    out = ROOT / "build" / "scratchpad_syms.txt"
    named = ROOT / "config" / "scratchpad_syms.ld"
    out.parent.mkdir(parents=True, exist_ok=True)
    syms = set()
    for p in list((ROOT / "src").glob("*.c")) + list((ROOT / "src" / "overlays").glob("*/*.c")):
        syms.update(re.findall(r"D_1F80[0-9A-F]{4}", p.read_text()))
    prefix = named.read_text() if named.exists() else ""
    if prefix and not prefix.endswith("\n"):
        prefix += "\n"
    content = prefix + "\n".join(f"{s} = 0x{s[2:]};" for s in sorted(syms)) + "\n"
    if not out.exists() or out.read_text() != content:
        out.write_text(content)
    return out


def split_yaml(yml_path, preserve_dir):
    """Run splat on yml_path without modifying existing files under preserve_dir."""
    keep = preserve_dir.with_name(preserve_dir.name + ".splat_keep")
    if keep.exists():
        raise RuntimeError(f"stale backup dir {keep}")
    preserve_dir.rename(keep)
    try:
        subprocess.run(
            [str(ROOT / ".venv" / "bin" / "python"), "-m", "splat", "split", str(yml_path)],
            cwd=ROOT, check=True,
        )
    finally:
        if preserve_dir.exists():
            subprocess.run(["rm", "-rf", str(preserve_dir)], check=True)
        keep.rename(preserve_dir)


def parse_ld_objs(ld_path):
    """Return unique .o paths referenced by a splat linker script."""
    objs = []
    seen = set()
    for m in re.finditer(r"(build/[^\s();]+\.o)\(", ld_path.read_text()):
        p = m.group(1)
        if p not in seen:
            seen.add(p)
            objs.append(p)
    return objs


def build_obj(obj_rel, build_prefix, defines, reorder_srcs):
    """Build one .o file from its corresponding .s or .c source."""
    obj_path = ROOT / obj_rel
    if not obj_rel.startswith(build_prefix + "/"):
        raise ValueError(f"unexpected object path {obj_rel} for prefix {build_prefix}")
    src_rel = obj_rel[len(build_prefix) + 1:]
    obj_path.parent.mkdir(parents=True, exist_ok=True)
    if src_rel.startswith("asm/"):
        s_path = ROOT / pathlib.Path(src_rel).with_suffix(".s")
        subprocess.run([CROSS + "as", *ASFLAGS, "-o", str(obj_path), str(s_path)], cwd=ROOT, check=True)
    elif src_rel.startswith("src/"):
        c_rel = str(pathlib.Path(src_rel).with_suffix(".c"))
        c_path = ROOT / c_rel
        cpp_cmd = ["cpp", *CPPFLAGS, *[f"-D{d}" for d in defines], str(c_path)]
        use_reorder = c_rel in reorder_srcs
        mid_cmd = (
            [sys.executable, "tools/as_reorder.py"] if use_reorder
            else [sys.executable, "tools/maspsx/maspsx.py", "--aspsx-version=2.56", "--expand-div"]
        )
        p1 = subprocess.Popen(cpp_cmd, cwd=ROOT, stdout=subprocess.PIPE)
        p2 = subprocess.Popen(["tools/gcc/2.7.2/cc1", "-O2", "-G0", "-quiet"], cwd=ROOT, stdin=p1.stdout, stdout=subprocess.PIPE)
        p3 = subprocess.Popen(mid_cmd, cwd=ROOT, stdin=p2.stdout, stdout=subprocess.PIPE)
        p4 = subprocess.Popen([CROSS + "as", *ASFLAGS, "-o", str(obj_path)], cwd=ROOT, stdin=p3.stdout)
        p1.stdout.close(); p2.stdout.close(); p3.stdout.close()
        rc = p4.wait()
        p3.wait(); p2.wait(); p1.wait()
        if rc != 0 or p1.returncode != 0 or p2.returncode != 0 or p3.returncode != 0:
            raise subprocess.CalledProcessError(rc or 1, cpp_cmd)
    else:
        raise ValueError(f"unknown source root for {obj_rel}")


def write_bss_syms(sym_file, out_file):
    lines = [re.sub(r"\s*//.*", "", l) for l in sym_file.read_text().splitlines() if "absolute:True" in l]
    out_file.write_text("\n".join(lines) + "\n")


def yaml_sha1(yml_path):
    m = re.search(r"^sha1:\s*([0-9a-fA-F]+)", yml_path.read_text(), re.M)
    if not m:
        raise ValueError(f"missing sha1 in {yml_path}")
    return m.group(1).lower()


def fix_auto_label_collisions(asm_dir, sym_file, prefix):
    """Detect duplicate auto-generated dlabel/glabel symbols in split asm and alias them."""
    dup_addrs = set()
    existing = set()
    for l in sym_file.read_text().splitlines():
        m = re.match(r"^(\S+)\s*=\s*0x([0-9A-Fa-f]+);", l.strip())
        if m:
            existing.add(m.group(1))
    for sfile in sorted(asm_dir.rglob("*.s")):
        txt = sfile.read_text()
        seen = {}
        for m in re.finditer(r"^(?:dlabel|glabel)\s+((?:D|func)_([0-9A-F]{8}))\n\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})", txt, re.M):
            name, hex_in_name, actual = m.group(1), m.group(2), m.group(3)
            seen.setdefault(name, []).append((hex_in_name, actual))
        for name, occs in seen.items():
            if len(occs) > 1:
                for hex_in_name, actual in occs:
                    if actual == hex_in_name:
                        alias = f"{prefix}_{actual}"
                        if alias not in existing:
                            dup_addrs.add((alias, actual, name.startswith("func_")))
    if not dup_addrs:
        return False
    lines = [f"{alias} = 0x{addr};{' // type:func' if is_fn else ''}" for alias, addr, is_fn in sorted(dup_addrs)]
    with open(sym_file, "a") as f:
        f.write("\n// Auto-resolved splat label collisions\n" + "\n".join(lines) + "\n")
    return True


def build_main(reg, do_split=False, jobs=4):
    meta = region_meta(reg)
    m_eu = re.fullmatch(r"eu([1-8])", reg)
    if m_eu:
        yml, sym_file = eu_slots.generate_slot_main_cfg(int(m_eu.group(1)))
    else:
        yml = ROOT / "regions" / reg / f"{meta['basename']}.yaml"
        sym_file = ROOT / "regions" / reg / "symbol_addrs.txt"
    build_prefix = f"build/regions/{reg}"
    build_dir = ROOT / build_prefix
    build_dir.mkdir(parents=True, exist_ok=True)
    if do_split or not (build_dir / f"{meta['basename']}.ld").exists():
        split_yaml(yml, ROOT / "src")
        if m_eu and fix_auto_label_collisions(ROOT / "asm" / "regions" / reg, sym_file, f"D_{reg}"):
            split_yaml(yml, ROOT / "src")
    ld_path = build_dir / f"{meta['basename']}.ld"
    objs = parse_ld_objs(ld_path)
    reorder_srcs = load_reorder_srcs()
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        list(ex.map(lambda o: build_obj(o, build_prefix, meta["defines"], reorder_srcs), objs))
    bss_file = build_dir / "bss_syms.txt"
    write_bss_syms(sym_file, bss_file)
    scratchpad = ensure_scratchpad_syms()
    elf = build_dir / f"{meta['basename']}.elf"
    subprocess.run(
        [CROSS + "ld", "-EL", "-m", "elf32ltsmip", "--no-check-sections", "-nostdlib",
         "-T", str(ld_path),
         "-T", str(build_dir / "undefined_funcs_auto.txt"),
         "-T", str(build_dir / "undefined_syms_auto.txt"),
         "-T", str(bss_file),
         "-T", str(scratchpad),
         "-Map", str(build_dir / f"{meta['basename']}.map"),
         "-o", str(elf)],
        cwd=ROOT, check=True,
    )
    out_bin = build_dir / meta["bin"]
    subprocess.run([CROSS + "objcopy", "-O", "binary", str(elf), str(out_bin)], cwd=ROOT, check=True)
    got = hashlib.sha1(out_bin.read_bytes()).hexdigest()
    exp = yaml_sha1(yml)
    ok = (got == exp)
    print(f"[{reg}] {meta['bin']}: {'OK' if ok else 'FAILED'}")

    # Refresh main_syms.ld and main_syms_abs.txt whenever ELF linked cleanly
    nm_out = subprocess.check_output([CROSS + "nm", str(elf)], text=True, env={**os.environ, "LC_ALL": "C"})
    msyms = set()
    for line in nm_out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in "TtDdBbRrAa":
            a = int(parts[0], 16)
            if (a < meta["ovl_vram"] or a > 0x801FFFFF) and not (0x1F800000 <= a <= 0x1F800FFF):
                msyms.add(f"{parts[2]} = 0x{parts[0]};")
    (build_dir / "main_syms.ld").write_text("\n".join(sorted(msyms)) + "\n")
    abs_lines = [f"// Absolute main symbols for {reg} overlays"]
    for line in sym_file.read_text().splitlines():
        if line.startswith("//") or not line.strip():
            continue
        base = re.sub(r"\s*//.*", "", line).strip()
        am = re.search(r"=\s*0x([0-9A-Fa-f]+);", base)
        if am:
            addr = int(am.group(1), 16)
            if meta["ovl_vram"] <= addr <= 0x801FFFFF:
                continue
        attrs = "type:func absolute:True" if "type:func" in line else "absolute:True"
        abs_lines.append(f"{base} // {attrs}")
    (build_dir / "main_syms_abs.txt").write_text("\n".join(abs_lines) + "\n")
    return ok


def build_overlay(reg, ovl, do_split=False, jobs=4):
    meta = region_meta(reg)
    build_prefix = f"build/regions/{reg}"
    build_dir = ROOT / build_prefix
    ovl_dir = build_dir / "overlays"
    ovl_dir.mkdir(parents=True, exist_ok=True)
    if not (build_dir / "main_syms.ld").exists():
        if not build_main(reg, do_split=True, jobs=jobs):
            return False
    m_eu = re.fullmatch(r"eu([1-8])", reg)
    if m_eu:
        yml, sym_file, cb = eu_slots.generate_slot_overlay_cfg(int(m_eu.group(1)), ovl)
    else:
        yml = ROOT / "regions" / reg / "overlays" / f"{ovl}.yaml"
        sym_file = ROOT / "regions" / reg / "overlays" / f"{ovl}_syms.txt"
        cb = ROOT / "regions" / reg / "overlays" / "area_callbacks.ld"
    if do_split or not (ovl_dir / f"{ovl}.ld").exists():
        split_yaml(yml, ROOT / "src" / "overlays" / ovl)
        if m_eu and fix_auto_label_collisions(ROOT / "asm" / "regions" / reg / "overlays" / ovl, sym_file, f"D_{reg}_{ovl}"):
            split_yaml(yml, ROOT / "src" / "overlays" / ovl)
    ld_path = ovl_dir / f"{ovl}.ld"
    objs = parse_ld_objs(ld_path)
    reorder_srcs = load_reorder_srcs()
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        list(ex.map(lambda o: build_obj(o, build_prefix, meta["defines"], reorder_srcs), objs))
    bss_file = ovl_dir / f"{ovl}_bss_syms.txt"
    write_bss_syms(sym_file, bss_file)
    scratchpad = ensure_scratchpad_syms()
    elf = ovl_dir / f"{ovl}.elf"
    ld_cmd = [
        CROSS + "ld", "-EL", "-m", "elf32ltsmip", "--no-check-sections", "-nostdlib",
        "-T", str(build_dir / "main_syms.ld"),
        "-T", str(scratchpad),
    ]
    if ovl.startswith("x") and cb.exists():
        ld_cmd.extend(["-T", str(cb)])
    ld_cmd.extend([
        "-T", str(ld_path),
        "-T", str(ovl_dir / f"{ovl}_undefined_funcs_auto.txt"),
        "-T", str(ovl_dir / f"{ovl}_undefined_syms_auto.txt"),
        "-T", str(bss_file),
        "-Map", str(ovl_dir / f"{ovl}.map"),
        "-o", str(elf),
    ])
    subprocess.run(ld_cmd, cwd=ROOT, check=True)
    out_bin = ovl_dir / f"{ovl}.bin"
    subprocess.run([CROSS + "objcopy", "-O", "binary", str(elf), str(out_bin)], cwd=ROOT, check=True)
    got = hashlib.sha1(out_bin.read_bytes()).hexdigest()
    exp = yaml_sha1(yml)
    ok = (got == exp)
    print(f"[{reg}] overlay {ovl:10s}: {'OK' if ok else 'FAILED'}")
    return ok


def check_tu(reg, cfile, ovl=None):
    meta = region_meta(reg)
    cpath = ROOT / cfile
    code = re.sub(r"/\*.*?\*/|//[^\n]*", "", cpath.read_text(), flags=re.S)
    funcs = update_readme.DEFINITION.findall(code)
    if ovl:
        asm_dir = f"asm/regions/{reg}/overlays/{ovl}"
        symfiles = [f"regions/{reg}/symbol_addrs.txt", f"regions/{reg}/overlays/{ovl}_syms.txt"]
    else:
        asm_dir = f"asm/regions/{reg}"
        symfiles = [f"regions/{reg}/symbol_addrs.txt"]
    matched = 0
    diffs = []
    missing = []
    for fn in funcs:
        cmd = [sys.executable, "tools/cctest.py", "--asm-dir", asm_dir]
        for sf in symfiles:
            cmd.extend(["--symfile", sf])
        for d in meta["defines"]:
            cmd.extend(["-D", d])
        cmd.extend([cfile, fn])
        res = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
        out = (res.stdout + res.stderr).strip().splitlines()
        last = out[-1] if out else ""
        if res.returncode == 0:
            matched += 1
        elif "not found in asm/" in last:
            missing.append(fn)
        else:
            diffs.append((fn, last))
    print(f"[{reg}] {cfile}: {matched}/{len(funcs)} MATCH, {len(diffs)} differ, {len(missing)} not found")
    for fn, msg in diffs:
        print(f"  DIFF: {msg}")
    for fn in missing:
        print(f"  MISSING: {fn}")
    return len(diffs) == 0 and len(missing) == 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("region")
    ap.add_argument("--main", action="store_true")
    ap.add_argument("--overlay", nargs="+", default=[])
    ap.add_argument("--overlays", action="store_true", help="Build all overlays in region")
    ap.add_argument("--all", action="store_true", help="Build main and all overlays")
    ap.add_argument("--split", action="store_true", help="Re-run splat before building")
    ap.add_argument("--check-tu", default=None, help="Run cctest.py on every function in CFILE")
    ap.add_argument("-j", "--jobs", type=int, default=4)
    args = ap.parse_args()

    if args.check_tu:
        ovl = args.overlay[0] if args.overlay else None
        ok = check_tu(args.region, args.check_tu, ovl=ovl)
        sys.exit(0 if ok else 1)

    ok = True
    do_main = args.main or args.all or (not args.overlay and not args.overlays)
    if do_main:
        ok = build_main(args.region, do_split=args.split, jobs=args.jobs) and ok
    ovls = list(args.overlay)
    if args.overlays or args.all:
        ovl_src_reg = "eu0" if re.fullmatch(r"eu[1-8]", args.region) else args.region
        ovls = sorted(p.stem for p in (ROOT / "regions" / ovl_src_reg / "overlays").glob("*.yaml"))
    for ovl in ovls:
        ok = build_overlay(args.region, ovl, do_split=args.split, jobs=args.jobs) and ok
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
