#!/usr/bin/env python3
"""Show US C coverage using the same categories as the README."""
import argparse

if __package__:
    from .update_readme import collect, collect_overlays, pct, summary_rows, totals
else:
    from update_readme import collect, collect_overlays, pct, summary_rows, totals


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--main', action='store_true', help='only show game code in the executable')
    args = parser.parse_args()
    rows = collect()
    if args.main:
        summary = [('Main executable', totals(rows), 'functions')]
    else:
        summary = summary_rows(rows, collect_overlays())
    for label, (done, count, size, total), unit in summary:
        print(f'{label:<20} {pct(size, total):6.2f}%  {size:,}/{total:,} bytes  '
              f'{done:,}/{count:,} {unit}')


if __name__ == '__main__':
    main()
