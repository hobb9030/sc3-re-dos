"""Hints for writing the C of a function, read off the original code.

    python Tools/rebuild/hints.py NAME|ADDRESS [...]
    python Tools/rebuild/hints.py --module ADDRESS

For every function:
  * arguments: the registers of EAX, EDX, EBX, ECX it reads before writing (Watcom passes the
    arguments in this order), the registers it saves, "ret N" = N/4 more arguments on the stack;
  * result: whether EAX is set on the way to every ret, and whether the callers use it
    (test/cmp/mov of EAX right after the call) - a function whose result is set and used
    returns a value even if nothing seems to need it;
  * signedness: every conditional jump with the compare before it - jl/jg/... are signed,
    jb/ja/... unsigned - and what was compared (a field [reg+off], a global, a value loaded from
    one); movsx/movzx loads (signed/unsigned char and short); idiv/div, sar/shr, imul/mul;
    a summary per field and global at the end, with a warning when both kinds are seen;
  * shape: chains of compares of one register with constants (a switch, also when the case
    values are not a jump table), jump tables, calls through tables, jumps into another
    function (a shared epilogue: the functions are written in one file, in this order).
The hints are heuristics on straight-line code (no data flow): read them with the disassembly.
"""
import os
import re
import sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from find_missed import load_img, candidates      # noqa: E402
from module_brief import module_of                 # noqa: E402

ARGS = ['eax', 'edx', 'ebx', 'ecx']
SIGNED = {'jl', 'jle', 'jg', 'jge'}
UNSIGNED = {'jb', 'jbe', 'ja', 'jae'}
SIGNS = {'js', 'jns'}
FLAGSET = {'cmp', 'test', 'and', 'or', 'xor', 'sub', 'add', 'dec', 'inc', 'neg', 'sar', 'shr', 'shl'}
R32 = {'al': 'eax', 'ah': 'eax', 'ax': 'eax', 'bl': 'ebx', 'bh': 'ebx', 'bx': 'ebx', 'cl': 'ecx',
       'ch': 'ecx', 'cx': 'ecx', 'dl': 'edx', 'dh': 'edx', 'dx': 'edx', 'si': 'esi', 'di': 'edi',
       'bp': 'ebp', 'sp': 'esp'}


def full(r):
    return R32.get(r, r)


