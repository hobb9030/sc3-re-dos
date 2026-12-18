"""Find prototypes that disagree - across src/ and with the original code.

    python Tools/rebuild/protos.py [NAME ...] [--all] [--types] [--fix]

A function declared one way in one file and another way in the next compiles to different
code at the call sites (an int argument instead of a short, void instead of int), and such a
difference is slow to find from the bytes. For every function this collects the definitions
and declarations in src/*.c, src/*.h and src/wip/*.c (parameter names dropped) and prints those
with more than one form that changes the code at a call (the width or sign of a scalar,
void or a value; --types: also forms that differ only in pointer types); the form of a definition that matches the original (a file outside
wip/) is marked as the reference. It also compares every prototype with what hints.py reads off
the original: the number of arguments (registers read first + ret N) and whether a value is
returned (EAX set before every ret and used by callers). --all prints every function checked.
--fix rewrites declarations in src/wip that differ in what the code depends on from the one
form that the matching files (outside wip/) use. Matching files are proof only for their own
calls: the game's sources themselves disagreed at times (xor_rect is called with int and
defined with short), so a form is never forced on a file outside wip/.
"""
import os
import re
import sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                     # noqa: E402

PROTO = re.compile(r'^([A-Za-z_][\w \t\*]*?\b(\w+)\s*\(([^;{]*?)\))\s*(;|\n\{)', re.M | re.S)
KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof'}
TYPE_WORDS = {'int', 'unsigned', 'signed', 'short', 'long', 'char', 'void', 'struct', 'const',
              'volatile', 'union', 'enum', 'float', 'double', 'far', 'near', '__far', '__near'}


def split_args(args):
    out, depth, cur = [], 0, ''
    for ch in args + ',':
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
            continue
        depth += {'(': 1, ')': -1}.get(ch, 0)
        cur += ch
    return [a for a in out if a]


def strip_name(a):
    """The type of one parameter: 'unsigned char *p' -> 'unsigned char *', fn pointers too."""
    a = ' '.join(a.split())
    m = re.match(r'(.*\(\s*\*)\s*\w+\s*(\).*)', a)
    if m:                                             # int (*fn)(void *p)
        inner = re.sub(r'\((.*)\)$', lambda x: '(' + ', '.join(strip_name(y) for y in split_args(x.group(1))) + ')',
                       m.group(2))
        return (m.group(1) + inner).replace(' )', ')')
    m = re.match(r'(.*?)(\w+)\s*((?:\[[^\]]*\])*)$', a)
    if m and m.group(2) not in TYPE_WORDS and (m.group(1).strip() or '*' in a):
        t = (m.group(1).strip() + ('*' if m.group(3) else '')).replace(' *', '*').strip()
        return t
    return a.replace(' *', '*')


def signature(ret, args):
    args = ' '.join(args.split())
    if args in ('', 'void'):
        parts = []
    else:
        parts = [strip_name(a) for a in split_args(args)]
    ret = ' '.join(ret.split()).replace(' *', '*')
    for kw in ('extern ', 'static '):
        ret = ret.replace(kw, '')
    return f'{ret}({", ".join(parts) or "void"})'


RAW = {}


def collect():
    seen = defaultdict(list)          # name -> [(sig, file, 'def'|'decl')]
    for d in (B.SRC, os.path.join(B.SRC, 'wip')):
        for f in sorted(os.listdir(d)):
            if not f.endswith(('.c', '.h')):
                continue
            rel = os.path.relpath(os.path.join(d, f), B.SRC)
            text = open(os.path.join(d, f), encoding='latin-1').read()
            text = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group(0).count('\n'), text, flags=re.S)
            for m in PROTO.finditer(text):
                name = m.group(2)
                if name in KEYWORDS or name in TYPE_WORDS:
                    continue
                head = m.group(1)
                ret = head[:head.index(name)].strip()
                if not ret or ret.split()[-1] in ('return', 'else'):
                    continue
                kind = 'def' if m.group(4).startswith('\n') else 'decl'
                seen[name].append((signature(ret, m.group(3)), rel, kind))
                RAW[(name, rel, signature(ret, m.group(3)))] = ' '.join(m.group(1).split())
    return seen


def codegen_form(sig):
    """What changes the code at a call: pointers are all alike, scalars keep width and sign."""
    ret, args = sig[:sig.index('(')], sig[sig.index('(') + 1:-1]
    def one(t):
        t = t.replace('__cdecl', '').strip()
        if '*' in t or '(' in t:
            return 'ptr'
        t = t.replace('unsigned char', 'uchar').replace('signed char', 'schar').replace('unsigned', 'u').replace(' int', '').replace('long', 'int')
        return ' '.join(t.split()) or 'int'
    r = one(ret) if ret.strip() not in ('void', 'void __cdecl') else 'void'
    return r + '(' + ', '.join(one(a) for a in split_args(args) if a != 'void') + ')'


