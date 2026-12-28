"""search.py SPEC.py [--seconds S] [--seed N] [--batch K] : try many neutral spellings of one virtual method per build.
search.py SPEC.py --dump dim=i ...  : diff of one spelling against the target
search.py SPEC.py --apply dim=i ... : write one spelling into the source

Run it from the root of a work copy: it edits SRC and PROBE in place and restores them (not after SIGKILL).
Each build holds K variants, each in its own namespace as a class derived from CLASS that overrides METHOD.
Score: 1000 * unpaired instructions + paired ones whose operands differ; 0 is a candidate, not exact credit.

SPEC defines UNIT SRC PROBE TARGET SIZE CLASS METHOD, RANGE = (start, end) text markers of the method in SRC,
CALL(object) -> C expression that calls the method, and K = {dimension: [choice, ...]}. A choice is a list of
(old, new) replacements; choice 0 is usually []. ('HELPER', text) adds helper code in front of the variant."""
import argparse, difflib, pathlib, random, re, runpy, signal, subprocess, sys, time
import capstone, pefile

ap = argparse.ArgumentParser()
ap.add_argument('spec')
ap.add_argument('--seconds', type=float, default=480)
ap.add_argument('--seed', type=int, default=1)
ap.add_argument('--batch', type=int, default=14)
ap.add_argument('--dump', nargs='*')
ap.add_argument('--apply', nargs='*')
args = ap.parse_args()
sp = runpy.run_path(args.spec)
SRC, PROBE = pathlib.Path(sp['SRC']), pathlib.Path(sp['PROBE'])
src, probe = SRC.read_text(), PROBE.read_text()
K, CLASS, METHOD, SIZE = sp['K'], sp['CLASS'], sp['METHOD'], sp['SIZE']
i = src.index(sp['RANGE'][0])
j = src.index(sp['RANGE'][1], i)
HEAD, BODY, TAIL = src[:i], src[i:j], src[j:]
SIG = re.search(r'\w+ %s::%s\((.*?)\)\n\{' % (CLASS, METHOD), BODY, re.S)[1]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def lines(code):
    out = []
    for ins in md.disasm(code, 0):
        op = '' if ins.mnemonic == 'call' or ins.mnemonic[0] == 'j' else ins.op_str
        op = re.sub(r'\[0x[0-9a-f]{6}\]', '[A]', op)
        out.append(ins.mnemonic + ' ' + re.sub(r'\b0x4[0-9a-f]{5}\b', 'A', op))
    return out


def mask(code):
    return [re.sub(r'\[(esp|ebp)( [+-] \w+)?\]', '[S]', x) for x in code]


pe = pefile.PE('resources/th128.exe')
target = lines(pe.get_data(sp['TARGET'] - pe.OPTIONAL_HEADER.ImageBase, SIZE))
masked = mask(target)


def score(code):
    blocks = difflib.SequenceMatcher(None, mask(code), masked, autojunk=False).get_matching_blocks()
    paired = sum(b.size for b in blocks)
    operands = sum(code[b.a + n] != target[b.b + n] for b in blocks for n in range(b.size))
    return (max(len(code), len(target)) - paired) * 1000 + operands


def spell(k):
    text, helper = BODY, ''
    for dim, choice in k.items():
        for old, new in K[dim][choice]:
            if old == 'HELPER':
                helper += new
            elif old in text:
                text = text.replace(old, new)
            else:
                return None  # this combination does not exist
    return helper, text


