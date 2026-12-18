"""Search for a source of one function that compiles to the original bytes (like decomp-permuter).

    python Tools/rebuild/permute.py src/FILE.c FUNCTION [--rounds 8] [--batch 48] [--seed 1] [--equiv 40]
    python Tools/rebuild/permute.py src/wip/FILE.c FUNCTION ...   (#include "../x.h" works)

Only the body of FUNCTION is changed, at the token level, by semantics-preserving rewrites
that change what Watcom 10.0a does with registers and instruction order:
  * swap the operands of + * & | ^ == != ;
  * x = a OP b;  <->  x = a; x OP= b;
  * swap two adjacent declarations without initialisers (or with constant ones);
  * x++; <-> ++x; <-> x += 1;   x--; likewise;
  * a < b <-> b > a (and <=, >=);
  * int <-> unsigned <-> long for a local; a block declaration moved to the top;
  * swap two adjacent statements that share no variable (p++; n--; <-> n--; p++;);
  * swap two adjacent statements that only read each other's variables (no calls);
  * a = E; b = E;  <->  a = b = E;
  * a constant operand of & | ^ == != < > ... becomes (short)N, (unsigned short)N, (char)N,
    N u, or ~M for a mask with one cleared bit;
  * if (c) {A} else {B}  ->  if (!(c)) {B} else {A};
  * for (a; b; c) {...}  ->  a; while (b) {... c;}  (no continue in the body);
  * the type of a local: int, unsigned, long, short, unsigned short, char, signed char;
  * reorder the cases of a switch that end with break;
  * (int) around a call or a variable in a condition.
Rewrites need not keep the meaning: a variant that compiles to the original bytes is the proof;
a better-scoring variant that does not match is first run against the original with equiv.py
(--equiv RUNS, 0 = off) and dropped when it behaves differently (the constant rewrites can change
a mask), so the best source written is a fair draft. A variant is scored by the distance between its instruction sequences and the original's: by shape
(all numbers replaced) and in full (stack offsets and immediates kept, addresses and jump
targets ignored), so a size change does not hide progress and swapped stack slots count;
0 = the same
bytes outside fixup fields and the same relocation targets (two stores of one constant to
different globals differ only in their targets). The best ones survive (beam search). Byte-identical output
is the proof: whatever variant matches is correct. The best source is written to
build/permute/<function>.c; the file in src/ is not touched.
"""
import os
import random
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                       # noqa: E402
from delink import Image                # noqa: E402
from omf import parse, functions        # noqa: E402

TOKEN = re.compile(r'''
    (?P<ws>\s+|/\*.*?\*/|//[^\n]*)
  | (?P<pp>^\#(?:\\\n|[^\n])*)
  | (?P<str>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')
  | (?P<num>0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*)
  | (?P<id>[A-Za-z_]\w*)
  | (?P<op>>>=|<<=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|[-+*/%&|^~!<>=?:;,.(){}\[\]])
''', re.S | re.M | re.X)

PREC = {'*': 13, '/': 13, '%': 13, '+': 12, '-': 12, '<<': 11, '>>': 11, '<': 10, '>': 10, '<=': 10,
        '>=': 10, '==': 9, '!=': 9, '&': 8, '^': 7, '|': 6, '&&': 5, '||': 4}
COMMUTE = {'+', '*', '&', '|', '^', '==', '!='}
FLIP = {'<': '>', '>': '<', '<=': '>=', '>=': '<='}
STOP = {';', ',', '(', '{', '}', '?', ':', '=', 'return', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=',
        '<<=', '>>=', 'case'}
TYPES = {'int', 'unsigned', 'signed', 'char', 'short', 'long', 'struct', 'register', 'const', 'volatile'}


def tokenize(text):
    """[(kind, text, leading whitespace)] — the source is rebuilt exactly by join()."""
    out, ws, pos = [], '', 0
    while pos < len(text):
        m = TOKEN.match(text, pos)
        if not m:
            raise SystemExit(f'cannot tokenize at {text[pos:pos + 20]!r}')
        pos = m.end()
        if m.lastgroup == 'ws':
            ws += m.group()
        else:
            out.append([m.lastgroup, m.group(), ws])
            ws = ''
    out.append(['eof', '', ws])
    return out


