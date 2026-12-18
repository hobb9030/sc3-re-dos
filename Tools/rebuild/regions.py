"""Where a large function differs from the original, by lines of its C source.

    python Tools/rebuild/regions.py src/FILE.c FUNC [--all] [--gap N] [--slots] [--lines A-B]
    python Tools/rebuild/regions.py src/FILE.c FUNC --show A[-B]     instructions of C lines A..B
    python Tools/rebuild/regions.py src/FILE.c FUNC --variants V.txt [--apply NAME]

try.py --diff on a function of several kilobytes is mostly noise: one missing local moves every
stack slot, and every line that touches a slot differs. This tool
1. compiles FILE with -d1 (line numbers; the code is the same) and aligns the instructions of FUNC
   with the original with numbers masked (try.norm);
2. maps the stack slots one to one (compiled [ebp-0x36] <-> original [ebp-0x26]) by how often
   aligned instructions pair them, and renames the compiled slots before comparing again;
3. classifies every instruction: ok (same, slots renamed), reloc (same, but the relocation names
   another symbol - stores to two globals in another order), slot (same shape, the slot pairs with
   another slot elsewhere - a variable shares or swaps slots), const (other immediate), target (a
   jump inside the function to another place: compared by the original instruction the target
   pairs with, so an inserted block does not count at every jump over it), moved (same code at
   another place of the function - block order), reg (same
   with registers masked), struct (no counterpart in the shape alignment: other code, order or
   blocks), extra (compiled only) / missing (original only);
4. gives every instruction the C line of the compiled instruction (missing ones: of the previous
   compiled one) and prints the source with the counts per line; runs of ok lines are folded.

Summary first: totals, frame sizes, slots only in the original (a local the source lacks - or one
the source keeps in a register) and only in the compiled code, with the C variable that most
often appears on the lines using the slot. --slots lists the whole mapping, --all prints every
line, --gap N folds ok runs longer than N lines (default 2), --lines A-B limits the listing;
--show A-B prints the paired instructions (original | compiled, kind) of those C lines only.
--variants V.txt ranks whole definitions of FUNC (sections "=== name", as try.py) by this tool's
count of instructions that are not ok - slot renaming makes it blind to a shifted frame, which
dominates try.py's counts in a large function; a frame size other than the original's adds
1000 (the renaming would hide a missing or extra local); --apply NAME writes one into FILE.
"""
import collections
import difflib
import importlib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                       # noqa: E402
from find_missed import load_img        # noqa: E402
from omf import parse, functions        # noqa: E402
T = importlib.import_module('try')
V = importlib.import_module('variants')

SLOT = re.compile(r'\[(e[bs]p)(?: ([+-]) (0x[0-9a-f]+|\d+))?\]')
REG = re.compile(r'\b(e?[abcd]x|[abcd][lh]|e?[sd]i)\b')
KINDS = ('ok', 'reloc', 'slot', 'const', 'target', 'reg', 'struct', 'moved', 'missing', 'extra')


FRAME = ['ebp']          # bases that address stack slots; without 'mov ebp, esp' only esp


def slots_of(x):
    out = []
    for m in SLOT.finditer(re.sub(r';.*', '', x)):
        if m.group(1) not in FRAME and m.group(1) != 'esp':
            continue
        v = int(m.group(3), 0) if m.group(3) else 0
        out.append((m.group(1), -v if m.group(2) == '-' else v))
    return out


def slot_text(s):
    base, v = s
    return f'[{base} - {-v:#x}]' if v < 0 else f'[{base} + {v:#x}]' if v else f'[{base}]'


def rename_slots(x, mapping):
    def rep(m):
        v = int(m.group(3), 0) if m.group(3) else 0
        s = (m.group(1), -v if m.group(2) == '-' else v)
        return slot_text(mapping[s]) if s in mapping else f'[?{m.group(1)}{v:+#x}]'
    return SLOT.sub(rep, x)


def shape(x):
    """try.norm with every stack operand alike ([ebp - N] and [ebp + N] are both '[S]'); with a
    relocation the displacement is dropped ([edx + 0xfa0b0] in the original, [edx] in an object)."""
    if ';' in x:
        x = re.sub(r'\s*\+\s*(?:0x[0-9a-f]+|\d+)(?=\])', '', x.split(';')[0])
    return T.norm(SLOT.sub('[S]', re.sub(r';.*', '', x)))