class Fn:
    def __init__(self, img, md, a, end):
        self.img, self.a, self.end = img, a, end
        self.ins = list(md.disasm(img.le.read(a, end - a), a))
        while self.ins and self.filler(self.ins[-1]):
            self.ins.pop()
        # keep the code reachable from the entry: a missed function start makes `end` too far
        idx = {i.address: k for k, i in enumerate(self.ins)}
        seen, todo = set(), [0] if self.ins else []
        while todo:
            k = todo.pop()
            while k is not None and k not in seen and k < len(self.ins):
                seen.add(k)
                i = self.ins[k]
                if i.mnemonic.startswith('j') and i.op_str.startswith('0x'):
                    t = idx.get(int(i.op_str, 16))
                    if t is not None:
                        todo.append(t)
                if i.mnemonic in ('ret', 'jmp', 'iretd'):
                    break
                k += 1
        if seen:
            self.ins = [i for k, i in enumerate(self.ins) if k in seen]
        self.targets = set()
        for i in self.ins:
            if i.mnemonic.startswith('j') and i.op_str.startswith('0x'):
                self.targets.add(int(i.op_str, 16))

    @staticmethod
    def filler(i):
        """Alignment padding: nop, lea r, [r(+0)], mov r, r."""
        if i.mnemonic == 'nop':
            return True
        m = re.fullmatch(r'(\w+), \[(\w+)(?: \+ 0)?\]', i.op_str)
        if i.mnemonic == 'lea' and m and m.group(1) == m.group(2):
            return True
        m = re.fullmatch(r'(\w+), (\w+)', i.op_str)
        return i.mnemonic == 'mov' and bool(m) and m.group(1) == m.group(2)

    def sym(self, v):
        img = self.img
        return img.fnames.get(v) or img.dnames.get(v) or None

    def operand(self, i, text):
        """A readable name for a memory operand: [reg + off] -> 'field +0x6', [abs] -> global."""
        m = re.search(r'\[([^\]]*)\]', text)
        if not m:
            return None
        inner = m.group(1)
        for fo in range(i.address, i.address + i.size):
            fx = self.img.fixups.get(fo)
            if fx and self.img.dbase <= fx[1] < self.img.dbase + self.img.dvs + 0x40000:
                n = self.sym(fx[1]) or 'dat_%06x' % fx[1]
                return n + ('[...]' if '+' in inner or '*' in inner else '')
        if re.fullmatch(r'e[sb]p \+ (0x[0-9a-f]+|\d+)', inner) or inner in ('esp', 'ebp'):
            return f'local [{inner}]'
        mm = re.fullmatch(r'(e\w\w)(?: \+ e\w\w(?:\*\d)?)?(?: ([+-]) (0x[0-9a-f]+|\d+))?', inner)
        if mm:
            off = int(mm.group(3), 0) if mm.group(3) else 0
            return f'field {"-" if mm.group(2) == "-" else "+"}{off:#x}'
        return f'[{inner}]'

    def source_of(self, k, reg):
        """Where the value of reg at instruction k came from (a load a few instructions back)."""
        reg = full(reg)
        for j in range(k - 1, max(k - 8, -1), -1):
            i = self.ins[j]
            ops = [x.strip() for x in i.op_str.split(',')]
            if ops and full(ops[0]) == reg and i.mnemonic in ('mov', 'movsx', 'movzx', 'lea', 'add', 'sub',
                                                              'and', 'or', 'xor', 'shl', 'sar', 'shr'):
                if i.mnemonic in ('mov', 'movsx', 'movzx') and len(ops) == 2 and '[' in ops[1]:
                    return self.operand(i, ops[1])
                if i.mnemonic in ('and', 'add', 'sub', 'or', 'shl', 'sar', 'shr'):
                    if i.address in self.targets:
                        return None
                    continue            # value changed in place: keep looking for the load
                return None
            if i.address in self.targets:
                return None             # a join: the value may come from elsewhere
        return None

    def args(self):
        """Registers of EAX..ECX read before written, in address order (calls keep every register
        but EAX under Watcom's convention, so the scan goes through them; it reads the code
        linearly, which is right for the straight code before the first loop)."""
        pushed, written, read = [], set(), set()
        self.eax_to_call = False
        prologue = True
        for i in self.ins:
            m, ops = i.mnemonic, [x.strip() for x in i.op_str.split(',')] if i.op_str else []
            if prologue and m == 'push' and ops and re.fullmatch(r'e[a-d]x|e[sd]i|ebp', ops[0]):
                pushed.append(ops[0])
                continue
            prologue = False
            if m == 'ret' or self.filler(i):
                continue
            if m == 'call':
                if 'eax' not in written and 'eax' not in read:
                    self.eax_to_call = True  # only passed on unchanged - or the callee takes nothing
                    read.add('eax')
                written.add('eax')
                continue
            if m.startswith('j') or m == 'push' and not ops:
                continue
            self_clear = m in ('xor', 'sub') and len(ops) == 2 and ops[0] == ops[1] or m.startswith('set')
            srcs = ops[1:] if m in ('mov', 'movsx', 'movzx', 'lea') and ops and '[' not in ops[0] else ops
            if not self_clear:
                for o in srcs:
                    for r in ARGS:
                        names = [r] + [k for k, v in R32.items() if v == r]
                        if re.search(r'\b(' + '|'.join(names) + r')\b', o) and r not in written:
                            read.add(r)
            if ops and '[' not in ops[0] and m not in ('cmp', 'test', 'push'):
                written.add(full(ops[0]))          # a part (al, ah) counts: what is read later is ours
        n = 0
        for k, r in enumerate(ARGS):
            if r in read and r not in pushed:
                n = k + 1
        rets = {i.op_str for i in self.ins if i.mnemonic == 'ret'}
        stack = [int(x, 0) // 4 for x in rets if x]
        return n, pushed, [r for r in ARGS if r in read], stack

    def preds(self, k):
        """Indexes of the instructions that lead to instruction k (fall-through and jumps)."""
        out = []
        at = self.ins[k].address
        if k > 0 and self.ins[k - 1].mnemonic not in ('jmp', 'ret'):
            out.append(k - 1)
        for j, i in enumerate(self.ins):
            if i.mnemonic.startswith('j') and i.op_str == hex(at):
                out.append(j)
        return out

    def eax_before(self, k, depth=0, seen=None):
        """How EAX got its value on the way to instruction k: 'set', 'from a call', 'not set'."""
        seen = seen if seen is not None else set()
        if k in seen or depth > 12:
            return {'set'}          # a loop: whatever the other paths say
        seen.add(k)
        kinds = set()
        ps = self.preds(k)
        if not ps:
            return {'not set'}
        for j in ps:
            p = self.ins[j]
            ops = [x.strip() for x in p.op_str.split(',')] if p.op_str else []
            if p.mnemonic == 'call':
                kinds.add('from a call')
            elif ops and ops[0] in ('eax', 'ax', 'al') and p.mnemonic not in ('cmp', 'test', 'push', 'out'):
                kinds.add('set')
            else:
                kinds |= self.eax_before(j, depth + 1, seen)
        return kinds

    def result(self):
        out = []
        for k, i in enumerate(self.ins):
            if i.mnemonic == 'ret':
                out.append((i.address, self.eax_before(k)))
        return out

    def callers_use(self):
        used = unused = 0
        img = self.img
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        for f, t, n, typ in img.flows:
            if t != self.a or 'CALL' not in typ:
                continue
            nxt = list(md.disasm(img.le.read(f + n, 16), f + n, 3))
            use = False
            for i in nxt:
                ops = [x.strip() for x in i.op_str.split(',')] if i.op_str else []
                reads = ops[1:] if i.mnemonic in ('mov', 'movsx', 'movzx', 'lea') else ops
                if any(re.search(r'\b(eax|ax|al)\b', o) for o in reads) and i.mnemonic != 'xor':
                    use = True
                    break
                if ops and full(ops[0]) == 'eax' or i.mnemonic in ('call', 'ret') or i.mnemonic.startswith('j'):
                    break
            used += use
            unused += not use
        return used, unused

    def compares(self, fields):
        out = []
        for k, i in enumerate(self.ins):
            m = i.mnemonic
            kind = 'signed' if m in SIGNED else 'unsigned' if m in UNSIGNED else 'sign bit' if m in SIGNS else None
            if not kind or k == 0:
                continue
            p = self.ins[k - 1]
            if p.mnemonic not in FLAGSET:
                continue
            ops = [x.strip() for x in p.op_str.split(',')]
            what = []
            for o in ops:
                if '[' in o:
                    what.append(self.operand(p, o))
                elif re.fullmatch(r'e?[a-d][xlh]|e[sd]i|ebp', o):
                    s = self.source_of(k - 1, o)
                    if s:
                        what.append(s)
            for w in what:
                if w and not w.startswith('local'):
                    fields[w].add(kind)
            out.append(f'  {p.address:06x}  {p.mnemonic} {p.op_str:28} {m:4} {kind:9}'
                       + (f'  {", ".join(dict.fromkeys(w for w in what if w))}' if any(what) else ''))
        return out

    def loads(self, fields):
        out = []
        for k, i in enumerate(self.ins):
            m = i.mnemonic
            ops = [x.strip() for x in i.op_str.split(',')] if i.op_str else []
            if m in ('movsx', 'movzx') and len(ops) == 2 and '[' in ops[1]:
                size = 'char' if 'byte' in ops[1] else 'short'
                kind = ('signed ' if m == 'movsx' else 'unsigned ') + size
                w = self.operand(i, ops[1])
                if w and not w.startswith('local'):
                    fields[w].add(kind)
                out.append(f'  {i.address:06x}  {m} {i.op_str:36} {kind}' + (f'  {w}' if w else ''))
            elif m in ('movsx', 'movzx') and len(ops) == 2 and re.fullmatch(r'[a-d][lh]|[a-d]x', ops[1]):
                kind = ('signed ' if m == 'movsx' else 'unsigned ') + ('char' if ops[1][1] in 'lh' else 'short')
                out.append(f'  {i.address:06x}  {m} {i.op_str:36} {kind} (register)')
            elif m in ('idiv', 'div', 'sar', 'shr', 'imul', 'mul', 'cdq', 'cwde'):
                if m in ('sar', 'shr') and ops and ops[-1] == '0x1f':
                    out.append(f'  {i.address:06x}  {m} {i.op_str:36} sign of a signed division')
                    continue
                note = {'idiv': 'signed division', 'div': 'unsigned division', 'sar': 'signed shift',
                        'shr': 'unsigned shift', 'imul': 'multiply', 'mul': 'unsigned multiply',
                        'cdq': 'signed widen', 'cwde': 'signed widen'}[m]
                out.append(f'  {i.address:06x}  {m} {i.op_str:36} {note}')
        return out

    def shape(self):
        out = []
        chains = []
        cur = None
        for k, i in enumerate(self.ins):
            ops = [x.strip() for x in i.op_str.split(',')] if i.op_str else []
            if i.mnemonic == 'cmp' and len(ops) == 2 and re.fullmatch(r'e?[a-d]x|e[sd]i|ebp', ops[0]) \
                    and re.fullmatch(r'-?(0x[0-9a-f]+|\d+)', ops[1]):
                v = int(ops[1], 0)
                if cur and cur[0] == ops[0] and k - cur[2] <= 3:
                    cur[1].append(v)
                    cur[2] = k
                else:
                    cur = [ops[0], [v], k, i.address]
                    chains.append(cur)
            elif i.mnemonic == 'test' and len(ops) == 2 and ops[0] == ops[1] and cur and cur[0] == ops[0] \
                    and k - cur[2] <= 3:
                cur[1].append(0)
                cur[2] = k
            if re.search(r'jmp\s', i.mnemonic + ' ') and re.search(r'\[\w+\*4', i.op_str):
                out.append(f'  {i.address:06x}  jump table: {i.op_str} (switch)')
            if i.mnemonic == 'call' and '[' in i.op_str:
                w = self.operand(i, i.op_str)
                out.append(f'  {i.address:06x}  call through {w or i.op_str}')
            if i.mnemonic.startswith('j') and i.op_str.startswith('0x'):
                t = int(i.op_str, 16)
                if not self.a <= t < self.end:
                    owner = max((s for s in self.img.starts if s <= t), default=0)
                    if owner and owner != t:
                        out.append(f'  {i.address:06x}  {i.mnemonic} into {self.img.fnames.get(owner, "sub_%06x" % owner)}'
                                   f'+{t - owner:#x} (shared code: same file, written next to it)')
                    elif i.mnemonic == 'jmp':
                        out.append(f'  {i.address:06x}  tail jump to {self.img.fnames.get(t, "sub_%06x" % t)}')
        for reg, vals, _, at in chains:
            if len(set(vals)) >= 2:
                out.append(f'  {at:06x}  {reg} compared with {", ".join(str(v) for v in vals)}: a switch '
                           f'(or an if chain on one value)')
        return out


def report(img, md, a, end):
    f = Fn(img, md, a, end)
    name = img.fnames.get(a, 'sub_%06x' % a)
    print(f'## {a:06x} {name} ({end - a} bytes)')
    n, pushed, regs, stack = f.args()
    st = f' + {stack[0]} on the stack (ret {stack[0] * 4})' if stack else ''
    if f.eax_to_call:
        st += '; eax only reaches a call unchanged: an argument passed on, or none'
    print(f'arguments: {n} in registers ({", ".join(ARGS[:n]) or "none"}){st}; saves {", ".join(pushed) or "nothing"}')
    res = f.result()
    used, unused = f.callers_use()
    kinds = set().union(*[h for _, h in res]) if res else set()
    if not res:
        verdict = 'ends in shared code (see shape)'
    elif 'not set' not in kinds and unused and not used:
        verdict = 'eax is set, but no caller uses it: void, or a status nobody checks (as free: -1/0)'
    elif kinds == {'from a call'}:
        verdict = 'void, or returns what a call returned'
    elif 'not set' not in kinds:
        verdict = 'returns a value'
    elif kinds == {'not set'}:
        verdict = 'void'
    else:
        verdict = 'eax set on some paths only (void, or a value left over)'
    print(f'result: {verdict} (eax before {len(res)} ret: {", ".join(sorted(kinds))}); '
          f'callers use it {used}, ignore {unused}')
    fields = defaultdict(set)
    c = f.compares(fields)
    lo = f.loads(fields)
    sh = f.shape()
    if c:
        print('compares:')
        print('\n'.join(c))
    if lo:
        print('loads and arithmetic:')
        print('\n'.join(lo))
    if sh:
        print('shape:')
        print('\n'.join(sh))
    if fields:
        print('types:')
        for w, ks in sorted(fields.items()):
            mixed = ' <- BOTH: check' if {'signed', 'unsigned'} <= ks or \
                ('signed char' in ks and 'unsigned char' in ks) else ''
            print(f'  {w:30} {", ".join(sorted(ks))}{mixed}')
    print()


def main():
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    img = load_img()
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    if args[0] == '--module':
        lo, hi, _, _ = module_of(int(args[1], 16))
        missed = {x for x, _ in candidates(img, lo, hi)}
        starts = sorted({s for s in img.starts if lo <= s < hi} | missed)
        for k, s in enumerate(starts):
            report(img, md, s, starts[k + 1] if k + 1 < len(starts) else hi)
        return
    byname = {n: a for a, n in img.fnames.items()}
    for x in args:
        a = byname.get(x)
        if a is None:
            a = int(x, 16)
        report(img, md, a, img.ends.get(a, a + 0x100))


if __name__ == '__main__':
    main()
