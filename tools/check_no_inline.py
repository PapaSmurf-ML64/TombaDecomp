"""Reject inline declarations in C sources and headers, ignoring comments and literals."""
from collections import Counter
from pathlib import Path
import re
import subprocess
import sys

SKIP = re.compile(r"""//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.S)
INLINE = re.compile(r"\b(?:inline|__(?:always_)?inline(?:__)?|always_inline)\b")


def declarations(source):
    code = SKIP.sub(" ", source.replace("\\\n", ""))
    return Counter(line.strip() for line in code.splitlines() if INLINE.search(line))


def main(base, root, *files):
    failed = False
    for name in files:
        path = Path(root, name)
        if path.suffix not in (".c", ".h") or not path.is_file():
            continue
        found = declarations(path.read_text())
        if not found:
            continue
        # During conversion, allow unchanged declarations in partially converted files.
        prior = subprocess.run(["git", "show", f"{base}:{name}"], capture_output=True, text=True)
        if prior.returncode == 0:
            found -= declarations(prior.stdout)
        for line in found:
            print(f"{name}: inline functions are prohibited: {line}", file=sys.stderr)
            failed = True
    return int(failed)


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:]))