def trim_tail(orig, mine):
    """Drop the prologue of the next function that the original listing runs into (its start is
    unknown when no function of names.csv follows)."""
    if mine and mine[-1].startswith('ret') and orig:
        last = max((k for k, x in enumerate(orig) if x.startswith('ret')), default=None)
        if last is not None and last < len(orig) - 1 and all(
                x.startswith('push') for x in orig[last + 1:last + 3]):
            return orig[:last + 1]
    return orig


def regmask(x):
    return shape(REG.sub('R', x))


def compiled_addresses(obj, func):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    seg, funcs = functions(parse(open(obj, 'rb').read())[0])
    for name, off, ln in funcs:
        if name.rstrip('_').lstrip('_') == func.strip('_'):
            md = Cs(CS_ARCH_X86, CS_MODE_32)
            return [i.address for i in md.disasm(bytes(seg.data[off:off + ln]), off)]
    sys.exit(f'{func} is not in the object')


def map_slots(pairs, orig, mine):
    """{compiled slot: original slot} by votes of aligned instructions; one to one."""
    votes = collections.Counter()
    for i, j in pairs:
        a, b = slots_of(orig[i]), slots_of(mine[j])
        if len(a) == len(b):
            for x, y in zip(a, b):
                if x[0] == y[0] or x[0] == 'ebp' and y[0] == 'ebp':
                    votes[(y, x)] += 1
    mapping, used = {}, set()
    for (y, x), n in votes.most_common():
        if y not in mapping and x not in used:
            mapping[y] = x
            used.add(x)
    return mapping, votes


def classify(orig, mine):
    """[(kind, original index or None, compiled index or None)] and the slot mapping."""
    FRAME[:] = ['ebp'] if any(x.startswith('mov ebp, esp') for x in orig[:16]) else []
    a = [shape(x) for x in orig]
    b = [shape(x) for x in mine]
    ops = difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
    pairs = [(i1 + k, j1 + k) for tag, i1, i2, j1, j2 in ops if tag == 'equal' for k in range(i2 - i1)]
    mapping, votes = map_slots(pairs, orig, mine)
    out = []
    for tag, i1, i2, j1, j2 in ops:
        if tag == 'equal':
            out += [('eq', i1 + k, j1 + k) for k in range(i2 - i1)]
            continue
        # inside a differing block: align again with registers masked
        ra = [regmask(x) for x in orig[i1:i2]]
        rb = [regmask(x) for x in mine[j1:j2]]
        for t2, p1, p2, q1, q2 in difflib.SequenceMatcher(None, ra, rb, autojunk=False).get_opcodes():
            if t2 == 'equal':
                out += [('reg', i1 + p1 + k, j1 + q1 + k) for k in range(p2 - p1)]
            else:
                n = max(p2 - p1, q2 - q1)
                for k in range(n):
                    i = i1 + p1 + k if p1 + k < p2 else None
                    j = j1 + q1 + k if q1 + k < q2 else None
                    out.append(('struct' if i is not None and j is not None else
                                'missing' if j is None else 'extra', i, j))
    out = find_moved(out, orig, mine)
    # a jump inside the function compares by the original instruction its target pairs with
    m2o = {j: i for _, i, j in out if i is not None and j is not None}

    def target(x):
        return re.sub(r' @(\d+)$', lambda m: f' @{m2o.get(int(m.group(1)), "?")}', x)
    for n, (kind, i, j) in enumerate(out):
        if kind not in ('eq', 'moved'):
            continue
        eo = T.norm_exact(orig[i])
        em = T.norm_exact(target(rename_slots(mine[j], mapping)))
        if kind == 'moved':
            continue
        if eo == em:
            kind = 'reloc' if reloc_differs(orig[i], mine[j]) else 'ok'
        elif re.search(r' @\S+$', eo) and re.sub(r' @\S+$', '', eo) == re.sub(r' @\S+$', '', em):
            kind = 'target'
        elif re.sub(r'\[\??e[bs]p[^\]]*\]', 'S', eo) == re.sub(r'\[\??e[bs]p[^\]]*\]', 'S', em):
            kind = 'slot'
        else:
            kind = 'const'
        out[n] = (kind, i, j)
    return out, mapping, votes