def join(toks):
    return ''.join(ws + t for _, t, ws in toks)


def body_range(toks, func):
    depth = 0
    for i, (k, t, _) in enumerate(toks):
        if t == '{':
            depth += 1
        elif t == '}':
            depth -= 1
        elif depth == 0 and t == func and toks[i + 1][1] == '(':
            j = i + 1
            while toks[j][1] != '{':
                if toks[j][1] == ';':
                    break
                j += 1
            if toks[j][1] != '{':
                continue
            d = 0
            for e in range(j, len(toks)):
                d += toks[e][1] == '{'
                d -= toks[e][1] == '}'
                if d == 0:
                    return j + 1, e
    raise SystemExit(f'function {func} not found')


def is_binary(toks, i):
    p = toks[i - 1]
    return p[0] in ('id', 'num', 'str') and p[1] not in STOP and p[1] not in TYPES or p[1] in (')', ']', '++', '--')


def operand(toks, i, step, prec, lo, hi):
    """Span of the operand of the binary operator at i, scanning left (step -1) or right (+1)."""
    j = i + step
    depth = 0
    last = i
    while lo <= j < hi:
        t = toks[j][1]
        if t in ('(', '['):
            if step < 0 and depth == 0:
                break
            depth += 1 if step > 0 else -1
        elif t in (')', ']'):
            if step > 0 and depth == 0:
                break
            depth += -1 if step > 0 else 1
        elif depth == 0:
            if t in STOP or t in ('}', '{'):
                break
            if t in PREC and is_binary(toks, j) and PREC[t] <= prec:
                break
        last = j
        j += step
    return (last, i) if step < 0 else (i + 1, last + 1)


def m_commute(toks, lo, hi, rnd):
    cand = [i for i in range(lo, hi) if toks[i][1] in COMMUTE | set(FLIP) and is_binary(toks, i)]
    if not cand:
        return None
    i = rnd.choice(cand)
    op = toks[i][1]
    a0, a1 = operand(toks, i, -1, PREC[op], lo, hi)
    b0, b1 = operand(toks, i, +1, PREC[op], lo, hi)
    if a0 >= a1 or b0 >= b1:
        return None
    left, right = toks[a0:a1], toks[b0:b1]
    ws_l, ws_r = left[0][2], right[0][2]
    left = [t[:] for t in left]
    right = [t[:] for t in right]
    right[0][2], left[0][2] = ws_l, ws_r
    mid = [toks[i][:]]
    if op in FLIP:
        mid[0][1] = FLIP[op]
    return toks[:a0] + right + mid + left + toks[b1:]


def statements(toks, lo, hi):
    """Simple statements of the body (any nesting): (start, index of ';')."""
    out, s, par = [], lo, []
    for i in range(lo, hi):
        t = toks[i][1]
        if t == '(':
            par.append(toks[i - 1][1])
        elif t == ')':
            kw = par.pop() if par else ''
            if not par and kw in ('if', 'while', 'for', 'switch'):
                s = i + 1
        elif par:
            continue
        elif t in ('{', '}', 'else'):
            s = i + 1
        elif t == ':' and (toks[s][1] in ('case', 'default')):
            s = i + 1
        elif t == ';':
            out.append((s, i))
            s = i + 1
    return out


