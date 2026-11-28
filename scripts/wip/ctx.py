import csv, re, sys, tomllib, collections
sys.path.insert(0,'scripts')
from target_identity import pe_bytes_at
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
t=open('resources/th128.exe','rb').read(); md=Cs(CS_ARCH_X86,CS_MODE_32)
fn={int(r['address'],0):r for r in csv.DictReader(open('config/functions.csv'))}
org={int(r['address'],0):r['disposition'] for r in csv.DictReader(open('config/function-origins.csv'))}
ex={int(r['address'],0):r for r in csv.DictReader(open('config/matches.csv'))}
units=tomllib.load(open('config/match-units.toml','rb'))['units']
src={int(r['address'],0):units[r['unit']]['source'] for r in ex.values() if r['unit'] in units}
groups=collections.defaultdict(list)
for a,r in fn.items():
    if org.get(a)!='authored' or a in ex: continue
    sz=int(r['size'],0)
    b=pe_bytes_at(t,a,sz); calls=set()
    for i in md.disasm(b,a):
        if i.mnemonic=='call':
            m=re.match(r'0x([0-9a-f]+)$',i.op_str)
            if m: calls.add(int(m.group(1),16))
    authored=[c for c in calls if org.get(c)=='authored']
    if any(c not in ex for c in authored) or not authored: continue
    s=frozenset(src.get(c,'?') for c in authored)
    groups[s].append((sz,a))
rows=sorted(groups.items(), key=lambda kv:-sum(x[0] for x in kv[1]))
for s,l in rows[:40]:
    print(sum(x[0] for x in l), len(l), ' + '.join(sorted(s)), ' '.join(f'{a:#x}:{z}' for z,a in sorted(l,reverse=True)[:8]))
