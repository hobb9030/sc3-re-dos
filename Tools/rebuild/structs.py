"""A struct draft from the accesses of the original code.

    python Tools/rebuild/structs.py ADDRESS|NAME [SIZE] [--stride N]  a global struct or array
    python Tools/rebuild/structs.py --via FUNC [FUNC ...]             what FUNC returns (fleet_get)
    python Tools/rebuild/structs.py --arg FUNC N                      argument N (1..4) of FUNC

Collects every memory access to the object and prints, per field offset: the access widths,
loads with sign extension (movsx: signed) or zero extension (movzx/and: unsigned), compares
followed by signed or unsigned jumps, bit tests (`test byte ptr [..], 4`: a bit field), stores,
and then a C struct draft - field types from width and sign, gaps as padding, bit tests as
comments. A global array: the element size is --stride, else guessed from the multipliers used
with the index (imul r, r, N / lea chains), else the object is taken as one struct.
--via follows the pointer a function returns: after every call of FUNC the register holding
EAX (and its copies) is tracked forward until it is overwritten (straight-line code, a
heuristic). --arg does the same inside FUNC for the register of argument N.
"""
import os
import re
import sys
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from find_missed import load_img         # noqa: E402

CODE_END = 0x6E6B1
ARGS = ['eax', 'edx', 'ebx', 'ecx']
R32 = {'al': 'eax', 'ah': 'eax', 'ax': 'eax', 'eax': 'eax', 'bl': 'ebx', 'bh': 'ebx', 'bx': 'ebx',
       'ebx': 'ebx', 'cl': 'ecx', 'ch': 'ecx', 'cx': 'ecx', 'ecx': 'ecx', 'dl': 'edx', 'dh': 'edx',
       'dx': 'edx', 'edx': 'edx', 'si': 'esi', 'esi': 'esi', 'di': 'edi', 'edi': 'edi', 'bp': 'ebp',
       'ebp': 'ebp', 'sp': 'esp', 'esp': 'esp'}
SIGNED = {'jl', 'jle', 'jg', 'jge'}
UNSIGNED = {'jb', 'jbe', 'ja', 'jae'}


class Code:
    def __init__(self):
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        self.md = Cs(CS_ARCH_X86, CS_MODE_32)
        self.md.detail = True
        self.img = load_img()
        self.ins = {}
        for s in self.img.starts:
            if s >= CODE_END:
                break
            e = min(self.img.ends.get(s, s), CODE_END)
            self.ins[s] = list(self.md.disasm(self.img.le.read(s, e - s), s))
        self.byname = {n: a for a, n in self.img.fnames.items()}
        self.byname.update({n: a for a, n in self.img.dnames.items()})

    def addr(self, x):
        if x in self.byname:
            return self.byname[x]
        return int(x, 16)

    def name(self, a):
        return self.img.fnames.get(a, 'sub_%06x' % a)


def mem_operand(i):
    """(base, index, scale, disp, size) of the memory operand, or None."""
    from capstone.x86 import X86_OP_MEM
    for op in i.operands:
        if op.type == X86_OP_MEM:
            m = op.mem
            base = i.reg_name(m.base) if m.base else None
            index = i.reg_name(m.index) if m.index else None
            return base, index, m.scale, m.disp & 0xFFFFFFFF, op.size
    return None


