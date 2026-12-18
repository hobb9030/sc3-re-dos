"""Compile one source file and compare it with the original - the edit-compile loop of one module.

    python Tools/rebuild/try.py src/FILE.c [FUNC ...]              status of the functions (all or FUNC)
    python Tools/rebuild/try.py src/FILE.c FUNC --diff [WIDTH] [--exact]   side by side: original | compiled
    python Tools/rebuild/try.py src/FILE.c FUNC --variants V.txt   try whole definitions of FUNC
    python Tools/rebuild/try.py src/FILE.c FUNC --variants V.txt --apply NAME

Only FILE is compiled (src/wip files too), so a try takes seconds instead of the full build.
A variants file holds sections "=== name" followed by a complete definition of FUNC; every
variant replaces the definition in a copy of FILE, all copies are compiled in one DOSBox run,
and each gets its status and the number of differing instructions (0 and "match" = done).
--apply writes the named variant into FILE. The file in src/ is not changed otherwise.

The diff marks with | the lines that differ after numbers and names are masked (--exact: only
branch targets and addresses are masked, so stack offsets and constants count); relocation
targets of the compiled side are shown after ';'.
"""
import difflib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                     # noqa: E402
from find_missed import load_img      # noqa: E402
from omf import parse, functions      # noqa: E402

KEEP = ('e?[abcd]x|[abcd][lh]|e?[sd]i|e?[bs]p|byte|word|dword|ptr')


def unit_text(path):
    text = open(path, encoding='latin-1').read()
    return re.sub(r'#include "\.\./', '#include "', text)      # wip files: headers of src/ are E:\


def definition_span(text, func):
    m = re.search(r'\n[^\n;]*\b' + func + r'\(([^;{}]*?)\)[ \t]*\n(?:[ \t]+(?:[^\n;{}()]+;[ \t]*)+\n)*\{', text)
    if not m:
        sys.exit(f'no definition of {func}')
    start = m.start() + 1
    return start, text.index('\n}\n', start) + 3


def compile_units(units):
    return B.compile_batch(units, B.scratch('try'))


def status(img, obj, only=None):
    ok, pubs, seg, lines, origin = B.check_module(img, obj, True)
    out = []
    keep = True
    for line in lines:
        m = re.match(r'  [0-9a-f]{6} (\S+)', line)
        if m:
            keep = only is None or m.group(1).strip('_') in only
        if keep:
            out.append(line)
    return out


def norm(x):
    x = re.sub(r';.*', '', x)
    x = re.sub(r'\b(?!(?:' + KEEP + r')\b)[a-z_][a-z0-9_]*\b(?=\s*[\]+-]|$)|0x[0-9a-f]+|\b\d+\b', 'N', x)
    while True:
        y = re.sub(r'N\s*[-+*]\s*N', 'N', x)
        if y == x:
            return ' '.join(x.split())
        x = y


def local_target(i, ins, lo, hi):
    """' @k' for a jump to the k-th instruction of the same function (compared by --exact)."""
    if not (i.mnemonic.startswith(('j', 'loop')) and i.op_str.startswith('0x')):
        return ''
    t = int(i.op_str, 16)
    if not lo <= t < hi:
        return ''
    k = next((n for n, x in enumerate(ins) if x.address == t), None)
    return f' @{k}' if k is not None else ' @?'


