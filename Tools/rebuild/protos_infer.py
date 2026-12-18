"""Prototypes read off the original executable: width and signedness of results and arguments.

    python Tools/rebuild/protos_infer.py NAME|ADDRESS [...]     the evidence for some functions
    python Tools/rebuild/protos_infer.py --check src/F.c [...]  declarations that disagree
    python Tools/rebuild/protos_infer.py --all [CSV]            every called function (build/protos.csv)

wcc386 converts a result and the arguments at the call site to the types of the prototype the
caller saw, so the original calls tell what the prototypes were:
  * result, at every call site: the first use of EAX after the call - `test al, al`,
    `mov dl, al`, `movsx edx, al` (a byte: char; movsx = signed char), `cwde`, `test ax, ax`,
    `movzx edx, ax` (a short / unsigned short), `test eax, eax`, `mov ebx, eax`, `push eax`
    (32 bits: int or a pointer), or EAX written first (the result is not used);
  * result, in the callee: how EAX is set before every ret - `mov al, ...`, `xor al, al`,
    `setcc al` (a char result), `mov ax, ...` (short), full writes (int); `movsx eax, ...`
    is an int computed from a narrower value;
  * arguments: the last write of EAX, EDX, EBX, ECX before the call (Watcom's order) -
    `movsx`/`movzx`/`and 0xFF`/`and 0xFFFF`/`xor r, r` + a byte or word write/`cwde` give
    the width and the sign, a full write gives 32 bits. A register loaded for a later call
    shows up too: trust an argument only when most call sites agree.
The width classes: s8 u8 8 (sign unknown) s16 u16 16 32, and "-" for an unused result.
--check reads the declarations and definitions of the given files and prints those whose
result or one of the first four arguments disagree with a clear majority of the evidence.
"""
import csv
import os
import re
import sys
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                        # noqa: E402
from find_missed import load_img         # noqa: E402

ARGS = ['eax', 'edx', 'ebx', 'ecx']
SUB = {'al': ('eax', 8), 'ah': ('eax', 8), 'ax': ('eax', 16), 'eax': ('eax', 32),
       'bl': ('ebx', 8), 'bh': ('ebx', 8), 'bx': ('ebx', 16), 'ebx': ('ebx', 32),
       'cl': ('ecx', 8), 'ch': ('ecx', 8), 'cx': ('ecx', 16), 'ecx': ('ecx', 32),
       'dl': ('edx', 8), 'dh': ('edx', 8), 'dx': ('edx', 16), 'edx': ('edx', 32),
       'si': ('esi', 16), 'esi': ('esi', 32), 'di': ('edi', 16), 'edi': ('edi', 32),
       'bp': ('ebp', 16), 'ebp': ('ebp', 32)}
LO8 = {'eax': 'al', 'ebx': 'bl', 'ecx': 'cl', 'edx': 'dl'}
LO16 = {'eax': 'ax', 'ebx': 'bx', 'ecx': 'cx', 'edx': 'dx'}
NOWRITE = {'cmp', 'test', 'push', 'jmp', 'call', 'ret'}
CODE_END = 0x6E6B1


def regs_of(op):
    return [SUB[r] for r in re.findall(r'\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?bp)\b', op) if r in SUB]


def split_ops(i):
    return [x.strip() for x in i.op_str.split(',')] if i.op_str else []


FILL = re.compile(r'(?:lea|mov) (\w+), \[?\1\]?')


def writes(i):
    """(register, width) written by the instruction (destination), or None."""
    m = i.mnemonic
    if m == 'nop' or FILL.fullmatch(f'{m} {i.op_str}'):
        return None
    if m in NOWRITE or m.startswith('j') or m.startswith('set') and False:
        return None
    ops = split_ops(i)
    if m == 'cwde':
        return ('eax', 32)
    if m == 'cdq':
        return ('edx', 32)
    if m in ('div', 'idiv', 'mul') or (m == 'imul' and len(ops) == 1):
        return ('eax', 32)
    if not ops or '[' in ops[0]:
        return None
    return SUB.get(ops[0])


def reads(i, reg):
    """Width with which the instruction reads REG (a 32-bit name), or None."""
    m = i.mnemonic
    ops = split_ops(i)
    if m == 'cwde':
        return 16 if reg == 'eax' else None
    if m == 'cdq':
        return 32 if reg == 'eax' else None
    if m in ('div', 'idiv', 'mul') or (m == 'imul' and len(ops) == 1):
        if reg == 'eax':
            return 32
    if m in ('xor', 'sub', 'sbb') and len(ops) == 2 and ops[0] == ops[1]:
        return None                             # xor r, r: no read
    if FILL.fullmatch(f'{m} {i.op_str}') or m == 'nop':
        return None                             # alignment filler
    if m in ('mov', 'movsx', 'movzx', 'lea') or m.startswith('set') or m == 'pop' or (m == 'imul' and len(ops) == 3):
        srcs = ops[1:] + [o for o in ops[:1] if '[' in o]
    else:
        srcs = ops
    best = None
    for op in srcs:
        for r, w in regs_of(op):
            if r == reg:
                best = max(best or 0, 32 if '[' in op else w)
    return best


