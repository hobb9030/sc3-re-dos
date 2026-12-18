"""Compiler warnings of the sources - the cheap check for behaviour bugs of drafts.

    python Tools/rebuild/lint.py [src/FILE.c ...] [--all] [--wip | --src]

Every file (default: src/*.c and src/wip/*.c) is compiled once more with -w4 (warnings do not
change the code) in one DOSBox run, and the warnings are listed as FILE:LINE. The ones that were
real bugs of drafts before: W301 "No prototype found" (an undeclared function: its result is
taken as int and its arguments are not converted - `fixsq`, `pit_read_us`), W107 "Missing return
value", W111 "Meaningless use of an expression", any error. Unused symbols (W202) and labels
(W118 - an unused label is sometimes kept on purpose as a block boundary) are only counted,
--all lists them too.
"""
import collections
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                       # noqa: E402

QUIET = {'W202', 'W118'}


def unit_of(text):
    """(text with -w4 added to its flags, number of lines added in front)."""
    text = re.sub(r'#include "\.\./', '#include "', text)
    m = re.match(r'\s*/\*\s*wcc386:(.*)\*/', text)
    if m:
        return text[:m.start(1)] + ' ' + m.group(1).strip() + ' -w4 ' + text[m.end(1):], 0
    return f'/* wcc386: {B.CFLAGS} -w4 */\n' + text, 1


def main():
    args = sys.argv[1:]
    files = [a for a in args if a.endswith('.c')]
    if not files:
        if '--src' not in args:
            files += sorted(glob.glob(os.path.join(B.SRC, 'wip', '*.c')))
        if '--wip' not in args:
            files += sorted(glob.glob(os.path.join(B.SRC, '*.c')))
    units, shifts = {}, {}
    for k, p in enumerate(files):
        units[f'l{k:05d}'], shifts[f'l{k:05d}'] = unit_of(open(p, encoding='latin-1').read())
    res = B.compile_batch(units, B.scratch('lint'))
    quiet = collections.Counter()
    shown = 0
    for k, p in enumerate(files):
        key = f'l{k:05d}'
        obj, msg = res[key]
        rel = os.path.relpath(p, os.path.dirname(B.SRC))
        if not obj and not re.search(r'Error!', msg):
            print(f'{rel}: does not compile\n    ' + msg.replace('\n', '\n    '))
            shown += 1
        for line in msg.splitlines():
            m = re.match(r'\S+\((\d+)\): (Warning|Error)! ([EW]\d+): (.*)', line.strip())
            if not m:
                continue
            code = m.group(3)
            if code in QUIET and '--all' not in args:
                quiet[code] += 1
                continue
            print(f'{rel}:{int(m.group(1)) - shifts[key]}: {code} {m.group(4)}')
            shown += 1
    print(f'{len(files)} files, {shown} warnings/errors shown' +
          (', not shown: ' + ', '.join(f'{c} {n}' for c, n in sorted(quiet.items())) + ' (--all)' if quiet else ''))


if __name__ == '__main__':
    main()