def reloc_name(x):
    """The relocation target after ';' as a plain name (+offset), None for an unnamed address."""
    if ';' not in x:
        return None
    r = x.split(';', 1)[1].strip()
    if re.fullmatch(r'[0-9a-f]{6}(\+0x[0-9a-f]+)?', r):
        return None
    m = re.fullmatch(r'_*(\w+?)_*(\+0x[0-9a-f]+)?', r)
    return (m.group(1), m.group(2) or '') if m else r


def reloc_differs(o, m):
    """Same instruction, but a relocation to another symbol (stores to two globals swapped)."""
    a, b = reloc_name(o), reloc_name(m)
    return a is not None and b is not None and a != b


def find_moved(out, orig, mine, least=4):
    """Pair runs of original-only code with compiled-only code anywhere in the function (a block
    the compiler placed elsewhere: another order of cases, of if/else, a loop test at the top)."""
    miss = [n for n, (k, i, j) in enumerate(out) if k == 'missing']
    extra = [n for n, (k, i, j) in enumerate(out) if k == 'extra']
    if not miss or not extra:
        return out
    a = [regmask(orig[out[n][1]]) for n in miss]
    b = [regmask(mine[out[n][2]]) for n in extra]
    pairs = {}
    for blk in difflib.SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks():
        if blk.size >= least:
            for k in range(blk.size):
                pairs[miss[blk.a + k]] = extra[blk.b + k]
    if not pairs:
        return out
    # the second pass catches blocks the single alignment above crossed out
    rest_a = [n for n in miss if n not in pairs]
    used = set(pairs.values())
    rest_b = [n for n in extra if n not in used]
    sa = [regmask(orig[out[n][1]]) for n in rest_a]
    sb = [regmask(mine[out[n][2]]) for n in rest_b]
    for blk in difflib.SequenceMatcher(None, sa, sb, autojunk=False).get_matching_blocks():
        if blk.size >= least:
            for k in range(blk.size):
                pairs[rest_a[blk.a + k]] = rest_b[blk.b + k]
    drop = set(pairs.values())
    new = []
    for n, e in enumerate(out):
        if n in drop:
            continue
        new.append(('moved', e[1], out[pairs[n]][2]) if n in pairs else e)
    return new


FRAME_PENALTY = 1000     # a variant with another frame size is worse than any with the right one


def frame_size(lines):
    for x in lines[:12]:
        m = re.match(r'sub esp, (0x[0-9a-f]+|\d+)', x)
        if m:
            return int(m.group(1), 0)
    return 0


def local_names(text, func):
    """Names of the parameters and the locals declared in the function (any block)."""
    s, e = T.definition_span(text, func)
    body = re.sub(r'/\*.*?\*/|//[^\n]*', '', text[s:e], flags=re.S)
    head, rest = body.split('{', 1)
    names = set(re.findall(r'(\w+)\s*(?:\[[^\]]*\])?\s*(?=[,)])', head.split('(', 1)[1]))
    for m in re.finditer(r'(?:^|[{;])\s*(?:(?:unsigned|signed|const|static|register|volatile|struct)\s+)*'
                         r'(?:char|short|int|long|void|\w+_t|[A-Za-z_]\w*)\s+([^;(){}=]+(?:=[^;]*)?);', rest):
        for part in m.group(1).split(','):
            n = re.search(r'\**\s*(\w+)\s*(?:\[[^\]]*\])?\s*(?:=|$)', part.strip())
            if n:
                names.add(n.group(1))
    return names


