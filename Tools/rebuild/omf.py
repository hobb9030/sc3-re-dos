"""OMF object files and libraries (the Watcom flavour): a reader and a minimal writer.

    python omf.py FILE.OBJ|FILE.LIB      list modules, code segments and publics

Reader: `parse(data)` -> [Module]; a code segment keeps its bytes and the set of byte
offsets covered by fixups (those bytes are not comparable between builds).
Writer: `Writer` builds one module with segments, publics, externals and fixups —
just enough to re-link pieces of SC3.EXE with wlink.
"""
import bisect
import struct
import sys
from dataclasses import dataclass, field

LOC_SIZE = {0: 1, 1: 2, 2: 2, 3: 4, 4: 1, 5: 2, 9: 4, 11: 6, 13: 4}


# ---------------------------------------------------------------- reader

@dataclass
class Seg:
    name: str
    cls: str
    size: int
    data: bytearray = field(default_factory=bytearray)
    fix: set = field(default_factory=set)
    # offset of the field -> (kind 'abs'|'rel'|'other', ('ext', name) | ('seg', name), displacement)
    targets: dict = field(default_factory=dict)


@dataclass
class Module:
    name: str
    segs: dict = field(default_factory=dict)      # segment index -> Seg
    pubs: list = field(default_factory=list)      # (name, segment index, offset)
    exts: list = field(default_factory=list)
    lpubs: list = field(default_factory=list)     # static symbols (LPUBDEF): (name, segment index, offset)


def _idx(b, p):
    v = b[p]
    if v & 0x80:
        return ((v & 0x7F) << 8) | b[p + 1], p + 2
    return v, p + 1


def parse(data):
    mods = []
    pos = page = 0
    if data[0] == 0xF0:                           # library header: page size
        page = struct.unpack_from('<H', data, 1)[0] + 3
        pos = page
    cur = lnames = segidx = last = None
    while pos + 3 <= len(data):
        typ = data[pos]
        ln = struct.unpack_from('<H', data, pos + 1)[0]
        body = data[pos + 3:pos + 3 + ln - 1]
        nxt = pos + 3 + ln
        is32 = typ & 1
        if typ == 0xF1:                           # library dictionary
            break
        if typ == 0x80:                           # THEADR
            cur = Module(body[1:1 + body[0]].decode('latin-1'))
            lnames, segidx, last = [None], [None], None
        elif typ == 0x96:                         # LNAMES
            p = 0
            while p < len(body):
                n = body[p]
                lnames.append(body[p + 1:p + 1 + n].decode('latin-1'))
                p += 1 + n
        elif typ in (0x98, 0x99):                 # SEGDEF
            p = 1 + (3 if body[0] >> 5 == 0 else 0)
            size = struct.unpack_from('<I' if is32 else '<H', body, p)[0]
            p += 4 if is32 else 2
            ni, p = _idx(body, p)
            ci, p = _idx(body, p)
            s = Seg(lnames[ni], lnames[ci], size, bytearray(size))
            segidx.append(s)
            cur.segs[len(segidx) - 1] = s
        elif typ in (0x90, 0x91, 0xB6, 0xB7):     # PUBDEF, LPUBDEF
            _, p = _idx(body, 0)
            si, p = _idx(body, p)
            if si == 0:
                p += 2
            while p < len(body):
                n = body[p]
                name = body[p + 1:p + 1 + n].decode('latin-1')
                p += 1 + n
                off = struct.unpack_from('<I' if is32 else '<H', body, p)[0]
                p += 4 if is32 else 2
                _, p = _idx(body, p)
                (cur.pubs if typ < 0xB0 else cur.lpubs).append((name, si, off))
        elif typ in (0x8C, 0xB4, 0xB5):           # EXTDEF, LEXTDEF (one index space)
            p = 0
            while p < len(body):
                n = body[p]
                cur.exts.append(body[p + 1:p + 1 + n].decode('latin-1'))
                p += 1 + n
                _, p = _idx(body, p)
        elif typ in (0xA0, 0xA1):                 # LEDATA
            si, p = _idx(body, 0)
            off = struct.unpack_from('<I' if is32 else '<H', body, p)[0]
            p += 4 if is32 else 2
            s = segidx[si]
            chunk = body[p:]
            if off + len(chunk) > len(s.data):
                s.data.extend(bytes(off + len(chunk) - len(s.data)))
            s.data[off:off + len(chunk)] = chunk
            last = (s, off)
        elif typ in (0xA2, 0xA3):                 # LIDATA: not expanded (not used for code)
            last = None
        elif typ in (0x9C, 0x9D):                 # FIXUPP
            p = 0
            while p < len(body):
                b = body[p]
                if b & 0x80:
                    locat = (b << 8) | body[p + 1]
                    p += 2
                    loc = (locat >> 10) & 0xF
                    drec = locat & 0x3FF
                    rel = not (locat & 0x4000)
                    fd = body[p]
                    p += 1
                    if not fd & 0x80:
                        fm = (fd >> 4) & 7
                        if fm < 3:
                            _, p = _idx(body, p)
                        elif fm == 3:
                            p += 2
                    tgt = None
                    if not fd & 0x08:
                        tdat, p = _idx(body, p)
                        tm = fd & 3
                        if tm == 0:
                            tgt = ('seg', segidx[tdat].name)
                        elif tm == 2:
                            tgt = ('ext', cur.exts[tdat - 1])
                    disp = 0
                    if not fd & 0x04:
                        disp = struct.unpack_from('<i' if is32 else '<h', body, p)[0]
                        p += 4 if is32 else 2
                    if last:
                        s, base = last
                        for k in range(LOC_SIZE.get(loc, 4)):
                            s.fix.add(base + drec + k)
                        if tgt and loc in (9, 13):
                            inline = struct.unpack_from('<i', s.data, base + drec)[0]
                            s.targets[base + drec] = ('rel' if rel else 'abs', tgt, disp + inline)
                        else:
                            s.targets[base + drec] = ('other', tgt, disp)
                else:                             # THREAD subrecord
                    method = (b >> 2) & 7
                    p += 1
                    if (b & 0x40 and method < 3) or (not b & 0x40 and method < 4):
                        _, p = _idx(body, p)
        elif typ in (0x8A, 0x8B):                 # MODEND
            mods.append(cur)
            cur = None
            if page:
                nxt = (nxt + page - 1) // page * page
        pos = nxt
    return mods


