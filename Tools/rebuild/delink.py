"""Cut SC3.EXE into relinkable OMF modules (the input of wlink).

Code (LE object 1) is cut into chunks: from the start of a function (data/rebuild/functions.csv)
to the start of the next one. Every chunk becomes its own module Fxxxxxx.OBJ (segment _TEXT,
byte alignment) so that it can be swapped for a module compiled from C. Every 32-bit address
(the LE fixups) and every rel32 call/jump between chunks becomes an OMF fixup to a symbol, so the
layout may change without breaking references. Data (object 2) is one module DATA.OBJ with
_DATA (initialised), _BSS and STACK in DGROUP.

Symbols published for C code:
  functions  sub_XXXXXX_ / _sub_XXXXXX for every chunk, plus the known name (Ghidra or
             src/names.csv) decorated by the calling convention (watcall name_, cdecl _name);
  data       _dat_XXXXXX for every address referenced by a fixup, plus _name for named data.

Nothing here is written to the repository: the objects are rebuilt from the user's own SC3.EXE.
"""
import bisect
import csv
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from le import LE                      # noqa: E402
from omf import Writer                 # noqa: E402

STACK_SIZE = 0x1000   # _end (0x11CAA8, from cstart) aligned up, to the end of object 2
MODNAME = 'sc3_'      # module name in the resident name table of the original


def chunk_name(a):
    return 'F%06X' % a


def valid_ident(n):
    return n and (n[0].isalpha() or n[0] == '_') and n.replace('_', 'a').isalnum()


class Image:
    """The original executable split into chunks, with all the reference information."""

    def __init__(self, exe, functions_csv, flowrefs_csv, names=None):
        le = self.le = LE(exe)
        self.cbase, self.cimg = le.mem[1]
        self.dbase, self.dimg = le.mem[2]
        self.cend = self.cbase + le.objs[0][0]
        self.dvs = le.objs[1][0]
        # initialised part of object 2 = its pages in the file; wlink drops trailing zeros of
        # the last page, so extend over fixup fields and align to 16 (_edata of SC3 = 0xDF930)
        npages, lastpage = le.hdr(0x14), le.hdr(0x2C)
        pmi, pmn = le.objs[1][3], le.objs[1][4]
        dinit = (pmn - 1) * le.pgsize + (lastpage if pmi + pmn - 1 == npages else le.pgsize)
        fend = max([s + 4 for s, t, ty in le.fixups if self.dbase <= s < self.dbase + dinit + 4]
                   + [self.dbase + dinit])
        self.dinit = (max(dinit, fend - self.dbase) + 15) & ~15
        self.entry = (le.hdr(0x18), le.hdr(0x1C))

        frows = [r for r in csv.DictReader(open(functions_csv)) if self.cbase <= int(r['entry'], 16) < self.cend]
        self.flows = [(int(r['from'], 16), int(r['to'], 16), int(r['len']), r['type'])
                      for r in csv.DictReader(open(flowrefs_csv))]
        # a function start inside a fixup field or inside a branch instruction is a markup error
        inside = set()
        for sva, tva, stype in le.fixups:
            inside.update(range(sva + 1, sva + (2 if stype == 2 else 4)))
        for a, t, n, _ in self.flows:
            inside.update(range(a + 1, a + n))
        funcs = {int(r['entry'], 16) for r in frows}
        funcs |= {a for kind, a, n in (names or []) if kind == 'func' and self.cbase <= a < self.cend}
        self.bad_starts = sorted(a for a in funcs if a in inside)
        self.starts = sorted((funcs | {self.cbase}) - set(self.bad_starts))
        self.ends = dict(zip(self.starts, self.starts[1:] + [self.cend]))

        # names: address -> (name, calling convention)
        cc = {int(r['entry'], 16): r['cc'] for r in frows}
        count = {}
        for r in frows:
            count[r['name']] = count.get(r['name'], 0) + 1
        self.fnames = {}
        for r in frows:
            n, a = r['name'], int(r['entry'], 16)
            if count[n] == 1 and valid_ident(n) and not n.startswith(('FUN_', 'thunk_FUN_', 'LAB_', 'caseD_')):
                self.fnames[a] = n
        self.dnames = {}
        for kind, a, n in (names or []):
            if kind == 'func':
                self.fnames[a] = n
            else:
                self.dnames[a] = n
        self.cc = cc

        self.fixups = {sva: ('abs32' if stype == 7 else 'base16', tva) for sva, tva, stype in le.fixups}
        self.rel = {}           # rel32 field address -> target, between different chunks
        self.rel8 = 0
        for a, t, n, typ in self.flows:
            if not (self.cbase <= a < self.cend and self.cbase <= t < self.cend):
                continue
            b = bytes(self.cimg[a - self.cbase:a - self.cbase + n])
            if n >= 5 and b[-5] in (0xE8, 0xE9) or n >= 6 and b[-6] == 0x0F and 0x80 <= b[-5] <= 0x8F:
                if (struct.unpack('<i', b[-4:])[0] + a + n) & 0xFFFFFFFF != t:
                    continue
                if self.chunk_of(a) != self.chunk_of(t) and a + n - 4 not in self.fixups:
                    self.rel[a + n - 4] = t
            elif self.chunk_of(a) != self.chunk_of(t) and typ != 'COMPUTED_JUMP':
                self.rel8 += 1

    def chunk_of(self, va):
        i = bisect.bisect_right(self.starts, va) - 1
        return self.starts[max(i, 0)]

    def decorated(self, a):
        """Public names of a code chunk."""
        out = ['sub_%06x_' % a, '_sub_%06x' % a]
        n = self.fnames.get(a)
        if n and n != 'sub_%06x' % a:      # names.csv may list a start with its generic name
            # both decorations: watcall name_ and cdecl _name (Ghidra's convention is a guess:
            # the variadic CRT sscanf is sscanf_, AIL functions it calls plain are _AIL_...)
            out.append(n + '_')
            out.append('_' + n)
            if n.startswith('__'):          # runtime helpers called by generated code (__GETDS)
                out.append(n)
        return out

    def data_targets(self):
        return sorted({t for s, (k, t) in self.fixups.items()
                       if k == 'abs32' and self.dbase <= t < self.dbase + self.dvs})


