"""Edits of the source around the first difference, tried in batches until the function matches.

    python Tools/rebuild/variants.py src/FILE.c FUNC [--rounds N] [--lines K] [--apply] [-v]

1. FILE is compiled with -d1 (line numbers; the code is the same) and FUNC is compared with the
   original (try.py --exact rules). The first differing instructions of the compiled side are
   mapped to source lines through the LINNUM records.
2. Around the first K (default 3) such lines and in the declarations of FUNC, typical edits are
   generated - the ones that decided the matches so far:
     * operands of a comparison swapped (a < b -> b > a), of + * & | ^ swapped;
     * a cast added to / removed from a constant in a comparison or an assignment:
       (short) (unsigned short) (char) (signed char) (unsigned char) (int);
     * x op= y <-> x = x op y, ++x <-> x++ in a statement;
     * c ? a : b -> !c ? b : a (== and != flipped);
     * if (c) X; else Y; -> if (!c) Y; else X; (one-line bodies);
     * two neighbouring simple statements swapped;
     * a local variable's type changed (int unsigned short "unsigned short" char "signed char"
       "unsigned char"), two declarations swapped, names of one declaration reordered.
3. All edits are compiled in one DOSBox run and scored (differing instructions, then bytes);
   the best one that improves is kept and the search goes on from it (--rounds, default 4).
The source file is changed only with --apply (the best text found); otherwise the best text
is written to build/variants/FUNC.c.
"""
import difflib
import importlib
import itertools
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                     # noqa: E402
from find_missed import load_img      # noqa: E402
from omf import parse, functions, _idx  # noqa: E402

T = importlib.import_module('try')
OUT = os.path.join(B.BUILD, 'variants')
TYPES = ['int', 'unsigned', 'short', 'unsigned short', 'char', 'signed char', 'unsigned char']
CASTS = ['short', 'unsigned short', 'char', 'signed char', 'unsigned char', 'int']
MIRROR = {'<': '>', '>': '<', '<=': '>=', '>=': '<=', '==': '==', '!=': '!='}
OPERAND = r'(?:\(\w[\w ]*\)\s*)?[\w\.\[\]>\-]+?(?:\[[^\]]*\])*'


# ------------------------------------------------------------------ compile and score

def linnums(obj):
    """[(offset in the code segment, line)] from the LINNUM records of an object."""
    data = open(obj, 'rb').read()
    pos, out = 0, []
    while pos + 3 <= len(data):
        typ = data[pos]
        ln = struct.unpack_from('<H', data, pos + 1)[0]
        body = data[pos + 3:pos + 3 + ln - 1]
        if typ in (0x94, 0x95):
            p = 0
            _, p = _idx(body, p)
            _, p = _idx(body, p)
            step = 6 if typ == 0x95 else 4
            while p + step <= len(body):
                line = struct.unpack_from('<H', body, p)[0]
                off = struct.unpack_from('<I' if typ == 0x95 else '<H', body, p + 2)[0]
                out.append((off, line))
                p += step
        pos += 3 + ln
    return sorted(out)


def with_d1(text):
    m = re.match(r'\s*/\*\s*wcc386:(.*)\*/', text)
    if m:
        return text[:m.start(1)] + ' ' + m.group(1).strip() + ' -d1 ' + text[m.end(1):], 0
    return f'/* wcc386: {B.CFLAGS} -d1 */\n' + text, 1