def rank_variants(path, func, vfile, apply=None):
    parts = re.split(r'^=== (.*)\n', open(vfile).read(), flags=re.M)[1:]
    variants = list(zip(parts[::2], parts[1::2]))
    text = open(path, encoding='latin-1').read()
    s, e = T.definition_span(text, func)
    if apply:
        body = dict(variants)[apply]
        open(path, 'w', encoding='latin-1').write(text[:s] + body.rstrip('\n') + '\n' + text[e:])
        print(f'{apply} written to {path}')
        return
    units = {f'v{k:05d}': T.unit_text_of(text[:s] + body.rstrip('\n') + '\n' + text[e:]) if hasattr(T, 'unit_text_of')
             else re.sub(r'#include "\.\./', '#include "', text[:s] + body.rstrip('\n') + '\n' + text[e:])
             for k, (name, body) in enumerate(variants)}
    res = B.compile_batch(units, B.scratch('regions'))
    img = load_img()
    out = []
    for k, (name, body) in enumerate(variants):
        obj = res[f'v{k:05d}'][0]
        if not obj:
            out.append((10 ** 9, name, 'compile failed'))
            continue
        st = T.status(img, obj, {func})
        if any(x.rstrip().endswith(' match') for x in st):
            out.append((-1, name, 'MATCH'))
            continue
        orig, mine = T.listings(img, obj, func)
        orig = trim_tail(orig, mine)
        cls = collections.Counter(kd for kd, _, _ in classify(orig, mine)[0])
        bad = sum(n for kd, n in cls.items() if kd != 'ok')
        fo, fm = frame_size(orig), frame_size(mine)
        bad += FRAME_PENALTY * (fo != fm)
        out.append((bad, name, ', '.join(f'{kd} {cls[kd]}' for kd in KINDS if cls[kd] and kd != 'ok')
                    + (f', FRAME {fm:#x} (original {fo:#x})' if fo != fm else '')))
    for bad, name, info in sorted(out):
        print(f'{name:16} {bad if bad >= 0 else 0:6}  {info}')


