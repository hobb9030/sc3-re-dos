"""Split a source file into files of matching functions and a draft of the rest.

    python Tools/rebuild/split.py src/FILE.c                 the plan only
    python Tools/rebuild/split.py src/FILE.c --write a.c b.c [--header x.h] [--wip w.c]

The build replaces the address range of a file from its first to its last function, so a file
of matching C must cover a run of functions that follow each other in the executable and all
match. One function that does not match makes the near calls of every function after it in the
same file differ (they are relative), which hides matches: this compiles FILE and compares
every function with --exact rules (only branch targets and addresses masked), so a function
that differs only by such calls counts as matching.

A function that jumps into another one (a shared epilogue: Watcom merges the ends of functions
of one file) is tied to it: both go to the same file, and both must match.

The plan lists the runs (address range, functions) and what stays a draft. --write creates one
file per run with the names given (8.3, in src/), the drafts in src/wip/ (--wip, default
wip/<FILE>wip.c), and with --header the text before the first function goes to that header
(guarded) instead of being copied into every file, with the prototypes of all functions of
the module (the new files call each other). Without --header every file gets that text and
calls between the files go undeclared - give --header when the module calls itself. FILE is removed when it is replaced.
Check with the full build afterwards.
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                                  # noqa: E402
import importlib                                   # noqa: E402
T = importlib.import_module('try')                 # try.py: 'try' is a keyword
from find_missed import load_img, candidates       # noqa: E402


def definitions(text):
    """[(name, start, end)] of the function definitions in a C text, in order."""
    out = []
    # an old-style definition has its parameter declarations between ')' and '{'
    for m in re.finditer(r'^[A-Za-z_][^\n;{}]*?\b(\w+)\s*\([^;{}]*?\)[ \t]*\n(?:[ \t]+(?:[^\n;{}()]+;[ \t]*)+\n)*\{', text, re.M):
        end = text.index('\n}\n', m.start()) + 3
        start = m.start()
        # keep a comment block right above the definition with it
        before = text[:start].rstrip('\n')
        if before.endswith('*/'):
            c = before.rfind('/*')
            line_start = before.rfind('\n', 0, c) + 1
            if before[line_start:c].strip() == '':
                start = line_start
        out.append((m.group(1), start, end))
    return out


_CODE_END = None


def switch_tables(img, lo, hi):
    """Addresses of the jump tables of `switch`es in [lo, hi): wcc386 puts a table right before the
    function that uses it, and find_missed takes the table for a function Ghidra missed."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    out = set()
    for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(img.le.read(lo, hi - lo), lo):
        m = re.search(r'jmp dword ptr (?:cs:)?\[\w+\*4 \+ (0x[0-9a-f]+)\]', i.mnemonic + ' ' + i.op_str)
        if m:
            out.add(int(m.group(1), 16))
    return out


def code_end(a):
    """The end of the code Ghidra assigns to the function at A (functions.csv ranges), or no limit."""
    global _CODE_END
    if _CODE_END is None:
        import csv
        _CODE_END = {}
        for r in csv.DictReader(open(os.path.join(B.DATA, 'functions.csv'))):
            ends = [int(x.split('-')[1], 16) + 1 for x in r['ranges'].split() if '-' in x]
            if ends:
                _CODE_END[int(r['entry'], 16)] = max(ends)
    return _CODE_END.get(a, 1 << 32)


def ties(img, a, end, starts):
    """Functions that the code of [a, end) jumps into (not at their start): shared code."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    out = set()
    for i in md.disasm(img.le.read(a, end - a), a):
        if i.mnemonic.startswith('j') and i.op_str.startswith('0x'):
            t = int(i.op_str, 16)
            if not a <= t < end:
                owner = max((s for s in starts if s <= t), default=None)
                if owner is not None and owner != a and owner != t:     # into the middle, not a tail call
                    out.add(owner)
    return out


def falls_through(img, a, end):
    """The function's last instruction (before the filler) is not a ret or jmp: it runs into
    the next function (Watcom turns a final call of the next function into a fall-through)."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    ins = list(md.disasm(img.le.read(a, end - a), a))
    while ins and (ins[-1].mnemonic == 'nop' or re.fullmatch(r'(lea|mov) (\w+), \[?\2(?: \+ 0)?\]?',
                                                              f'{ins[-1].mnemonic} {ins[-1].op_str}')):
        ins.pop()
    return bool(ins) and ins[-1].mnemonic not in ('ret', 'retf', 'jmp', 'iretd')


FILL = re.compile(r'nop|(?:lea|mov) (\w+), \[?\1\]?')


def strip_fill(lines):
    """Without the alignment filler at the end: the last function of an object file has none,
    the same function in the executable is padded to the next one."""
    lines = list(lines)
    while lines and FILL.fullmatch(lines[-1].split(';')[0].strip()):
        lines.pop()
    return lines


