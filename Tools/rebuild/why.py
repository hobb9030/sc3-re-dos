"""Why a draft does not match: the kind of every difference, and type hints that disagree.

    python Tools/rebuild/why.py [src/wip/FILE.c ...] [--func NAME]    (default: every file of src/wip)

For every function of the files (compiled one file per DOSBox run) it aligns the original and
the compiled instructions (only addresses and calls masked) and sorts the differing lines:
  registers   - the same instruction with other registers; when one consistent renaming
                explains them all it is printed (eax->edx, ...): the variables live in other
                registers - order of declarations, the lifetime of a variable, a temporary;
  stack       - the same instruction with other [esp+N]: stack slots in another order - the
                order or size of the locals;
  both        - registers and stack slots;
  order       - the same instructions in another order (statement order, block layout);
  other       - other instructions: an expression, a type, a construct.
Then the hints read off both codes that disagree: signed and unsigned compares (jl vs jb),
movsx vs movzx, idiv vs div, sar vs shr, ret N - each pointing at a type in the C.
"""
import collections
import difflib
import importlib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                       # noqa: E402
from find_missed import load_img        # noqa: E402
T = importlib.import_module('try')

REG = r'\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?bp)\b'
SIGNED = {'jl', 'jle', 'jg', 'jge', 'setl', 'setle', 'setg', 'setge'}
UNSIGNED = {'jb', 'jbe', 'ja', 'jae', 'setb', 'setbe', 'seta', 'setae'}
PAIRS = [('movsx', 'movzx'), ('idiv', 'div'), ('sar', 'shr'), ('imul', 'mul'), ('cwde', None), ('cdq', None)]
R32 = {'al': 'eax', 'ah': 'eax', 'ax': 'eax', 'bl': 'ebx', 'bh': 'ebx', 'bx': 'ebx', 'cl': 'ecx', 'ch': 'ecx',
       'cx': 'ecx', 'dl': 'edx', 'dh': 'edx', 'dx': 'edx', 'si': 'esi', 'di': 'edi', 'bp': 'ebp'}


def full(r):
    return R32.get(r, r)


def mask_regs(x):
    return re.sub(REG, 'R', x)


def mask_stack(x):
    return re.sub(r'\[esp( \+ (0x[0-9a-f]+|\d+))?\]', '[esp+S]', x)


def regs_of(x):
    return [full(r) for r in re.findall(REG, x)]


def classify(orig, mine):
    """Counts of differing lines by kind, the register renaming if consistent, order note."""
    a = [T.norm_exact(x) for x in orig]
    b = [T.norm_exact(x) for x in mine]
    kinds = collections.Counter()
    ren = collections.defaultdict(collections.Counter)
    pairs = []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag == 'equal':
            continue
        n = min(i2 - i1, j2 - j1)
        for k in range(n):
            x, y = a[i1 + k], b[j1 + k]
            pairs.append((orig[i1 + k], mine[j1 + k]))
            if mask_regs(x) == mask_regs(y):
                kinds['registers'] += 1
                for r, s in zip(regs_of(x), regs_of(y)):
                    if r != s:
                        ren[r][s] += 1
            elif mask_stack(x) == mask_stack(y):
                kinds['stack'] += 1
            elif mask_regs(mask_stack(x)) == mask_regs(mask_stack(y)):
                kinds['both'] += 1
            else:
                kinds['other'] += 1
        extra = (i2 - i1) - n + (j2 - j1) - n
        if extra:
            kinds['other'] += extra
    # moved lines: the same masked instruction appears on both sides, unpaired
    ca, cb = collections.Counter(mask_regs(x) for x in a), collections.Counter(mask_regs(x) for x in b)
    order = sum((ca & cb).values()) == len(a) == len(b) and a != b
    mapping = {r: c.most_common(1)[0][0] for r, c in ren.items()}
    consistent = all(len(c) == 1 for c in ren.values()) and len(set(mapping.values())) == len(mapping)
    return kinds, (mapping if consistent else None), order, pairs


def features(lines):
    f = collections.Counter()
    for x in lines:
        m = x.split()[0] if x.split() else ''
        if m in SIGNED:
            f['signed compare'] += 1
        elif m in UNSIGNED:
            f['unsigned compare'] += 1
        for s, u in PAIRS:
            if m == s:
                f[s] += 1
            elif u and m == u:
                f[u] += 1
        if m == 'ret':
            n = x.split()[1] if len(x.split()) > 1 else ''
            f[f'rets{" " + n if n else ""} (an epilogue per return, or one shared)'] += 1
    return f


def hint_diff(orig, mine, pairs):
    fo, fm = features(orig), features(mine)
    out = []
    for k in sorted(set(fo) | set(fm)):
        if fo[k] != fm[k]:
            out.append(f'{k}: original {fo[k]}, yours {fm[k]}')
    for x, y in pairs:                       # aligned compares of the other kind
        mx, my = x.split()[0], y.split()[0]
        if (mx in SIGNED and my in UNSIGNED) or (mx in UNSIGNED and my in SIGNED):
            out.append(f'signedness: original "{x.split("  ;")[0]}", yours "{y.split("  ;")[0]}"')
        for s, u in PAIRS:
            if u and {mx, my} == {s, u}:
                out.append(f'{s}/{u}: original "{x.split("  ;")[0]}", yours "{y.split("  ;")[0]}"')
    return out


def report(img, path, only=None):
    base = os.path.splitext(os.path.basename(path))[0]
    obj, msg = T.compile_units({base: T.unit_text(path)})[base]
    if not obj:
        print(f'{path}: does not compile\n{msg}')
        return
    from omf import parse, functions
    try:
        seg, funcs = functions(parse(open(obj, 'rb').read())[0])
    except ValueError:
        print(f'{path}: no code')
        return
    for name, off, ln in funcs:
        fn = name.rstrip('_').lstrip('_')
        if only and fn not in only:
            continue
        o, m = T.listings(img, obj, fn)
        kinds, mapping, order, pairs = classify(o, m)
        total = sum(kinds.values())
        rel = os.path.relpath(path, B.SRC)
        if not total:
            print(f'{rel:18} {fn:30} matches (apart from calls and addresses)')
            continue
        desc = ', '.join(f'{k} {v}' for k, v in kinds.most_common())
        print(f'{rel:18} {fn:30} {total} lines: {desc}')
        if mapping:
            print(f'{"":49} one renaming explains the registers: '
                  + ', '.join(f'{r}->{s}' for r, s in sorted(mapping.items())))
        if order:
            print(f'{"":49} the same instructions in another order')
        for h in hint_diff(o, m, pairs):
            print(f'{"":49} {h}')


def main():
    args = sys.argv[1:]
    only = None
    if '--func' in args:
        k = args.index('--func')
        only = set(args[k + 1:k + 2])
        del args[k:k + 2]
    files = args or sorted(os.path.join(B.SRC, 'wip', f) for f in os.listdir(os.path.join(B.SRC, 'wip'))
                           if f.endswith('.c'))
    img = load_img()
    for p in files:
        report(img, p, only)


if __name__ == '__main__':
    main()