def m_split(toks, lo, hi, rnd):
    """x = a OP b;  ->  x = a; x OP= b;   and back."""
    sts = statements(toks, lo, hi)
    rnd.shuffle(sts)
    for s, e in sts:
        seg = toks[s:e]
        if len(seg) >= 5 and seg[0][0] == 'id' and seg[1][1] == '=':
            if any(x[1] in ('==', '!=', '<', '>', '<=', '>=', '&&', '||', '?', ',') for x in seg[2:]):
                continue
            depth, top = 0, []
            for k in range(2, len(seg)):
                t = seg[k][1]
                depth += t in ('(', '[')
                depth -= t in (')', ']')
                if depth == 0 and t in ('+', '-', '|', '&', '^') and is_binary(seg, k):
                    top.append(k)
            if not top:
                continue
            low = min(PREC[seg[k][1]] for k in top)
            top = [k for k in top if PREC[seg[k][1]] == low]
            last = top[-1]
            ok = [k for k in top if seg[k][1] != '-' and all(seg[j][1] != '-' for j in top if j > k)] + [last]
            k = rnd.choice(ok)
            x = seg[0][1]
            new = seg[:k] + [['op', ';', '']] + [['id', x, ' ']] + [['op', seg[k][1] + '=', ' ']] + \
                [[t[0], t[1], t[2]] for t in seg[k + 1:]]
            new[k + 3][2] = ' '
            return toks[:s] + new + toks[e:]
        if len(seg) >= 3 and seg[0][0] == 'id' and seg[1][1] in ('+=', '|=', '&=', '^=', '-='):
            # merge with the previous "x = ...;"
            prev = [p for p in statements(toks, lo, hi) if p[1] == s - 1]
            if prev:
                ps, pe = prev[0]
                ptoks = toks[ps:pe]
                if len(ptoks) >= 3 and ptoks[0][1] == seg[0][1] and ptoks[1][1] == '=':
                    op = seg[1][1][:-1]
                    new = ptoks + [['op', op, ' ']] + [[t[0], t[1], t[2]] for t in seg[2:]]
                    new[len(ptoks) + 1][2] = ' '
                    return toks[:ps] + new + toks[e:]
    return None


def m_incdec(toks, lo, hi, rnd):
    sts = statements(toks, lo, hi)
    rnd.shuffle(sts)
    for s, e in sts:
        seg = [t[1] for t in toks[s:e]]
        ws = toks[s][2]
        if len(seg) == 2 and seg[1] in ('++', '--') and toks[s][0] == 'id':
            alt = rnd.choice([[seg[1], seg[0]], [seg[0], seg[1][0] + '=', '1']])
        elif len(seg) == 2 and seg[0] in ('++', '--') and toks[s + 1][0] == 'id':
            alt = [seg[1], seg[0][0] + '=', '1']
        elif len(seg) == 3 and seg[1] in ('+=', '-=') and seg[2] == '1':
            alt = [seg[0], seg[1][0] * 2]
        else:
            continue
        new = [['x', t, ws if k == 0 else (' ' if t not in ('++', '--') else '')] for k, t in enumerate(alt)]
        return toks[:s] + new + toks[e:]
    return None


def m_decls(toks, lo, hi, rnd):
    sts = statements(toks, lo, hi)
    decl = [(s, e) for s, e in sts if toks[s][1] in TYPES and
            ('=' not in [t[1] for t in toks[s:e]] or all(t[0] in ('num', 'op', 'id') and t[1] != '(' for t in toks[s:e]))]
    pairs = [(a, b) for a, b in zip(decl, decl[1:]) if a[1] + 1 == b[0]]
    if not pairs:
        return None
    (s1, e1), (s2, e2) = rnd.choice(pairs)
    a, b = [t[:] for t in toks[s1:e1 + 1]], [t[:] for t in toks[s2:e2 + 1]]
    a[0][2], b[0][2] = b[0][2], a[0][2]
    return toks[:s1] + b + a + toks[e2 + 1:]


def m_type(toks, lo, hi, rnd):
    """int <-> unsigned <-> long for a local declaration (32-bit: same size, other code)."""
    cand = [i for i in range(lo, hi) if toks[i][1] in ('int', 'unsigned', 'long') and toks[i - 1][1] in (';', '{', '}')
            and toks[i + 1][0] == 'id']
    if not cand:
        return None
    i = rnd.choice(cand)
    t = [x[:] for x in toks]
    t[i][1] = rnd.choice([x for x in ('int', 'unsigned', 'long') if x != toks[i][1]])
    return t