def plan(path):
    img = load_img()
    text = open(path, encoding='latin-1').read()
    defs = definitions(text)
    base = os.path.splitext(os.path.basename(path))[0]
    obj, msg = T.compile_units({base: T.unit_text(path)})[base]
    if not obj:
        sys.exit(f'{path} does not compile:\n{msg}')
    byname = {n: a for a, n in img.fnames.items()}
    # build's verdict per function: bytes outside relocated fields and every relocation target equal
    # (the listing diff can be fooled by data after a function, e.g. a switch table of the next one)
    _, _, _, lines, _ = B.check_module(img, obj, False)
    exact_ok, judged = set(), set()
    for ln in lines:
        mm = re.match(r'  [0-9a-f]{6} (\S+)\s+\d+\s+(.*)$', ln)
        if mm:
            judged.add(mm.group(1).strip('_'))
        if mm and (mm.group(2) == 'match' or re.fullmatch(r'0 bytes differ(, offset in module \S+ != \S+)?', mm.group(2))):
            exact_ok.add(mm.group(1).strip('_'))
    funcs = []
    for name, s, e in defs:
        a = byname.get(name)
        if a is None:
            m = re.fullmatch(r'sub_([0-9a-f]{6})', name)
            a = int(m.group(1), 16) if m else None
        if a is None:
            sys.exit(f'{name}: no address (src/names.csv)')
        o, mine = T.listings(img, obj, name)
        _, nd = T.diff_lines(strip_fill(o), strip_fill(mine), exact=True)
        # the build's verdict wins: a wrong relocation (e.g. to a literal of the module) can hide
        # behind an equal listing
        ok = name.strip('_') in exact_ok if name.strip('_') in judged else nd == 0
        funcs.append({'name': name, 'addr': a, 'span': (s, e), 'match': ok, 'diff': 0 if ok else nd})
    funcs.sort(key=lambda f: f['addr'])
    lo = min(f['addr'] for f in funcs)
    hi = max(img.ends.get(f['addr'], f['addr']) for f in funcs)
    starts = sorted(set(img.starts) | {x for x, _ in candidates(img, lo, hi)} - switch_tables(img, lo, hi))
    nxt = {s: starts[k + 1] for k, s in enumerate(starts[:-1])}
    addrs = {f['addr'] for f in funcs}
    # functions tied by shared code: all of a group must match to leave the draft
    group = {f['addr']: {f['addr']} for f in funcs}
    for f in funcs:
        if falls_through(img, f['addr'], nxt.get(f['addr'], f['addr'] + 16)):
            f['falls'] = True                       # ends in the next function: keep them together
            n = nxt.get(f['addr'])
            if n in addrs:
                g = group[f['addr']] | group[n]
                for x in g:
                    group[x] = g
        # up to the end of the function's code: data after it (a switch table of the next function)
        # decodes as nonsense jumps
        tend = min(nxt.get(f['addr'], f['addr'] + 16), code_end(f['addr']))
        for t in ties(img, f['addr'], tend, starts):
            if t in addrs:
                g = group[f['addr']] | group[t]
                for x in g:
                    group[x] = g
            else:
                f['tied_out'] = t
    for f in funcs:
        f['next'] = nxt.get(f['addr'], f['addr'])
    by = {f['addr']: f for f in funcs}
    for f in funcs:
        f['ok'] = all(by[x]['match'] for x in group[f['addr']]) and 'tied_out' not in f
    # runs: consecutive in the executable (no function of another file in between)
    runs, cur = [], []
    for f in funcs:
        if f['ok'] and cur and nxt.get(cur[-1]['addr']) == f['addr']:
            cur.append(f)
        else:
            if cur:
                runs.append(cur)
            cur = [f] if f['ok'] else []
    if cur:
        runs.append(cur)
    # a run must not cut a group in two
    out = []
    for r in runs:
        ids = {f['addr'] for f in r}
        if all(group[f['addr']] <= ids for f in r):
            out.append(r)
    keep = [f for f in funcs if not any(f in r for r in out)]
    return text, defs, funcs, out, keep, nxt, group


def describe(funcs, runs, keep, nxt, group, img_names=None):
    for k, r in enumerate(runs):
        a, e = r[0]['addr'], nxt.get(r[-1]['addr'], r[-1]['addr'])
        print(f'run {k + 1}: {a:06x}-{e - 1:06x}, {len(r)} functions: ' + ', '.join(f['name'] for f in r))
    if keep:
        print('draft:')
        for f in keep:
            why = f'{f["diff"]} differing lines' if not f['match'] else ''
            if f['match'] and 'tied_out' in f:
                why = f'matches, but jumps into {f["tied_out"]:06x} (another file)'
            elif f['match']:
                others = [g for g in group[f['addr']] if g != f['addr']]
                why = 'matches, but tied by shared code to ' + ', '.join('%06x' % g for g in others) \
                    if others else 'matches, but alone between drafts'
            print(f'  {f["addr"]:06x} {f["name"]:32} {why}')


