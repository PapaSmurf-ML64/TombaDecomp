"""Check the library comparison inventory using synthetic split metadata."""
import tempfile
import unittest
from pathlib import Path

if __package__:
    from .check_psyq import inventory
else:
    from check_psyq import inventory


class LibraryInventoryTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / 'scus_942.36.yaml').write_text(
            '- [0x10, c, psyq/lib/test]\n- [0x20, c, psyq/extra/test]\n- [0x28, data]\n')
        self.source = Path('src/psyq/lib/test.c')
        for name in ('lib', 'extra'):
            (self.root / 'src/psyq' / name).mkdir(parents=True)
            (self.root / 'asm/nonmatchings/psyq' / name / 'test').mkdir(parents=True)
        (self.root / self.source).write_text(
            'void first(void) {}\nINCLUDE_ASM("folder", second);\n')
        (self.root / 'src/psyq/extra/test.c').write_text(
            '#define DEFINE(f) void f(void) {}\nDEFINE(third)\n')
        self.split = self.root / 'asm/nonmatchings/psyq/lib/test'
        for name in ('first', 'second'):
            (self.split / (name + '.s')).write_text(f'nonmatching {name}, 0x8\n')
        (self.root / 'asm/nonmatchings/psyq/extra/test/third.s').write_text(
            'nonmatching third, 0x8\n')

    def test_macros_and_stubs(self):
        self.assertEqual(inventory(self.root), [
            (self.source, 'first'), (Path('src/psyq/extra/test.c'), 'third')])

    def test_missing_metadata(self):
        (self.split / 'second.s').unlink()
        with self.assertRaisesRegex(ValueError, 'Check split'):
            inventory(self.root)

    def test_unaccounted_symbol(self):
        (self.root / self.source).write_text('INCLUDE_ASM("folder", second);\n')
        with self.assertRaisesRegex(ValueError, 'disagree'):
            inventory(self.root)
