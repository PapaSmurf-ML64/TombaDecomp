#!/usr/bin/env python3
"""Report decompilation progress for game code (src/*.c), by functions and bytes."""
if __package__:
    from .update_readme import collect, totals
else:
    from update_readme import collect, totals

done_n, total_n, done_b, total_b = totals(collect())
print(f'game code: {done_n}/{total_n} functions, {done_b}/{total_b} bytes '
      f'({100 * done_b / max(total_b, 1):.2f}%) decompiled')