class Prog:
    def __init__(self):
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        self.md = Cs(CS_ARCH_X86, CS_MODE_32)
        self.img = load_img()
        self.ins = {}                           # function start -> instructions
        for s in self.img.starts:
            if s >= CODE_END:
                break
            e = min(self.img.ends.get(s, s), CODE_END)
            self.ins[s] = list(self.md.disasm(self.img.le.read(s, e - s), s))
        self.names = dict(self.img.fnames)
        self.byname = {n: a for a, n in self.names.items()}

    def name(self, a):
        return self.names.get(a, 'sub_%06x' % a)


def classify_write(seq, k, reg):
    """Class of the value of REG written by seq[k] (looking back for a zeroing xor)."""
    i = seq[k]
    m, ops = i.mnemonic, split_ops(i)
    w = writes(i)[1]
    src = ops[1] if len(ops) > 1 else ''
    if m == 'movsx':
        return 's8' if ('byte' in src or src in ('al', 'bl', 'cl', 'dl', 'ah', 'bh', 'ch', 'dh')) else 's16'
    if m == 'movzx':
        return 'u8' if ('byte' in src or src in ('al', 'bl', 'cl', 'dl', 'ah', 'bh', 'ch', 'dh')) else 'u16'
    if m == 'cwde':
        return 's16'
    if m == 'and' and w == 32 and src in ('0xff', '0xffff'):
        return 'u8' if src == '0xff' else 'u16'
    if w in (8, 16):
        # a partial write after "xor r, r" is a zero extension
        for j in range(k - 1, max(k - 8, -1), -1):
            p = seq[j]
            pw = writes(p)
            if pw and pw[0] == reg:
                po = split_ops(p)
                if p.mnemonic == 'xor' and len(po) == 2 and po[0] == po[1]:
                    return 'u8' if w == 8 else 'u16'
                break
        return str(w)
    return '32'


def call_sites(prog):
    """[(caller start, index, callee)] of every direct call."""
    out = []
    for s, seq in prog.ins.items():
        for k, i in enumerate(seq):
            if i.mnemonic == 'call' and i.op_str.startswith('0x'):
                out.append((s, k, int(i.op_str, 16)))
    return out


def result_use(seq, k):
    """Class of the use of EAX after the call at seq[k]."""
    for j in range(k + 1, min(k + 12, len(seq))):
        i = seq[j]
        m, ops = i.mnemonic, split_ops(i)
        if m.startswith('j') and m != 'jmp' or m == 'ret':
            return None
        r = reads(i, 'eax')
        w = writes(i)
        if r:
            if m == 'movsx':
                return 's8' if r == 8 else 's16'
            if m == 'movzx':
                return 'u8' if r == 8 else 'u16'
            if m == 'cwde':
                return 's16'
            if m == 'and' and ops and ops[0] == 'eax' and ops[-1] in ('0xff', '0xffff'):
                return 'u8' if ops[-1] == '0xff' else 'u16'
            return str(r)
        if w and w[0] == 'eax':
            return '-'
        if m in ('call', 'jmp'):
            return '-' if m == 'call' else None
    return None


def callee_result(seq):
    """Classes of the last write of EAX before every ret of a function."""
    out = Counter()
    for k, i in enumerate(seq):
        if i.mnemonic != 'ret':
            continue
        for j in range(k - 1, max(k - 10, -1), -1):
            p = seq[j]
            if p.mnemonic.startswith('j') or p.mnemonic == 'call':
                break
            w = writes(p)
            if w and w[0] == 'eax':
                if p.mnemonic.startswith('set'):
                    out['8'] += 1
                elif p.mnemonic in ('movsx', 'movzx'):
                    out['32'] += 1
                else:
                    out[str(w[1])] += 1
                break
    return out


def arg_classes(seq, k):
    """{register: class} of the last writes of the argument registers before the call."""
    out = {}
    for j in range(k - 1, max(k - 14, -1), -1):
        i = seq[j]
        if i.mnemonic in ('call', 'ret') or i.mnemonic.startswith('j'):
            break
        w = writes(i)
        if w and w[0] in ARGS and w[0] not in out:
            out[w[0]] = classify_write(seq, j, w[0])
    return out


def infer(prog):
    res = defaultdict(Counter)
    args = defaultdict(lambda: defaultdict(Counter))
    nsite = Counter()
    for s, k, t in call_sites(prog):
        seq = prog.ins[s]
        nsite[t] += 1
        u = result_use(seq, k)
        if u:
            res[t][u] += 1
        for r, c in arg_classes(seq, k).items():
            args[t][r][c] += 1
    body = {t: callee_result(prog.ins[t]) for t in nsite if t in prog.ins}
    return res, args, body, nsite


def majority(counter, min_n=2, share=0.75):
    n = sum(counter.values())
    if n < min_n:
        return None
    c, k = counter.most_common(1)[0]
    return c if k / n >= share else None


def merge_width(counter):
    """Collapse s8/u8/8 and s16/u16/16 when deciding the width only."""
    w = Counter()
    for c, n in counter.items():
        w['8' if '8' in c else '16' if '16' in c else c] += n
    return w