def score(img, obj, func):
    """(differing lines, differing bytes, [compiled offsets of the first differing instructions])."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    orig, mine = T.listings(img, obj, func)
    a = [T.norm_exact(x) for x in orig]
    b = [T.norm_exact(x) for x in mine]
    nd, offs = 0, []
    mod = parse(open(obj, 'rb').read())[0]
    seg, funcs = functions(mod)
    for name, off, ln in funcs:
        if name.strip('_') == func:
            break
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    ins = list(md.disasm(bytes(seg.data[off:off + ln]), off))
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag != 'equal':
            nd += max(i2 - i1, j2 - j1)
            for j in range(j1, j2 if j2 > j1 else j1 + 1):
                if j < len(ins):
                    offs.append(ins[j].address)
    st = T.status(img, obj, [func])
    m = re.search(r'(\d+) bytes differ', ' '.join(st))
    nb = 0 if any(x.endswith('match') for x in st) else int(m.group(1)) if m else 10 ** 6
    return nd, nb, offs


def lines_of(offs, lnum, shift, k):
    out = []
    for o in offs:
        cand = [ln for off, ln in lnum if off <= o]
        if cand:
            line = cand[-1] - shift
            if line not in out:
                out.append(line)
        if len(out) >= k:
            break
    return out


# ------------------------------------------------------------------ edits

def body_span(text, func):
    s, e = T.definition_span(text, func)
    return s, e


def line_edits(line):
    """Variants of one source line."""
    out = []
    # comparisons: swap operands
    for m in re.finditer(r'(' + OPERAND + r')\s*(<=|>=|==|!=|<|>)\s*(' + OPERAND + r')(?=\s*(?:\)|&&|\|\||\?|;|,))', line):
        a, op, b = m.group(1), m.group(2), m.group(3)
        if op in ('<', '>') and ('->' in a + b):
            pass
        out.append(line[:m.start()] + f'{b} {MIRROR[op]} {a}' + line[m.end():])
    # casts on constants after a comparison or an assignment
    for m in re.finditer(r'(==|!=|<=|>=|<|>|=)\s*(\((?:unsigned |signed )?(?:short|char|int)\)\s*)?(-?(?:0x[0-9A-Fa-f]+|\d+)u?)\b', line):
        pre = line[:m.start(2) if m.group(2) else m.start(3)]
        post = line[m.end(3):]
        if m.group(1) == '=' and re.search(r'[=!<>]$', pre[:m.start(1)].rstrip()):
            continue
        for c in CASTS:
            if m.group(2) and m.group(2).strip() == f'({c})':
                continue
            out.append(pre + f'({c}){m.group(3)}' + post)
        if m.group(2):
            out.append(pre + m.group(3) + post)
    # compound assignments
    m = re.match(r'(\s*)([\w\.\[\]>\-]+)\s*([+\-*|&^]|<<|>>)=\s*(.+);', line)
    if m:
        out.append(f'{m.group(1)}{m.group(2)} = {m.group(2)} {m.group(3)} {m.group(4)};')
    m = re.match(r'(\s*)([\w\.\[\]>\-]+)\s*=\s*\2\s*([+\-*|&^]|<<|>>)\s*(.+);', line)
    if m:
        out.append(f'{m.group(1)}{m.group(2)} {m.group(3)}= {m.group(4)};')
    m = re.match(r'(\s*)([\w\.\[\]>\-]+)(\+\+|--);', line)
    if m:
        out.append(f'{m.group(1)}{m.group(3)}{m.group(2)};')
    m = re.match(r'(\s*)(\+\+|--)([\w\.\[\]>\-]+);', line)
    if m:
        out.append(f'{m.group(1)}{m.group(3)}{m.group(2)};')
    # ?: with == / !=
    m = re.search(r'([^?:(,=]+?)\s*(==|!=)\s*([^?:]+?)\s*\?\s*([^:?]+?)\s*:\s*([^;,)]+)', line)
    if m:
        flip = '!=' if m.group(2) == '==' else '=='
        out.append(line[:m.start()] + f'{m.group(1).strip()} {flip} {m.group(3).strip()} ? {m.group(5).strip()} : '
                   f'{m.group(4).strip()}' + line[m.end():])
    # commutative + * & | ^ on simple operands
    for m in re.finditer(r'\b(\w[\w\.\[\]]*)\s*([+*&|^])\s*(\w[\w\.\[\]]*)\b', line):
        if m.group(2) in '+*&|^':
            out.append(line[:m.start()] + f'{m.group(3)} {m.group(2)} {m.group(1)}' + line[m.end():])
    return [x for x in dict.fromkeys(out) if x != line]


def negate(cond):
    m = re.fullmatch(r'(.+?)\s*(==|!=|<=|>=|<|>)\s*(.+)', cond)
    if m and '&&' not in cond and '||' not in cond:
        inv = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}[m.group(2)]
        return f'{m.group(1)} {inv} {m.group(3)}'
    if cond.startswith('!') and re.fullmatch(r'![\w\.\[\]>\-]+', cond):
        return cond[1:]
    return f'!({cond})'


def block_edits(lines, k):
    """Variants touching neighbouring lines: statement swaps, if/else exchange."""
    out = []
    simple = re.compile(r'\s*[^{}\s][^{}]*;\s*$')
    for j in (k - 1, k):
        if 0 <= j and j + 1 < len(lines) and simple.match(lines[j]) and simple.match(lines[j + 1]) \
                and not re.match(r'\s*(return|break|continue|goto)\b', lines[j]) \
                and not re.match(r'\s*(if|else|for|while)\b', lines[j]):
            new = lines[:]
            new[j], new[j + 1] = new[j + 1], new[j]
            out.append(new)
    # if (c)\n  X;\nelse\n  Y;
    for j in range(max(0, k - 3), min(len(lines) - 3, k + 1)):
        m = re.match(r'(\s*)if \((.*)\)\s*$', lines[j])
        if m and lines[j + 2].strip() == 'else' and simple.match(lines[j + 1]) and simple.match(lines[j + 3]):
            new = lines[:]
            new[j] = f'{m.group(1)}if ({negate(m.group(2))})'
            new[j + 1], new[j + 3] = lines[j + 3], lines[j + 1]
            out.append(new)
    return out


DECL = re.compile(r'^(\s+)((?:unsigned |signed )?(?:int|short|char|long|unsigned|signed))\s+([\w, ]+);\s*$')


def decl_edits(lines):
    """Variants of the declarations at the top of a function body."""
    out = []
    decl = [j for j, l in enumerate(lines) if DECL.match(l)]
    for j in decl:
        m = DECL.match(lines[j])
        ind, typ, names = m.group(1), m.group(2), [x.strip() for x in m.group(3).split(',')]
        # change the type of one variable
        for n in names:
            for t in TYPES:
                if t == typ:
                    continue
                rest = [x for x in names if x != n]
                new = lines[:]
                new[j] = (f'{ind}{typ} {", ".join(rest)};\n' if rest else '') + f'{ind}{t} {n};'
                out.append(new)
        # reorder the names
        if 1 < len(names) <= 4:
            for p in itertools.permutations(names):
                if list(p) != names:
                    new = lines[:]
                    new[j] = f'{ind}{typ} {", ".join(p)};'
                    out.append(new)
    for a, b in zip(decl, decl[1:]):
        if b == a + 1:
            new = lines[:]
            new[a], new[b] = new[b], new[a]
            out.append(new)
    return out


CLASS_TYPE = {'s8': 'signed char', 'u8': 'unsigned char', '8': 'char', 's16': 'short',
              'u16': 'unsigned short', '16': 'short', '32': 'int'}
_INFER = None


def infer():
    global _INFER
    if _INFER is None:
        P = importlib.import_module('protos_infer')
        prog = P.Prog()
        res, argc, body, nsite = P.infer(prog)
        _INFER = (P, prog, res, argc, body, nsite)
    return _INFER


def proto_edits(text, func):
    """Prototypes of the callees of FUNC (declared in the file) set to what protos_infer.py reads
    off the original: the result, and arguments passed sign- or zero-extended."""
    P, prog, res, argc, body, nsite = infer()
    s, e = body_span(text, func)
    used = set(re.findall(r'\b(\w+)\s*\(', text[s:e]))
    out = []
    for m in re.finditer(r'^([A-Za-z_][\w \t\*]*?[\s\*])(\w+)\s*\(([^;{}]*)\);', text[:s], re.M):
        ret, name, params = m.group(1).strip(), m.group(2), m.group(3)
        if name not in used or name == func:
            continue
        a = prog.byname.get(name)
        if a is None or a not in nsite:
            continue
        c, _ = P.verdict_result(res[a], body.get(a, P.Counter()))
        new_ret = ret
        if c and c != '-' and not P.compatible(P.c_class(ret), c) and '*' not in ret:
            new_ret = CLASS_TYPE[c]
        ps = [] if params.strip() in ('', 'void') else [x.strip() for x in params.split(',')]
        new_ps = []
        for k, p in enumerate(ps):
            inf = P.majority(argc[a][P.ARGS[k]], min_n=2, share=0.8) if k < 4 else None
            if inf and inf != '32' and '*' not in p and p != '...' and not P.compatible(P.c_class(P.param_type(p)), inf):
                nm = re.search(r'(\w+)$', p).group(1) if ' ' in p else ''
                new_ps.append(f'{CLASS_TYPE[inf]} {nm}'.strip())
            else:
                new_ps.append(p)
        if new_ret != ret or new_ps != ps:
            decl = f'{new_ret} {name}({", ".join(new_ps) if new_ps else "void"});'
            out.append(text[:m.start()] + decl + text[m.end():])
            if new_ret != ret and new_ps != ps:
                out.append(text[:m.start()] + f'{new_ret} {name}({params});' + text[m.end():])
    return out


def variants(text, func, targets):
    s, e = body_span(text, func)
    head = text[:s]
    lines = text[s:e].split('\n')
    first = head.count('\n') + 1                 # source line of lines[0]
    out = []
    for t in targets:
        k = t - first
        if not 0 <= k < len(lines):
            continue
        for v in line_edits(lines[k]):
            new = lines[:]
            new[k] = v
            out.append(new)
        out += block_edits(lines, k)
    out += decl_edits(lines)
    texts = []
    seen = set()
    for new in out:
        body = '\n'.join(new)
        if body not in seen:
            seen.add(body)
            texts.append(head + body + text[e:])
    if '--no-protos' not in sys.argv:
        texts += proto_edits(text, func)
    return texts


# ------------------------------------------------------------------ search

def evaluate(img, texts, func, batch=40):
    """[(score, text, obj)] for every text (compiled with -d1)."""
    res = []
    for k in range(0, len(texts), batch):
        units = {}
        for j, t in enumerate(texts[k:k + batch]):
            units[f'v{k + j:05d}'[-8:]] = with_d1(T.unit_text_of(t) if hasattr(T, 'unit_text_of') else
                                                re.sub(r'#include "\.\./', '#include "', t))[0]
        objs = B.compile_batch(units, B.scratch('variants'))
        for j, t in enumerate(texts[k:k + batch]):
            obj, msg = objs[f'v{k + j:05d}'[-8:]]
            if not obj:
                continue
            try:
                sc = score(img, obj, func)
            except SystemExit:
                continue
            keep = os.path.join(OUT, f'best{len(res):05d}.obj')
            res.append((sc, t))
    return res


def main():
    args = sys.argv[1:]
    if len(args) < 2:
        sys.exit(__doc__)
    path, func = args[0], args[1]
    rounds = int(args[args.index('--rounds') + 1]) if '--rounds' in args else 4
    nlines = int(args[args.index('--lines') + 1]) if '--lines' in args else 3
    verbose = '-v' in args
    os.makedirs(OUT, exist_ok=True)
    img = load_img()
    text = open(path, encoding='latin-1').read()
    unit, shift = with_d1(re.sub(r'#include "\.\./', '#include "', text))
    obj, msg = B.compile_batch({'base': unit}, B.scratch('variants'))['base']
    if not obj:
        sys.exit(f'{path} does not compile:\n{msg}')
    best = score(img, obj, func)
    lnum = linnums(obj)
    print(f'start: {best[0]} differing instructions, {best[1]} bytes')
    cur = text
    for r in range(rounds):
        if best[0] == 0 and best[1] == 0:
            break
        targets = lines_of(best[2], lnum, shift, nlines)
        cand = variants(cur, func, targets)
        print(f'round {r + 1}: lines {targets}, {len(cand)} variants')
        if not cand:
            break
        res = evaluate(img, cand, func)
        if not res:
            break
        res.sort(key=lambda x: (x[0][0] + (1000 if x[0][1] > best[1] else 0), x[0][1]))
        (nd, nb, offs), t = res[0]
        if verbose:
            for (a, b, _), _t in res[:5]:
                print(f'   {a} lines, {b} bytes')
        if (nd, nb) >= (best[0], best[1]) or nb > best[1]:
            print(f'  no improvement (best {nd} lines, {nb} bytes)')
            break
        print(f'  {nd} differing instructions, {nb} bytes')
        for l in difflib.unified_diff(cur.split('\n'), t.split('\n'), lineterm='', n=0):
            if l.startswith(('+', '-')) and not l.startswith(('+++', '---')):
                print('    ' + l)
        cur, best = t, (nd, nb, offs)
        unit, shift = with_d1(re.sub(r'#include "\.\./', '#include "', cur))
        obj, _ = B.compile_batch({'base': unit}, B.scratch('variants'))['base']
        lnum = linnums(obj)
    if cur != text:
        if '--apply' in args:
            open(path, 'w', encoding='latin-1').write(cur)
            print(f'written to {path}')
        else:
            out = os.path.join(OUT, f'{func}.c')
            open(out, 'w', encoding='latin-1').write(cur)
            print(f'best text: {out} (--apply to write it)')
    print('match' if best[0] == 0 and best[1] == 0 else f'final: {best[0]} differing instructions, {best[1]} bytes')


if __name__ == '__main__':
    main()
