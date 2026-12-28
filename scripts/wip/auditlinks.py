"""auditlinks.py: check every exact unit's linkages: import symbols against the target's import table, and one address per symbol."""
import pefile,tomllib,re,collections
p=pefile.PE('resources/th128.exe'); imp={i.address:(i.name or b'#%d'%i.ordinal).decode() for d in p.DIRECTORY_ENTRY_IMPORT for i in d.imports}
U=tomllib.load(open('config/match-units.toml','rb'))['units']; A=collections.defaultdict(lambda: collections.defaultdict(list))
for n,u in U.items():
    if u.get('frontier'): continue
    for l in u.get('linkages',[]):
        s,t=l.get('symbol'),l.get('target')
        if s is None or t is None: continue
        A[s][t].append(n)
        m=re.match(r'__imp__?(.*?)(@\d+)?$',s)
        if m and imp.get(t)!=m[1] and imp.get(t)!=s[6:]: print('IMPORT',n,s,hex(t),imp.get(t))
        if not m and t in imp: print('NOTIMP',n,s,hex(t),imp[t])
for s,d in A.items():
    if len(d)>1 and not s.startswith('$'): print('MULTI',s,{hex(k):(len(v),v[0]) for k,v in d.items()})
