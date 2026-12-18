"""Check that a C function behaves like the original when it does not match byte for byte.

    python Tools/rebuild/equiv.py src/wip/FILE.c FUNCTION [--runs 300] [--seed 1] [-v]

The original SC3.EXE is loaded into unicorn at its own addresses; the compiled module of
FILE.c is loaded next to it with its relocations resolved to the same symbols, so both
versions call the same original callees and use the same globals. Both are run from the same
random state, many times:
  * arguments from the prototype in FILE.c: integers from a range that matters for screen
    code (negative, inside and beyond 640x480, edge values), `struct surface *` - a surface
    with its own pixel buffer, other pointers - scratch buffers;
  * globals: the original data object, plus a screen surface of 640x480, a random clip
    rectangle, drawing origin, colours (see setup_world).
After a run they must agree in the return value (unless void), every byte of the data object
and the scratch area, and the sequence of `int` and `in`/`out` instructions executed (those
are recorded and skipped). A run that faults must fault in both (the state after the fault is not compared: each
version stops at a different point); one that hits the instruction limit must do so in both. The result is "equivalent on N runs" - a test, not a proof; only byte identity is a
proof. Needs unicorn and capstone.
"""
import os
import random
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                        # noqa: E402
from delink import Image                 # noqa: E402
from omf import parse, functions, code_segs   # noqa: E402

CODE, CODE_END = 0x10000, 0x92000
DATA, DATA_END = 0xA0000, 0x11E000
NEW = 0x130000                           # the compiled module
SCRATCH, SCRATCH_END = 0x200000, 0x400000
STACK, STACK_END = 0x500000, 0x540000
RET = 0x7FFF0000                         # return address: execution stops here
LIMIT = 3_000_000                        # instructions per run

INT_TYPES = {'int', 'unsigned', 'long', 'short', 'char', 'signed'}

# Callees replaced by Python - the hook for per-function generators (build/v/eq*.py); empty by
# default. {name or address: fn(w, call) -> eax or None}: when either version reaches the entry of the
# original function NAME, fn runs instead of it (call.arg(i) - the i-th argument in Watcom's
# register convention: eax, edx, ebx, ecx, then the stack); the stub returns to the caller and
# pops the stack arguments the original pops (its `ret N`; set call.pop to override). The stub
# may append to w.trace - the sequence compared between the versions, so a stub that records
# its call and arguments makes the callee's calls part of the behaviour.
stubs = {}


def prototype(text, func):
    """(return type, [(type, name)]) of FUNCTION's definition in the source."""
    for m in re.finditer(r'^([A-Za-z_][\w \t\*]*?)\b' + func + r'\s*\(', text, re.M):
        i, d = m.end(), 1
        while d:
            d += {'(': 1, ')': -1}.get(text[i], 0)
            i += 1
        if re.match(r'\s*\{', text[i:]):
            break
    else:
        raise SystemExit(f'{func}: definition not found')
    ret = ' '.join(m.group(1).split())
    params, depth, cur = [], 0, ''
    for ch in text[m.end():i - 1] + ',':
        if ch == ',' and depth == 0:
            p = ' '.join(cur.split())
            cur = ''
            if p == '...':
                params.append(('...', '...'))
                continue
            if not p or p == 'void':
                continue
            n = re.search(r'\(\s*\*\s*(\w+)\s*\)', p) or re.search(r'(\w+)$', p)
            params.append(('fnptr' if '(*' in p.replace(' ', '') else p[:n.start()].strip(), n.group(1)))
            continue
        depth += {'(': 1, ')': -1}.get(ch, 0)
        cur += ch
    return ret, params


