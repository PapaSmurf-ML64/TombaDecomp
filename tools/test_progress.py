"""Regression checks for progress after moving functions between files."""
import tempfile
import unittest
from pathlib import Path

if __package__:
    from .update_readme import count
else:
    from update_readme import count


class ProgressTest(unittest.TestCase):
    def test_stale_files_and_declarations(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source = root / 'sample.c'
            source.write_text("""
void func_80000000(void);
void func_80000004(int i, void (*callback)(void)) { callback(); }
void func_80000008(i) int i; { func_80000000(); }
int *func_8000000C(int i) MAKE_BODY(i)
int *func_80000010(void) { return 0; }
INCLUDE_ASM("sample", func_80000014);
/* void func_80000018(void) {} */
""")
            for offset in range(0, 28, 4):
                name = f'func_{0x80000000 + offset:08X}'
                (root / (name + '.s')).write_text(f'nonmatching {name}, 0x4\n')
            self.assertEqual(count(source, root), (4, 5, 16, 20))


if __name__ == '__main__':
    unittest.main()
