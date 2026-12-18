"""Find functions that Ghidra missed: code after a function's end and Watcom's filler.

    python Tools/rebuild/find_missed.py [START END] [--csv]

wcc386 starts every function of a module at a 16-byte boundary and fills the gap after the
previous one with do-nothing instructions (lea r,[r+0], mov r,r, nop); wlink fills between
modules with zeros. Ghidra misses functions that are only called through pointers, tail-called
or not called at all. This scans every byte of the code modules (data/rebuild/modules.csv,
kind "code") that no function range of functions.csv covers, skips the filler and reports each
16-byte-aligned start of real code that is not already a function in functions.csv or
src/names.csv and not the target of a jump in the code around it (wcc386 aligns loop heads
with the same filler), with what refers to it (direct calls/jumps, relocated pointers).

With --csv the candidates are printed as lines for src/names.csv (sub_XXXXXX, "missed by
Ghidra"). A candidate is a candidate: look at it (disasm.py ADDRESS) before adding it.
"""
import csv
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                       # noqa: E402
from delink import Image                # noqa: E402

FILLER_LEA = re.compile(r'^(e[abcd]x|e[sd]i|ebp), \[(\1)(?: \+ 0)?\]$')


def is_filler(i):
    """An instruction wcc386 or wlink puts between functions."""
    if i.mnemonic == 'nop':
        return True
    if i.mnemonic == 'lea' and FILLER_LEA.match(i.op_str.replace('0x0', '0')):
        return True
    if i.mnemonic == 'mov':
        a, _, b = i.op_str.partition(', ')
        return a == b
    return i.bytes == b'\0\0'                  # add [eax], al: wlink's zero fill


def load_img():
    exe = os.path.join(os.environ.get('SC3_ROOT', B.REPO), 'sc3_game', 'SC3.EXE')
    return Image(exe, os.path.join(B.DATA, 'functions.csv'), os.path.join(B.DATA, 'flowrefs.csv'), B.load_names())


def known_starts():
    starts = {int(r['entry'], 16) for r in csv.DictReader(open(os.path.join(B.DATA, 'functions.csv')))}
    starts |= {a for k, a, n in B.load_names() if k == 'func'}
    return starts


def covered_ranges():
    """Byte ranges of every function of functions.csv (end inclusive in the file)."""
    out = []
    for r in csv.DictReader(open(os.path.join(B.DATA, 'functions.csv'))):
        for rng in r['ranges'].split():
            lo, hi = (int(x, 16) for x in rng.split('-'))
            out.append((lo, hi + 1))
    return sorted(out)


def code_modules():
    return [(int(r['start'], 16), int(r['end'], 16), r['name'])
            for r in csv.DictReader(open(os.path.join(B.DATA, 'modules.csv'))) if r['kind'] == 'code']


def references(img, targets):
    """{target: ['call 12345', 'jmp 12345', 'ptr 12345']} for direct calls/jumps and relocations."""
    code = bytes(img.cimg)
    refs = {t: [] for t in targets}
    for k in range(len(code) - 5):
        if code[k] in (0xE8, 0xE9):
            t = img.cbase + k + 5 + struct.unpack_from('<i', code, k + 1)[0]
            if t in refs:
                refs[t].append(('call ' if code[k] == 0xE8 else 'jmp ') + '%x' % (img.cbase + k))
    for site, (kind, t) in img.fixups.items():
        if t in refs:
            refs[t].append('ptr %x' % site)
    return refs


def candidates(img, lo=None, hi=None):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    known = known_starts()
    cov = covered_ranges()
    found = []
    for mlo, mhi, mname in code_modules():
        if lo is not None and (mhi <= lo or mlo >= hi):
            continue
        # gaps of the module not covered by any function range
        gaps, pos = [], mlo
        for a, b in cov:
            if b <= pos or a >= mhi:
                continue
            if a > pos:
                gaps.append((pos, min(a, mhi)))
            pos = max(pos, b)
        if pos < mhi:
            gaps.append((pos, mhi))
        for glo, ghi in gaps:
            # the gap with the function before it: jumps from there can target its labels
            prev = max([a for a in known if a < glo] + [mlo])
            data = img.le.read(prev, ghi - prev)
            insns = list(md.disasm(data, prev))
            # branch targets inside: Watcom aligns loop heads with the same filler as functions
            labels = set()
            for i in insns:
                if i.mnemonic.startswith('j') and i.op_str.startswith('0x'):
                    labels.add(int(i.op_str, 16))
            after_end = True                  # a gap starts right after a function's end
            for i in insns:
                if i.address < glo:
                    continue
                if is_filler(i):
                    after_end = True
                    continue
                if after_end and i.address % 16 == 0 and i.address not in known and i.address not in labels:
                    found.append((i.address, mname))
                    known.add(i.address)
                after_end = i.mnemonic in ('ret', 'retf', 'iretd', 'jmp')
    return found


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    lo, hi = (int(args[0], 16), int(args[1], 16)) if len(args) == 2 else (None, None)
    img = load_img()
    found = candidates(img, lo, hi)
    refs = references(img, {a for a, _ in found})
    for a, mname in found:
        r = refs[a]
        how = ', '.join(r[:4]) + (f' (+{len(r) - 4})' if len(r) > 4 else '') if r else 'no direct reference'
        if '--csv' in sys.argv:
            print(f'{a:x},sub_{a:06x},func,"missed by Ghidra; {how}"')
        else:
            print(f'{a:06x}  module {mname:28} {how}')
    if '--csv' not in sys.argv:
        print(f'{len(found)} candidates')


if __name__ == '__main__':
    main()
