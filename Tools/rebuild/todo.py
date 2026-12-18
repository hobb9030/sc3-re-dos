"""What is left to write: the game's functions by module, with their state and size.

    python Tools/rebuild/todo.py [LO HI]            modules with unwritten code in [LO, HI) (hex)
    python Tools/rebuild/todo.py LO HI --all        every function of those modules
    python Tools/rebuild/todo.py --summary          unwritten bytes per 64 KB and the largest modules

A function is "written" when a definition with its name (src/names.csv, functions.csv or
sub_xxxxxx) is in src/*.c ("match" - by build's rule, it is in a file outside src/wip) or in
src/wip/*.c ("draft"). Modules come from data/rebuild/modules.csv; library modules (not 'code')
are skipped. "asm" marks a function that looks hand-written: encodings an assembler picks and
wcc386 never does (xor/sub/mov reg,reg with the 33/2B/8B opcodes, pushad/popad, the 2E 8B C0
filler) - such code is not C and stays as it is.
"""
import csv
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                     # noqa: E402
from find_missed import load_img      # noqa: E402

DEF = re.compile(r'^[A-Za-z_][^\n;{}]*?\b(\w+)\s*\([^;{}]*?\)[ \t]*\n(?:[ \t]+(?:[^\n;{}()]+;[ \t]*)+\n)*\{', re.M)


def written():
    """{name: 'match' | 'draft'}."""
    out = {}
    for f in sorted(glob.glob(os.path.join(B.SRC, '*.c'))) + sorted(glob.glob(os.path.join(B.SRC, 'wip', '*.c'))):
        state = 'draft' if os.sep + 'wip' + os.sep in f else 'match'
        for m in DEF.finditer(open(f, encoding='latin-1').read()):
            out.setdefault(m.group(1), state)
    return out


def asm_score(code, addr=0):
    """Signs of an assembler in a function's bytes (0 = looks like wcc386): reg,reg moves, xors and
    subtractions encoded in the "load" direction (8B/33/2B) outnumbering wcc386's 89/31/29, the
    pushad/popad pair, the 2E 8B C0 filler."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    load = store = 0
    for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(bytes(code), addr):
        b = i.bytes
        if len(b) == 2 and b[1] >= 0xC0 and (b[1] >> 3 & 7) != (b[1] & 7):
            if b[0] in (0x8B, 0x33, 0x2B):
                load += 1
            elif b[0] in (0x89, 0x31, 0x29):
                store += 1
    n = 3 * code.count(b'\x2e\x8b\xc0') + 3 * (b'\x60' in code and b'\x61' in code and code[:1] == b'\x60')
    return n + (load if load > store else 0)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    lo, hi = (int(args[0], 16), int(args[1], 16)) if len(args) >= 2 else (0x10000, 0x6E6B2)
    img = load_img()
    names = {}
    for k, a, n in B.load_names():
        names.setdefault(a, n)
    # names.csv entries marked "not code" (local array initialisers, jump tables, -zc tables in
    # _TEXT): data that the C file of the module emits; Ghidra's "functions" inside them are noise
    not_code = set()
    for r in csv.DictReader(open(os.path.join(B.SRC, 'names.csv'))):
        if r['kind'] == 'func' and 'not code' in r['note']:
            not_code.add(int(r['addr'], 16))
    done = written()
    funcs = []
    for r in csv.DictReader(open(os.path.join(B.DATA, 'functions.csv'))):
        a = int(r['entry'], 16)
        name = names.get(a, r['name'])
        rng = r['ranges'].split()[-1].split('-') if 'ranges' in r else None
        end = img.ends.get(a, a + 16)
        rend = int(rng[1], 16) + 1 if rng and len(rng) == 2 else end
        state = next((done[x] for x in (name, r['name'], 'sub_%06x' % a) if x in done), None)
        funcs.append((a, end, name, state, rend))
    # a not-code region runs from its start to the next function that is written or named
    real = sorted(a for a, _, n, st, _ in funcs if a not in not_code and (st or a in names))
    regions = []
    for nc in sorted(not_code):
        nxt = next((x for x in real if x > nc), nc + 16)
        regions.append((nc, nxt))
    funcs = [(a, end, name, st) for a, end, name, st, rend in funcs
             if not any(a < re_ and rs < max(rend, end) for rs, re_ in regions)
             or st is not None]
    mods = []
    for r in csv.reader(open(os.path.join(B.DATA, 'modules.csv'))):
        if r[0] == 'start' or len(r) < 3 or r[2] != 'code':
            continue
        mods.append((int(r[0], 16), int(r[1], 16), r[3] if len(r) > 3 else ''))
    mods.sort()
    if '--summary' in sys.argv:
        per, big = {}, []
        for s, e, first in mods:
            if e <= lo or s >= hi:              # the game's own code by default (no Miles, Crusher)
                continue
            fs = [f for f in funcs if s <= f[0] < e and f[3] is None]
            size = sum(f[1] - f[0] for f in fs)
            if size:
                per[s >> 16] = per.get(s >> 16, 0) + size
                big.append((size, s, e, first, len(fs)))
        for k in sorted(per):
            print(f'{k:x}0000  {per[k]:7} bytes unwritten')
        print('largest modules:')
        for size, s, e, first, n in sorted(big, reverse=True)[:25]:
            print(f'  {s:06x}-{e:06x} {first:32} {n:4} functions {size:7} bytes')
        return
    for s, e, first in mods:
        if e <= lo or s >= hi:
            continue
        fs = [f for f in funcs if s <= f[0] < e]
        todo = [f for f in fs if f[3] is None]
        if not todo and '--all' not in sys.argv:
            continue
        nd = sum(1 for f in fs if f[3] == 'draft')
        nm = sum(1 for f in fs if f[3] == 'match')
        print(f'{s:06x}-{e:06x} {first}: {nm} written, {nd} drafts, {len(todo)} to do '
              f'({sum(f[1] - f[0] for f in todo)} bytes)')
        for a, end, name, state in fs:
            if state and '--all' not in sys.argv:
                continue
            code = img.le.read(a, max(end - a, 1))
            tag = ' asm' if asm_score(code, a) >= 3 else ''
            print(f'    {a:06x} {name:34} {end - a:5}  {state or "-"}{tag}')


if __name__ == '__main__':
    main()