def m_hoist(toks, lo, hi, rnd):
    """{ int k = e; ... }  ->  int k; at the start of the function, k = e; in place."""
    depth = 0
    cand = []
    for i in range(lo, hi):
        t = toks[i][1]
        depth += t == '{'
        depth -= t == '}'
        if depth > 0 and t in ('int', 'unsigned', 'long') and toks[i - 1][1] in ('{', ';') \
                and toks[i + 1][0] == 'id' and toks[i + 2][1] == '=':
            cand.append(i)
    if not cand:
        return None
    i = rnd.choice(cand)
    typ, name = toks[i][1], toks[i + 1][1]
    t = [x[:] for x in toks]
    t[i + 1][2] = t[i][2]
    del t[i]
    return t[:lo] + [['id', typ, '\n    '], ['id', name, ' '], ['op', ';', '']] + t[lo:]


def m_swap(toks, lo, hi, rnd):
    """Swap two adjacent simple statements that share no identifier and call nothing."""
    sts = statements(toks, lo, hi)
    pairs = []
    for (s1, e1), (s2, e2) in zip(sts, sts[1:]):
        if e1 + 1 != s2:
            continue
        a, b = toks[s1:e1], toks[s2:e2]
        if not a or not b or a[0][1] in TYPES | {'return', 'break', 'continue', 'goto'} \
                or b[0][1] in TYPES | {'return', 'break', 'continue', 'goto'}:
            continue
        ida = {t[1] for t in a if t[0] == 'id'}
        idb = {t[1] for t in b if t[0] == 'id'}
        if ida & idb or any(t[1] == '(' and k and a[k - 1][0] == 'id' for k, t in enumerate(a)) \
                or any(t[1] == '(' and k and b[k - 1][0] == 'id' for k, t in enumerate(b)):
            continue
        pairs.append((s1, e1, s2, e2))
    if not pairs:
        return None
    s1, e1, s2, e2 = rnd.choice(pairs)
    a, b = [t[:] for t in toks[s1:e1 + 1]], [t[:] for t in toks[s2:e2 + 1]]
    a[0][2], b[0][2] = b[0][2], a[0][2]
    return toks[:s1] + b + a + toks[e2 + 1:]


ASSIGN_OPS = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}


def rw_sets(seg):
    """(written names, read names, has call, writes through a pointer) of a simple statement."""
    ids = [t[1] for t in seg if t[0] == 'id']
    call = any(t[1] == '(' and k and seg[k - 1][0] == 'id' and seg[k - 1][1] not in TYPES
               for k, t in enumerate(seg))
    w, ptr = set(), False
    for k, t in enumerate(seg):
        if t[1] in ASSIGN_OPS:
            lhs = seg[:k]
            if lhs and lhs[0][1] == '*':
                ptr = True
            for x in lhs:
                if x[0] == 'id':
                    w.add(x[1])
                    break
        if t[1] in ('++', '--'):
            nb = [x for x in (seg[k - 1] if k else None, seg[k + 1] if k + 1 < len(seg) else None) if x and x[0] == 'id']
            if nb:
                w.add(nb[0][1])
    return w, set(ids), call, ptr


def m_swap_dep(toks, lo, hi, rnd):
    """Swap two adjacent simple statements when neither writes what the other uses."""
    sts = statements(toks, lo, hi)
    pairs = []
    stop = TYPES | {'return', 'break', 'continue', 'goto', 'case', 'default'}
    for (s1, e1), (s2, e2) in zip(sts, sts[1:]):
        if e1 + 1 != s2:
            continue
        a, b = toks[s1:e1], toks[s2:e2]
        if not a or not b or a[0][1] in stop or b[0][1] in stop:
            continue
        wa, ra, ca, pa = rw_sets(a)
        wb, rb, cb, pb = rw_sets(b)
        if ca or cb or (pa and pb) or wa & rb or wb & ra:
            continue
        pairs.append((s1, e1, s2, e2))
    if not pairs:
        return None
    s1, e1, s2, e2 = rnd.choice(pairs)
    a, b = [t[:] for t in toks[s1:e1 + 1]], [t[:] for t in toks[s2:e2 + 1]]
    a[0][2], b[0][2] = b[0][2], a[0][2]
    return toks[:s1] + b + a + toks[e2 + 1:]


