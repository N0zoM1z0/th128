#!/usr/bin/env python3
"""Cheap caller and data-reference search over the target (diagnostic only).

Usage: scripts/repo-python scripts/wip/refs.py 0xADDR...
Lists rel32 call/jmp sites and raw pointer occurrences. [x] marks an exact
owner and [s] an owner with source. Use ghidra.py for attested analysis.
"""
import csv, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
t = (ROOT / 'resources/th128.exe').read_bytes()
pe = struct.unpack_from('<I', t, 0x3c)[0]
count = struct.unpack_from('<H', t, pe + 6)[0]
optional = struct.unpack_from('<H', t, pe + 20)[0]
base = struct.unpack_from('<I', t, pe + 24 + 28)[0]
table = pe + 24 + optional
sections = [struct.unpack_from('<IIII', t, table + 40 * i + 8) for i in range(count)]
rows = list(csv.DictReader(open(ROOT / 'config/functions.csv')))


def owner(address):
    for r in rows:
        start = int(r['address'], 16)
        if start <= address < start + int(r['size']):
            mark = '[x]' if r['status'] == 'exact' else ('[s]' if r['source_file'] else '')
            return f"{start:#x} {r['proposed_name'] or r['current_name']}{mark}"
    return hex(address)


def refs(target):
    out = []
    for _, rva, raw_size, raw in sections:
        data = t[raw:raw + raw_size]
        start = base + rva
        for i in range(len(data) - 4):
            if struct.unpack_from('<I', data, i)[0] == target:
                out.append(f'data@{start + i:#x}')
            if data[i] in (0xE8, 0xE9) and start + i + 5 + struct.unpack_from('<i', data, i + 1)[0] == target:
                out.append(owner(start + i))
    return out


for argument in sys.argv[1:]:
    print(argument, refs(int(argument, 16)))