def wrap(text, width=96):
    lines, cur = [], ''
    for w in text.rstrip('\n').split(' '):
        if cur and len(cur) + 1 + len(w) > width:
            lines.append(cur)
            cur = w
        else:
            cur = f'{cur} {w}' if cur else w
    return lines + [cur + '\n'] if cur else lines


def write(path, text, defs, runs, keep, names, header, wip):
    first = min(s for _, s, _ in defs)
    pre = text[:first]
    m = re.match(r'\s*/\*.*?\*/\s*', pre, re.S)
    comment, body = (pre[:m.end()], pre[m.end():]) if m else ('', pre)
    span = {n: (s, e) for n, s, e in defs}
    # declarations between functions (not part of any definition): every file whose functions
    # come after them gets them, the draft gets all of them - otherwise they are lost
    order = sorted((s, e) for _, s, e in defs)
    gaps = [(order[i + 1][0], text[order[i][1]:order[i + 1][0]].strip('\n'))
            for i in range(len(order) - 1)]
    gaps = [(at, g) for at, g in gaps if g.strip()]

    def decls(before):
        return ''.join(g + '\n\n' for at, g in gaps if at <= before)
    created = []
    if header:
        guard = re.sub(r'\W', '_', os.path.basename(header)).upper()
        hb = re.sub(r'#include "\.\./', '#include "', body)
        # the functions of the module call each other across the new files: declare them all
        protos = []
        for n, a, e in defs:
            m = re.match(r'(?:/\*.*?\*/\s*)?([^{]*?\))\s*\{', text[a:e], re.S)
            if m and m.group(1).strip() + ';' not in hb:
                protos.append(' '.join(m.group(1).split()) + ';')
        open(os.path.join(B.SRC, header), 'w', encoding='latin-1').write(
            comment + f'#ifndef {guard}\n#define {guard}\n\n' + hb.strip('\n') + '\n\n'
            + '\n'.join(protos) + '\n\n#endif\n')
        created.append(header)
    for r, name in zip(runs, names):
        funcs = '\n'.join(text[span[f['name']][0]:span[f['name']][1]] for f in r)
        rng = f'SC3.EXE 0x{r[0]["addr"]:05X}-0x{r[-1]["next"] - 1:05X}'
        head = f'/* {rng}: ' + ', '.join(f['name'] for f in r) + '. */\n'
        head = '\n   '.join(wrap(head))
        inc = f'#include "{header}"\n\n' if header else re.sub(r'#include "\.\./', '#include "', body)
        extra = '' if header else decls(max(span[f['name']][0] for f in r))
        open(os.path.join(B.SRC, name), 'w', encoding='latin-1').write(head + inc + extra + funcs)
        created.append(name)
    if keep:
        funcs = '\n'.join(text[span[f['name']][0]:span[f['name']][1]] for f in sorted(keep, key=lambda f: span[f['name']][0]))
        inc = f'#include "../{header}"\n\n' if header else re.sub(r'#include "(?!\.\./)(\w+\.h)"', r'#include "../\1"', body)
        head = comment if comment else '/* Drafts. */\n'
        extra = decls(len(text))
        open(os.path.join(B.SRC, wip), 'w', encoding='latin-1').write(head + inc + extra + funcs)
        created.append(wip)
    if os.path.relpath(path, B.SRC) not in created:
        os.remove(path)
    return created


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    path = args[0]
    text, defs, funcs, runs, keep, nxt, group = plan(path)
    describe(funcs, runs, keep, nxt, group)
    if '--write' not in args:
        return
    k = args.index('--write')
    names = []
    for x in args[k + 1:]:
        if x.startswith('--'):
            break
        names.append(x)
    if len(names) != len(runs):
        sys.exit(f'{len(runs)} runs, {len(names)} file names given')
    for n in names:
        if not B.DOS83.match(n):
            sys.exit(f'{n}: not an 8.3 lower-case name')
        if os.path.exists(os.path.join(B.SRC, n)) and os.path.relpath(path, B.SRC) != n:
            sys.exit(f'{n}: already exists in src/ - choose another name')
    header = args[args.index('--header') + 1] if '--header' in args else None
    base = os.path.splitext(os.path.basename(path))[0]
    wip = args[args.index('--wip') + 1] if '--wip' in args else os.path.join('wip', (base[:5] + 'wip')[:8] + '.c')
    created = write(path, text, defs, runs, keep, names, header, wip)
    print('written: ' + ', '.join(created))
    for n in created:
        if n.endswith('.c'):
            p = os.path.join(B.SRC, n)
            obj, msg = T.compile_units({'chk': T.unit_text(p)})['chk']
            if not obj:
                print(f'{n}: does not compile (declarations in the header?)\n{msg}')
                continue
            st = T.status(load_img(), obj)
            print(n + ':\n' + '\n'.join(x for x in st if re.match(r'  [0-9a-f]{6} ', x)))


if __name__ == '__main__':
    main()