def build(ks, dump=False):
    out, live = [HEAD], []
    for n, k in enumerate(ks):
        made = spell(k)
        if made is None:
            continue
        live.append(n)
        out.append('namespace V%d {\nnamespace {\n%s}\nstruct X : %s { virtual int %s(%s); };\n%s\n%s *Make() { return new X; }\n}\n' % (
            n, made[0], CLASS, METHOD, SIG, made[1].replace('%s::%s' % (CLASS, METHOD), 'X::' + METHOD), CLASS))
    SRC.write_text(''.join(out) + BODY + TAIL)
    a = probe.index('extern "C"')
    r = probe.index('    return ', a)
    PROBE.write_text(probe[:a] + 'namespace th128 {\n' + ''.join('namespace V%d { %s *Make(); }\n' % (n, CLASS) for n in live) + '}\n'
        + probe[a:r] + '    int total = 0;\n' + ''.join('    total += %s;\n' % sp['CALL']('th128::V%d::Make()' % n) for n in live)
        + probe[r:].replace('return ', 'return total + ', 1))
    done = subprocess.run(['nice', '-n', '19', sys.executable, 'scripts/wip/align.py', sp['UNIT']], capture_output=True, text=True)
    errors = [l for l in (done.stdout + done.stderr).splitlines() if re.search(r'error C\d|LNK\d', l)]
    if errors:
        sys.exit('\n'.join(errors[:4]))
    where = pathlib.Path('build/hand') / sp['UNIT']
    image = pefile.PE(str(where / 'source.exe'))
    base = image.OPTIONAL_HEADER.ImageBase
    symbols = sorted((int(m[2], 16), m[1]) for m in re.finditer(r'^ \d{4}:\w+\s+(\S+)\s+([0-9a-f]{8}) ', (where / 'source.map').read_text(errors='replace'), re.M))
    result = []
    for n in range(len(ks)):
        at = next((v for v, s in symbols if s.startswith('?%s@X@V%d@th128@@' % (METHOD, n))), None)
        if at is None:
            result.append((999999, 0))
            continue
        end = next((v for v, _ in symbols if v > at), at + SIZE + 200)
        code = image.get_data(at - base, min(end - at, SIZE + 200)).rstrip(b'\xcc')
        text = lines(code)
        result.append((score(text), len(code)))
        if dump:
            print('\n'.join(difflib.unified_diff(target, text, 'target', 'candidate', lineterm='', n=2)))
    return result


first = {dim: 0 for dim in K}
if args.apply is not None or args.dump is not None:
    pick = dict(first, **{a: int(b) for a, b in (x.split('=') for x in (args.apply or args.dump or []))})
if args.apply is not None:
    made = spell(pick)
    if made is None:
        sys.exit('this combination does not exist')
    if made[0]:
        print('add the helpers this spelling uses by hand')
    SRC.write_text(HEAD + made[1] + TAIL)
    sys.exit()
signal.signal(signal.SIGTERM, lambda *_: sys.exit(143))
try:
    if args.dump is not None:
        print(build([pick], True))
        sys.exit()
    rng, seen, best = random.Random(args.seed), set(), []
    queue = [first] + [dict(first, **{dim: n}) for dim in K for n in range(1, len(K[dim]))]
    end = time.time() + args.seconds
    while time.time() < end and not (best and min(best, key=lambda b: b[0])[0] == 0):
        ks, tries, top = [], 0, sorted(best, key=lambda b: b[0])[:15]
        while len(ks) < args.batch and tries < 3000:
            tries += 1
            if queue:
                k = queue.pop(0)
            elif top and rng.random() < 0.8:  # mostly recombine the best spellings
                k, other = dict(rng.choice(top)[1]), rng.choice(top)[1]
                for dim in k:
                    if rng.random() < 0.3:
                        k[dim] = other[dim]
                for dim in rng.sample(list(k), min(len(k), rng.choice([1, 1, 2]))):
                    k[dim] = rng.randrange(len(K[dim]))
            else:
                k = {dim: rng.randrange(len(K[dim])) for dim in K}
            if tuple(k.values()) not in seen:
                seen.add(tuple(k.values()))
                ks.append(k)
        if not ks:
            break
        for k, (value, size) in zip(ks, build(ks)):
            best.append((value, k))
            print(value, size, ' '.join('%s=%d' % x for x in k.items() if x[1]) or 'base', flush=True)
finally:
    SRC.write_text(src)
    PROBE.write_text(probe)
