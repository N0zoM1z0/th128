#!/usr/bin/env python3
"""Disassemble functions in a COFF object: objdis.py OBJ [SUBSTR...]"""
import importlib.util, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'scripts'))
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
spec = importlib.util.spec_from_file_location('cc', ROOT / 'scripts/compare-coff-function.py')
cc = importlib.util.module_from_spec(spec); spec.loader.exec_module(cc)
import struct
data = open(sys.argv[1], 'rb').read()
nsec = struct.unpack_from('<H', data, 2)[0]; symoff, nsym = struct.unpack_from('<II', data, 8)
strtab = symoff + nsym * 18
names = []
i = 0
while i < nsym:
    e = data[symoff + i * 18: symoff + i * 18 + 18]
    if e[:4] == b'\0\0\0\0':
        o = struct.unpack_from('<I', e, 4)[0]; n = data[strtab + o: data.index(b'\0', strtab + o)].decode()
    else:
        n = e[:8].rstrip(b'\0').decode()
    sec = struct.unpack_from('<h', e, 12)[0]; typ = struct.unpack_from('<H', e, 14)[0]; cls = e[16]
    if typ == 0x20 and cls == 2 and sec > 0: names.append(n)
    i += 1 + e[17]
md = Cs(CS_ARCH_X86, CS_MODE_32)
for n in names:
    if len(sys.argv) > 2 and not any(s in n for s in sys.argv[2:]): continue
    code, _ = cc.object_function(Path(sys.argv[1]), n)
    print(f'== {n} ({len(code)}B)')
    for ins in md.disasm(bytes(code), 0): print(f'  {ins.address:4x}: {ins.mnemonic} {ins.op_str}')
