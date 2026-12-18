"""How much of the game's own code is C that matches byte for byte.

    python Tools/rebuild/progress.py [--cached]

Compiles src/*.c (with --cached: uses the objects of the last build in build/cc) and counts the
functions that match the original. The game's own code is 0x10003-0x6E6B1 of object 1 (after it
come the C runtime, Miles AIL and Crusher!); its functions are those of
data/rebuild/functions.csv, src/names.csv and the candidates of find_missed.py.
Prints functions and bytes: matching / all, and the same per 64 KB of address space.
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                                          # noqa: E402
from find_missed import load_img, known_starts, candidates  # noqa: E402

GAME = (0x10003, 0x6E6B1)


def main():
    img = load_img()
    sources = sorted(glob.glob(os.path.join(B.SRC, '*.c')))
    if '--cached' in sys.argv:
        objs = {}
        for s in sources:
            o = os.path.join(B.BUILD, 'cc', os.path.splitext(os.path.basename(s))[0].upper() + '.OBJ')
            if not os.path.exists(o) or os.path.getmtime(o) < os.path.getmtime(s):
                sys.exit(f'{o} is missing or older than its source: run without --cached')
            objs[s] = o
    else:
        objs = B.compile_sources(sources)
    matched = {}
    for src, obj in objs.items():
        ok, pubs, seg, lines, origin = B.check_module(img, obj, False)
        for line in lines:
            m = re.match(r'  ([0-9a-f]{6}) \S+\s+(\d+)  match$', line)
            if m:
                matched[int(m.group(1), 16)] = int(m.group(2))
    lo, hi = GAME
    starts = sorted({a for a in known_starts() | {a for a, _ in candidates(img, lo, hi)} if lo <= a < hi})
    mbytes = sum(n for a, n in matched.items() if lo <= a < hi)
    mfun = sum(1 for a in matched if lo <= a < hi)
    total = hi - lo
    print(f'game code {lo:#x}-{hi:#x}: {total} bytes, {len(starts)} functions')
    print(f'matching:  {mfun} functions ({100 * mfun / len(starts):.1f}%), '
          f'{mbytes} bytes ({100 * mbytes / total:.1f}%)')
    print('\nper 64 KB:')
    for b in range(lo & ~0xFFFF, hi, 0x10000):
        e = min(b + 0x10000, hi)
        s = max(b, lo)
        mb = sum(n for a, n in matched.items() if s <= a < e)
        nf = sum(1 for a in starts if s <= a < e)
        mf = sum(1 for a in matched if s <= a < e)
        print(f'  {s:06x}-{e:06x}  {mf:4}/{nf:4} functions  {100 * mb / (e - s):5.1f}% bytes')


if __name__ == '__main__':
    main()
