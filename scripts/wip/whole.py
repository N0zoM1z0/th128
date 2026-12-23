#!/usr/bin/env python3
"""Fast diagnostic VC10 LTCG links: every maintained source, or one match unit.

The original game was linked as one program, so private calling conventions,
register assignment and inlining depend on the whole call graph. This builds
src/*.cpp together, joins the view-class aliases that the match units bind to
one target address, and reports each unit's candidate against the target.
Nothing here grants exact credit.

    whole.py                        build what changed, link all src, report
    whole.py --nobuild              report from the last image
    whole.py --diff UNIT [...]      side-by-side listing (candidate | target)
    whole.py --unit UNIT [--with src/A.cpp] [--without src/B.cpp]
                                    rebuild one unit's recipe and compare it

Objects are cached by flags, source and header contents, and each profile is
compiled by one cl process, so only edited files cost time. A --unit image
uses the canonical object names and link switches; acceptance still goes
through build-match-unit.py and compare-linked-function.py.
"""
import argparse
import csv
import difflib
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'scripts'))

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from linked_image import LinkedImageError, PEImage, linked_functions, map_publics
from ltcg_link import LINK_PROFILE, tool_environment, unresolved_symbols, write_anchors
from target_identity import pe_bytes_at

OUT = ROOT / 'build/whole'
# Parallel trials of one unit recipe need their own output directories.
ITER = ROOT / os.environ.get('WHOLE_ITER', 'build/iter')
CACHE = ROOT / 'build/objcache'
DEFAULT = ['/TP', '/O2', '/Ob1', '/Oy-', '/Gy', '/MT', '/Isrc', '/GL']
ENTRY = 'WinMain@16'
MSVC = ROOT / '.tools/msvc1000'
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)


def win(path):
    return 'Z:' + str(Path(path).resolve()).replace('/', '\\')


def load_units():
    units = tomllib.load(open(ROOT / 'config/match-units.toml', 'rb'))['units']
    exact = {row['unit'] for row in csv.DictReader(open(ROOT / 'config/matches.csv'))}
    return units, exact


def profiles(units, exact, sources):
    """The profile each source uses in its own units, preferring exact ones."""
    votes = defaultdict(Counter)
    for name, unit in units.items():
        if unit.get('artifact_kind') != 'linked-pe':
            continue
        weight = 100 if name in exact else 1
        base = unit['profile']
        votes[unit['source']][tuple(base)] += weight * 100
        overrides = unit.get('support_profiles', {})
        for source in unit.get('support_sources', []):
            votes[source][tuple(overrides.get(source, base))] += weight
    result = {}
    for source in sources:
        flags = list(votes[source].most_common(1)[0][0]) if votes[source] else list(DEFAULT)
        if '/GL' not in flags:
            flags.append('/GL')
        result[source] = flags
    return result


def closure(source, seen):
    path = ROOT / source
    if path in seen or not path.is_file():
        return
    seen.add(path)
    for name in INCLUDE_RE.findall(path.read_text(errors='replace')):
        for base in (path.parent, ROOT / 'src'):
            if (base / name).is_file():
                closure((base / name).resolve().relative_to(ROOT), seen)
                break


def stamp(source, flags):
    seen = set()
    closure(source, seen)
    digest = hashlib.sha256(' '.join(flags).encode())
    for path in sorted(seen):
        digest.update(path.read_bytes())
    return digest.hexdigest()


def wine(command, env, log):
    with open(log, 'w') as out:
        return subprocess.run([str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
                               *command], cwd=ROOT, env=env, stdout=out, stderr=subprocess.STDOUT).returncode


def compile_all(wanted, env):
    """Return {(source, flags): cached object}, compiling what is missing."""
    CACHE.mkdir(parents=True, exist_ok=True)
    env = dict(env)
    sdk = MSVC / 'Microsoft SDKs/Windows/v7.0A'
    env['INCLUDE'] = win(MSVC / 'VC/include') + ';' + win(sdk / 'Include')
    objects, groups = {}, defaultdict(list)
    for source, flags in wanted:
        objects[source, flags] = CACHE / (stamp(source, flags) + '.obj')
        if not objects[source, flags].exists():
            groups[flags].append(source)
    total, done, failed = sum(map(len, groups.values())), 0, []
    for flags, members in sorted(groups.items(), key=lambda item: -len(item[1])):
        for start in range(0, len(members), 40):
            batch = members[start:start + 40]
            scratch = CACHE / f'batch-{os.getpid()}'
            shutil.rmtree(scratch, ignore_errors=True)
            scratch.mkdir()
            response = scratch / 'compile.rsp'
            response.write_text('\n'.join(['/nologo', '/c', *flags, f'"/Fo{win(scratch)}\\\\"',
                                           f'"/Fd{win(scratch / "compile.pdb")}"',
                                           *(f'"{win(ROOT / s)}"' for s in batch)]) + '\n')
            wine([str(MSVC / 'VC/bin/cl.exe'), '@' + win(response)], env, scratch / 'compile.log')
            lost = []
            for source in batch:
                made = scratch / (Path(source).stem + '.obj')
                if made.exists():
                    made.replace(objects[source, flags])
                else:
                    lost.append(source)
            done += len(batch)
            if total > 1:
                print(f'compiled {done}/{total}', flush=True)
            if lost:
                print((scratch / 'compile.log').read_text(errors='replace')[-3000:])
                failed += lost
            shutil.rmtree(scratch)
    if failed:
        raise SystemExit('compile failed: ' + ' '.join(failed))
    return objects


