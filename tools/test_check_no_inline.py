"""Regression checks for the forced inlining policy."""
import unittest

if __package__:
    from .check_no_inline import declarations
else:
    from check_no_inline import declarations


class InlinePolicyTest(unittest.TestCase):
    def test_optional_inline(self):
        for keyword in ("", "inline", "__inline", "__inline__"):
            with self.subTest(keyword=keyword):
                self.assertEqual(declarations(f"static {keyword} int f(void) {{ return 1; }}"), [])

    def test_forced_inline(self):
        for declaration in (
            "static inline __attribute__((always_inline)) int f(void);",
            "__attribute__((__always_inline__)) void f(void);",
            "__forceinline void f(void);",
            "#define REQUIRED __always_inline",
            "#pragma forceinline",
            "__force\\\ninline int f(void);",
        ):
            with self.subTest(declaration=declaration):
                self.assertTrue(declarations(declaration))

    def test_comments_literals_and_longer_names(self):
        self.assertEqual(declarations("""
            /* __always_inline */ // __forceinline
            const char *name = "always_inline";
            int check_forceinline_flag;
        """), [])


if __name__ == "__main__":
    unittest.main()