def m_chain(toks, lo, hi, rnd):
    """a = E; b = E;  ->  a = b = E;  (E without calls), and a = b = E; -> b = E; a = b;"""
    sts = statements(toks, lo, hi)
    cand = []
    for (s1, e1), (s2, e2) in zip(sts, sts[1:]):
        a, b = toks[s1:e1], toks[s2:e2]
        if e1 + 1 == s2 and len(a) >= 3 and len(b) >= 3 and a[1][1] == '=' and b[1][1] == '=' \
                and a[0][0] == 'id' and b[0][0] == 'id' and [t[1] for t in a[2:]] == [t[1] for t in b[2:]] \
                and '(' not in [t[1] for t in a[2:]]:
            cand.append((s1, e1, s2, e2))
    if cand:
        s1, e1, s2, e2 = rnd.choice(cand)
        a = toks[s1:e1]
        first, second = (a, toks[s2:e2]) if rnd.random() < 0.5 else (toks[s2:e2], a)
        new = [first[0][:], ['op', '=', ' '], [second[0][0], second[0][1], ' ']] + [t[:] for t in toks[s2 + 1:e2]]
        new[0][2] = toks[s1][2]
        return toks[:s1] + new + toks[e2:]
    for s, e in sts:
        seg = toks[s:e]
        if len(seg) >= 5 and seg[0][0] == 'id' and seg[1][1] == '=' and seg[2][0] == 'id' and seg[3][1] == '=':
            ws = seg[0][2]
            first = [[seg[2][0], seg[2][1], ws]] + [t[:] for t in seg[3:]] + [['op', ';', '']]
            second = [[seg[0][0], seg[0][1], ws], ['op', '=', ' '], ['id', seg[2][1], ' ']]
            return toks[:s] + first + second + toks[e:]
    return None


CMP_OPS = {'&', '|', '^', '==', '!=', '<', '>', '<=', '>=', '&=', '|=', '^='}


def m_const(toks, lo, hi, rnd):
    """A constant operand of a bitwise or comparison operator in another type or form."""
    cand = [i for i in range(lo + 1, hi) if toks[i][0] == 'num' and toks[i - 1][1] in CMP_OPS]
    if not cand:
        return None
    i = rnd.choice(cand)
    num = toks[i][1]
    try:
        v = int(num.rstrip('uUlL'), 0)
    except ValueError:
        return None
    forms = ['(short)' + num, '(unsigned short)' + num, '(char)' + num, '(unsigned char)' + num,
             num.rstrip('uUlL') + 'u', '(int)' + num]
    if toks[i - 1][1] in ('&', '&=') and 0 < v < 0x10000:
        for bits in (0xFF, 0xFFFF):
            inv = bits & ~v
            if inv and inv & (inv - 1) == 0:
                forms.append('~%#x' % inv)
    form = rnd.choice(forms)
    t = [x[:] for x in toks]
    t[i:i + 1] = [[k, x, t[i][2] if n == 0 else ''] for n, (k, x) in
                  enumerate((m.lastgroup, m.group()) for m in TOKEN.finditer(form) if m.lastgroup != 'ws')]
    return t


def block_end(toks, i):
    """toks[i] == '{' -> index of the matching '}'."""
    d = 0
    for j in range(i, len(toks)):
        d += toks[j][1] == '{'
        d -= toks[j][1] == '}'
        if d == 0:
            return j
    return None


def paren_end(toks, i):
    d = 0
    for j in range(i, len(toks)):
        d += toks[j][1] == '('
        d -= toks[j][1] == ')'
        if d == 0:
            return j
    return None


