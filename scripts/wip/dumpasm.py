import csv,sys,re
sys.path.insert(0,'scripts')
from target_identity import pe_bytes_at
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
t=open('resources/th128.exe','rb').read()
md=Cs(CS_ARCH_X86,CS_MODE_32)
fn={int(r['address'],0):r for r in csv.DictReader(open('config/functions.csv'))}
ex={int(r['address'],0):r for r in csv.DictReader(open('config/matches.csv'))}
def name(a):
    r=fn.get(a)
    if not r: return None
    n=r['proposed_name'] or r['current_name']
    return n+(' [exact]' if a in ex else '')
addrs=[int(l,16) for l in open('.analysis/decomp/addrs.txt')] if len(sys.argv)<2 else [int(x,16) for x in sys.argv[1:]]
for a in addrs:
    sz=int(fn[a]['size'],0)
    b=pe_bytes_at(t,a,sz)
    with open(f'.analysis/decomp/{a:08X}.asm','w') as f:
        f.write(f'; {a:#010x} size {sz} name {name(a)}\n')
        for i in md.disasm(b,a):
            c=''
            m=re.match(r'0x([0-9a-f]+)$',i.op_str)
            if i.mnemonic=='call' and m:
                n=name(int(m.group(1),16)); c=f'  ; {n}' if n else ''
            f.write(f'{i.address:08x}: {i.bytes.hex():<20s} {i.mnemonic} {i.op_str}{c}\n')