class Fields:
    def __init__(self):
        self.f = defaultdict(lambda: defaultdict(Counter))

    def add(self, off, i, seq, k):
        mo = mem_operand(i)
        size = mo[4] if mo else 0
        d = self.f[off]
        d['size'][size] += 1
        m = i.mnemonic
        ops = [x.strip() for x in i.op_str.split(',')]
        if m == 'movsx':
            d['kind']['signed load'] += 1
        elif m == 'movzx':
            d['kind']['unsigned load'] += 1
        elif m == 'mov' and '[' in ops[0]:
            d['kind']['store'] += 1
        elif m == 'mov':
            d['kind']['load'] += 1
            # a byte/word load followed by and 0xff / xor-extend is unsigned
        elif m in ('test', 'and', 'or') and len(ops) == 2 and ops[1].startswith(('0x', '1', '2', '4', '8')) \
                and size in (1, 2):
            try:
                v = int(ops[1], 0)
            except ValueError:
                v = 0
            if v and v & (v - 1) == 0 or m == 'test':
                d['bits'][v] += 1
            d['kind'][m] += 1
        elif m in ('cmp', 'inc', 'dec', 'add', 'sub', 'lea', 'push', 'imul', 'call'):
            d['kind'][m] += 1
        else:
            d['kind'][m] += 1
        if m == 'cmp':
            for j in range(k + 1, min(k + 3, len(seq))):
                jm = seq[j].mnemonic
                if jm in SIGNED:
                    d['cmp']['signed'] += 1
                    break
                if jm in UNSIGNED:
                    d['cmp']['unsigned'] += 1
                    break

    def ctype(self, off):
        d = self.f[off]
        size = d['size'].most_common(1)[0][0] if d['size'] else 0
        signed = d['kind']['signed load'] + d['cmp']['signed']
        unsigned = d['kind']['unsigned load'] + d['cmp']['unsigned']
        if size == 1:
            return 'signed char' if signed > unsigned else 'unsigned char'
        if size == 2:
            return 'short' if signed >= unsigned else 'unsigned short'
        if size == 4:
            return 'unsigned' if unsigned > signed else 'int'
        return 'char'

    def report(self, title, total=None):
        print(title)
        for off in sorted(self.f):
            d = self.f[off]
            parts = [f'size {dict(d["size"])}', ' '.join(f'{k} {v}' for k, v in d['kind'].most_common())]
            if d['cmp']:
                parts.append('compares ' + ' '.join(f'{k} {v}' for k, v in d['cmp'].items()))
            if d['bits']:
                parts.append('bits ' + ' '.join(f'{b:#x}' for b in sorted(d['bits'])))
            print(f'  +{off:#05x}: ' + '; '.join(parts))
        print('\n#pragma pack(1)\nstruct draft {')
        pos = 0
        for off in sorted(self.f):
            if off < pos:
                continue
            if off > pos:
                print(f'    char pad{pos:x}[{off - pos:#x}];')
            t = self.ctype(off)
            size = {'signed char': 1, 'unsigned char': 1, 'char': 1, 'short': 2, 'unsigned short': 2}.get(t, 4)
            bits = self.f[off]['bits']
            note = ('  /* bits ' + ' '.join(f'{b:#x}' for b in sorted(bits)) + ' */') if bits else ''
            print(f'    {t} f{off:x};{" " * max(1, 24 - len(t) - len(f"f{off:x};"))}/* +{off:#04x} */{note}')
            pos = off + size
        if total and total > pos:
            print(f'    char pad{pos:x}[{total - pos:#x}];')
        print('};\n#pragma pack()')


def guess_stride(code, lo, hi):
    """Multipliers applied to an index register right before an access [r + lo..hi]."""
    c = Counter()
    for s, seq in code.ins.items():
        for k, i in enumerate(seq):
            mo = mem_operand(i)
            if not mo or mo[0] is None and mo[1] is None or not lo <= mo[3] < hi:
                continue
            for j in range(k - 1, max(k - 8, -1), -1):
                p = seq[j]
                ops = [x.strip() for x in p.op_str.split(',')]
                if p.mnemonic == 'imul' and len(ops) == 3:
                    try:
                        c[int(ops[2], 0) * (mo[2] or 1)] += 1
                    except ValueError:
                        pass
                    break
                if p.mnemonic == 'shl' and len(ops) == 2 and ops[1].isdigit():
                    c[(1 << int(ops[1])) * (mo[2] or 1)] += 1
                    break
            else:
                if mo[2] and mo[2] > 1:
                    c[mo[2]] += 1
    return c


def collect_global(code, a, size):
    f = Fields()
    for s, seq in code.ins.items():
        for k, i in enumerate(seq):
            mo = mem_operand(i)
            if mo and a <= mo[3] < a + size:
                f.add(mo[3] - a, i, seq, k)
            elif i.op_str and not mo:
                for t in re.findall(r'0x([0-9a-f]{5,})', i.op_str):
                    v = int(t, 16)
                    if a <= v < a + size:                     # address taken: mov eax, offset
                        f.f[v - a]['kind']['address'] += 1
    return f