def m_ifswap(toks, lo, hi, rnd):
    """if (c) {A} else {B}  ->  if (!(c)) {B} else {A}"""
    cand = []
    for i in range(lo, hi):
        if toks[i][1] == 'if' and toks[i + 1][1] == '(':
            pe = paren_end(toks, i + 1)
            if pe and toks[pe + 1][1] == '{':
                be = block_end(toks, pe + 1)
                if be and toks[be + 1][1] == 'else' and toks[be + 2][1] == '{':
                    ee = block_end(toks, be + 2)
                    if ee:
                        cand.append((i, pe, be, ee))
    if not cand:
        return None
    i, pe, be, ee = rnd.choice(cand)
    cond = [t[:] for t in toks[i + 2:pe]]
    a = [t[:] for t in toks[pe + 2:be]]
    b = [t[:] for t in toks[be + 3:ee]]
    neg = [['op', '!', ''], ['op', '(', '']] + cond + [['op', ')', '']]
    if cond:
        cond[0][2] = ''
    return toks[:i + 2] + neg + toks[pe:pe + 2] + b + [toks[be]] + toks[be + 1:be + 3] + a + toks[ee:]


def m_forwhile(toks, lo, hi, rnd):
    """for (a; b; c) {body}  ->  a; while (b) {body c;}"""
    cand = []
    for i in range(lo, hi):
        if toks[i][1] == 'for' and toks[i + 1][1] == '(':
            pe = paren_end(toks, i + 1)
            if pe and toks[pe + 1][1] == '{':
                be = block_end(toks, pe + 1)
                if be and 'continue' not in [t[1] for t in toks[pe + 1:be]]:
                    semis = [j for j in range(i + 2, pe) if toks[j][1] == ';']
                    if len(semis) == 2 and semis[0] > i + 2 and semis[1] + 1 < pe:
                        cand.append((i, pe, be, semis))
    if not cand:
        return None
    i, pe, be, (s1, s2) = rnd.choice(cand)
    ws = toks[i][2]
    init = [t[:] for t in toks[i + 2:s1]]
    init[0][2] = ws
    cond = [t[:] for t in toks[s1 + 1:s2]]
    step = [t[:] for t in toks[s2 + 1:pe]]
    step[0][2] = ws + '    '
    body = [t[:] for t in toks[pe + 2:be]]
    return toks[:i] + init + [['op', ';', '']] + [['id', 'while', ws], ['op', '(', ' ']] + cond + \
        [['op', ')', ''], ['op', '{', ' ']] + body + step + [['op', ';', '']] + toks[be:]


LOCAL_TYPES = [['int'], ['unsigned'], ['long'], ['short'], ['unsigned', 'short'], ['char'],
               ['signed', 'char'], ['unsigned', 'char']]


def m_localtype(toks, lo, hi, rnd):
    """Change the type of a scalar local declaration."""
    cand = []
    for i in range(lo, hi):
        if toks[i - 1][1] in (';', '{', '}') and toks[i][1] in ('int', 'unsigned', 'long', 'short', 'char', 'signed'):
            j = i
            while toks[j][1] in ('int', 'unsigned', 'long', 'short', 'char', 'signed'):
                j += 1
            if toks[j][0] == 'id' and toks[j + 1][1] in (';', ',', '='):
                cand.append((i, j))
    if not cand:
        return None
    i, j = rnd.choice(cand)
    typ = rnd.choice(LOCAL_TYPES)
    new = [['id', x, toks[i][2] if n == 0 else ' '] for n, x in enumerate(typ)]
    return toks[:i] + new + toks[j:]


