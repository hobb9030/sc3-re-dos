"""Disassemble functions of SC3.EXE with symbolic names — the view to write C from.

    python Tools/rebuild/disasm.py NAME|ADDRESS [...]      one or more functions
    python Tools/rebuild/disasm.py --module ADDRESS         every function of a module (modules.csv)
        [--reg eax='struct mobj *' ...] [--no-types]

Addresses are replaced by names: functions (data/rebuild/functions.csv, src/names.csv,
otherwise sub_XXXXXX) and data (src/names.csv, otherwise dat_XXXXXX[+offset]).
Memory operands get the struct field they touch (`; mobj.wait2`), from the types of
typeflow.py: the function's prototype in src/ (or --reg REG=TYPE for one not written yet, e.g.
--reg edx='struct ai *'), pointer fields, stack slots, typed globals, call results.
Needs capstone.
"""
import bisect
import csv
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
from le import LE   # noqa: E402


def main():
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    exe = os.path.join(os.environ.get('SC3_ROOT', REPO), 'sc3_game', 'SC3.EXE')
    le = LE(exe)
    data = os.path.join(REPO, 'data', 'rebuild')
    funcs = {int(r['entry'], 16): r for r in csv.DictReader(open(os.path.join(data, 'functions.csv')))}
    fname = {a: r['name'] for a, r in funcs.items() if not r['name'].startswith('FUN_')}
    dname = {}
    names = os.path.join(REPO, 'src', 'names.csv')
    if os.path.exists(names):
        for r in csv.DictReader(open(names, encoding='utf-8')):
            (fname if r['kind'] == 'func' else dname)[int(r['addr'], 16)] = r['name']
    starts = sorted(funcs)
    dkeys = sorted(dname)

    def sym(v):
        if v in funcs or v in fname:
            return fname.get(v, 'sub_%06x' % v)
        if 0x10000 <= v < 0xA0000:
            i = bisect.bisect_right(starts, v) - 1
            f = starts[i]
            return f'{fname.get(f, "sub_%06x" % f)}+{v - f:#x}'
        if 0xA0000 <= v < 0x120000:
            i = bisect.bisect_right(dkeys, v) - 1
            if i >= 0 and v - dkeys[i] < 0x40:
                d = dkeys[i]
                return dname[d] + (f'+{v - d:#x}' if v != d else '')
            return 'dat_%06x' % v
        return None

    def end_of(a):
        i = bisect.bisect_right(starts, a)
        return starts[i] if i < len(starts) else a + 0x1000

    args = sys.argv[1:]
    overrides = []
    while '--reg' in args:
        k = args.index('--reg')
        overrides.append(args[k + 1])
        del args[k:k + 2]
    types = '--no-types' not in args
    args = [a for a in args if a != '--no-types']
    structs = None
    if types:
        from cstruct import Structs
        import typeflow
        structs = Structs().read_tree()
        exact = {**{a: n for a, n in fname.items()}, **dname}
    todo = []
    if args and args[0] == '--module':
        a = int(args[1], 16)
        for r in csv.DictReader(open(os.path.join(data, 'modules.csv'))):
            lo, hi = int(r['start'], 16), int(r['end'], 16)
            if lo <= a < hi:
                todo = [s for s in starts if lo <= s < hi]
    else:
        inv = {v: k for k, v in fname.items()}
        for x in args:
            todo.append(inv[x] if x in inv else int(x[4:] if x.startswith('sub_') else x, 16))
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    hexnum = re.compile(r'0x[0-9a-f]+')
    for a in todo:
        r = funcs.get(a, {})
        name = fname.get(a, "sub_%06x" % a)
        print(f'\n; {a:06x} {name}   {r.get("signature", "")}')
        e = end_of(a)
        ins = list(md.disasm(le.read(a, e - a), a))
        flow = None
        if types:
            et = typeflow.entry_types(structs, name, overrides)
            if et:
                print('; ' + ', '.join(f'{k if isinstance(k, str) else "stack arg %d" % k[1]}: {t!r}'
                                       for k, t in et.items()))
                flow = typeflow.Flow(structs, ins, et, exact.get)
        for k, i in enumerate(ins):
            ops = hexnum.sub(lambda m: sym(int(m.group(), 16)) or m.group(), i.op_str)
            note = flow.note(k) if flow else ''
            line = f'  {i.address:06x}  {i.bytes.hex():16} {i.mnemonic:6} {ops}'
            print(f'{line:70} ; {note}' if note else line)


if __name__ == '__main__':
    main()
