"""Which struct each register points to, through one function - to name the fields it touches.

Used by disasm.py (field names after the instructions). The types start from the function's
prototype in src/ (Watcom's registers: EAX EDX EBX ECX, then the stack) or from --reg overrides,
and flow through mov/lea/push/pop, loads of pointer fields ([esi+0x3f] of a struct mobj * is a
struct mship *), stack slots, typed globals (extern declarations) and the results of calls with
known prototypes. Any other write to a register forgets its type; at a join the types must agree.
A guide for reading, not a proof: a register reused for another struct between two jumps can be
named after the wrong one.
"""
import re

from cstruct import Type

REGS32 = ['eax', 'ebx', 'ecx', 'edx', 'esi', 'edi', 'ebp']
SUB = {'ax': 'eax', 'al': 'eax', 'ah': 'eax', 'bx': 'ebx', 'bl': 'ebx', 'bh': 'ebx', 'cx': 'ecx', 'cl': 'ecx',
       'ch': 'ecx', 'dx': 'edx', 'dl': 'edx', 'dh': 'edx', 'si': 'esi', 'di': 'edi', 'bp': 'ebp'}
ARGS = ['eax', 'edx', 'ebx', 'ecx']
STRING_OPS = {p + s for p in ('movs', 'stos', 'lods', 'cmps', 'scas') for s in 'bwd'}


def full(r):
    return r if r in REGS32 or r == 'esp' else SUB.get(r)


def parse_type(structs, s):
    """'struct mobj *' -> Type."""
    return structs.parse_type(s.replace('*', ' * ').split())


