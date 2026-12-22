#!/usr/bin/env python3
"""Register source-present, not-yet-exact functions from a TSV.
Columns: address, name, module, source, convention, signature, notes."""
import csv, io, sys
from pathlib import Path
CONFIG = Path(__file__).resolve().parents[2] / 'config'


def load(name):
    with (CONFIG / name).open(newline='', encoding='utf-8') as stream:
        reader = csv.DictReader(stream)
        return reader.fieldnames, list(reader)


def save(name, fields, rows):
    with (CONFIG / name).open('w', newline='', encoding='utf-8') as stream:
        writer = csv.DictWriter(stream, fieldnames=fields, lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


entries = [line.rstrip('\n').split('\t') for line in open(sys.argv[1], encoding='utf-8') if line.strip()]
fields, rows = load('functions.csv')
by_address = {row['address']: row for row in rows}
for address, name, module, source, convention, signature, notes in entries:
    row = by_address[address]
    if row['status'] == 'exact':
        raise SystemExit(f'{address} is already exact')
    row.update(proposed_name=name, module=module, source_file=source, calling_convention=convention,
               signature=signature, notes=notes + ' Source present, not exact.',
               evidence='Direct hash-attested target extent, neighbor and reference review.')
save('functions.csv', fields, rows)
path = CONFIG / 'implemented.csv'
lines = path.read_text(encoding='utf-8').splitlines()
path.write_text('\n'.join(sorted(set(lines) | {entry[1] for entry in entries})) + '\n', encoding='utf-8')
path = CONFIG / 'reccmp-functions.csv'
lines = path.read_text(encoding='utf-8').splitlines()
new = {entry[0] for entry in entries}
body = [line for line in lines[1:] if line.rsplit(',', 2)[1] not in new]
body += [f'{entry[1]},{entry[0]},function' for entry in entries]
path.write_text('\n'.join([lines[0]] + sorted(body, key=lambda line: int(line.rsplit(',', 2)[1], 16))) + '\n',
                encoding='utf-8')