def main():
    args = sys.argv[1:]
    if len(args) < 2:
        sys.exit(__doc__)
    path, func = args[0], args[1]
    if '--variants' in args:
        rank_variants(path, func, args[args.index('--variants') + 1],
                      args[args.index('--apply') + 1] if '--apply' in args else None)
        return
    gap = int(args[args.index('--gap') + 1]) if '--gap' in args else 2
    lim = None
    if '--lines' in args:
        lo, hi = args[args.index('--lines') + 1].split('-')
        lim = (int(lo), int(hi))
    text = open(path, encoding='latin-1').read()
    unit, shift = V.with_d1(T.unit_text(path))
    obj, msg = B.compile_batch({'regions': unit}, B.scratch('regions'))['regions']
    if not obj:
        sys.exit(f'{path} does not compile:\n{msg}')
    img = load_img()
    orig, mine = T.listings(img, obj, func)
    orig = trim_tail(orig, mine)
    addrs = compiled_addresses(obj, func)
    lnum = V.linnums(obj)
    loffs = [o for o, _ in lnum]

    def line_of(j):
        import bisect
        k = bisect.bisect_right(loffs, addrs[j]) - 1
        return lnum[k][1] - shift if k >= 0 else 0

    res, mapping, votes = classify(orig, mine)
    src = text.split('\n')
    per = collections.defaultdict(collections.Counter)
    slot_lines = collections.defaultdict(collections.Counter)    # slot -> C lines using it
    last = 0
    moves = []                       # [original place (C line before it), C lines of the block]
    where = []                       # C line of every entry of res
    for kind, i, j in res:
        if kind == 'moved':
            ln = line_of(j)
            if moves and moves[-1][0] == last and moves[-1][2] == i - 1:
                moves[-1][1].add(ln)
                moves[-1][2] = i
            else:
                moves.append([last, {ln}, i])
        elif j is not None:
            ln = last = line_of(j)
        else:
            ln = last
        where.append(ln)
        per[ln][kind] += 1
        if kind != 'ok':
            per[ln]['bad'] += 1
        if i is not None:
            for s in slots_of(orig[i]):
                slot_lines[('o', s)][ln] += 1
        if j is not None:
            for s in slots_of(mine[j]):
                slot_lines[('m', s)][ln] += 1

    tot = collections.Counter(k for k, _, _ in res)
    print(f'== {func}: {len(orig)} original / {len(mine)} compiled instructions')
    print('   ' + ', '.join(f'{k} {tot[k]}' for k in KINDS if tot[k]))
    print(f'   frame: original {frame_size(orig):#x}, compiled {frame_size(mine):#x}')

    names = local_names(text, func)

    def guess(key):
        c = collections.Counter()
        for ln, n in slot_lines[key].items():
            if 0 < ln <= len(src):
                for w in set(re.findall(r'\b\w+\b', src[ln - 1])) & names:
                    c[w] += n
        return ', '.join(f'{w}' for w, _ in c.most_common(2)) or '?'

    ouse = collections.Counter()
    muse = collections.Counter()
    for kind, i, j in res:
        if i is not None:
            for s in slots_of(orig[i]):
                ouse[s] += 1
        if j is not None:
            for s in slots_of(mine[j]):
                muse[s] += 1
    inv = {v: k for k, v in mapping.items()}
    oonly = [s for s in ouse if s not in inv and s[0] == 'ebp']
    monly = [s for s in muse if s not in mapping and s[0] == 'ebp']
    conflict = collections.Counter()
    for (y, x), n in votes.items():
        if mapping.get(y) != x:
            conflict[y] += n
    if oonly:
        print('   slots only in the original (uses; C lines: variable): ' + '; '.join(
            f'{slot_text(s)} {ouse[s]}: {guess(("o", s))}' for s in sorted(oonly, key=lambda s: -ouse[s])[:12]))
    if monly:
        print('   slots only in the compiled code: ' + '; '.join(
            f'{slot_text(s)} {muse[s]}: {guess(("m", s))}' for s in sorted(monly, key=lambda s: -muse[s])[:12]))
    shared = [y for y in conflict if conflict[y] >= 2]
    if shared:
        print('   compiled slots that pair with two original ones (variables sharing a slot): ' + '; '.join(
            f'{slot_text(y)}={guess(("m", y))}' for y in sorted(shared, key=lambda y: -conflict[y])[:10]))
    if moves:
        print('   moved blocks (C lines of the block: where the original has it):')
        for after, lns, _ in moves:
            lns = sorted(x for x in lns if x > 0)
            if not lns:
                continue
            span = f'{lns[0]}-{lns[-1]}' if len(lns) > 1 else f'{lns[0]}'
            n = sum(1 for k, i, j in res if k == 'moved' and line_of(j) in lns)
            print(f'     {span:>11}  after line {after}')
    if '--slots' in args:
        print('   mapping (compiled -> original, votes, variable):')
        for y, x in sorted(mapping.items(), key=lambda t: t[1][1]):
            print(f'     {slot_text(y):18} -> {slot_text(x):18} {votes[(y, x)]:4}  {guess(("m", y))}')

    if '--show' in args:
        lo, hi = (int(x) for x in (args[args.index('--show') + 1] + '-').split('-')[:2] if x) \
            if '-' in args[args.index('--show') + 1] else (int(args[args.index('--show') + 1]),) * 2
        cur = None
        for (kind, i, j), ln in zip(res, where):
            if not lo <= ln <= hi:
                continue
            if ln != cur:
                cur = ln
                print(f'\n {ln}: {src[ln - 1].strip()[:100]}')
            o = orig[i] if i is not None else ''
            m = mine[j] if j is not None else ''
            mark = ' ' if kind == 'ok' else kind[:6]
            print(f'   {mark:6} {o[:58]:<58} {m[:58]}')
        return
    print('\n line  ' + ' '.join(f'{k[:6]:>6}' for k in KINDS) + '  source')
    lines = sorted(ln for ln in per if ln > 0)
    if not lines:
        return
    first = max(1, lines[0] - 1)
    end = min(len(src), lines[-1] + 1)
    if lim:
        first, end = max(first, lim[0]), min(end, lim[1])
    okrun = []

    def flush():
        if not okrun:
            return
        if len(okrun) > gap and '--all' not in args:
            n = sum(per[x]['ok'] for x in okrun)
            print(f' {okrun[0]:4}-{okrun[-1]:<4} ok ({n} instructions)')
        else:
            for x in okrun:
                show(x)
        okrun.clear()

    def show(x):
        c = per.get(x)
        cnt = ' '.join(f'{c[k] if c and c[k] else "":>6}' for k in KINDS) if c else ' ' * (7 * len(KINDS) - 1)
        print(f' {x:5} {cnt}  {src[x - 1].rstrip()[:90]}')

    for x in range(first, end + 1):
        c = per.get(x)
        if c is None or c['bad'] == 0:
            okrun.append(x)
        else:
            flush()
            show(x)
    flush()


if __name__ == '__main__':
    main()
