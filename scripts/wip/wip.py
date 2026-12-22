#!/usr/bin/env python3
"""Ad-hoc WIP build + diff (diagnostic only, no exact credit).
Usage: wip.py NAME SRC PROBE ENTRY [--prof "/TP /O2 ..."] [--nobuild] SYM:ADDR:SIZE ...
"""
import sys, argparse
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'scripts'))
from ltcg_link import cold_link, tool_environment
from linked_image import linked_functions
from target_identity import pe_bytes_at
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
ap = argparse.ArgumentParser()
ap.add_argument('name'); ap.add_argument('src'); ap.add_argument('probe'); ap.add_argument('entry')
ap.add_argument('--prof', default='/TP /O2 /Ob1 /Oy- /Gy /MT /Isrc /GL')
ap.add_argument('--nobuild', action='store_true')
ap.add_argument('--full', action='store_true')
ap.add_argument('--limit', type=int, default=80)
ap.add_argument('--regnorm', action='store_true')
ap.add_argument('--sprof', action='append', default=[])
ap.add_argument('--nsup', default='')
ap.add_argument('specs', nargs='*')
a = ap.parse_args()
d = ROOT / 'build/wip' / a.name
if not a.nobuild:
    import fcntl
    (ROOT / '.analysis').mkdir(exist_ok=True)
    lk = open(ROOT / '.analysis/wine-build.lock', 'w'); fcntl.flock(lk, fcntl.LOCK_EX)
    linker, env = tool_environment()
    sup = [ROOT / p for p in a.probe.split(',') if p]
    sp = {}
    for x in a.sprof:
        k, v = x.split('=', 1); sp[k] = v.split()
    cold_link(ROOT / a.src, d, a.entry, linker, env, profile=a.prof.split(), support_sources=sup, support_profiles=sp,
              normal_support_sources=[ROOT / p for p in a.nsup.split(',') if p])
img = open(d / 'source.exe', 'rb').read(); t = open(ROOT / 'resources/th128.exe', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
funcs = {f['symbol']: f for f in linked_functions(str(d / 'source.exe'), str(d / 'source.map'), str(d / 'source.pdb'))['functions']}
import re
def norm(s):
    s = re.sub(r'^call 0x[0-9a-f]+$', 'call R', s)
    s = re.sub(r'^(j[a-z]+) 0x[0-9a-f]+$', r'\1 L', s)
    s = re.sub(r'0x[0-9a-f]{5,}', 'X', s)
    if a.regnorm: s = re.sub(r'\b(e[a-d]x|e[sd]i|[a-d][lh]|[sd]i)\b', 'R', s)
    return s
for spec in a.specs:
    sym, addr, size = spec.rsplit(':', 2); addr = int(addr, 0); size = int(size, 0)
    cands = [k for k in funcs if sym in k]
    if not cands: print('MISSING', sym); continue
    f = funcs[cands[0]]
    off = int(f['address'], 16) - 0x401000 + 0x400; c = img[off:off + f['size']]
    tb = pe_bytes_at(t, addr, size)
    A = [f"{i.mnemonic} {i.op_str}" for i in md.disasm(c, 0)]; B = [f"{i.mnemonic} {i.op_str}" for i in md.disasm(tb, 0)]
    diff = sum(1 for i in range(max(len(A), len(B))) if (A[i] if i < len(A) else '') != (B[i] if i < len(B) else ''))
    ndiff = sum(1 for i in range(max(len(A), len(B))) if norm(A[i] if i < len(A) else '') != norm(B[i] if i < len(B) else ''))
    print(f"== {cands[0]} @{addr:#x}: size {f['size']} vs {size}; ins {len(A)} vs {len(B)}; diff {diff} normdiff {ndiff}")
    import difflib
    sm = difflib.SequenceMatcher(None, [norm(x) for x in A], [norm(x) for x in B], autojunk=False)
    shown = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal' and not a.full: continue
        for k in range(max(i2 - i1, j2 - j1)):
            l = A[i1 + k] if i1 + k < i2 else ''; r = B[j1 + k] if j1 + k < j2 else ''
            print(f"{i1+k:4d}/{j1+k:4d} " + ('  ' if tag == 'equal' else '* ') + f"{l:44s} | {r}")
            shown += 1
        if shown > a.limit: print('...'); break