def unit_link(name, unit, added, removed, linker, env, primary=None):
    """Relink one unit the way build-match-unit.py does, from cached objects."""
    base = tuple(unit['profile'])
    overrides = unit.get('support_profiles', {})
    normals = set(unit.get('normal_support_sources', []))
    supports = [s for s in unit.get('support_sources', []) if s not in removed]
    supports += [s for s in added if s not in supports and s != unit['source']]
    sources = [unit['source'], *supports]
    flags = []
    for source in sources:
        chosen = tuple(f for f in base if f != '/GL') if source in normals else base
        flags.append(tuple(overrides.get(source, chosen)))
    if primary:
        flags[0] = tuple(primary)
    cached = compile_all(list(zip(sources, flags)), env)
    out = ITER / name
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    objects = [out / 'source.ltcg.obj']
    for index, source in enumerate(supports):
        kind = 'normal' if source in normals else 'ltcg'
        objects.append(out / f'support-{index:02d}-{Path(source).stem}.{kind}.obj')
    for target, key in zip(objects, zip(sources, flags)):
        shutil.copyfile(cached[key], target)
    image, mapping, pdb = out / 'source.exe', out / 'source.map', out / 'source.pdb'
    symbols, extra = [], []
    for attempt in range(8):
        command = [str(linker), '/nologo', *LINK_PROFILE, f'/entry:{unit["entry"]}', f'/map:{win(mapping)}',
                   f'/pdb:{win(pdb)}', f'/out:{win(image)}', *(win(o) for o in objects), *extra]
        wine(command, env, out / 'link.log')
        output = (out / 'link.log').read_text(errors='replace')
        missing = unresolved_symbols(output)
        if image.exists() and not missing:
            return out
        fresh = set(missing) - set(symbols)
        if not fresh:
            raise SystemExit(output[-4000:])
        symbols = sorted(set(symbols) | fresh)
        anchor, aliases, _ = write_anchors(out, symbols)
        extra = [win(anchor), '@' + win(aliases)]
    raise SystemExit('link did not converge')


def symbol_addresses(units):
    """symbol -> target address, from every unit definition and linkage."""
    votes = defaultdict(Counter)
    for unit in units.values():
        if unit.get('symbol'):
            votes[unit['symbol']][unit['target_address']] += 100
        for field in unit.get('linkages', []):
            if 'symbol' in field and 'target' in field and not field.get('eh_static'):
                votes[field['symbol']][field['target']] += 1
    return {symbol: count.most_common(1)[0][0] for symbol, count in votes.items()}


