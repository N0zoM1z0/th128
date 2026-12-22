#!/usr/bin/env python3
"""Find existing source that already covers a sourceless function (diagnostic only).

Usage: scripts/repo-python scripts/wip/scan-unmapped.py [MIN_RATIO]
Compares every function of every built image under build/match-linked and
build/wip with each sourceless target of 60 bytes or more, with addresses and
registers normalized. It only sees what has been built, so build the units of
the neighbouring subsystem first. A high ratio is a lead to read, not proof.
"""
import difflib, glob, re, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'scripts'))
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from linked_image import linked_functions
from target_identity import pe_bytes_at

md = Cs(CS_ARCH_X86, CS_MODE_32)
target = (ROOT / 'resources/th128.exe').read_bytes()
limit = float(sys.argv[1]) if len(sys.argv) > 1 else 0.55


def shape(code):
    out = []
    for i in md.disasm(code, 0):
        operand = i.op_str
        if (i.mnemonic.startswith('j') or i.mnemonic == 'call') and operand.startswith('0x'):
            operand = 'R'
        operand = re.sub(r'0x[0-9a-f]{5,}', 'X', operand)
        operand = re.sub(r'\b(e[a-d]x|e[sd]i)\b', 'r', operand)
        out.append(i.mnemonic + ' ' + operand)
    while out and out[-1].startswith('int3'):
        out.pop()
    return out


listing = subprocess.run([sys.executable, str(ROOT / 'scripts/wip/sourceless.py')],
                         capture_output=True, text=True, check=True).stdout.splitlines()[1:]
wanted = []
for line in listing:
    address, size = line.split()[:2]
    if int(size) >= 60:
        wanted.append((int(address, 16), int(size), shape(pe_bytes_at(target, int(address, 16), int(size)))))

best, seen = {}, set()
for d in glob.glob(f'{ROOT}/build/match-linked/*/') + glob.glob(f'{ROOT}/build/wip/*/'):
    try:
        functions = linked_functions(d + 'source.exe', d + 'source.map', d + 'source.pdb')['functions']
    except Exception:
        continue
    image = open(d + 'source.exe', 'rb').read()
    for f in functions:
        symbol, size = f['symbol'], f['size']
        if size < 50 or (symbol.startswith('_') and '@th128' not in symbol):
            continue
        offset = int(f['address'], 16) - 0x401000 + 0x400
        code = image[offset:offset + size]
        if (symbol, code) in seen:
            continue
        seen.add((symbol, code))
        mine = None
        for address, target_size, theirs in wanted:
            if not 0.75 * target_size <= size <= 1.3 * target_size:
                continue
            mine = shape(code) if mine is None else mine
            matcher = difflib.SequenceMatcher(None, mine, theirs, autojunk=False)
            if matcher.quick_ratio() < 0.6:
                continue
            ratio = matcher.ratio()
            if ratio > best.get(address, (0,))[0]:
                best[address] = (ratio, symbol, size, d, target_size)
for address, (ratio, symbol, size, d, target_size) in sorted(best.items(), key=lambda x: -x[1][0]):
    if ratio > limit:
        print(f'{address:#x} {target_size} <- {ratio:.2f} {size} {symbol[:110]} {d}')