def delink(img, outdir, replacements=(), stack_size=STACK_SIZE, wanted=()):
    """Write the objects and SC3.LNK.
    replacements: [(obj path, {address: public name}, code bytes, fixup offsets, address of offset 0)];
    wanted: names _dat_XXXXXX referenced by the compiled modules.
    Returns a list of warnings."""
    os.makedirs(outdir, exist_ok=True)
    warn = []
    cb, db, dinit = img.cbase, img.dbase, img.dinit

    # replaced ranges: from the first to the end of the last chunk of the module's functions
    repl_at = {}            # chunk start -> (obj, length, region end)
    repl_pub = {}           # function address inside a replaced range -> public name
    repl_code = {}          # range start -> (end, first public, code bytes, fixup offsets)
    removed = set()
    for path, pubs, code, fix, origin in replacements:
        length = len(code)
        # the module may start with data (wcc386 puts initialisers of local arrays in _TEXT)
        lo, hi = origin, max(pubs)
        for a in list(pubs) + [lo]:
            if a not in img.ends:
                raise SystemExit(f'{path}: {a:x} is not a function start')
        k0 = img.starts.index(lo)
        k1 = img.starts.index(hi)
        chunks = img.starts[k0:k1 + 1]
        end = img.ends[hi]
        if removed & set(chunks):
            raise SystemExit(f'{path}: overlaps another replaced module')
        removed |= set(chunks)
        repl_at[lo] = (path, length, end)
        repl_pub.update(pubs)
        first = min(pubs)
        repl_code[lo] = (end, pubs[first], first, code, fix)
        if length > end - lo:
            warn.append(f'{os.path.basename(path)}: code is {length - (end - lo)} bytes longer than '
                        f'the original {lo:x}-{end:x}; everything after it moves')

    def target(va, src_chunk=None, src_is_data=False):
        if cb <= va <= img.cend and va < db:
            c = img.chunk_of(va) if va < img.cend else img.starts[-1]
            if c in removed:
                if va in repl_pub:
                    return ('ext', repl_pub[va], 0)
                return into_module(va)
            if c == src_chunk:
                return ('seg', 1, va - c)
            return ('ext', chunk_name(c), va - c)
        if va >= db + dinit:
            return ('seg', 2, va - db - dinit) if src_is_data else ('ext', 'D_BSS', va - db - dinit)
        return ('seg', 1, va - db) if src_is_data else ('ext', 'D_DATA', va - db)

    def into_module(va):
        """A jump into the middle of a replaced module (Watcom shares epilogues between the
        functions of one module). Allowed while the C code has the same bytes at that offset."""
        lo = max(a for a in repl_code if a <= va)
        end, pub, pub_va, code, fix = repl_code[lo]
        off = va - lo
        orig = img.cimg[va - cb:va - cb + 4]
        same = off + 4 <= len(code) and all(code[off + i] == orig[i] for i in range(4) if off + i not in fix)
        if not same:
            raise SystemExit(f'reference to {va:x} inside the replaced module at {lo:x}: the C code differs there')
        warn.append(f'jump to {va:x} (module {lo:x} +{off:#x}, a shared epilogue) relies on the same '
                    f'layout of the C module; decompile the whole source module to remove this')
        return ('ext', pub, va - pub_va)

    def emit(s, e, name, publics):
        m = Writer(name)
        si = m.seg('_TEXT', 'CODE', e - s, img.cimg[s - cb:e - cb])
        for p in publics:
            m.pubs.append((p, si, 0))
        for va in range(s, e):
            if va in img.fixups:
                kind, tva = img.fixups[va]
                if kind == 'base16':
                    m.fix(si, va - s, 'base16', ('ext', 'D_DATA', 0))
                else:
                    m.fix(si, va - s, 'abs32', target(tva, s))
            elif va in img.rel:
                m.fix(si, va - s, 'rel32', target(img.rel[va], s))
        if img.entry[0] == 1 and s <= cb + img.entry[1] < e:
            m.start = (si, cb + img.entry[1] - s)
        open(os.path.join(outdir, name + '.OBJ'), 'wb').write(m.build())

    objs = []
    for s in img.starts:
        if s in repl_at:
            path, length, end = repl_at[s]
            name = 'C%06X' % s
            open(os.path.join(outdir, name + '.OBJ'), 'wb').write(open(path, 'rb').read())
            objs.append(name)
            if length < end - s:          # keep the layout: the rest with the original bytes
                tail = 'T%06X' % (s + length)
                emit(s + length, end, tail, [chunk_name(s + length)])
                objs.append(tail)
            continue
        if s in removed:
            continue
        emit(s, img.ends[s], chunk_name(s), [chunk_name(s)] + img.decorated(s))
        objs.append(chunk_name(s))

    m = Writer('DATA')
    sd = m.seg('_DATA', 'DATA', dinit, img.dimg[:dinit])
    sb = m.seg('_BSS', 'BSS', img.dvs - dinit - stack_size)
    ss = m.seg('STACK', 'STACK', stack_size)
    m.groups.append(('DGROUP', [sd, sb, ss]))
    m.pubs += [('D_DATA', sd, 0), ('D_BSS', sb, 0)]
    # a C module with floating point declares these to pull the emulator and the 8087 check
    # from the runtime library; nothing refers to their address, so any definition does
    m.pubs += [('_fltused_', sd, 0), ('__8087', sd, 0), ('__init_387_emulator', sd, 0)]
    # main() declares __argc for the same reason: to pull the startup code of the runtime
    m.pubs += [('__argc', sd, 0)]
    # _dat_XXXXXX for every referenced address, and for any address a C module asks for
    # (an indexed access may fold an offset into the address: tbl[i + 1] -> tbl+2)
    pubs = {a: ['_dat_%06x' % a] for a in img.data_targets()}
    for n in wanted:
        a = int(n[5:], 16)
        if db <= a < db + img.dvs and a not in pubs:
            pubs[a] = [n]
    for a, n in img.dnames.items():
        pubs.setdefault(a, []).append('_' + n)
    for a, names in sorted(pubs.items()):
        for n in names:
            if a < db + dinit:
                m.pubs.append((n, sd, a - db))
            elif a < db + img.dvs - stack_size:
                m.pubs.append((n, sb, a - db - dinit))
    for va in range(db, db + dinit):
        if va in img.fixups:
            m.fix(sd, va - db, 'abs32', target(img.fixups[va][1], None, True))
    open(os.path.join(outdir, 'DATA.OBJ'), 'wb').write(m.build())

    with open(os.path.join(outdir, 'SC3.LNK'), 'w', newline='\r\n') as w:
        w.write('system dos4g\noption nodefaultlibs\noption quiet\noption map=SC3.MAP\n'
                f'option modname={MODNAME}\nname SC3.EXE\n')
        for o in objs:
            w.write(f'file {o}.OBJ\n')
        w.write('file DATA.OBJ\n')
    return warn


if __name__ == '__main__':
    exe, fcsv, rcsv, out = sys.argv[1:5]
    im = Image(exe, fcsv, rcsv)
    for w in delink(im, out):
        print('warning:', w)
    print(f'{len(im.starts)} chunks, {len(im.rel)} rel32 between chunks, {im.rel8} short jumps between chunks, '
          f'bad function starts: {[hex(a) for a in im.bad_starts]}')
