"""Compare a rebuilt LE with the original, and bind the original DOS/4GW loader to it.

    python lecmp.py ORIG.EXE NEW.EXE [--bind OUT.EXE]

Compared: objects, entry point and stack, the loaded images (fixups applied) and the set of
fixups. --bind: everything in front of the LE header comes from the original (the DOS/4GW
Professional loader and the inner stub), the LE part from the rebuild; data pages start on a
512-byte boundary from the inner stub, as in the original.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from le import LE  # noqa: E402

HEADER_FIELDS = [('eip object', 0x18), ('eip', 0x1C), ('esp object', 0x20), ('esp', 0x24),
                 ('module flags', 0x10), ('pages', 0x14), ('last page', 0x2C)]


def compare(a, b, out=print):
    """Returns (images equal, list of differing addresses of object 1)."""
    ok = True
    for name, o in HEADER_FIELDS:
        if a.hdr(o) != b.hdr(o):
            out(f'  {name}: {a.hdr(o):#x} != {b.hdr(o):#x}')
            ok = False
    if a.objs != b.objs:
        out(f'  objects: {a.objs} != {b.objs}')
        ok = False
    code_diff = []
    for k in a.mem:
        ba, ia = a.mem[k]
        _, ib = b.mem.get(k, (None, b''))
        diff = [ba + i for i in range(min(len(ia), len(ib))) if ia[i] != ib[i]]
        if k == 1:
            code_diff = diff
        out(f'  object {k}: {len(diff)} bytes differ' + (f', first {[hex(x) for x in diff[:6]]}' if diff else ''))
        ok = ok and not diff
    sa, sb = set(a.fixups), set(b.fixups)
    out(f'  fixups: {len(sa)} / {len(sb)}, only in original {len(sa - sb)}, only in rebuild {len(sb - sa)}')
    return ok and sa == sb, code_diff


def bind(a, b, path):
    dp_old = b.hdr(0x80) + b.stub
    used = max(b.hdr(0x38), b.hdr(0x78) + 1)       # loader + fixup sections
    head = b.data[b.le:b.le + used]
    rel = a.le - a.stub
    dp = (rel + len(head) + 0x1FF) & ~0x1FF
    data = bytearray(a.data[:a.le] + head + bytes(dp - rel - len(head)) + b.data[dp_old:])
    data[a.le + 0x80:a.le + 0x84] = dp.to_bytes(4, 'little')
    open(path, 'wb').write(data)
    return bytes(data)


def main():
    a, b = LE(sys.argv[1]), LE(sys.argv[2])
    ok, _ = compare(a, b)
    print('images and fixups match' if ok else 'DIFFERENCES')
    if '--bind' in sys.argv:
        out = sys.argv[sys.argv.index('--bind') + 1]
        data = bind(a, b, out)
        diff = sum(1 for x, y in zip(data, a.data) if x != y) + abs(len(data) - len(a.data))
        print(f'{out}: {len(data)} bytes, {diff} differ from the original')


if __name__ == '__main__':
    main()