def nargs(sig):
    inner = sig[sig.index('(') + 1:-1]
    return 0 if inner == 'void' else len(split_args(inner))


def main():
    only = [x for x in sys.argv[1:] if not x.startswith('--')]
    seen = collect()
    hint = None
    try:
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        from find_missed import load_img
        import hints as H
        img = load_img()
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        byname = {n: a for a, n in img.fnames.items()}

        def hint(name):
            a = byname.get(name)
            if a is None or not img.cbase <= a < 0x6E6B1:
                return None
            f = H.Fn(img, md, a, img.ends.get(a, a + 0x100))
            n, pushed, regs, stack = f.args()
            res = f.result()
            used, unused = f.callers_use()
            kinds = set().union(*[h for _, h in res]) if res else set()
            # one caller reading EAX after the call proves little (it may reuse a value it set
            # itself): a value is "used" when at least a fifth of the callers read it
            value = None if not res else (False if kinds == {'not set'} else
                                          True if 'not set' not in kinds and used and used * 5 >= used + unused
                                          else None)
            ends_shared = not res
            return n + (stack[0] if stack else 0), f.eax_to_call, value, ends_shared
    except ImportError:
        pass
    problems = 0
    for name in sorted(seen):
        if only and name not in only:
            continue
        forms = seen[name]
        sigs = {s for s, _, _ in forms}
        ref = next((s for s, f, k in forms if k == 'def' and not f.startswith('wip')), None)
        if ref is None:
            ref = next((s for s, f, k in forms if not f.startswith('wip')), None)
        notes = []
        if len(sigs) > 1:
            cg = {codegen_form(x) for x in sigs if '...' not in x}
            # a void declaration of a function that returns a value changes nothing at a call
            # that ignores the result (and a call that uses it does not compile): compare the
            # arguments, and the results only between declarations that have one
            params = {c[c.index('('):] for c in cg}
            rets = {c[:c.index('(')] for c in cg} - {'void'}
            if len(params) > 1 or len(rets) > 1:
                notes.append('forms differ in what the code depends on: ' + ' / '.join(sorted(cg)))
            elif '--types' in sys.argv:
                notes.append('forms differ (pointer types only)')
        h = hint(name) if hint else None
        if h:
            n, eax_maybe, value, ends_shared = h
            for s in sigs:
                if '...' in s:
                    continue
                k = nargs(s)
                # fewer arguments than the original reads is an error; more can be unused ones
                # (and the count is not known when the function ends in another one's epilogue)
                if k < n and not ends_shared and not (eax_maybe and k == n - 1):
                    notes.append(f'{s}: {k} arguments, the original reads {n}')
                if value is True and s.startswith('void('):
                    notes.append(f'{s}: void, but the original sets EAX and callers read it')
                if value is False and not s.startswith('void('):
                    notes.append(f'{s}: returns a value, but the original leaves EAX unset')
        if notes or '--all' in sys.argv:
            problems += bool(notes)
            print(f'{name}' + (f'   (reference: {ref})' if ref else ''))
            for n in dict.fromkeys(notes):
                print(f'  ! {n}')
            for s, f, k in forms:
                mark = '*' if s == ref else ' '
                print(f'  {mark} {s:60} {k:4} {f}')
    print(f'\n{problems} functions with problems')
    if '--fix' in sys.argv:
        fix(seen)


def fix(seen):
    """Rewrite declarations in src/wip whose code-relevant form differs from the form that files
    outside wip/ use (they match the original, so their form is proven for their calls). When
    the matching files themselves use several forms (the game's own sources disagreed, as
    xor_rect: called with int, defined with short), nothing is rewritten."""
    changed = 0
    for name, forms in sorted(seen.items()):
        proven = {}
        for sg, f, k in forms:
            if not f.startswith('wip') and '...' not in sg:
                proven.setdefault(codegen_form(sg), (sg, f))
        if len(proven) != 1:
            continue
        (want, (ref, rf)), = proven.items()
        proto = RAW[(name, rf, ref)]
        for sg, f, k in forms:
            if k != 'decl' or not f.startswith('wip') or '...' in sg or codegen_form(sg) == want:
                continue
            path = os.path.join(B.SRC, f)
            text = open(path, encoding='latin-1').read()
            m = re.search(r'^[^\n;{}]*\b' + name + r'\s*\([^;{]*?\)\s*;', text, re.M | re.S)
            if not m:
                print(f'  {f}: declaration of {name} not found')
                continue
            text = text[:m.start()] + proto + ';' + text[m.end():]
            open(path, 'w', encoding='latin-1').write(text)
            print(f'  {f}: {name} -> {proto}')
            changed += 1
    print(f'{changed} declarations rewritten')

if __name__ == '__main__':
    main()
