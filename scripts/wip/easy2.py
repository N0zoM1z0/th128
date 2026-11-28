import csv, re, sys, tomllib
sys.path.insert(0,'scripts')
from target_identity import pe_bytes_at
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
t=open('resources/th128.exe','rb').read(); md=Cs(CS_ARCH_X86,CS_MODE_32)
fn={int(r['address'],0):r for r in csv.DictReader(open('config/functions.csv'))}
org={int(r['address'],0):r['disposition'] for r in csv.DictReader(open('config/function-origins.csv'))}
ex={int(r['address'],0):r for r in csv.DictReader(open('config/matches.csv'))}
units=tomllib.load(open('config/match-units.toml','rb'))['units']
src={}
for r in ex.values():
    u=units.get(r['unit']);
    if u: src[int(r['address'],0)]=u['source']
lo=int(sys.argv[1]) if len(sys.argv)>1 else 100; hi=int(sys.argv[2]) if len(sys.argv)>2 else 100000
out=[]
for a,r in fn.items():
    if org.get(a)!='authored' or a in ex: continue
    sz=int(r['size'],0)
    if not lo<=sz<=hi: continue
    b=pe_bytes_at(t,a,sz); calls=set(); ind=0; fs=0
    for i in md.disasm(b,a):
        if i.mnemonic=='call':
            m=re.match(r'0x([0-9a-f]+)$',i.op_str)
            if m: calls.add(int(m.group(1),16))
            elif 'dword ptr [0x' not in i.op_str: ind+=1
        if i.mnemonic=='fsincos': fs=1
    if fs: continue
    bad=[c for c in calls if org.get(c)=='authored' and c not in ex]
    if bad: continue
    srcs=sorted({src.get(c,'?') for c in calls if c in ex})
    out.append((sz,a,len(calls),ind,srcs))
out.sort(reverse=True)
for sz,a,n,ind,s in out: print(f'{a:#x} {sz:5d} calls={n} ind={ind} {" ".join(s)}')