def link(objects, addresses, linker, env):
    image, mapping, pdb = OUT / 'source.exe', OUT / 'source.map', OUT / 'source.pdb'
    listing = OUT / 'objects.rsp'
    listing.write_text('\n'.join(f'"{win(o)}"' for o in objects) + '\n')

    def run(extra):
        for path in (image, mapping, pdb):
            path.unlink(missing_ok=True)
        command = [str(linker), '/nologo', *LINK_PROFILE, '/force:multiple', f'/entry:{ENTRY}',
                   f'/map:{win(mapping)}', f'/pdb:{win(pdb)}', f'/out:{win(image)}',
                   '@' + win(listing), *extra]
        wine(command, env, OUT / 'link.log')
        return (OUT / 'link.log').read_text(errors='replace')

    state = OUT / 'aliases.json'
    known = json.loads(state.read_text()) if state.exists() else {'alias': {}, 'anchor': []}
    for attempt in range(8):
        extra = []
        bindings = {}
        if known['anchor']:
            anchor_object, anchor_aliases, bindings = write_anchors(OUT, known['anchor'])
            extra += [win(anchor_object), '@' + win(anchor_aliases)]
        if known['alias']:
            response = OUT / 'join.rsp'
            response.write_text(''.join(f'/alternatename:{a}={bindings.get(b, b)}\n'
                                        for a, b in known['alias'].items()))
            extra.append('@' + win(response))
        output = run(extra)
        # /force cannot merge two definitions of one function under /LTCG.
        clash = re.search(r'^(\S+)\.obj : fatal error LNK1179', output, re.M)
        while clash:
            print('dropped duplicate definition:', clash.group(1), flush=True)
            objects = [o for o in objects if Path(o).stem != clash.group(1)]
            listing.write_text('\n'.join(f'"{win(o)}"' for o in objects) + '\n')
            output = run(extra)
            clash = re.search(r'^(\S+)\.obj : fatal error LNK1179', output, re.M)
        missing = unresolved_symbols(output)
        if image.exists() and not missing:
            state.write_text(json.dumps(known))
            return
        print(f'link attempt {attempt + 1}: {len(missing)} unresolved', flush=True)
        if not missing:
            raise SystemExit(output[-4000:])
        # Join a missing view name to a definition at the same target address,
        # else give all names of one address the same data anchor.
        try:
            defined = {p['symbol'] for p in map_publics(mapping) if 'link-anchors' not in str(p['object'])}
        except (LinkedImageError, OSError):
            defined = set()
        by_address = defaultdict(list)
        for symbol, address in addresses.items():
            by_address[address].append(symbol)
        first = {addresses[s]: s for s in known['anchor'] if s in addresses}
        for symbol in missing:
            address = addresses.get(symbol)
            stale = known['alias'].pop(symbol, None)
            if symbol in known['anchor']:
                continue
            same = sorted(s for s in by_address.get(address, []) if s in defined and s != symbol and s != stale)
            if same:
                known['alias'][symbol] = same[0]
            elif address is not None and address in first and first[address] != symbol:
                known['alias'][symbol] = first[address]
            else:
                known['anchor'].append(symbol)
                if address is not None:
                    first[address] = symbol
        state.write_text(json.dumps(known))
    raise SystemExit('link did not converge')


class Image:
    def __init__(self, units, addresses):
        self.units, self.addresses = units, addresses
        self.data = (OUT / 'source.exe').read_bytes()
        info = linked_functions(OUT / 'source.exe', OUT / 'source.map', OUT / 'source.pdb')
        self.functions = {}
        self.start = {}
        for f in info['functions']:
            f['address'] = int(f['address'], 16)
            self.functions[f['symbol']] = f
            self.start[f['address']] = f['symbol']
        # A call into a data anchor stands for the symbol the anchor replaced.
        response = OUT / 'link-aliases.rsp'
        if response.exists():
            anchors = {}
            for symbol, anchor in re.findall(r'^/alternatename:(\S+)=(\S+)$', response.read_text(), re.M):
                anchors.setdefault(anchor, symbol)
            for public in map_publics(OUT / 'source.map'):
                if public['symbol'] in anchors:
                    self.start.setdefault(public['address'], anchors[public['symbol']])
        self.pe = PEImage(OUT / 'source.exe')
        self.target = (ROOT / 'resources/th128.exe').read_bytes()
        self.md = Cs(CS_ARCH_X86, CS_MODE_32)

    def code(self, symbol):
        f = self.functions[symbol]
        section = self.pe.section(1)
        offset = f['address'] - self.pe.image_base - section.rva
        return f['address'], self.pe.read_section(1, offset, f['size'])

    def listing(self, data, base, size, candidate):
        # Switch tables and their byte index maps follow the code and are data:
        # list pointers as offsets and everything else as bytes.
        def local(at):
            if at + 4 > len(data):
                return None
            value = int.from_bytes(data[at:at + 4], 'little') - base
            return value if 0 <= value < size else None

        end = next((at for at in range(len(data) - 7)
                    if local(at) is not None and local(at + 4) is not None), len(data))
        while end >= 4 and local(end - 4) is not None:
            end -= 4
        tail, at = [], end
        while at < len(data):
            entry = local(at)
            tail.append(f'byte {data[at]:#04x}' if entry is None else f'table +{entry:#x}')
            at += 1 if entry is None else 4
        lines = []
        for i in self.md.disasm(data[:end], base):
            text = f'{i.mnemonic} {i.op_str}'
            branch = re.fullmatch(r'(call|j\w+) (0x[0-9a-f]+)', text)
            if branch:
                where = int(branch.group(2), 16)
                if base <= where < base + size:
                    text = f'{branch.group(1)} +{where - base:#x}'
                else:
                    if candidate:
                        where = self.addresses.get(self.start.get(where), where)
                    text = f'{branch.group(1)} {where:#x}'
            else:
                # The all-source image ends above 0x00AA0000, past the target's.
                text = re.sub(r'0x[0-9a-f]{6,8}\b',
                              lambda m: 'A' if 0x400000 <= int(m.group(0), 16) < 0xb00000 else m.group(0), text)
            lines.append(text)
        return lines + tail

    def compare(self, name):
        unit = self.units[name]
        symbol = unit.get('symbol')
        if symbol not in self.functions:
            return None
        base, data = self.code(symbol)
        address, size = unit['target_address'], unit['size']
        a = self.listing(data, base, len(data), True)
        b = self.listing(pe_bytes_at(self.target, address, size), address, size, False)
        matcher = difflib.SequenceMatcher(None, a, b, autojunk=False)
        differing = sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in matcher.get_opcodes() if tag != 'equal')
        return {'unit': name, 'size': len(data), 'target': size, 'diff': differing, 'count': len(b), 'a': a, 'b': b}


