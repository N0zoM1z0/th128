import csv,sys
sys.path.insert(0,'scripts')
from target_identity import pe_bytes_at
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
t=open('resources/th128.exe','rb').read()
md=Cs(CS_ARCH_X86,CS_MODE_32)
fn=list(csv.DictReader(open('config/functions.csv')))
org={int(r['address'],0):r['disposition'] for r in csv.DictReader(open('config/function-origins.csv'))}
ex={int(r['address'],0) for r in csv.DictReader(open('config/matches.csv'))}
src={int(r['address'],0):r for r in csv.DictReader(open('config/reccmp-functions.csv'))} if False else {}
out=[]
for r in fn:
    a=int(r['address'],0)
    if org.get(a)!='authored' or a in ex: continue
    sz=int(r['size'],0)
    b=pe_bytes_at(t,a,sz)
    calls=0; fpu=0; eh=0; fsc=0; sw=0
    for i in md.disasm(b,a):
        if i.mnemonic=='call': calls+=1
        if i.mnemonic.startswith('f'): fpu+=1
        if i.mnemonic=='fsincos': fsc+=1
        if 'fs:' in i.op_str: eh+=1
        if i.mnemonic=='jmp' and '*4' in i.op_str: sw+=1
    out.append((a,sz,calls,fpu,eh,fsc,sw,r['proposed_name'],r['module'],r['source_file']))
out.sort(key=lambda x:-x[1])
with open('.analysis/backlog.tsv','w') as f:
    for o in out: f.write('\t'.join([hex(o[0])]+[str(x) for x in o[1:]])+'\n')
print(len(out), sum(o[1] for o in out))