class Flow:
    def __init__(self, structs, ins, entry_types, gname):
        """INS: capstone instructions (detail on); ENTRY_TYPES: {reg or ('arg', k): Type};
        GNAME(address) -> global name or None."""
        self.s, self.ins, self.gname = structs, ins, gname
        self.index = {i.address: k for k, i in enumerate(ins)}
        self.state = [None] * len(ins)            # (regs dict, slots dict, esp delta) before ins k
        regs = {r: t for r, t in entry_types.items() if isinstance(r, str)}
        slots = {4 + 4 * k: t for (_, k), t in ((x, t) for x, t in entry_types.items() if not isinstance(x, str))}
        self.state[0] = (regs, slots, 0)
        work = [0]
        n = 0
        while work and n < 20000:
            n += 1
            k = work.pop()
            out = self.step(k, self.state[k])
            for succ in self.successors(k):
                if succ is None:
                    continue
                old = self.state[succ]
                new = out if old is None else self.merge(old, out)
                if old is None or not self.same(old, new):
                    self.state[succ] = new
                    work.append(succ)

    @staticmethod
    def same(a, b):
        return repr(a[0]) == repr(b[0]) and repr(a[1]) == repr(b[1]) and a[2] == b[2]

    @staticmethod
    def merge(a, b):
        regs = {r: t for r, t in a[0].items() if r in b[0] and repr(b[0][r]) == repr(t)}
        slots = {o: t for o, t in a[1].items() if o in b[1] and repr(b[1][o]) == repr(t)}
        return regs, slots, a[2]

    def successors(self, k):
        i = self.ins[k]
        m = i.mnemonic
        nxt = k + 1 if k + 1 < len(self.ins) else None
        if m in ('ret', 'retf', 'iretd') or m.startswith('ret'):
            return []
        target = None
        if (m.startswith('j') or m.startswith('loop')) and i.op_str.startswith('0x'):
            target = self.index.get(int(i.op_str, 16))
        if m == 'jmp':
            return [target]
        if m.startswith('j') or m.startswith('loop'):
            return [nxt, target]
        return [nxt]

    def mem(self, i):
        """(base reg, disp) of the memory operand of I, or None."""
        from capstone.x86 import X86_OP_MEM
        for op in i.operands:
            if op.type == X86_OP_MEM:
                base = i.reg_name(op.mem.base) if op.mem.base else None
                index = i.reg_name(op.mem.index) if op.mem.index else None
                return base, index, op.mem.disp
        return None

    def ptr_struct(self, t):
        return t.to if t is not None and t.kind == 'ptr' and t.to is not None and t.to.kind == 'struct' else None

    def load_type(self, regs, slots, delta, i):
        """Type of the value a mov reg, [mem] loads."""
        mm = self.mem(i)
        if not mm:
            return None
        base, index, disp = mm
        if base == 'esp' and not index:
            return slots.get(delta + disp)
        if base is None and index is None:
            name = self.gname(disp & 0xFFFFFFFF)
            return self.s.globals.get(name) if name else None
        if base and not index:
            st = self.ptr_struct(regs.get(full(base)))
            if st is not None:
                return self.s.field_type(st, disp)
        return None

    def step(self, k, st):
        regs, slots, delta = dict(st[0]), dict(st[1]), st[2]
        i = self.ins[k]
        m, ops = i.mnemonic, [x.strip() for x in i.op_str.split(',')] if i.op_str else []
        dst = full(ops[0]) if ops and re.fullmatch(r'[a-z]{2,3}', ops[0]) else None
        if m == 'push':
            delta -= 4
            r = full(ops[0]) if re.fullmatch(r'[a-z]{2,3}', ops[0]) else None
            slots[delta] = regs.get(r) if r and r in REGS32 else None
            return regs, slots, delta
        if m == 'pop':
            if dst:
                regs[dst] = slots.get(delta)
                if regs[dst] is None:
                    regs.pop(dst)
            delta += 4
            return regs, slots, delta
        if m in ('sub', 'add') and ops[0] == 'esp' and ops[1].startswith('0x') or (m in ('sub', 'add') and
                                                                                     ops[0] == 'esp' and ops[1].isdigit()):
            v = int(ops[1], 0)
            delta += -v if m == 'sub' else v
            return regs, slots, delta
        if m == 'call':
            t = None
            if i.op_str.startswith('0x'):
                name = self.gname(int(i.op_str, 16))
                p = self.s.protos.get(name) if name else None
                t = p[0] if p else None
            regs.pop('eax', None)
            if t is not None and t.kind == 'ptr':
                regs['eax'] = t
            return regs, slots, delta
        if m in ('mov', 'lea') and dst in REGS32 and len(ops) == 2:
            src = ops[1]
            if m == 'mov' and re.fullmatch(r'e[a-z]{2}', src):
                t = regs.get(src)
            elif m == 'mov':
                t = self.load_type(regs, slots, delta, i)
            else:                                          # lea: a pointer to the field
                t = None
                mm = self.mem(i)
                if mm and mm[0] and not mm[1]:
                    stt = self.ptr_struct(regs.get(full(mm[0])))
                    if stt is not None:
                        ft = self.s.struct_at(stt, mm[2])
                        if ft is not None:
                            t = Type('ptr', to=ft)
            if t is None:
                regs.pop(dst, None)
            else:
                regs[dst] = t
            return regs, slots, delta
        if m == 'mov' and len(ops) == 2 and ops[0].startswith('dword ptr [esp'):
            mm = self.mem(i)
            r = full(ops[1]) if re.fullmatch(r'e[a-z]{2}', ops[1]) else None
            if mm:
                slots[delta + mm[2]] = regs.get(r) if r else None
            return regs, slots, delta
        # anything else that writes a register forgets it
        try:
            _, written = i.regs_access()
            for w in written:
                r = full(i.reg_name(w))
                if r in REGS32:
                    regs.pop(r, None)
        except Exception:
            if dst:
                regs.pop(dst, None)
        return regs, slots, delta

    def note(self, k):
        """'struct.field' for the memory operand of instruction K, or ''."""
        st = self.state[k]
        if st is None:
            return ''
        i = self.ins[k]
        if i.mnemonic.split()[-1] in STRING_OPS:
            return ''                                   # string instructions: implicit [esi]/[edi]
        mm = self.mem(i)
        if not mm or not mm[0] or mm[0] == 'esp':
            return ''
        base, index, disp = mm
        stt = self.ptr_struct(st[0].get(full(base)))
        if stt is None:
            return ''
        if index:
            return f'{stt.name}[...]'
        f = self.s.field_at(stt, disp)
        return f'{stt.name}.{f}' if f else f'{stt.name}+{disp:#x}?'


def entry_types(structs, name, overrides):
    """{reg or ('arg', k): Type} from the prototype of NAME and 'reg=type' overrides."""
    out = {}
    p = structs.protos.get(name)
    if p:
        for k, (t, _) in enumerate(p[1]):
            key = ARGS[k] if k < len(ARGS) else ('arg', k - len(ARGS))
            if t.kind == 'ptr':
                out[key] = t
    for o in overrides:
        r, t = o.split('=', 1)
        out[r.strip()] = parse_type(structs, t)
    return out
