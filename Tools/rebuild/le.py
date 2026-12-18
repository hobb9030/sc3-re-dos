"""Linear Executable (DOS/4G) loader: objects as flat images with fixups applied.

    python le.py EXE dis VA N      disassemble N instructions at VA (needs capstone)
    python le.py EXE va2file VA    file offset of a virtual address
"""
import struct
import sys


class LE:
    def __init__(self, path):
        d = self.data = open(path, 'rb').read()
        le = d.find(b"LE\x00\x00")
        # the MZ stub whose e_lfanew points at this LE header (DOS/4GW Professional
        # puts its own loader in front of it)
        self.stub = next(p for p in range(le - 2, -1, -2)
                         if d[p:p + 2] == b"MZ" and struct.unpack_from("<I", d, p + 0x3C)[0] + p == le)
        self.le = le
        f = lambda o: struct.unpack_from('<I', d, le + o)[0]
        self.pgsize = f(0x28)
        npages = f(0x14)
        lastpage = f(0x2C)
        datapages = f(0x80) + self.stub          # data pages are relative to the stub
        ot = le + f(0x40)
        self.objs = []                           # (vsize, base, flags, first page, page count)
        for i in range(f(0x44)):
            vs, base, fl, pmi, pmn, _ = struct.unpack_from('<6I', d, ot + i * 24)
            self.objs.append((vs, base, fl, pmi, pmn))
        pm = le + f(0x48)
        fixpage = le + f(0x68)
        fixrec = le + f(0x6C)
        self.page_va = {}
        self.mem = {}                            # object number -> (base, bytearray)
        self.fixups = []                         # (source va, target va, source type)
        for oi, (vs, base, fl, pmi, pmn) in enumerate(self.objs):
            buf = bytearray(max(vs, pmn * self.pgsize))
            for k in range(pmn):
                p = pmi + k
                hi, lo, _ = struct.unpack_from('>HBB', d, pm + (p - 1) * 4)
                off = datapages + (((hi << 8) | lo) - 1) * self.pgsize
                size = lastpage if p == npages else self.pgsize
                buf[k * self.pgsize:k * self.pgsize + size] = d[off:off + size]
                self.page_va[p] = base + k * self.pgsize
            self.mem[oi + 1] = (base, buf)
        for p in range(1, npages + 1):
            a, b = struct.unpack_from('<II', d, fixpage + (p - 1) * 4)
            pos, end = fixrec + a, fixrec + b
            pva = self.page_va[p]
            while pos < end:
                src, flg = d[pos], d[pos + 1]
                pos += 2
                if src & 0x20:
                    cnt = d[pos]
                    pos += 1
                else:
                    so = struct.unpack_from('<h', d, pos)[0]
                    pos += 2
                assert flg & 3 == 0, hex(flg)    # internal references only
                if flg & 0x40:
                    obj = struct.unpack_from('<H', d, pos)[0]
                    pos += 2
                else:
                    obj = d[pos]
                    pos += 1
                stype = src & 0xF
                if stype == 2:                   # 16-bit selector
                    toff = 0
                elif flg & 0x10:
                    toff = struct.unpack_from('<I', d, pos)[0]
                    pos += 4
                else:
                    toff = struct.unpack_from('<H', d, pos)[0]
                    pos += 2
                if src & 0x20:
                    lst = struct.unpack_from('<%dh' % cnt, d, pos)
                    pos += 2 * cnt
                else:
                    lst = [so]
                tva = (self.mem[obj][0] + toff) & 0xFFFFFFFF   # offsets may be "negative"
                for so in lst:
                    sva = pva + so
                    self.fixups.append((sva, tva, stype))
                    if stype == 7:
                        self._put(sva, struct.pack('<I', tva))
                    elif stype == 8:
                        self._put(sva, struct.pack('<i', tva - (sva + 4)))

    def hdr(self, off):
        return struct.unpack_from('<I', self.data, self.le + off)[0]

    def _put(self, va, b):
        for base, buf in self.mem.values():
            if base <= va < base + len(buf):
                o = va - base
                n = min(len(b), len(buf) - o)
                buf[o:o + n] = b[:n]
                if n < len(b):
                    self._put(va + n, b[n:])
                return

    def read(self, va, n):
        for base, buf in self.mem.values():
            if base <= va < base + len(buf):
                return bytes(buf[va - base:va - base + n])
        raise ValueError(hex(va))

    def va2file(self, va):
        for p, pva in self.page_va.items():
            if pva <= va < pva + self.pgsize:
                hi, lo, _ = struct.unpack_from('>HBB', self.data, self.le + self.hdr(0x48) + (p - 1) * 4)
                return self.hdr(0x80) + self.stub + (((hi << 8) | lo) - 1) * self.pgsize + va - pva
        raise ValueError(hex(va))

    def dis(self, va, n):
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        out = []
        for i in md.disasm(self.read(va, n * 15), va):
            out.append(i)
            if len(out) >= n:
                break
        return out


if __name__ == '__main__':
    le = LE(sys.argv[1])
    if sys.argv[2] == 'dis':
        for i in le.dis(int(sys.argv[3], 16), int(sys.argv[4])):
            print(f'{i.address:08x}  {i.bytes.hex():24} {i.mnemonic} {i.op_str}')
    elif sys.argv[2] == 'va2file':
        print(hex(le.va2file(int(sys.argv[3], 16))))
