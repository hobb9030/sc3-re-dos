"""Everything to start a module with, in one listing.

    python Tools/rebuild/module_brief.py ADDRESS [-o FILE]

For the code module (data/rebuild/modules.csv) that contains ADDRESS:
  * its functions - known ones and candidates Ghidra missed (find_missed.py) - with size,
    state (in C / draft in src/wip / not yet), callers outside the module and calls out;
  * the functions it calls outside itself with a prototype: from src/ (definition or
    declaration), else the note in src/names.csv, else Ghidra's signature;
  * the data it refers to (relocations into the data object): name, a declaration found in
    src/, and the text when the target is a string;
  * jump tables (jmp [reg*4 + table]) with their targets.
Then write the C with disasm.py --module ADDRESS next to it.
"""
import csv
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                                         # noqa: E402
from find_missed import load_img, candidates, references  # noqa: E402

SRC = B.SRC


def module_of(addr):
    for r in csv.DictReader(open(os.path.join(B.DATA, 'modules.csv'))):
        lo, hi = int(r['start'], 16), int(r['end'], 16)
        if lo <= addr < hi:
            return lo, hi, r['name'], r['kind']
    raise SystemExit(f'{addr:x} is in no module')


def c_sources():
    """{name: (file, 'def'|'decl', prototype)} for functions; {name: (file, declaration)} for data."""
    funcs, data = {}, {}
    proto = re.compile(r'^([A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{]*\))\s*(;|\n\{)', re.M)
    ext = re.compile(r'^extern\s+([^;]*?\b(\w+)\s*(?:\[[^\]]*\])*)\s*;', re.M)
    for d in (SRC, os.path.join(SRC, 'wip')):
        for f in sorted(os.listdir(d)):
            if not f.endswith(('.c', '.h')):
                continue
            rel = os.path.relpath(os.path.join(d, f), SRC)
            text = open(os.path.join(d, f), encoding='latin-1').read()
            for m in proto.finditer(text):
                kind = 'def' if m.group(3).startswith('\n') else 'decl'
                sig = ' '.join(m.group(1).split())
                old = funcs.get(m.group(2))
                if old is None or (kind == 'def' and old[1] != 'def') or (old[1] == 'decl' and kind == 'decl' and 'wip' in old[0]):
                    funcs[m.group(2)] = (rel, kind, sig)
            for m in ext.finditer(text):
                data.setdefault(m.group(2), (rel, ' '.join(m.group(1).split())))
    return funcs, data


def notes():
    out = {}
    for r in csv.DictReader(open(os.path.join(SRC, 'names.csv'), encoding='utf-8')):
        out[int(r['addr'], 16)] = r['note']
    return out


def ghidra_sigs():
    return {int(r['entry'], 16): r['signature'] for r in csv.DictReader(open(os.path.join(B.DATA, 'functions.csv')))}


def string_at(img, a):
    try:
        raw = img.le.read(a, 80)
    except Exception:
        return None
    end = raw.find(b'\0')
    s = raw[:end if end >= 0 else 80]
    if len(s) >= 2 and all(32 <= c < 127 or c in (9, 10, 13) for c in s):
        return s.decode('latin-1')
    return None