def m_cases(toks, lo, hi, rnd):
    """Swap two adjacent case groups (each ending with break) of a switch."""
    cand = []
    for i in range(lo, hi):
        if toks[i][1] == 'switch' and toks[i + 1][1] == '(':
            pe = paren_end(toks, i + 1)
            if not pe or toks[pe + 1][1] != '{':
                continue
            be = block_end(toks, pe + 1)
            groups, start, d = [], None, 0
            j = pe + 2
            while j < be:
                t = toks[j][1]
                if t == '{':
                    d += 1
                elif t == '}':
                    d -= 1
                elif d == 0 and t in ('case', 'default') and start is None:
                    start = j
                elif d == 0 and t == 'break' and start is not None and toks[j + 1][1] == ';':
                    groups.append((start, j + 2))
                    start = None
                j += 1
            for g1, g2 in zip(groups, groups[1:]):
                if g1[1] == g2[0]:
                    cand.append((g1, g2))
    if not cand:
        return None
    (a0, a1), (b0, b1) = rnd.choice(cand)
    a, b = [t[:] for t in toks[a0:a1]], [t[:] for t in toks[b0:b1]]
    a[0][2], b[0][2] = b[0][2], a[0][2]
    return toks[:a0] + b + a + toks[b1:]


def m_intcast(toks, lo, hi, rnd):
    """(int) around a call or a variable that is an operand of a comparison or a condition."""
    cand = []
    for i in range(lo, hi):
        if toks[i][0] == 'id' and toks[i][1] not in TYPES and toks[i - 1][1] in CMP_OPS | {'(', '!', '&&', '||'} \
                and toks[i - 1][1] != '&':
            if toks[i + 1][1] == '(' and toks[i - 2][1] in {'if', 'while', '&&', '||', '!', '('} | CMP_OPS:
                e = paren_end(toks, i + 1)
                if e:
                    cand.append((i, e + 1))
            elif toks[i + 1][1] in CMP_OPS | {')', '&&', '||'}:
                cand.append((i, i + 1))
    if not cand:
        return None
    i, e = rnd.choice(cand)
    ws = toks[i][2]
    inner = [t[:] for t in toks[i:e]]
    inner[0][2] = ''
    return toks[:i] + [['op', '(', ws], ['id', 'int', ''], ['op', ')', '']] + inner + toks[e:]


MUTATIONS = [m_commute, m_commute, m_split, m_incdec, m_decls, m_type, m_hoist, m_swap, m_swap,
             m_swap_dep, m_swap_dep, m_swap_dep, m_chain, m_const, m_const, m_ifswap, m_forwhile,
             m_localtype, m_localtype, m_cases, m_intcast]


def mutate(toks, func, rnd, n):
    for _ in range(n):
        lo, hi = body_range(toks, func)
        for _ in range(10):
            new = rnd.choice(MUTATIONS)(toks, lo, hi, rnd)
            if new is not None and join(new) != join(toks):
                toks = new
                break
    return toks


_NUM = re.compile(r'\b(?:0x[0-9a-f]+|\d+)\b')