def main():
    global OUT
    parser = argparse.ArgumentParser()
    parser.add_argument('--nobuild', action='store_true')
    parser.add_argument('--diff', nargs='*', default=[])
    parser.add_argument('--full', action='store_true')
    parser.add_argument('--dir', help='report from another build directory, such as a canonical unit build')
    parser.add_argument('--unit', help='rebuild one unit recipe into build/iter/UNIT')
    parser.add_argument('--with', dest='added', action='append', default=[], help='extra support source')
    parser.add_argument('--without', dest='removed', action='append', default=[], help='dropped support source')
    parser.add_argument('--prof', help='replace the profile of the unit primary source (with --unit)')
    args = parser.parse_args()
    units, exact = load_units()
    addresses = symbol_addresses(units)
    if args.dir:
        OUT, args.nobuild = ROOT / args.dir, True
    if args.unit:
        OUT = ITER / args.unit
        if not args.nobuild:
            linker, env = tool_environment()
            unit_link(args.unit, units[args.unit], args.added, args.removed, linker, env,
                      args.prof.split() if args.prof else None)
        args.diff = args.diff or [args.unit]
    elif not args.nobuild:
        sources = sorted(str(p.relative_to(ROOT)) for p in (ROOT / 'src').glob('*.cpp'))
        linker, env = tool_environment()
        flags = profiles(units, exact, sources)
        wanted = [(s, tuple(flags[s])) for s in sources]
        cached = compile_all(wanted, env)
        OUT.mkdir(parents=True, exist_ok=True)
        objects = []
        for source, choice in wanted:
            objects.append(OUT / (Path(source).stem + '.obj'))
            shutil.copyfile(cached[source, choice], objects[-1])
        link(objects, addresses, linker, env)
    image = Image(units, addresses)
    for name in args.diff:
        row = image.compare(name)
        if row is None:
            print(name, 'not in the image')
            continue
        print(f"== {name}: {row['size']}/{row['target']} B, {row['diff']} of {row['count']} instructions differ")
        matcher = difflib.SequenceMatcher(None, row['a'], row['b'], autojunk=False)
        for tag, i1, i2, j1, j2 in matcher.get_opcodes():
            if tag == 'equal' and not args.full:
                continue
            for k in range(max(i2 - i1, j2 - j1)):
                left = row['a'][i1 + k] if i1 + k < i2 else ''
                right = row['b'][j1 + k] if j1 + k < j2 else ''
                print(f'{i1 + k:4d}/{j1 + k:4d} {"  " if tag == "equal" else "* "}{left:44s} | {right}')
    if args.diff:
        return
    rows = []
    with open(OUT / 'report.tsv', 'w') as out:
        out.write('unit\taddress\tledger\tsize\ttarget\tdiff\n')
        for name, unit in units.items():
            if unit.get('artifact_kind') != 'linked-pe':
                continue
            row = image.compare(name)
            ledger = 'exact' if name in exact else 'open'
            values = ('-', unit['size'], '-') if row is None else (row['size'], row['target'], row['diff'])
            out.write(f"{name}\t{unit['target_address']:#x}\t{ledger}\t" + '\t'.join(map(str, values)) + '\n')
            rows.append((ledger, row))
    for ledger in ('exact', 'open'):
        group = [r for tag, r in rows if tag == ledger]
        present = [r for r in group if r]
        same = [r for r in present if r['diff'] == 0 and r['size'] == r['target']]
        print(f'{ledger}: {len(group)} units, {len(present)} in the image, {len(same)} instruction-identical')
    print('report:', OUT / 'report.tsv')


if __name__ == '__main__':
    main()