def code_segs(mod):
    return [(i, s) for i, s in mod.segs.items() if s.cls.upper() == 'CODE' and s.size]


def functions(mod):
    """Public symbols of the code segment as (name, offset, length) in address order."""
    (si, seg), = code_segs(mod)
    pubs = sorted((off, name) for name, s, off in mod.pubs if s == si)
    out = []
    for k, (off, name) in enumerate(pubs):
        end = pubs[k + 1][0] if k + 1 < len(pubs) else len(seg.data)
        out.append((name, off, end - off))
    return seg, out


# ---------------------------------------------------------------- writer

LEDATA_MAX = 1024
FIX_SIZE = {'abs32': 4, 'rel32': 4, 'base16': 2}


def _u32(v):
    return struct.pack('<I', v & 0xFFFFFFFF)


def _rec(typ, body):
    data = bytes([typ]) + struct.pack('<H', len(body) + 1) + body
    return data + bytes([(-sum(data)) & 0xFF])


def _name(s):
    b = s.encode('latin-1')
    return bytes([len(b)]) + b


def _wi(i):
    return bytes([i]) if i < 0x80 else bytes([0x80 | (i >> 8), i & 0xFF])


class Writer:
    """One OMF module: 32-bit segments, publics, externals, fixups, optional start address."""

    def __init__(self, modname):
        self.modname = modname
        self.lnames = ['']
        self.segs = []      # [name, class, length, acbp, data or None, fixups]
        self.exts = []
        self.pubs = []      # (name, segment number, offset)
        self.groups = []    # (name, [segment numbers])
        self.start = None   # (segment number, offset)

    def lname(self, s):
        if s not in self.lnames:
            self.lnames.append(s)
        return self.lnames.index(s)

    def ext(self, s):
        if s not in self.exts:
            self.exts.append(s)
        return self.exts.index(s) + 1

    def seg(self, segname, cls, length, data=None, align=1):
        """align: 1 byte, 3 paragraph, 5 dword (OMF A field); STACK class combines as stack."""
        comb = 5 if cls == 'STACK' else 2
        self.segs.append([segname, cls, length, (align << 5) | (comb << 2) | 1,
                          bytearray(data) if data is not None else None, []])
        return len(self.segs)

    def fix(self, seg, off, kind, target):
        """kind: abs32 | rel32 | base16; target: ('ext', name, disp) | ('seg', number, disp).
        The field is cleared: an OMF linker adds the target to the stored value."""
        s = self.segs[seg - 1]
        s[5].append((off, kind, target))
        s[4][off:off + FIX_SIZE[kind]] = bytes(FIX_SIZE[kind])

    def build(self):
        out = [_rec(0x80, _name(self.modname))]
        flat = self.lname('FLAT')
        for s in self.segs:
            self.lname(s[0])
            self.lname(s[1])
        for g, _ in self.groups:
            self.lname(g)
        out.append(_rec(0x96, b''.join(_name(x) for x in self.lnames[1:])))
        for segname, cls, length, acbp, data, fx in self.segs:
            out.append(_rec(0x99, bytes([acbp]) + _u32(length) + _wi(self.lname(segname))
                            + _wi(self.lname(cls)) + _wi(1)))
        grp = {'FLAT': 1}
        out.append(_rec(0x9A, _wi(flat)))         # empty FLAT group, as wcc386 emits
        for g, members in self.groups:
            out.append(_rec(0x9A, _wi(self.lname(g)) + b''.join(b'\xff' + _wi(m) for m in members)))
            grp[g] = len(grp) + 1
        for s in self.segs:
            for off, kind, t in s[5]:
                if t[0] == 'ext':
                    self.ext(t[1])
        for k in range(0, len(self.exts), 64):
            out.append(_rec(0x8C, b''.join(_name(e) + b'\x00' for e in self.exts[k:k + 64])))
        for segi in sorted({p[1] for p in self.pubs}):
            items = [p for p in self.pubs if p[1] == segi]
            for k in range(0, len(items), 64):
                body = _wi(0) + _wi(segi)
                for pn, ps, po in items[k:k + 64]:
                    body += _name(pn) + _u32(po) + _wi(0)
                out.append(_rec(0x91, body))
        for segi, (segname, cls, length, acbp, data, fx) in enumerate(self.segs, 1):
            if data is None:
                continue
            fx = sorted(fx)
            offs = [o for o, _, _ in fx]
            pos = fi = 0
            while pos < len(data):
                end = min(pos + LEDATA_MAX, len(data))
                k = bisect.bisect_left(offs, end - 3)      # never split a fixup field
                while k < len(fx) and fx[k][0] < end:
                    off, kind, _ = fx[k]
                    if pos < off < end < off + FIX_SIZE[kind]:
                        end = off
                        break
                    k += 1
                assert end > pos, (self.modname, pos)
                out.append(_rec(0xA1, _wi(segi) + _u32(pos) + bytes(data[pos:end])))
                body = b''
                while fi < len(fx) and fx[fi][0] < end:
                    off, kind, t = fx[fi]
                    fi += 1
                    d = off - pos
                    loc = 2 if kind == 'base16' else 9
                    m = 0 if kind == 'rel32' else 1
                    body += bytes([0x80 | (m << 6) | (loc << 2) | (d >> 8), d & 0xFF])
                    tm, tdat = (2, self.ext(t[1])) if t[0] == 'ext' else (0, t[1])
                    # frame F1 (group FLAT), target T0/T2 with a 32-bit displacement
                    body += bytes([0x10 | tm]) + _wi(grp['FLAT']) + _wi(tdat) + _u32(t[2])
                if body:
                    out.append(_rec(0x9D, body))
                pos = end
        if self.start:
            segi, off = self.start
            out.append(_rec(0x8B, bytes([0xC1, 0x10]) + _wi(grp['FLAT']) + _wi(segi) + _u32(off)))
        else:
            out.append(_rec(0x8A, b'\x00'))
        return b''.join(out)


if __name__ == '__main__':
    for m in parse(open(sys.argv[1], 'rb').read()):
        segs = [(s.name, s.size, len(s.fix)) for _, s in code_segs(m)]
        print(m.name, segs, [p[0] for p in m.pubs][:8])