def insns(code, addr, fix=None, off=0):
    """Two views of the instructions: by shape (all numbers replaced) and in full (small numbers -
    stack offsets, immediates - kept; addresses, relocated fields and jump targets replaced)."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    shape, full = [], []
    for i in md.disasm(bytes(code), addr):
        ops = i.op_str
        if i.mnemonic.startswith('j') or i.mnemonic == 'call':
            ops = ''
        shape.append(i.mnemonic + ' ' + _NUM.sub('N', ops))
        relocated = fix is not None and any(off + (i.address - addr) + k in fix for k in range(i.size))
        if relocated:
            f = _NUM.sub('A', ops)
        else:
            f = _NUM.sub(lambda m: 'A' if int(m.group(), 0) >= 0x10000 else m.group(), ops)
        full.append(i.mnemonic + ' ' + f)
    return shape, full


def _dist(a, b):
    import difflib
    m = sum(x.size for x in difflib.SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks())
    return len(a) + len(b) - 2 * m


def distance(code, target, addr, fix=None, off=0):
    """Instruction distance by shape (weighted) plus the distance in full."""
    sa, fa = insns(code, addr, fix, off)
    sb, fb = insns(target, addr)
    return 4 * _dist(sa, sb) + _dist(fa, fb)


def score(obj, public, target, addr, img=None):
    """0 = identical bytes (outside fixup fields) and the same relocation targets;
    otherwise 1 + instruction distance (+ 1 per wrong relocation target)."""
    try:
        seg, funcs = functions(parse(open(obj, 'rb').read())[0])
    except Exception:
        return 10 ** 6
    for name, off, length in funcs:
        if name == public:
            code = bytes(seg.data[off:off + length])
            bad = 0
            if img is not None:
                bad = len([x for x in B.check_fixups(img, seg, off, length, addr, addr - off)
                           if 'not checked' not in x])
            if length == len(target) and all(code[i] == target[i] for i in range(length) if (off + i) not in seg.fix):
                return 0 if not bad else 1 + bad
            return 1 + distance(code, target, addr, seg.fix, off) + bad
    return 10 ** 6


def main():
    src, func = sys.argv[1], sys.argv[2]
    opt = lambda k, d: int(sys.argv[sys.argv.index(k) + 1]) if k in sys.argv else d
    rounds, batch, beam = opt('--rounds', 8), opt('--batch', 48), opt('--beam', 6)
    rnd = random.Random(opt('--seed', 1))
    exe = os.path.join(os.environ.get('SC3_ROOT', B.REPO), 'sc3_game', 'SC3.EXE')
    img = Image(exe, os.path.join(B.DATA, 'functions.csv'), os.path.join(B.DATA, 'flowrefs.csv'), B.load_names())
    text = open(src, encoding='latin-1').read()
    # drafts in src/wip include "../x.h"; the compiler gets the headers of src/ as E:\
    text = re.sub(r'#include "\.\./', '#include "', text)
    work = B.scratch('permute')

    base_res = B.compile_batch({'base': text}, work)
    obj = base_res['base'][0]
    if not obj:
        sys.exit(base_res['base'][1])
    seg, funcs = functions(parse(open(obj, 'rb').read())[0])
    public = next(n for n, _, _ in funcs if n.strip('_') == func)
    addr = B.resolve(img, public)
    # the target span is the function's span in the module (the filler up to the next one included)
    tlen = next(n for p, _, n in funcs if p == public)
    target = img.le.read(addr, tlen)
    best = [(score(obj, public, target, addr, img), text)]
    print(f'{func} @ {addr:x}: start score {best[0][0]}')
    seen = {text}
    eq_runs = opt('--equiv', 40)
    checked, rejected = {}, [0]
    if eq_runs:
        import equiv as E
    for r in range(rounds):
        units = {}
        for k in range(batch):
            parent = rnd.choice(best)[1]
            toks = mutate(tokenize(parent), func, rnd, rnd.choice([1, 1, 2, 3]))
            t = join(toks)
            if t not in seen:
                seen.add(t)
                units[f'p{k:03d}'] = t
        res = B.compile_batch(units, work)
        scored = sorted(((score(o, public, target, addr, img), units[b], o) for b, (o, _) in res.items() if o),
                        key=lambda x: x[0])
        if eq_runs:
            # a rewrite need not keep the meaning: before a variant leads the beam, check that it
            # behaves like the original (equiv.py); a byte-identical one needs no check
            ok = []
            for sc, t, o in scored:
                if sc != 0 and sc < best[0][0] and (sc, t) not in checked:
                    checked[(sc, t)] = E.check(img, o, t, func, eq_runs, out=lambda *a: None)
                    if not checked[(sc, t)]:
                        rejected[0] += 1
                        continue
                ok.append((sc, t, o))
            scored = ok
        best = sorted(best + [(sc, t) for sc, t, _ in scored], key=lambda x: x[0])[:beam]
        print(f'round {r + 1}: {len(units)} variants, best score {best[0][0]}')
        if best[0][0] == 0:
            break
    out = os.path.join(B.BUILD, 'permute', func + '.c')
    os.makedirs(os.path.dirname(out), exist_ok=True)
    open(out, 'w', encoding='latin-1').write(best[0][1])
    if rejected[0]:
        print(f'{rejected[0]} better-scoring variants rejected: they do not behave like the original')
    print(('MATCH' if best[0][0] == 0 else f'best score {best[0][0]}') + f' -> {out}')


if __name__ == '__main__':
    main()