def main():
    addr = int(sys.argv[1], 16)
    out = open(sys.argv[sys.argv.index('-o') + 1], 'w') if '-o' in sys.argv else sys.stdout
    p = lambda *a: print(*a, file=out)
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    img = load_img()
    lo, hi, mname, kind = module_of(addr)
    funcs_c, data_c = c_sources()
    note, gsig = notes(), ghidra_sigs()
    name = lambda a: img.fnames.get(a, 'sub_%06x' % a)
    missed = {a for a, _ in candidates(img, lo, hi)}
    starts = sorted({a for a in img.starts if lo <= a < hi} | missed)
    starts = [a for a in starts if a < hi]
    allstarts = sorted(set(img.starts) | missed)

    def owner(a):
        k = max([s for s in allstarts if s <= a] or [0])
        return name(k) if k else '?'

    refs = references(img, set(starts))
    p(f'# module {mname} {lo:06x}-{hi:06x} ({kind}, {hi - lo} bytes, {len(starts)} functions)\n')
    p('## functions\n')
    calls_out, data_refs, tables = {}, {}, []
    for k, a in enumerate(starts):
        end = starts[k + 1] if k + 1 < len(starts) else hi
        n = name(a)
        src = funcs_c.get(n)
        state = 'in C' if src and src[1] == 'def' and not src[0].startswith('wip') else \
            'draft' if src and src[1] == 'def' else 'not yet'
        flag = ' MISSED BY GHIDRA (not in names.csv)' if a in missed else ''
        callers = refs.get(a, [])
        outside = [r for r in callers if not lo <= int(r.split()[1], 16) < hi]
        inside = sorted({owner(int(r.split()[1], 16)) for r in callers if lo <= int(r.split()[1], 16) < hi})
        cs = ', '.join(f'{r.split()[0]} from {owner(int(r.split()[1], 16))}' for r in outside[:4])
        if len(outside) > 4:
            cs += f' (+{len(outside) - 4})'
        p(f'{a:06x} {n:32} {end - a:5}  {state:8}{flag}')
        if cs:
            p(f'       used by: {cs}')
        if inside:
            p(f'       used in the module by: {", ".join(inside)}')
        if not callers:
            p('       used by: nothing direct (pointer in code, tail jump, or not called)')
        for i in md.disasm(img.le.read(a, end - a), a):
            if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x'):
                t = int(i.op_str, 16)
                if not lo <= t < hi:
                    calls_out.setdefault(t, set()).add(n)
            m = re.search(r'\[(\w+)\*4 \+ (0x[0-9a-f]+)\]', i.op_str)
            if i.mnemonic == 'jmp' and m:
                tables.append((n, i.address, int(m.group(2), 16)))
            for f in range(i.size):
                fx = img.fixups.get(i.address + f)
                if fx and img.dbase <= fx[1] < img.dbase + img.dvs + 0x40000:
                    data_refs.setdefault(fx[1], set()).add(n)

    p('\n## calls out of the module\n')
    for t in sorted(calls_out):
        n = name(t)
        src = funcs_c.get(n)
        sig = f'{src[2]}   [{src[0]}]' if src else (note.get(t) or gsig.get(t, '?'))
        p(f'{t:06x} {n:28} {sig}')
        p(f'       from: {", ".join(sorted(calls_out[t]))}')

    p('\n## data\n')
    dkeys = sorted(img.dnames)
    for t in sorted(data_refs):
        dn = img.dnames.get(t)
        nm = dn or 'dat_%06x' % t
        if not dn:
            below = [d for d in dkeys if t - 0x40 < d < t]
            if below:
                nm = '%s+%#x' % (img.dnames[below[-1]], t - below[-1])
        decl = data_c.get(dn) if dn else None
        txt = string_at(img, t)
        extra = f'  extern {decl[1]};   [{decl[0]}]' if decl else (f'  "{txt}"' if txt else '')
        if dn and t in note and not decl:
            extra += f'  ({note[t]})'
        p(f'{t:06x} {nm:28}{extra}')
        p(f'       used by: {", ".join(sorted(data_refs[t]))}')

    if tables:
        p('\n## jump tables\n')
        for n, at, tab in tables:
            ents = []
            for k in range(64):
                a = tab + 4 * k
                fx = img.fixups.get(a)
                if not fx or not lo <= fx[1] < hi:
                    break
                ents.append(fx[1])
            p(f'{n} at {at:06x}: table {tab:06x}, {len(ents)} cases: ' +
              ', '.join(f'{k}:{e:x}' for k, e in enumerate(ents)))
    if missed:
        p('\n## names.csv lines for the missed functions\n')
        for a in sorted(missed):
            p(f'{a:x},sub_{a:06x},func,missed by Ghidra')


if __name__ == '__main__':
    main()
