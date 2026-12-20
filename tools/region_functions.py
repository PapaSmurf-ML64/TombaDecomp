#!/usr/bin/env python3
"""Locate US game function bodies in regional executables and overlays."""
import argparse
import csv
import re
import struct
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

if __package__:
    from .update_readme import DEFINITION
else:
    from update_readme import DEFINITION

ROOT = Path(__file__).resolve().parents[1]
US = "SCUS_942.36"
JP = "SLPS_011.44"
PAL = ("SCES_013.30", "SCES_013.31")
SERIALS = (JP, *PAL)
FIELDS = ("source", "symbol", "us_state", "us_file", "us_offset", "size",
          "target_file", "status", "hits", "target_offset")


@dataclass(frozen=True)
class Function:
    source: str
    symbol: str
    state: str
    image: str
    offset: int
    size: int


def inventory(root):
    """Use README ownership rules and require a current split for every owner."""
    src = root / "src"
    functions = []
    seen = set()
    for path in sorted([*src.glob("*.c"), *src.glob("overlays/*/*.c")]):
        asm = root / "asm"
        image = US
        if path.parent != src:
            area = path.parent.name
            if path.stem.endswith("_common") and area != "x00":
                continue
            asm = asm / "overlays" / area
            image = area.upper() + ".BIN"
        code = re.sub(r"/\*.*?\*/|//[^\n]*", "", path.read_text(), flags=re.S)
        stubs = set(re.findall(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\)', code))
        for symbol in sorted(stubs | set(DEFINITION.findall(code))):
            metadata = asm / "nonmatchings" / path.stem / (symbol + ".s")
            if not metadata.is_file():
                raise ValueError(f"missing {metadata}, refresh the US split")
            text = metadata.read_text()
            length = re.search(rf"^nonmatching {symbol}, (0x[\da-fA-F]+)", text, re.M)
            start = re.search(rf"^glabel {symbol}\s+/\* ([\da-fA-F]+) ", text, re.M)
            if not length or not start:
                raise ValueError(f"missing function metadata in {metadata}")
            offset, size = int(start[1], 16), int(length[1], 16)
            if (image, offset) in seen or size == 0 or (offset | size) % 4:
                raise ValueError(f"duplicate or invalid function range in {metadata}")
            seen.add((image, offset))
            state = "stub" if symbol in stubs else "C"
            functions.append(Function(path.relative_to(root).as_posix(), symbol, state,
                                      image, offset, size))
    images = {fn.image for fn in functions}
    if US not in images or len(images) < 2:
        raise ValueError("expected both US main and overlay functions")
    return functions


def target_name(image, serial, slot):
    if image == US:
        return serial if serial == JP else f"EXE/MAIN{slot}.EXE"
    if serial == JP:
        return None if image == "GOVER.BIN" else "SYSTEM/" + image
    # PAL inserts the slot after the first letter, keeping an eight-character stem.
    stem = image[:-4]
    return "SYSTEM/" + stem[0] + str(slot) + stem[1:7] + ".BIN"


def signature(data):
    """Mask direct jumps into RAM and adjacent RAM address pairs, little-endian MIPS."""
    words = [v for v, in struct.iter_unpack("<I", data)]
    anchors = len(words) - words.count(0)
    for i, word in enumerate(words):
        op = word >> 26
        if op in (2, 3) and (word & 0x3ffffff) < 0x80000:
            words[i] = op << 26
            anchors -= 1
        elif op == 15 and i + 1 < len(words):
            reg = (word >> 16) & 31
            low = words[i + 1]
            if not reg or (low >> 21) & 31 != reg:
                continue
            # ADDIU, ORI and integer memory accesses with this base register.
            use = low >> 26
            if use not in (9, 13, 32, 33, 34, 35, 36, 37, 38, 40, 41, 42, 43, 46):
                continue
            displacement = low & 0xffff
            if use != 13 and displacement >= 0x8000:
                displacement -= 0x10000
            address = ((word & 0xffff) << 16) + displacement
            if 0x80000000 <= address < 0x80200000:
                # Canonicalize to a valid RAM base so literal zero pairs stay distinct.
                words[i] = (word & 0xffff0000) | 0x8000
                words[i + 1] &= 0xffff0000
                anchors -= 2
    return struct.pack(f"<{len(words)}I", *words), anchors


def normalized(data):
    return signature(data)[0]


def hits(data, body, verify=None):
    """Count overlapping, word-aligned occurrences, retaining only a unique offset."""
    count = start = 0
    offset = None
    while (found := data.find(body, start)) >= 0:
        if found % 4 == 0 and (verify is None or verify(found)):
            count += 1
            offset = found
        start = found + 1
    return count, offset if count == 1 else None


def locate(body, target, masked):
    count, offset = hits(target, body)
    if count:
        return ("exact_unique" if count == 1 else "exact_ambiguous", count, offset)
    if masked is not None and len(body) >= 32:
        pattern, anchors = signature(body)
        # Require some context beyond address material and padding.
        if anchors >= 4:
            # An address pair crossing a candidate boundary must not create a hit.
            def verify(start):
                return normalized(target[start:start + len(body)]) == pattern

            count, offset = hits(masked, pattern, verify)
            if count:
                return ("candidate_unique" if count == 1 else "candidate_ambiguous",
                        count, offset)
    return "absent", 0, None


def map_image(root, functions, region, serial, slot, structural):
    image = functions[0].image
    expected = root / "expected"
    source = (expected / image if image == US else expected / "overlays" / image).read_bytes()
    name = target_name(image, serial, slot)
    target = (region / name).read_bytes() if name else None
    masked = normalized(target) if structural and target is not None else None
    rows = []
    for fn in functions:
        body = source[fn.offset:fn.offset + fn.size]
        if len(body) != fn.size:
            raise ValueError(f"{fn.symbol} outside {image}")
        if target is None:
            status, count, offset = "unavailable", 0, None
        else:
            status, count, offset = locate(body, target, masked)
        rows.append((fn.source, fn.symbol, fn.state, image, fn.offset, fn.size,
                     name or "", status, count, offset))
    return rows


def report(root, functions, region, serial, output, slots, structural):
    groups = defaultdict(list)
    for fn in functions:
        groups[fn.image].append(fn)
    output.mkdir(parents=True, exist_ok=True)
    for slot in ([None] if serial == JP else slots):
        rows = []
        for group in groups.values():
            rows.extend(map_image(root, group, region, serial, slot, structural))
        suffix = "" if slot is None else f"-slot{slot}"
        path = output / f"{serial}{suffix}.csv"
        with path.open("w", newline="") as stream:
            writer = csv.writer(stream)
            writer.writerow(FIELDS)
            writer.writerows(rows)
        print(path.name, len(rows), dict(Counter(row[7] for row in rows)))
        print("  stubs", dict(Counter(row[7] for row in rows if row[2] == "stub")))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--regions", type=Path, default=ROOT / "disc/regions",
                        help="directory containing extracted serial subdirectories")
    parser.add_argument("--output", type=Path, help="default: REGIONS/maps")
    parser.add_argument("--serial", choices=SERIALS, action="append",
                        help="select a release (repeatable, default all)")
    parser.add_argument("--slot", type=int, choices=range(9), action="append",
                        help="select a PAL slot (repeatable, default all)")
    parser.add_argument("--exact-only", action="store_true", help="skip candidate search")
    args = parser.parse_args()
    try:
        functions = inventory(ROOT)
        for serial in args.serial or SERIALS:
            report(ROOT, functions, args.regions / serial, serial,
                   args.output or args.regions / "maps", args.slot or range(9),
                   not args.exact_only)
    except (OSError, ValueError, struct.error) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
