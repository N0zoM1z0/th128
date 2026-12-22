#!/usr/bin/env python3
"""From a wip build (build/wip/NAME), pre-check exactness and emit a match-units.toml stanza.
Usage: mkunit.py NAME SRC PROBE ENTRY 'PROFILE' UNITID:SYMSUBSTR:ADDR:SIZE:FUNCNAME [--data OFF:SIZE] ...
Diagnostic helper: the official compare-linked-function.py still decides exactness."""
import sys, struct, bisect, json
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'scripts'))
from linked_image import PEImage, linked_functions, linked_code_fields, map_publics
name, src, probe, entry, prof = sys.argv[1:6]
specs = sys.argv[6:]
sprofs = [x[8:] for x in specs if x.startswith('--sprof=')]
specs = [x for x in specs if not x.startswith('--sprof=')]
nsups = [p for x in specs if x.startswith('--nsup=') for p in x[7:].split(',') if p]
specs = [x for x in specs if not x.startswith('--nsup=')]
nsl = ('normal_support_sources = [' + ', '.join(f'"{p}"' for p in nsups) + ']\n') if nsups else ''
spl = ''
if sprofs:
    spl = 'support_profiles = { ' + ', '.join('"%s" = [%s]' % (k, ', '.join('"%s"' % f for f in v.split())) for k, v in (x.split('=', 1) for x in sprofs)) + ' }\n'
d = ROOT / 'build/wip' / name
img = PEImage(d / 'source.exe'); tgt = PEImage(ROOT / 'resources/th128.exe')
publics = [p for p in map_publics(d / 'source.map')]
rev = {}
ap = d / 'link-aliases.rsp'
if ap.exists():
    for line in ap.read_text().splitlines():
        n, an = line[len('/alternatename:'):].split('=')
        rev[an] = n
def real(n):
    return rev.get(n, rev.get(n.lstrip('_'), n))
pubs = sorted((int(p['address']), real(p['symbol'])) for p in publics)
addrs = [a for a, _ in pubs]
funcs = {f['symbol']: f for f in linked_functions(d / 'source.exe', d / 'source.map', d / 'source.pdb')['functions']}
hdr = src.replace('.cpp', '.hpp')
inputs = f'inputs = ["{hdr}"]\n' if (ROOT / hdr).exists() else ''
sup = ', '.join(f'"{p}"' for p in probe.split(',') if p)
profl = ', '.join(f'"{x}"' for x in prof.split())
i = 0; ok = True
while i < len(specs):
    spec = specs[i]; i += 1
    spans = []
    while i < len(specs) and specs[i] == '--data':
        o, s = specs[i + 1].split(':'); spans.append((int(o, 0), int(s, 0))); i += 2
    uid, symsub, addr, size, fname = spec.split(':', 4)
    base = int(addr, 0); size = int(size, 0)
    c = [k for k in funcs if symsub in k]
    if len(c) != 1: print(f'# {uid}: symbol match {c}', file=sys.stderr); ok = False; continue
    f = funcs[c[0]]; sym = c[0]; a = int(f['address'], 16)
    if f['size'] != size: print(f'# {uid}: SIZE {f["size"]} vs {size}', file=sys.stderr); ok = False; continue
    dec = linked_code_fields(img, publics, a, size, data_spans=spans)
    cand = bytearray(img.read_address(a, size)); orig = tgt.read_address(base, size)
    rows = []
    for fl in dec['fields']:
        off, w, kind, dest = fl['offset'], fl['width'], fl['type'], fl['candidate_target']
        if kind == 'DIR32':
            tval = struct.unpack_from('<I', orig, off)[0]
        else:
            rel = int.from_bytes(orig[off:off + w], 'little', signed=True); tval = base + fl['instruction_end'] + rel
        if a <= dest < a + size:
            rows.append(f'  {{ offset = {off}, type = "{kind}", local = true, target = 0x{tval:08X} }},')
            if tval - base != dest - a: print(f'# {uid}: local field {off} mismatch', file=sys.stderr)
        else:
            j = bisect.bisect_right(addrs, dest) - 1
            s_addr, s_name = pubs[j]
            # prefer exact candidate symbols
            exact = [real(n) for n in fl['candidate_symbols']]
            exact = [n for n in exact if '_ltcg_probe_anchor_' not in n]
            if exact: s_name, s_addr = exact[0], dest
            add = dest - s_addr
            t = tval - add
            rows.append(f'  {{ offset = {off}, type = "{kind}", symbol = "{s_name}", target = 0x{t:08X}' + (f', addend = {add}' if add else '') + ' },')
        cand[off:off + w] = orig[off:off + w]
    diffs = [k for k in range(size) if cand[k] != orig[k]]
    print(f'# {uid}: {"EXACT" if not diffs else "DIFF %d bytes first %s" % (len(diffs), diffs[:8])}; complete={dec["normalization_complete"]}', file=sys.stderr)
    if diffs: ok = False; continue
    ds = ''
    if spans: ds = 'data_spans = [' + ', '.join(f'{{ offset = {o}, size = {s} }}' for o, s in spans) + ']\n'
    lk = 'linkages = [\n' + '\n'.join(rows) + '\n]' if rows else 'linkages = []'
    print(f'''
[units.{uid}]
artifact_kind = "linked-pe"
source = "{src}"
{inputs}support_sources = [{sup}]
{nsl}{spl}output_dir = "build/match-linked/{name}"
profile = [{profl}]
entry = "{entry}"
functions = ["{fname}"]
symbol = "{sym}"
target_address = 0x{base:08X}
size = {size}
{ds}{lk}''')
