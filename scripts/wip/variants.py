#!/usr/bin/env python3
"""Score source variants of one unit by aligned matches (diagnostic only).

    variants.py SPEC.py UNIT

SPEC.py defines VARIANTS = [(name, [(file, old, new), ...]), ...]. Each variant
replaces the first occurrence of every `old`, rebuilds the unit, prints
"name candidate-bytes/target-bytes ... matched N" and restores the files.

The sources are edited in place: do not edit them or start another build while
this runs. SIGTERM (for example from `timeout`) still restores them; SIGKILL
does not, so check `git status` after an abnormal exit.
"""
import pathlib
import signal
import sys

import align

ROOT = align.ROOT


def score(unit):
    text = align.listing(unit)
    header = text.split('\n', 1)[0].split(': ', 1)[-1].split(',')[0]
    left, right, matched, _ = align.align(text)
    return f'{header} candidate {len(left)} target {len(right)} matched {matched}'


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    signal.signal(signal.SIGTERM, lambda *_: sys.exit('terminated'))
    spec = {}
    exec(pathlib.Path(sys.argv[1]).read_text(), spec)
    unit = sys.argv[2]
    for name, changes in [('base', [])] + spec['VARIANTS']:
        saved = {}
        try:
            for file, old, new in changes:
                path = ROOT / file
                text = path.read_text()
                saved.setdefault(path, text)
                if old not in text:
                    sys.exit(f'{name}: text not found in {file}: {old!r}')
                path.write_text(text.replace(old, new, 1))
            try:
                print(name, score(unit), flush=True)
            except align.BuildFailed:
                print(name, 'BUILD FAILED', flush=True)
        finally:
            for path, text in saved.items():
                path.write_text(text)


if __name__ == '__main__':
    main()
