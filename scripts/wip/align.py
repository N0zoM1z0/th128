#!/usr/bin/env python3
"""Aligned instruction diff of one unit (diagnostic only).

    align.py UNIT [--min N]     build the current source with whole.py, then align
    align.py --listing FILE     align an existing `whole.py --diff --full` listing

whole.py pairs instructions by position, so one inserted instruction makes the
rest of the listing differ. This re-aligns them and prints only the hunks
(left: candidate, right: target). Stack offsets and branch targets are ignored
when matching, so "matched N of N" does not mean the bytes are equal.
"""
import argparse
import difflib
import os
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
ITER = 'build/hand'


class BuildFailed(Exception):
    pass


def listing(unit):
    """Rebuild UNIT and return its full side-by-side listing."""
    env = dict(os.environ, WHOLE_ITER=ITER)
    env.setdefault('WHOLE_CPU', str(min(os.sched_getaffinity(0))))
    whole = [sys.executable, str(ROOT / 'scripts/wip/whole.py')]
    built = subprocess.run(whole + ['--unit', unit], cwd=ROOT, env=env,
                           capture_output=True, text=True)
    # A failed compile leaves the previous objects behind: never diff them.
    if built.returncode:
        raise BuildFailed((built.stdout + built.stderr)[-2000:])
    shown = subprocess.run(whole + ['--dir', f'{ITER}/{unit}', '--diff', unit, '--full'],
                           cwd=ROOT, env=env, capture_output=True, text=True)
    if shown.returncode:
        raise BuildFailed((shown.stdout + shown.stderr)[-2000:])
    return shown.stdout


def normalize(line):
    line = re.sub(r'^(j\w+|loop) .*', r'\1', line)
    line = re.sub(r'\[e[sb]p( [+-] 0x[0-9a-f]+| [+-] \d+)?\]', '[S]', line)
    return re.sub(r'\[ebx \+ (e[acd]x)', r'[\1 + ebx', line)


def align(text):
    """Return (candidate lines, target lines, matched count, opcodes)."""
    left, right = [], []
    for row in text.splitlines():
        match = re.match(r'\s*\d+/\s*\d+ [ *] (.*?)\|(.*)$', row)
        if not match:
            continue
        for side, value in ((left, match[1]), (right, match[2])):
            if value.strip():
                side.append(value.strip())
    matcher = difflib.SequenceMatcher(None, [normalize(x) for x in left],
                                      [normalize(x) for x in right], autojunk=False)
    matched = sum(block.size for block in matcher.get_matching_blocks())
    return left, right, matched, matcher.get_opcodes()


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('unit', nargs='?')
    parser.add_argument('--listing', type=pathlib.Path)
    parser.add_argument('--min', type=int, default=1, help='smallest hunk to print')
    args = parser.parse_args()
    if bool(args.unit) == bool(args.listing):
        parser.error('give a UNIT or --listing FILE')
    try:
        text = args.listing.read_text() if args.listing else listing(args.unit)
    except BuildFailed as error:
        sys.exit(f'build failed:\n{error}')
    print(text.split('\n', 1)[0])
    left, right, matched, opcodes = align(text)
    print(f'candidate {len(left)} target {len(right)} matched {matched}')
    for tag, i1, i2, j1, j2 in opcodes:
        if tag == 'equal' or max(i2 - i1, j2 - j1) < args.min:
            continue
        print(f'{tag} candidate {i1}-{i2} target {j1}-{j2}')
        for k in range(max(i2 - i1, j2 - j1)):
            print('    %-44s| %s' % (left[i1 + k] if i1 + k < i2 else '',
                                     right[j1 + k] if j1 + k < j2 else ''))


if __name__ == '__main__':
    main()
