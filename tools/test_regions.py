"""Regional disc preparation tests using invented ISO records and file contents."""
import hashlib
import io
import json
from pathlib import Path
import struct
import subprocess
import tempfile
import unittest
from unittest.mock import patch

if __package__:
    from . import iso_extract, regions
else:
    import iso_extract
    import regions


def record(name, lba, size, directory=False):
    name = name.encode("ascii")
    entry = bytearray((34 + len(name)) & ~1)
    entry[0] = len(entry)
    struct.pack_into("<I", entry, 2, lba)
    struct.pack_into("<I", entry, 10, size)
    entry[25] = 2 if directory else 0
    entry[32] = len(name)
    entry[33:33 + len(name)] = name
    return entry


def synthetic_disc(path, serial, raw=2048, off=0, missing=None):
    sectors = [bytearray(2048) for _ in range(31)]

    def add_file(name, data):
        entry = record(name + ";1", len(sectors), len(data))
        sectors.append(data.ljust(2048, b"\0"))
        return entry

    sectors[16][:6] = b"\x01CD001"
    sectors[16][156:190] = record("\0", 17, 2048, True)
    root = add_file("SYSTEM.CNF", f"BOOT = cdrom:\\{serial};1\r\n".encode())
    root += add_file(serial, b"PS-X EXE" + serial.encode())
    root += add_file("UNRELATED.BIN", b"ignored")
    root += record("SYSTEM", 18, 12 * 2048, True)
    if serial in regions.EU:
        root += record("EXE", 30, 2048, True)
        mains = b"".join(add_file(f"MAIN{i}.EXE", f"PS-X EXE slot {i}".encode())
                         for i in range(9) if missing != f"EXE/MAIN{i}.EXE")
        sectors[30][:len(mains)] = mains
    sectors[17][:len(root)] = root
    for i, name in enumerate(sorted(regions.overlay_names(serial) - {missing})):
        entry = add_file(Path(name).name, name.encode())
        # Leave padding in each directory sector.
        if i % 32 == 0:
            start = 0
        block = sectors[18 + i // 32]
        block[start:start + len(entry)] = entry
        start += len(entry)
    with path.open("wb") as f:
        for sector in sectors:
            f.write(bytes(off) + sector + bytes(raw - off - 2048))


class RegionsTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.image = Path(tmp.name) / "sample.bin"
        self.output = Path(tmp.name) / "out"

    def test_disc_layouts(self):
        for serial, raw, off, count in [
            (regions.JP, 2048, 0, 24),
            (regions.US, 2352, 16, 25),
            (regions.EU[0], 2352, 24, 225),
            (regions.EU[1], 2352, 24, 225),
        ]:
            with self.subTest(serial=serial):
                synthetic_disc(self.image, serial, raw, off)
                self.assertEqual(regions.prepare(self.image, self.output), serial)
                dest = self.output / serial
                manifest = json.loads((dest / "manifest.json").read_text())
                self.assertEqual(manifest["serial"], serial)
                executables = 10 if serial in regions.EU else 1
                self.assertEqual(manifest["file_count"], count + executables)
                self.assertEqual(manifest["executable_count"], executables)
                self.assertEqual(manifest["overlay_count"], count)
                names = {"SYSTEM", serial, "manifest.json"}
                if serial in regions.EU:
                    names.add("EXE")
                    self.assertEqual(len(list((dest / "EXE").iterdir())), 9)
                self.assertEqual({p.name for p in dest.iterdir()}, names)
                self.assertEqual(len(list((dest / "SYSTEM").iterdir())), count)
                for name, info in manifest["files"].items():
                    data = (dest / name).read_bytes()
                    self.assertEqual(info["size"], len(data))
                    self.assertEqual(info["sha1"], hashlib.sha1(data).hexdigest())
        regions.compare_europe(self.output)
        for name in ("EXE/MAIN8.EXE", "SYSTEM/O8PTSUB0.BIN"):
            (self.output / regions.EU[0] / name).write_bytes(b"different")
            with self.assertRaisesRegex(ValueError, name):
                regions.compare_europe(self.output)

    def test_repeat_and_conflict(self):
        synthetic_disc(self.image, regions.US)
        regions.prepare(self.image, self.output)
        regions.prepare(self.image, self.output)
        existing = self.output / regions.US / "SYSTEM/GOVER.BIN"
        existing.write_bytes(b"keep")
        with self.assertRaisesRegex(ValueError, "GOVER"):
            regions.prepare(self.image, self.output)
        self.assertEqual(existing.read_bytes(), b"keep")

    def test_missing_overlay_and_truncation_leave_no_release(self):
        synthetic_disc(self.image, regions.US, missing="SYSTEM/X19.BIN")
        with self.assertRaisesRegex(ValueError, "X19"):
            regions.prepare(self.image, self.output)
        synthetic_disc(self.image, regions.US)
        self.image.write_bytes(self.image.read_bytes()[:-20])
        with self.assertRaisesRegex(ValueError, "truncated"):
            regions.prepare(self.image, self.output)
        self.assertEqual(list(self.output.iterdir()), [])

    def test_missing_or_invalid_main(self):
        synthetic_disc(self.image, regions.EU[0], missing="EXE/MAIN2.EXE")
        with self.assertRaisesRegex(ValueError, "MAIN2"):
            regions.prepare(self.image, self.output)
        synthetic_disc(self.image, regions.EU[0])
        data = self.image.read_bytes().replace(b"PS-X EXE slot 3", b"bad file slot 3")
        self.image.write_bytes(data)
        with self.assertRaisesRegex(ValueError, "MAIN3"):
            regions.prepare(self.image, self.output)
        self.assertEqual(list(self.output.iterdir()), [])

    def test_no_expected_writes_or_symlink_redirects(self):
        synthetic_disc(self.image, regions.US)
        with patch.object(regions, "ROOT", self.output):
            with self.assertRaisesRegex(ValueError, "expected"):
                regions.prepare(self.image, self.output / "expected" / "test")
            self.assertFalse(self.output.exists())
        target = self.output / regions.US
        target.mkdir(parents=True)
        (target / "SYSTEM").symlink_to(self.output)
        with patch("sys.argv", ["iso_extract.py", str(self.image), "extract",
                                str(target), "SYSTEM/GOVER.BIN"]):
            with self.assertRaisesRegex(ValueError, "symlink"):
                iso_extract.main()
        self.assertFalse((self.output / "GOVER.BIN").exists())
        with self.assertRaises(ValueError):
            regions.prepare(self.image, self.output)

    def test_bad_boot(self):
        self.assertEqual(regions.boot_serial(b"boot=cdrom:/scus_942.36;1\n"), regions.US)
        for config in (b"", b"BOOT=cdrom:../SCUS_942.36", b"BOOT=cdrom:ABCD_123.45",
                       b"BOOT=cdrom:SCUS_942.36\nBOOT=cdrom:SLPS_011.44"):
            with self.assertRaises(ValueError):
                regions.boot_serial(config)

    def test_invalid_directory(self):
        for data in (b"\x01", record("../outside", 2, 1), record("LOOP", 0, 2048, True)):
            with self.assertRaises(ValueError):
                list(iso_extract.walk(io.BytesIO(data.ljust(2048, b"\0")), 2048, 0, 0, 2048))

    @patch.object(regions.subprocess, "run")
    def test_chd_order_and_cleanup(self, run):
        path = self.image.with_suffix(".CHD")
        with regions.raw_image(path) as binary:
            self.assertTrue(binary.parent.is_dir())
            self.assertEqual([call.args[0][1] for call in run.call_args_list],
                             ["verify", "extractcd"])
            self.assertTrue(all(call.kwargs["check"] for call in run.call_args_list))
        self.assertFalse(binary.parent.exists())
        run.reset_mock()
        run.side_effect = subprocess.CalledProcessError(1, "chdman")
        with self.assertRaises(subprocess.CalledProcessError):
            regions.prepare(path, self.output)
        run.assert_called_once()
        self.assertEqual(list(self.output.iterdir()), [])


if __name__ == "__main__":
    unittest.main()
