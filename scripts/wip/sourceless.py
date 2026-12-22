#!/usr/bin/env python3
"""List functions with no maintained source (diagnostic only).

Usage: scripts/repo-python scripts/wip/sourceless.py
Prints address, size, name and the start of the notes for every row of
config/functions.csv that is still `unclassified`, has no mapping and is not
the target of a match unit. The first line is the count and byte total.
"""
import csv, tomllib
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
rows = list(csv.DictReader(open(ROOT / 'config/functions.csv')))
names = {line.strip() for line in open(ROOT / 'config/implemented.csv')}
units = tomllib.load(open(ROOT / 'config/match-units.toml', 'rb'))['units']
targets = {u.get('target_address') for u in units.values()}
out = [r for r in rows
       if r['status'] == 'unclassified' and not r['source_file']
       and r['proposed_name'] not in names and r['current_name'] not in names
       and int(r['address'], 16) not in targets]
print(len(out), sum(int(r['size']) for r in out))
for r in out:
    print(r['address'], r['size'], r['proposed_name'] or r['current_name'], r['notes'][:80])