class World:
    def __init__(self, uc, img, rnd):
        self.uc, self.img, self.rnd = uc, img, rnd
        self.heap = SCRATCH

    def alloc(self, n, fill=None):
        a = self.heap
        self.heap = (self.heap + n + 15) & ~15
        if self.heap >= SCRATCH_END:
            raise MemoryError
        data = bytes(fill if fill is not None else self.rnd.getrandbits(8) for _ in range(n))
        self.uc.mem_write(a, data)
        return a

    def surface(self, x=None, y=None, w=None, h=None, at=None):
        r = self.rnd
        w = r.choice([0, 1, 3, 8, 16, 33, 64]) if w is None else w
        h = r.choice([0, 1, 2, 7, 16, 40]) if h is None else h
        x = r.choice([-40, -1, 0, 5, 100, 600, 639, 700]) if x is None else x
        y = r.choice([-40, -1, 0, 5, 100, 440, 479, 500]) if y is None else y
        pix = self.alloc(max(w * h, 1))
        handle = self.alloc(4, 0)
        self.uc.mem_write(handle, struct.pack('<I', pix))
        s = at if at is not None else self.alloc(0x11, 0)
        self.uc.mem_write(s, struct.pack('<hhHHII', x, y, w, h, handle, w * h) + b'\0')
        return s

    def sprite(self):
        """struct sprite (0x1E bytes): usually valid, sometimes empty or with a wrong magic."""
        r = self.rnd
        used = r.choice([0, 1, 1, 1, 2, 3])
        magic = 0xA712 if r.random() < 0.9 else 0x1234
        s = self.alloc(0x1E, 0)
        surf = self.surface(at=s + 0xC)
        frames = s + 0xC if used <= 1 else self.alloc(0x11 * used, 0)
        if used > 1:
            for k in range(used):
                self.surface(at=frames + 0x11 * k)
        self.uc.mem_write(s, struct.pack('<HIBBI', magic, r.randrange(1 << 20), used,
                                         r.randrange(used) if used else 0, frames))
        self.uc.mem_write(s + 0x1D, bytes([r.choice([0, 1, 4, 5])]))
        return s

    def sym(self, name):
        a = B.symbol_addr(self.img, '_' + name)
        if a is None:
            a = B.symbol_addr(self.img, name)
        return a

    def put(self, name, fmt, *v):
        a = self.sym(name)
        if a is not None:
            self.uc.mem_write(a, struct.pack('<' + fmt, *v))


class Call:
    """The arguments of a stubbed call (see `stubs`)."""
    def __init__(self, uc, pop):
        from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EDX, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_ESP
        self.uc, self.pop = uc, pop
        self.esp = uc.reg_read(UC_X86_REG_ESP)
        self.regs = [uc.reg_read(r) for r in (UC_X86_REG_EAX, UC_X86_REG_EDX, UC_X86_REG_EBX, UC_X86_REG_ECX)]

    def arg(self, i, stack_only=False):
        """The i-th argument (32 bits); stack_only: all arguments on the stack (cdecl)."""
        if i < 4 and not stack_only:
            return self.regs[i]
        k = i if stack_only else i - 4
        return struct.unpack('<I', self.uc.mem_read(self.esp + 4 + 4 * k, 4))[0]


