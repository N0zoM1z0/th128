#!/usr/bin/env python3
"""Rebuild and strictly compare every exact unit that compiles a changed file.

    replay-consumers.py src/A.cpp [src/B.cpp ...]
    replay-consumers.py --list src/A.cpp

`replay-exact-units.py --source` selects primary owners only. This also selects
units that list the file in `support_sources` or `inputs`; units sharing an
output directory are built once. Headers are not followed: pass the .cpp files
that include them.
"""
import argparse
import csv
import pathlib
import subprocess
import sys
import time
import tomllib

ROOT = pathlib.Path(__file__).resolve().parents[2]


def run(script, unit):
    return subprocess.run(['nice', '-n', '10', sys.executable, script, '--unit', unit],
                          cwd=ROOT, capture_output=True, text=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('files', nargs='+')
    parser.add_argument('--list', action='store_true', help='only name the units')
    args = parser.parse_args()
    units = tomllib.loads((ROOT / 'config/match-units.toml').read_text())['units']
    with (ROOT / 'config/matches.csv').open() as handle:
        exact = {row['unit'] for row in csv.DictReader(handle)}
    files = set(args.files)
    groups = {}
    for name, unit in units.items():
        used = [unit.get('source'), *unit.get('support_sources', []), *unit.get('inputs', [])]
        if name in exact and files & set(used):
            groups.setdefault(unit.get('output_dir', name), []).append(name)
    count = sum(map(len, groups.values()))
    print(f'{count} exact units in {len(groups)} builds', flush=True)
    if args.list:
        for members in groups.values():
            print(' '.join(members))
        return
    bad = []
    for members in groups.values():
        build = run('scripts/build-match-unit.py', members[0])
        if build.returncode:
            sys.exit(f'build of {members[0]} failed: {(build.stderr or build.stdout).strip()[-600:]}')
        for name in members:
            result = run('scripts/compare-linked-function.py' if units[name].get('artifact_kind') == 'linked-pe'
                         else 'scripts/compare-coff-function.py', name)
            if result.returncode:
                # A shared context can need this unit's own recipe.
                run('scripts/build-match-unit.py', name)
                result = run('scripts/compare-linked-function.py' if units[name].get('artifact_kind') == 'linked-pe'
                             else 'scripts/compare-coff-function.py', name)
            ok = result.returncode == 0
            print(time.strftime('%T'), 'ok' if ok else 'BAD', name,
                  '' if ok else (result.stdout + result.stderr)[-300:], flush=True)
            if not ok:
                bad.append(name)
    print(f'done {count} bad {bad}')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
