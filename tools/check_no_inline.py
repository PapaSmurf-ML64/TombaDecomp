"""Reject forced inlining in C sources and headers, ignoring comments and literals."""
from pathlib import Path
import re
import subprocess
import sys

SKIP = re.compile(r"""//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.S)
FORCED_INLINE = re.compile(r"\b_{0,2}(?:always_inline|force_?inline)(?:__)?\b")


def declarations(source):
    code = SKIP.sub(" ", source.replace("\\\n", ""))
    return [line.strip() for line in code.splitlines() if FORCED_INLINE.search(line)]


def main(files):
    if not files:
        names = subprocess.check_output(["git", "ls-files", "-z", "--", "*.c", "*.h"])
        files = names.decode().split("\0")[:-1]
    failed = False
    for name in files:
        path = Path(name)
        if path.suffix not in (".c", ".h"):
            continue
        for line in declarations(path.read_text()):
            print(f"{name}: forced inlining is prohibited in {line}", file=sys.stderr)
            failed = True
    return int(failed)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