def ret_pop(img, addr):
    """Bytes of stack arguments the original function at ADDR pops (its first `ret N`)."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(img.le.read(addr, min(func_end(addr), CODE_END) - addr), addr):
        if i.mnemonic == 'ret':
            return int(i.op_str, 0) if i.op_str else 0
    return 0


LOCAL = {}                               # name -> address of the compiled module's other functions
stub_names = {}                          # address of a stubbed original -> its name


def install_stubs(uc, w, img):
    """Hooks for `stubs` at the entries of the original functions."""
    from unicorn import UC_HOOK_CODE
    from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_ESP, UC_X86_REG_EIP
    hooks = []
    items = list(stubs.items())
    for name, fn in list(items):         # a stubbed callee defined in the same file: its compiled copy too
        n = stub_names.get(name, name if isinstance(name, str) else None)
        if n in LOCAL:
            items.append((('local', LOCAL[n], name if isinstance(name, int) else w.sym(name)), fn))
    for name, fn in items:
        if isinstance(name, tuple):
            addr, pop = name[1], _pops.setdefault(name[2], ret_pop(img, name[2]))
        else:
            addr = name if isinstance(name, int) else w.sym(name)
            if addr is None:
                raise SystemExit(f'stub {name}: no such function')
            pop = _pops.setdefault(addr, ret_pop(img, addr))

        def hook(uc, address, size, _, fn=fn, pop=pop):
            c = Call(uc, pop)
            r = fn(w, c)
            if r is not None:
                uc.reg_write(UC_X86_REG_EAX, r & 0xFFFFFFFF)
            back = struct.unpack('<I', uc.mem_read(c.esp, 4))[0]
            uc.reg_write(UC_X86_REG_ESP, c.esp + 4 + c.pop)
            uc.reg_write(UC_X86_REG_EIP, back)
        hooks.append(uc.hook_add(UC_HOOK_CODE, hook, None, addr, addr))
    return hooks


_pops = {}


def setup_world(w):
    """Globals that screen code needs to be sane."""
    r = w.rnd
    scr = w.sym('screen_surface')
    if scr is not None:
        w.surface(0, 0, 640, 480, at=scr)
        w.put('draw_surface', 'I', scr)
    w.put('screen_pitch', 'h', 640)
    x1, y1 = r.choice([0, 0, 10, 100]), r.choice([0, 0, 20, 200])
    w.put('clip_left', 'h', x1)
    w.put('clip_top', 'h', y1)
    w.put('clip_right', 'h', r.choice([639, 639, 300, x1 + 5]))
    w.put('clip_bottom', 'h', r.choice([479, 479, 300, y1 + 5]))
    w.put('draw_x', 'h', r.choice([0, 0, 10, -5]))
    w.put('draw_y', 'h', r.choice([0, 0, 10, -5]))
    w.put('draw_color', 'h', r.randrange(256))
    w.put('transparent_color', 'B', r.choice([0, 255, r.randrange(256)]))
    w.put('dirty_top', 'h', r.choice([480, 0, 100]))
    w.put('dirty_bottom', 'h', r.choice([0, 479, 200]))
    w.put('draw_mode', 'h', r.choice([0, 0, 0, 1, 2, 3, 0x7F, 0x80, 0x81, 0x83]))
    w.put('draw_undo', 'I', w.alloc(0x8C0))
    w.put('draw_undo_pos', 'h', r.choice([0, 0, 5]))
    w.put('draw_corner', 'h', r.choice([0, 2, 5, 10]))
    w.put('video_bank', 'I', r.choice([0, 1, 3]))


class Page(bytes):
    """The contents of a page mapped on demand: compared in full, printed short."""
    def __repr__(self):
        return f'<page {hash(self) & 0xFFFF:04x}>'


UNIVERSAL = 0x20202000                   # the page of the universal object (LAZY)
LAZY = False                             # map unmapped data pages on demand (set by generators)
STRUCT_SIZES = {}                        # struct name -> size, for arguments passed by value
KNOWN = {'IF@DATAN2': 0x6E847}           # wcc386 intrinsic helpers: their place in the original CRT


def struct_sizes(text):
    """{name: size} of the structs of TEXT made only of int/short/char fields (packed)."""
    size = {'int': 4, 'unsigned': 4, 'long': 4, 'short': 2, 'char': 1}
    out = {}
    for m in re.finditer(r'struct\s+(\w+)\s*\{([^{}]*)\}', text):
        n, ok = 0, True
        for f in m.group(2).split(';'):
            f = re.sub(r'/\*.*?\*/', '', f, flags=re.S).strip()
            if not f:
                continue
            words = f.split()
            base = [x for x in words if x in size]
            if not base or '*' in f or '(' in f:
                ok = False
                break
            names = ' '.join(words[len([x for x in words if x in size or x in ('signed', 'unsigned')]):]).split(',')
            n += size[base[-1]] * len(names)
        if ok and n:
            out[m.group(1)] = n
    return out


def arg_value(w, typ):
    r = w.rnd
    t = typ.replace('const ', '')
    if t == 'fnptr':
        return w.alloc(1, 0xC3)        # a function that returns at once
    if t.endswith('*'):
        base = t[:-1].strip()
        if base == 'struct surface':
            return w.surface()
        if base == 'struct sprite':
            return w.sprite()
        return w.alloc(256)
    if t.startswith('struct ') and STRUCT_SIZES.get(t[7:].strip()):
        n = STRUCT_SIZES[t[7:].strip()]   # by value: <= 4 bytes in a register, else on the stack
        if n <= 4:
            return struct.unpack('<i', struct.pack('<hh', arg_value(w, 'short'), arg_value(w, 'short')))[0]
        return b''.join(struct.pack('<i', arg_value(w, 'int')) for _ in range((n + 3) // 4))
    if t == '...':                       # variable arguments: six dwords, numbers and strings
        out = []
        for _ in range(6):
            out.append(r.choice([0, 1, 7, -1, 255, 1000, 0x12345, w.alloc(16, 0x41)]))
        return b''.join(struct.pack('<I', v & 0xFFFFFFFF) for v in out)
    words = set(t.split())
    if words <= INT_TYPES:
        if 'char' in words:
            return r.randrange(256) if 'unsigned' in words else r.randrange(-128, 128)
        v = r.choice([0, 1, 2, 3, 4, 5, 7, -1, -2, -40, 10, 100, 255, 300, 479, 480, 600, 639, 640, 700,
                      r.randrange(-100, 800), r.randrange(-100, 800)])
        if 'short' in words:
            v = ((v + 0x8000) & 0xFFFF) - 0x8000 if 'unsigned' not in words else v & 0xFFFF
        return v
    raise SystemExit(f'cannot make an argument of type {typ!r}')


def load_module(uc, img, obj):
    """Place the code segment of a compiled module at NEW with its relocations resolved."""
    mod = parse(open(obj, 'rb').read())[0]
    (si, seg), = code_segs(mod)
    data = bytearray(seg.data)
    for o, (kind, tgt, disp) in seg.targets.items():
        if kind == 'other' or tgt is None:
            continue
        if tgt[0] == 'seg':
            if tgt[1] != '_TEXT':
                raise SystemExit(f'the module refers to its own {tgt[1]}: not supported')
            dest = NEW + disp
        else:
            base = KNOWN.get(tgt[1]) or B.symbol_addr(img, tgt[1])
            if base is None:
                raise SystemExit(f'unknown symbol {tgt[1]}')
            dest = base + disp
        if kind == 'abs':
            struct.pack_into('<I', data, o, dest & 0xFFFFFFFF)
        else:
            struct.pack_into('<i', data, o, dest - (NEW + o + 4))
    uc.mem_write(NEW, bytes(data))
    return {name: NEW + off for name, off, _ in functions(mod)[1]}


def make_uc(img):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
    uc = Uc(UC_ARCH_X86, UC_MODE_32)
    for lo, hi in ((CODE, CODE_END), (DATA, DATA_END), (NEW, NEW + 0x40000), (SCRATCH, SCRATCH_END),
                   (STACK, STACK_END)):
        uc.mem_map(lo, hi - lo)
    return uc


def run_once(img, entry, params, ret, seed, regions, base_snapshot, verbose=False, cover=None, limit=None):
    """One run from the state given by seed, in a fresh engine (a fault can leave unicorn in a
    state that breaks the next run). Returns the outcome to compare."""
    from unicorn import (UcError, UC_HOOK_INTR, UC_HOOK_INSN, UC_HOOK_MEM_UNMAPPED)
    from unicorn.x86_const import (UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDX,
                                   UC_X86_REG_ESI, UC_X86_REG_EDI, UC_X86_REG_EBP, UC_X86_REG_ESP,
                                   UC_X86_REG_EIP, UC_X86_INS_IN, UC_X86_INS_OUT)
    uc = make_uc(img)
    for a, data in base_snapshot:
        uc.mem_write(a, data)
    rnd = random.Random(seed)
    w = World(uc, img, rnd)
    trace = w.trace = []
    setup_world(w)
    vals = [arg_value(w, t) for t, _ in params]
    regs = [UC_X86_REG_EAX, UC_X86_REG_EDX, UC_X86_REG_EBX, UC_X86_REG_ECX]
    for r in (UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDX, UC_X86_REG_ESI,
              UC_X86_REG_EDI, UC_X86_REG_EBP):
        uc.reg_write(r, 0x11111111)
    if any(t == '...' for t, _ in params):  # a variadic function takes everything on the stack
        vals = [v if isinstance(v, bytes) else struct.pack('<I', v & 0xFFFFFFFF) for v in vals]
    inreg = [v for v in vals if not isinstance(v, bytes)][:4]
    onstk, k = [], 0
    for v in vals:                       # structs over 4 bytes go on the stack, in order
        if isinstance(v, bytes):
            onstk.append(v)
        elif k < 4:
            k += 1
        else:
            onstk.append(struct.pack('<I', v & 0xFFFFFFFF))
    for r, v in zip(regs, inreg):
        uc.reg_write(r, v & 0xFFFFFFFF)
    sp = STACK_END - 0x100
    for v in reversed(onstk):
        sp -= len(v)
        uc.mem_write(sp, v)
    sp -= 4
    uc.mem_write(sp, struct.pack('<I', RET))
    uc.reg_write(UC_X86_REG_ESP, sp)

    def on_int(uc, n, _):
        trace.append(('int', n, uc.reg_read(UC_X86_REG_EAX) & 0xFFFF))

    def on_in(uc, port, size, _):
        trace.append(('in', port))
        return 0

    def on_out(uc, port, size, value, _):
        trace.append(('out', port, value))

    bad = []
    if cover is not None:
        from unicorn import UC_HOOK_CODE
        lo, hi, seen = cover

        def on_code(uc, address, size, _):
            seen.add(address)

    lazy = []
    wild = []

    def on_bad(uc, access, address, size, value, _):
        from unicorn import UC_MEM_FETCH_UNMAPPED
        if LAZY and len(lazy) < 512:
            ok = True
            for page in {address & ~0xFFF, (address + size - 1) & ~0xFFF}:
                if page in lazy:
                    continue
                if page >= 0x7FFF0000:
                    ok = False
                    continue
                pr = random.Random(seed * 0x10001 ^ page)
                uc.mem_map(page, 0x1000)
                uc.mem_write(page, bytes(pr.getrandbits(8) if pr.random() < 0.6 else 0 for _ in range(0x1000)))
                lazy.append(page)
            if ok:
                return True
        bad.append(address)
        return False

    hooks = [] if cover is None else [uc.hook_add(UC_HOOK_CODE, on_code, None, lo, hi - 1)]
    if LAZY and UNIVERSAL not in lazy:   # bytes 0x20: every field read from it points back into it
        uc.mem_map(UNIVERSAL, 0x1000)
        uc.mem_write(UNIVERSAL, b'\x20' * 0x1000)
        lazy.append(UNIVERSAL)
    if LAZY:                             # a call through a made-up function pointer: return at once
        from unicorn import UC_HOOK_CODE as _HC

        def on_data_code(uc, address, size, _):
            sp = uc.reg_read(UC_X86_REG_ESP)
            back = struct.unpack('<I', uc.mem_read(sp, 4))[0]
            if not (CODE <= back < CODE_END or NEW <= back < NEW + 0x40000 or back == RET):
                wild.append(address)     # a jump into data, not a call: stop here
                uc.emu_stop()
                return
            trace.append(('icall', address))
            uc.reg_write(UC_X86_REG_EAX, (address * 2654435761 >> 7) % 3)
            uc.reg_write(UC_X86_REG_ESP, sp + 4)
            uc.reg_write(UC_X86_REG_EIP, back)
        hooks += [uc.hook_add(_HC, on_data_code, None, 0, CODE - 1),
                  uc.hook_add(_HC, on_data_code, None, CODE_END, NEW - 1),
                  uc.hook_add(_HC, on_data_code, None, SCRATCH, 0xFFFFFFFF)]
    hooks += install_stubs(uc, w, img) if stubs else []
    hooks += [uc.hook_add(UC_HOOK_MEM_UNMAPPED, on_bad), uc.hook_add(UC_HOOK_INTR, on_int),
             uc.hook_add(UC_HOOK_INSN, on_in, None, 1, 0, UC_X86_INS_IN),
             uc.hook_add(UC_HOOK_INSN, on_out, None, 1, 0, UC_X86_INS_OUT)]
    status = 'ok'
    try:
        uc.emu_start(entry, RET, count=limit or LIMIT)
        if wild:
            status = 'fault wild jump into data'
        elif uc.reg_read(UC_X86_REG_EIP) != RET:
            status = 'limit'
    except UcError as e:
        status = f'fault {e} at eip {uc.reg_read(UC_X86_REG_EIP):#x}' + (f' address {bad[0]:#x}' if bad else '')
    for h in hooks:
        uc.hook_del(h)
    eax = uc.reg_read(UC_X86_REG_EAX)
    if ret.startswith('void') and '*' not in ret:
        eax = None
    elif 'char' in ret.split() and '*' not in ret:
        eax &= 0xFF
    elif 'short' in ret.split() and '*' not in ret:
        eax &= 0xFFFF
    mem = b''.join(bytes(uc.mem_read(lo, hi - lo)) for lo, hi in regions)
    for page in sorted(lazy):            # memory reached through made-up pointers: compared too
        trace.append(('page', page, Page(uc.mem_read(page, 0x1000))))
    return status, eax, mem, trace, vals


def func_end(addr):
    """End of the original function: the next start in functions.csv or names.csv."""
    import csv
    starts = {int(r['entry'], 16) for r in csv.DictReader(open(os.path.join(B.DATA, 'functions.csv')))}
    starts |= {a for k, a, n in B.load_names() if k == 'func'}
    return min(a for a in starts if a > addr)


def check(img, obj, text, func, runs=300, seed0=1, verbose=False, out=print):
    """Run FUNC of the compiled module OBJ (source TEXT, for the prototype) against the original.
    Returns True when every run agrees; OUT gets the report lines."""
    ret, params = prototype(text, func)
    uc = make_uc(img)
    uc.mem_write(CODE, img.le.read(CODE, 0x81935))
    uc.mem_write(DATA, img.le.read(DATA, 0x7DAB0))
    new = load_module(uc, img, obj)
    public = next(n for n in new if n.strip('_') == func)
    LOCAL.clear()                        # the other functions of the file: stubbed like the originals
    LOCAL.update({n.strip('_'): a for n, a in new.items() if n != public})
    orig = B.resolve(img, public)
    base_snapshot = [(CODE, bytes(uc.mem_read(CODE, CODE_END - CODE))),
                     (DATA, bytes(uc.mem_read(DATA, DATA_END - DATA))),
                     (NEW, bytes(uc.mem_read(NEW, 0x40000)))]
    regions = [(DATA, DATA_END), (SCRATCH, SCRATCH_END)]
    out(f'{func}: original {orig:06x}, compiled at {new[public]:06x}; {ret} ({", ".join(t for t, _ in params)})')
    stats = {}
    # coverage: instructions of the original function executed in at least one run
    fend = func_end(orig)
    seen = set()
    cover = (orig, fend, seen)
    for k in range(runs):
        a = run_once(img, orig, params, ret, seed0 * 100003 + k, regions, base_snapshot, cover=cover)
        b = run_once(img, new[public], params, ret, seed0 * 100003 + k, regions, base_snapshot)
        stats[a[0].split()[0]] = stats.get(a[0].split()[0], 0) + 1
        if (a[0] == 'limit') != (b[0] == 'limit'):
            # one of them only took longer: run that state again with a larger budget
            a = run_once(img, orig, params, ret, seed0 * 100003 + k, regions, base_snapshot, limit=LIMIT * 20)
            b = run_once(img, new[public], params, ret, seed0 * 100003 + k, regions, base_snapshot,
                         limit=LIMIT * 20)
        if a[0] == 'limit' and b[0] == 'limit':
            continue                    # both still running: not comparable
        if a[0].startswith('fault') and (a[0].split(' at eip')[0] == b[0].split(' at eip')[0]
                                         or LAZY and b[0].startswith('fault')):
            if verbose:
                out(f'  run {k}: {a[0]}')
            continue                    # both stopped at a bad access: their memory is not comparable
        if a[:2] != b[:2] or a[2] != b[2] or a[3] != b[3]:
            out(f'DIFFERENT on run {k} (args {a[4]}):')
            out(f'  original: {a[0]}, eax {a[1]}, {len(a[3])} port/int events')
            out(f'  compiled: {b[0]}, eax {b[1]}, {len(b[3])} port/int events')
            if a[2] != b[2]:
                diff = [i for i in range(len(a[2])) if a[2][i] != b[2][i]]
                off = diff[0]
                for lo, hi in regions:
                    if off < hi - lo:
                        break
                    off -= hi - lo
                out(f'  memory differs in {len(diff)} bytes, first at {lo + off:#x}')
            if a[3] != b[3]:
                i = next((i for i, (x, y) in enumerate(zip(a[3], b[3])) if x != y), min(len(a[3]), len(b[3])))
                out(f'  events differ at {i}: {a[3][max(i - 3, 0):i + 3]} vs {b[3][max(i - 3, 0):i + 3]}')
                x, y = (a[3][i], b[3][i]) if i < min(len(a[3]), len(b[3])) else (None, None)
                if x and y and x[0] == y[0] == 'page' and x[1] == y[1]:
                    d = [j for j in range(0x1000) if x[2][j] != y[2][j]]
                    out(f'  page {x[1]:#x}: {len(d)} bytes differ, first at +{d[0]:#x}: '
                        f'{x[2][d[0]:d[0] + 8].hex()} vs {y[2][d[0]:d[0] + 8].hex()}')
            return False
        if verbose:
            out(f'  run {k}: {a[0]} eax {a[1]} args {a[4]}')
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    total = [i.address for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(img.le.read(orig, fend - orig), orig)]
    cov = len(seen & set(total)) * 100 // max(len(total), 1)
    out(f'EQUIVALENT on {runs} runs (' + ', '.join(f'{n} {s}' for s, n in sorted(stats.items())) +
          f'), {cov}% of the original instructions executed')
    return True


def main():
    src, func = sys.argv[1], sys.argv[2]
    opt = lambda k, d: int(sys.argv[sys.argv.index(k) + 1]) if k in sys.argv else d
    runs, seed0, verbose = opt('--runs', 300), opt('--seed', 1), '-v' in sys.argv
    exe = os.path.join(os.environ.get('SC3_ROOT', B.REPO), 'sc3_game', 'SC3.EXE')
    img = Image(exe, os.path.join(B.DATA, 'functions.csv'), os.path.join(B.DATA, 'flowrefs.csv'), B.load_names())
    text = open(src, encoding='latin-1').read()
    full = text
    for inc in re.findall(r'#include\s+"([^"]+)"', text):
        hp = os.path.join(os.path.dirname(src), inc)
        hp = hp if os.path.exists(hp) else os.path.join('src', os.path.basename(inc))
        if os.path.exists(hp):
            full += '\n' + open(hp, encoding='latin-1').read()
    STRUCT_SIZES.update(struct_sizes(full))
    ctext = re.sub(r'#include "\.\./', '#include "', text)
    res = B.compile_batch({'equiv': ctext}, B.scratch('equiv'))
    obj, msg = res['equiv']
    if not obj:
        sys.exit(msg)
    if not check(img, obj, text, func, runs, seed0, verbose):
        sys.exit(1)


if __name__ == '__main__':
    main()