def track(code, seq, k, regs, f, limit=80):
    """Accesses [reg + off] for the registers of REGS from seq[k] on (straight-line)."""
    regs = set(regs)
    for j in range(k, min(k + limit, len(seq))):
        i = seq[j]
        m = i.mnemonic
        mo = mem_operand(i)
        if mo and mo[0] in regs and mo[1] is None and mo[3] < 0x10000:
            f.add(mo[3], i, seq, j)
        ops = [x.strip() for x in i.op_str.split(',')] if i.op_str else []
        if m in ('ret', 'jmp'):
            break
        if m == 'call':
            regs.discard('eax')
            continue
        if m == 'mov' and len(ops) == 2 and ops[1] in regs and ops[0] in R32 and R32[ops[0]] == ops[0]:
            regs.add(ops[0])
            continue
        if ops and ops[0] in R32 and m not in ('cmp', 'test', 'push') and not ('[' in ops[0]):
            regs.discard(R32[ops[0]])
        if not regs:
            break


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    code = Code()
    if args[0] == '--via':
        f = Fields()
        n = 0
        targets = {code.addr(x) for x in args[1:]}
        for s, seq in code.ins.items():
            for k, i in enumerate(seq):
                if i.mnemonic == 'call' and i.op_str.startswith('0x') and int(i.op_str, 16) in targets:
                    track(code, seq, k + 1, {'eax'}, f)
                    n += 1
        f.report(f'pointer returned by {", ".join(args[1:])}: {n} call sites')
        return
    if args[0] == '--arg':
        a = code.addr(args[1])
        reg = ARGS[int(args[2]) - 1]
        f = Fields()
        seq = code.ins[a]
        # registers that receive a copy of the argument and are never written otherwise
        regs = {reg}
        for _ in range(4):
            for i in seq:
                ops = [x.strip() for x in i.op_str.split(',')] if i.op_str else []
                if i.mnemonic == 'mov' and len(ops) == 2 and ops[1] in regs and ops[0] in R32 \
                        and R32[ops[0]] == ops[0]:
                    regs.add(ops[0])
        copies = set()
        for i in seq:
            ops = [x.strip() for x in i.op_str.split(',')] if i.op_str else []
            if not ops or ops[0] not in R32 or i.mnemonic in ('cmp', 'test', 'push', 'pop'):
                continue
            r = R32[ops[0]]
            if i.mnemonic == 'mov' and len(ops) == 2 and ops[1] in regs:
                continue
            if r in regs and not (r == reg and i.address == seq[0].address):
                copies.add(r)
        live = (regs - copies) or {reg}
        for k, i in enumerate(seq):
            mo = mem_operand(i)
            if mo and mo[0] in live and mo[1] is None and mo[3] < 0x10000:
                f.add(mo[3], i, seq, k)
        print('registers holding the argument: ' + ', '.join(sorted(live)))
        f.report(f'argument {args[2]} ({reg}) of {code.name(a)}')
        return
    a = code.addr(args[0])
    size = int(args[1], 0) if len(args) > 1 and not args[1].startswith('--') else 0x40
    stride = int(args[args.index('--stride') + 1], 0) if '--stride' in args else None
    if stride is None:
        c = guess_stride(code, a, a + size)
        if c:
            print('multipliers of the index: ' + ', '.join(f'{k:#x} ({v})' for k, v in c.most_common(5)))
            stride = c.most_common(1)[0][0]
    f = collect_global(code, a, size)
    if stride and stride < size:
        g = Fields()
        for off, d in f.f.items():
            dst = g.f[off % stride]
            for key, cnt in d.items():
                dst[key].update(cnt)
        g.report(f'{args[0]} at {a:06x}: {size:#x} bytes, elements of {stride:#x}', stride)
    else:
        f.report(f'{args[0]} at {a:06x}: {size:#x} bytes', size)


if __name__ == '__main__':
    main()