def verdict_result(res, body):
    """(class, reason) of the result."""
    use = res
    used = Counter({c: n for c, n in use.items() if c != '-'})
    if not used:
        return ('-', 'never used') if sum(use.values()) >= 2 else (None, 'no evidence')
    w = majority(merge_width(used), min_n=1, share=0.7)
    if w is None:
        return None, 'mixed'
    sign = Counter({c: n for c, n in used.items() if c in ('s' + w, 'u' + w)})
    c = majority(sign, min_n=1, share=0.9) or w
    bw = majority(merge_width(body), min_n=1, share=0.6)
    if w == '32' and bw in ('8', '16'):
        return bw, f'callee sets {bw} bits, callers use 32'
    return c, ''


C_CLASS = [
    (r'\bvoid\b(?!\s*\*)', '-'), (r'\bsigned char\b', 's8'), (r'\bunsigned char\b', 'u8'),
    (r'\bchar\b', 'u8'), (r'\bunsigned short\b', 'u16'), (r'\bshort\b', 's16'),
]


def c_class(t):
    t = ' '.join(t.split())
    if '*' in t or '(' in t:
        return '32'
    for rx, c in C_CLASS:
        if re.search(rx, t):
            return c
    return '32'


def compatible(decl, inferred):
    if inferred is None or decl is None:
        return True
    if inferred in ('8', '16', '32', '-'):
        return (decl.lstrip('su') if decl != '-' else '-') == inferred
    return decl == inferred


DECL = re.compile(r'^([A-Za-z_][\w \t\*]*?[\s\*])(\w+)\s*\(([^;{}()]*(?:\([^)]*\)[^;{}()]*)*)\)\s*(?:;|\n\{)', re.M)


def parse_decls(text):
    out = []
    for m in DECL.finditer(text):
        ret, name, params = m.group(1).strip(), m.group(2), m.group(3).strip()
        if ret.startswith(('return', 'else', 'typedef')) or name in ('if', 'while', 'for', 'switch'):
            continue
        ps = [] if params in ('', 'void') else [p.strip() for p in re.split(r',(?![^()]*\))', params)]
        out.append((name, ret, ps, text.count('\n', 0, m.start()) + 1))
    return out


def param_type(p):
    p = re.sub(r'\b\w+$', '', p.strip()) if not p.endswith('*') and ' ' in p else p
    return p


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    prog = Prog()
    res, argc, body, nsite = infer(prog)

    def show(a):
        print(f'{a:06x} {prog.name(a)}: {nsite[a]} call sites')
        c, why = verdict_result(res[a], body.get(a, Counter()))
        print(f'  result: {c or "?"}  {why}  callers {dict(res[a])}  callee {dict(body.get(a, {}))}')
        for r in ARGS:
            if argc[a][r]:
                print(f'  {r}: {majority(argc[a][r]) or "?"}  {dict(argc[a][r])}')

    if args[0] == '--all':
        out = args[1] if len(args) > 1 else os.path.join(B.BUILD, 'protos.csv')
        with open(out, 'w', newline='') as f:
            w = csv.writer(f)
            w.writerow(['addr', 'name', 'sites', 'result', 'eax', 'edx', 'ebx', 'ecx'])
            for a in sorted(nsite):
                c, _ = verdict_result(res[a], body.get(a, Counter()))
                w.writerow(['%06x' % a, prog.name(a), nsite[a], c or '?']
                           + [majority(argc[a][r]) or '' for r in ARGS])
        print(f'{len(nsite)} functions -> {out}')
        return
    if args[0] == '--check':
        bad = 0
        for path in args[1:]:
            text = open(path, encoding='latin-1').read()
            for name, ret, ps, line in parse_decls(text):
                a = prog.byname.get(name)
                if a is None:
                    m = re.fullmatch(r'sub_([0-9a-f]{6})', name)
                    a = int(m.group(1), 16) if m else None
                if a is None or a not in nsite:
                    continue
                msgs = []
                c, why = verdict_result(res[a], body.get(a, Counter()))
                dc = c_class(ret)
                if c and c != '-' and not compatible(dc, c) and not (c == '32' and dc != '-'):
                    msgs.append(f'result {ret} ({dc}), the original: {c} {why}'.rstrip())
                elif c == '32' and dc == '-':
                    msgs.append(f'result void, the callers use EAX {dict(res[a])}')
                for k, p in enumerate(ps[:4]):
                    if p == '...':
                        break
                    inf = majority(argc[a][ARGS[k]], min_n=3, share=0.8)
                    if inf and inf != '32' and not compatible(c_class(param_type(p)), inf):
                        msgs.append(f'argument {k + 1} "{p}" ({c_class(param_type(p))}), the callers pass {inf} '
                                    f'{dict(argc[a][ARGS[k]])}')
                for msg in msgs:
                    bad += 1
                    print(f'{os.path.relpath(path, B.REPO)}:{line}: {name}: {msg}')
        print(f'{bad} disagreements')
        return
    for x in args:
        a = prog.byname.get(x)
        if a is None:
            a = int(x, 16)
        show(a)


if __name__ == '__main__':
    main()
