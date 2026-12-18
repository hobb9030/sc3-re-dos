"""Recover the source modules (object files) of SC3.EXE -> data/rebuild/modules.csv.

    python modules.py SC3.EXE [WATCOM_ROOT] [--out data/rebuild/modules.csv]

Evidence used:
  * wcc386 aligns _TEXT of every module to 16 bytes and pads between functions of one module
    with NOP-like instructions (lea eax,[eax+0], mov edx,edx ...); wlink pads between modules
    with zeros. A zero gap in front of a function = module boundary; an instruction filler = none.
  * Watcom shares epilogues between functions of one module: a jump (not a call) from one
    function into the middle of another puts both, and everything between them, in one module.
  * Watcom C library modules (CLIB3R.LIB, MATH387R.LIB of WATCOM_ROOT) are found byte for byte;
    they are byte aligned and sit among the game's own library modules (wlink pulls library
    modules in the order it resolves them), so they are fixed blocks with known boundaries.
A boundary between two functions that touch without any gap is unknown ("?").
"""
import csv
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
from le import LE                    # noqa: E402
from omf import parse, code_segs     # noqa: E402


def find_library(img, base, libs):
    found = []
    for lib in libs:
        if not os.path.exists(lib):
            continue
        for m in parse(open(lib, 'rb').read()):
            for _, s in code_segs(m):
                if len(s.data) - len(s.fix) < 12:
                    continue
                pat = b''.join(b'.' if i in s.fix else re.escape(bytes([c])) for i, c in enumerate(s.data))
                hits = [h.start() for h in re.finditer(pat, img, re.S)]
                if len(hits) == 1:
                    found.append((base + hits[0], base + hits[0] + len(s.data), m.name))
    return sorted(found)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    out = sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else os.path.join(REPO, 'data', 'rebuild', 'modules.csv')
    exe = args[0]
    wroot = args[1] if len(args) > 1 else os.environ.get('WATCOM_ROOT', '')
    le = LE(exe)
    base, img = le.mem[1]
    img = bytes(img)
    cend = base + le.objs[0][0]
    rows = list(csv.DictReader(open(os.path.join(REPO, 'data', 'rebuild', 'functions.csv'))))
    name = {int(r['entry'], 16): r['name'] for r in rows if base <= int(r['entry'], 16) < cend}
    body_end = {}
    for r in rows:
        e = int(r['entry'], 16)
        m = e + 1
        for p in r['ranges'].split():
            a, b = (int(x, 16) for x in p.split('-'))
            if e <= a < e + 0x10000:
                m = max(m, b + 1)
        body_end[e] = m

    crt = find_library(img, base, [os.path.join(wroot, 'WATCOM', 'LIB386', 'DOS', 'CLIB3R.LIB'),
                                   os.path.join(wroot, 'WATCOM', 'LIB386', 'MATH387R.LIB')])
    crt = [c for c in crt if c[2] != 'cstrt386']     # 16 bytes of start-up code at 0x10000
    in_crt = lambda a: next((c for c in crt if c[0] <= a < c[1]), None)
    # units: functions outside CRT modules, plus every CRT module as one block
    starts = sorted({a for a in name if not in_crt(a)} | {c[0] for c in crt} | {c[1] for c in crt if c[1] < cend})
    crt_at = {c[0]: c for c in crt}

    kind = {}
    for a, n in zip(starts, starts[1:] + [cend]):
        if a in crt_at or in_crt(n - 1) or n in crt_at:
            kind[n] = 'crt'                    # a CRT module begins or ends here
            continue
        be = min(body_end.get(a, n), n)
        gap = img[be - base:n - base]
        if not gap:
            kind[n] = '?'
        elif not gap.strip(b'\0') and len(gap) < 16 and n % 16 == 0:
            kind[n] = 'zeros'          # the compiler filler (lea eax,[eax+0] ...) also ends in zeros
        elif len(gap) >= 16:
            kind[n] = '?'              # data or unknown code in between
        else:
            kind[n] = 'fill'
    # shared epilogues: a jump into the middle of another function
    unit = lambda a: starts[max(i for i in range(len(starts)) if starts[i] <= a)]
    import bisect
    unit = lambda a: starts[bisect.bisect_right(starts, a) - 1]
    forced = set()
    for r in csv.DictReader(open(os.path.join(REPO, 'data', 'rebuild', 'flowrefs.csv'))):
        if 'JUMP' not in r['type'] or 'COMPUTED' in r['type']:
            continue
        a, t = int(r['from'], 16), int(r['to'], 16)
        if not (base <= a < cend and base <= t < cend) or t in name:
            continue
        fa, ft = unit(a), unit(t)
        if fa != ft:
            lo, hi = min(fa, ft), max(fa, ft)
            forced.update(x for x in starts[bisect.bisect_right(starts, lo):bisect.bisect_right(starts, hi)])
    conflicts = sorted(x for x in forced if kind.get(x) in ('zeros', 'crt'))
    for x in forced:
        if kind.get(x) in ('?', 'fill'):
            kind[x] = 'same'

    mods, cur = [], [starts[0]]
    for x in starts[1:]:
        if kind.get(x) in ('zeros', 'crt'):
            mods.append(cur)
            cur = [x]
        else:
            cur.append(x)
    mods.append(cur)

    with open(out, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['start', 'end', 'kind', 'name', 'functions', 'unknown_boundaries'])
        for k, m in enumerate(mods):
            end = mods[k + 1][0] if k + 1 < len(mods) else cend
            if m[0] in crt_at:
                w.writerow([f'{m[0]:x}', f'{end:x}', 'crt', crt_at[m[0]][2], '', ''])
                continue
            unk = [f'{x:x}' for x in m[1:] if kind.get(x) == '?']
            fn = [x for x in m if x in name]
            named = next((name[x] for x in fn if not name[x].startswith('FUN_')), name.get(m[0], ''))
            w.writerow([f'{m[0]:x}', f'{end:x}', 'code', named, len(fn), ' '.join(unk)])
    ncode = sum(1 for m in mods if m[0] not in crt_at)
    nunk = sum(1 for x in starts if kind.get(x) == '?')
    print(f'{ncode} code modules separated by zero gaps, {len(crt)} CRT modules, {nunk} unknown boundaries, '
          f'{len(forced)} boundaries ruled out by shared epilogues, {len(conflicts)} conflicts -> {out}')
    if conflicts:
        print('  conflicts:', ' '.join(f'{x:x}' for x in conflicts[:40]))


if __name__ == '__main__':
    main()
