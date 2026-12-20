"""Check that only compiler definitions qualify for a comparison."""
import unittest

if __package__:
    from .cctest import require_definition
else:
    from cctest import require_definition


class DefinitionTest(unittest.TestCase):
    def test_exact_label(self):
        require_definition(["other:", "  candidate:\n"], "candidate")

    def test_stub_and_references(self):
        for lines in ([], ['.include "folder/candidate.s"'], ["candidate_extra:"],
                      ["other: candidate"], ["candidate2:"]):
            with self.subTest(lines=lines):
                with self.assertRaisesRegex(SystemExit, "no compiler definition"):
                    require_definition(lines, "candidate")


if __name__ == "__main__":
    unittest.main()
