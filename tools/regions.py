#!/usr/bin/env python3
"""Prepare local boot executables and overlays for four Tomba! releases."""

import argparse
from contextlib import contextmanager
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tempfile

if __package__:
    from . import iso_extract
else:
    import iso_extract


ROOT = Path(__file__).resolve().parents[1]
US = "SCUS_942.36"
JP = "SLPS_011.44"
EU = ("SCES_013.30", "SCES_013.31")
EU_MAINS = {f"EXE/MAIN{slot}.EXE" for slot in range(9)}
AREAS = (0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 13, 14, 16, 17, 18, 19)


def overlay_names(serial):
    names = ["DSPSUB", "DSPSUB2", "DSPSUB3", "INFO", "INFO2", "INFO3", "OPTSUB00"]
    names.extend(f"X{area:02}" for area in AREAS)
    if serial != JP:
        names.append("GOVER")
    if serial in EU:
        # European filenames insert the slot after the initial and keep 8 characters.
        names = [(name[0] + str(slot) + name[1:])[:8] for slot in range(9) for name in names]
    return {f"SYSTEM/{name}.BIN" for name in names}


@contextmanager
def raw_image(path):
    if path.suffix.lower() != ".chd":
        yield path
        return
    with tempfile.TemporaryDirectory(prefix="tomba-chd-") as scratch:
        cue = Path(scratch) / "disc.cue"
        binary = cue.with_suffix(".bin")
        subprocess.run(["chdman", "verify", "-i", path], check=True)
        subprocess.run(["chdman", "extractcd", "-i", path, "-o", cue, "-ob", binary],
                       check=True)
        yield binary


def boot_serial(config):
    lines = [line.strip() for line in config.rstrip(b"\0").splitlines()]
    entries = [line for line in lines if re.match(rb"(?i)boot\s*=", line)]
    if len(entries) != 1:
        raise ValueError("expected one BOOT directive in SYSTEM.CNF")
    match = re.fullmatch(rb"(?i)boot\s*=\s*cdrom:[\\/]?(\w{4}_\d{3}\.\d\d)(?:;1)?", entries[0])
    if not match:
        raise ValueError("invalid BOOT path in SYSTEM.CNF")
    serial = match[1].decode("ascii").upper()
    if serial not in (JP, US, *EU):
        raise ValueError(f"unsupported disc {serial}")
    return serial


def extract(image, stage):
    f, raw, off = iso_extract.open_image(image)
    with f:
        entries = {}
        for path, lba, size in iso_extract.files(f, raw, off):
            name = path.upper()
            if name in entries:
                raise ValueError(f"duplicate ISO entry {name}")
            entries[name] = (lba, size)
        if "SYSTEM.CNF" not in entries:
            raise ValueError("missing SYSTEM.CNF")
        serial = boot_serial(iso_extract.read(f, raw, off, *entries["SYSTEM.CNF"]))
        if serial not in entries:
            raise ValueError(f"missing boot executable {serial}")
        overlays = {name for name in entries if re.fullmatch(r"SYSTEM/[^/]+\.BIN", name)}
        expected = overlay_names(serial)
        if overlays != expected:
            raise ValueError(f"{serial} missing {sorted(expected - overlays)}, "
                             f"unexpected {sorted(overlays - expected)}")

        # A scan of all four discs found only the boot files and nine PAL mains.
        mains = EU_MAINS if serial in EU else set()
        executables = mains | {serial}
        missing = mains - entries.keys()
        if missing:
            raise ValueError(f"{serial} missing {sorted(missing)}")
        files = {}
        for name in sorted(executables | overlays):
            data = iso_extract.read(f, raw, off, *entries[name])
            if not data or (name in executables and not data.startswith(b"PS-X EXE")):
                raise ValueError(f"empty or invalid {name}")
            (stage / name).parent.mkdir(exist_ok=True)
            (stage / name).write_bytes(data)
            files[name] = {"size": len(data), "sha1": hashlib.sha1(data).hexdigest()}
        manifest = {"serial": serial, "file_count": len(files),
                    "executable_count": len(executables),
                    "overlay_count": len(overlays), "files": files}
        (stage / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                             encoding="utf-8")
        return serial


def prepare(path, output):
    output = output.resolve()
    expected = (ROOT / "expected").resolve()
    if output == expected or expected in output.parents:
        raise ValueError("refusing to write under expected/")
    output.mkdir(parents=True, exist_ok=True)
    with raw_image(path) as image, tempfile.TemporaryDirectory(dir=output) as scratch:
        stage = Path(scratch) / "release"
        stage.mkdir()
        serial = extract(image, stage)
        target = output / serial
        if target.is_symlink():
            raise ValueError(f"refusing symlink {target}")
        if target.exists():
            # Verify the actual files on repeat runs, including the manifest.
            for item in stage.rglob("*"):
                dest = target / item.relative_to(stage)
                if dest.is_symlink():
                    raise ValueError(f"refusing symlink {dest}")
                if item.is_file() and (not dest.is_file() or dest.read_bytes() != item.read_bytes()):
                    raise ValueError(f"existing output differs at {dest}, leaving it untouched")
        else:
            stage.rename(target)
    label = "10 executables" if serial in EU else "1 executable"
    print(f"{serial}: {label} and {len(overlay_names(serial))} overlays in {target}", flush=True)
    return serial


def compare_europe(output):
    first, second = (output / serial for serial in EU)
    for label, names in (("overlays", overlay_names(EU[0])), ("mains", EU_MAINS)):
        for name in sorted(names):
            if (first / name).read_bytes() != (second / name).read_bytes():
                raise ValueError(f"European {label} mismatch at {name}")
        print(f"European {label}: {len(names)} identical pairs")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("images", type=Path, nargs="+", help="CHD, raw BIN or 2048-byte ISO")
    parser.add_argument("--output", type=Path, default=ROOT / "disc" / "regions",
                        help="local output root (default: disc/regions)")
    args = parser.parse_args()
    try:
        prepared = {prepare(image, args.output) for image in args.images}
        if prepared.issuperset(EU):
            compare_europe(args.output)
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        parser.exit(1, f"{parser.prog}: {exc}\n")


if __name__ == "__main__":
    main()