def listings(img, obj, func):
    """(original lines, compiled lines) of one function."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    mod = parse(open(obj, 'rb').read())[0]
    seg, funcs = functions(mod)
    for name, off, ln in funcs:
        if name.rstrip('_').lstrip('_') == func.strip('_'):
            break
    else:
        sys.exit(f'{func} is not in the object')
    a = B.resolve(img, name)
    mine = []
    mins = list(md.disasm(bytes(seg.data[off:off + ln]), off))
    for i in mins:
        t = f'{i.mnemonic} {i.op_str}' + local_target(i, mins, off, off + ln)
        for fo in range(i.address, i.address + i.size):
            if fo in seg.targets:
                kind, tgt, disp = seg.targets[fo]
                if tgt:
                    t += f'  ;{tgt[1]}{disp:+#x}' if disp else f'  ;{tgt[1]}'
        mine.append(t)
    end = img.ends.get(a, a + ln)
    if end - a > ln + 16:            # the next start is unknown (code of another function follows)
        end = a + ln
    orig = []
    oins = list(md.disasm(img.le.read(a, max(end - a, ln)), a))
    while oins and oins[-1].bytes == b'\0\0':        # wlink's zero fill after the module
        oins.pop()
    for i in oins:
        t = f'{i.mnemonic} {i.op_str}' + local_target(i, oins, a, end)
        for fo in range(i.address, i.address + i.size):
            fx = img.fixups.get(fo)
            if fx:
                t += '  ;' + (img.fnames.get(fx[1]) or img.dnames.get(fx[1]) or '%06x' % fx[1])
                break
        if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x'):
            t2 = int(i.op_str, 16)
            if not a <= t2 < end:
                t += '  ;' + img.fnames.get(t2, 'sub_%06x' % t2)
        orig.append(t)
    return orig, mine


def norm_exact(x):
    """Keep immediates, stack offsets and jumps inside the function (by instruction index);
    mask calls, jumps out of the function and addresses."""
    reloc = ';' in x
    x = re.sub(r';.*', '', x).strip()
    if reloc:                                       # a call/jump to another function
        x = re.sub(r' @\S+$', '', x)
    x = re.sub(r'^(j\w+|loop\w*) 0x[0-9a-f]+ (@\S+)$', r'\1 \2', x)   # inside the function: by index
    x = re.sub(r'^(j\w+|call|loop\w*) 0x[0-9a-f]+$', r'\1 L', x)
    if reloc:                                       # the field holds an address: compare the rest
        x = re.sub(r'0x[0-9a-f]+|\b\d+\b', 'A', x)
        x = re.sub(r'\s*[+-]\s*A(?=\])', '', x)    # [reg + addr] in the original, [reg] in an object
    x = re.sub(r'0x[0-9a-f]{5,}', 'A', x)
    x = re.sub(r'(?<=[\[ ,])0(?=\]|$)', 'A', x)      # a relocated field is 0 in an object
    return ' '.join(x.split())


def diff_lines(orig, mine, width=60, exact=False):
    f = norm_exact if exact else norm
    a, b = [f(x) for x in orig], [f(x) for x in mine]
    out, ndiff = [], 0
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        for k in range(max(i2 - i1, j2 - j1)):
            left = orig[i1 + k] if i1 + k < i2 else ''
            right = mine[j1 + k] if j1 + k < j2 else ''
            mark = ' ' if tag == 'equal' else '|'
            ndiff += mark == '|'
            out.append(f'{left[:width]:<{width}} {mark} {right[:width]}')
    return out, ndiff


def measure(img, obj, func):
    """How far FUNC of a compiled module is from the original, as a sortable tuple:
    (not matching, lines that differ by --exact rules, wrong relocation targets, lines that differ
    by shape). (0, 0, 0, 0) = the function matches; a relocation target out of order (stores to
    two globals swapped) or a swapped stack slot counts, unlike in the plain diff."""
    st = status(img, obj, {func})
    wrong = sum(1 for x in st if re.match(r'      \+0x', x) and 'not checked' not in x)
    o, m = listings(img, obj, func)
    _, exact = diff_lines(o, m, exact=True)
    _, shape = diff_lines(o, m)
    matched = any(x.rstrip().endswith(' match') for x in st)
    return (0 if matched else 1, exact, wrong, shape)


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    path = args.pop(0)
    funcs = [x for x in args if not x.startswith('--') and re.fullmatch(r'\w+', x) and not x.isdigit()]
    base = os.path.splitext(os.path.basename(path))[0]
    img = load_img()
    if '--variants' in args:
        func = funcs[0]
        vf = args[args.index('--variants') + 1]
        parts = re.split(r'^=== (.*)\n', open(vf).read(), flags=re.M)[1:]
        variants = list(zip(parts[::2], parts[1::2]))
        text = open(path, encoding='latin-1').read()
        s, e = definition_span(text, func)
        if '--apply' in args:
            want = args[args.index('--apply') + 1]
            body = dict(variants)[want]
            open(path, 'w', encoding='latin-1').write(text[:s] + body.rstrip('\n') + '\n' + text[e:])
            print(f'{want} written to {path}')
            return
        units = {}
        for k, (name, body) in enumerate(variants):
            t = text[:s] + body.rstrip('\n') + '\n' + text[e:]
            units[f'v{k}'] = re.sub(r'#include "\.\./', '#include "', t)
        res = compile_units(units)
        for k, (name, body) in enumerate(variants):
            obj, msg = res[f'v{k}']
            if not obj:
                print(f'{name:12} compile failed: {msg.splitlines()[0] if msg else "?"}')
                continue
            st = status(img, obj, {func})
            _, ex, wrong, nd = measure(img, obj, func)
            print(f'{name:12} {st[0].split(None, 3)[3] if st else "?":50} differing lines {nd}, '
                  f'exact {ex}, wrong relocations {wrong}')
        return
    obj, msg = compile_units({base: unit_text(path)})[base]
    if msg:
        print(msg)
    if not obj:
        sys.exit(1)
    if '--diff' in args:
        k = args.index('--diff')
        width = int(args[k + 1]) if k + 1 < len(args) and args[k + 1].isdigit() else 60
        for func in funcs:
            o, m = listings(img, obj, func)
            lines, nd = diff_lines(o, m, width, '--exact' in args)
            print(f'== {func}: {nd} differing lines')
            print('\n'.join(lines))
        return
    print('\n'.join(status(img, obj, set(funcs) if funcs else None)))


if __name__ == '__main__':
    main()
