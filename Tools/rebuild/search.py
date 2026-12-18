"""Exhaustive or sampled search over orderings of one function's source, scored exactly.

    python Tools/rebuild/search.py src/FILE.c FUNC --decls [--split] [--apply]
    python Tools/rebuild/search.py src/FILE.c FUNC --lines A-B [--lines C-D ...] [--apply]
    python Tools/rebuild/search.py src/FILE.c FUNC --decls --lines A-B ...      (all combined)
        [--max 3000] [--seed 1] [--top 5] [--batch 150] [--equiv RUNS] [--climb [ROUNDS]] [--regions]

--decls permutes the declaration lines at the top of FUNC (--split first writes every name of
a multi-name declaration `int a, b;` on a line of its own, so their order can change too).
--lines A-B permutes the lines A..B (line numbers inside the function, 1 = the line of the
definition, counted in FILE as it is; a statement must fit on one line). Several groups
multiply. Line orders are not checked for meaning: a permutation that moves a use before its
assignment may score well - read the winner, or check it with --equiv N (equiv.py, N runs).

Every variant is compiled in batches (one DOSBox run per --batch variants) and scored by
try.measure: (not matching, lines differing by --exact rules - stack offsets and immediates
count, wrong relocation targets - stores to two globals in another order count, lines
differing by shape). A variant that does not compile is dropped and counted, never scored 0.
If the product is larger than --max, --max random combinations are tried. --apply writes the
best variant into FILE when it is better than the current text.

--regions scores by regions.py instead (instructions that are not ok after the stack slots are
mapped one to one): in a large function or a shifted frame try.measure is ruled by slot offsets.

--climb [ROUNDS] (default 20) replaces the exhaustive search by hill climbing, for groups too
long to enumerate (dozens of locals of a large function): every round compiles every move of
one line of a group to another place (n*(n-1) variants per group, sampled down to --max) and
keeps the best if it is better (on a plateau it steps to an equal unseen order, at most
--sideways times, default 3); it stops when no move helps. Moves rather than swaps: wcc386
gives slots by declaration order within a size class, so one variable moved over a run of
others is the usual fix. Start from the current text, so climbing again continues.
"""
import importlib.util
import itertools
import math
import os
import random
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                     # noqa: E402
from find_missed import load_img      # noqa: E402


def load_try():
    """try.py (its name is a Python keyword, so it is loaded by path)."""
    spec = importlib.util.spec_from_file_location('trymod', os.path.join(HERE, 'try.py'))
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


T = load_try()
DECL = re.compile(r'^\s+(?:(?:unsigned|signed|const|volatile|register|struct\s+\w+|union\s+\w+|'
                  r'int|char|short|long|void|float|double|\w+_t)\b[\s*]*)+[\w\[\]* ,]+;\s*(?:/\*.*\*/\s*)?$')


def split_decls(lines):
    """`    int a, *b;` -> `    int a;` `    int *b;` (only declarations without initialisers)."""
    out = []
    for ln in lines:
        m = re.match(r'^(\s+)((?:unsigned |signed |const |struct \w+ |\w+ )+)(.+);\s*$', ln)
        if m and '=' not in ln and '(' not in ln and ',' in m.group(3):
            for name in m.group(3).split(','):
                out.append(f'{m.group(1)}{m.group(2).rstrip()} {name.strip()};')
        else:
            out.append(ln)
    return out


def decl_count(body):
    """Number of declaration lines right after the opening brace (body[0] = the definition line,
    body[1] = '{')."""
    n = 0
    for ln in body[2:]:
        if DECL.match(ln):
            n += 1
        else:
            break
    return n


def main():
    args = sys.argv[1:]
    if len(args) < 2:
        sys.exit(__doc__)
    path, func = args[0], args[1]
    opt = lambda k, d: int(args[args.index(k) + 1]) if k in args else d
    limit, batch, top = opt('--max', 3000), opt('--batch', 150), opt('--top', 5)
    rnd = random.Random(opt('--seed', 1))
    text = open(path, encoding='latin-1').read()
    s, e = T.definition_span(text, func)
    body = text[s:e].rstrip('\n').split('\n')
    shift = 0                                    # --lines are numbered in the text before --split
    if '--split' in args:
        nd = decl_count(body)
        new = split_decls(body[2:2 + nd])
        shift = len(new) - nd
        body = body[:2] + new + body[2 + nd:]
    groups = []                                  # [(first index in body, last index)]
    if '--decls' in args:
        nd = decl_count(body)
        if nd < 2:
            sys.exit('fewer than two declaration lines')
        groups.append((2, 2 + nd - 1))
    for k, a in enumerate(args):
        if a == '--lines':
            lo, hi = (int(x) for x in args[k + 1].split('-'))
            groups.append((lo - 1 + shift, hi - 1 + shift))
    if not groups:
        sys.exit('nothing to permute: --decls and/or --lines A-B')
    for lo, hi in groups:
        print('group:', ' / '.join(x.strip() for x in body[lo:hi + 1]))
    total = math.prod(math.factorial(hi - lo + 1) for lo, hi in groups)

    def variant(perms):
        b = list(body)
        for (lo, hi), p in zip(groups, perms):
            b[lo:hi + 1] = [body[lo + i] for i in p]
        return text[:s] + '\n'.join(b) + '\n' + text[e:]

    img = load_img()
    work = B.scratch('search')
    ident = tuple(tuple(range(hi - lo + 1)) for lo, hi in groups)
    failed = [0]

    def score(obj):
        if '--regions' not in args:
            return T.measure(img, obj, func)
        import regions as RG
        st = T.status(img, obj, {func})
        if any(x.rstrip().endswith(' match') for x in st):
            return (0, 0, 0, 0)
        o, m = T.listings(img, obj, func)
        o = RG.trim_tail(o, m)
        bad = sum(1 for kd, _, _ in RG.classify(o, m)[0] if kd != 'ok')
        bad += RG.FRAME_PENALTY * (RG.frame_size(o) != RG.frame_size(m))
        return (1, bad, 0, 0)

    def evaluate(combos, label=''):
        out = []
        for start in range(0, len(combos), batch):
            chunk = combos[start:start + batch]
            units = {f's{start + k:05d}': re.sub(r'#include "\.\./', '#include "', variant(c))
                     for k, c in enumerate(chunk)}
            res = B.compile_batch(units, work)
            for k, c in enumerate(chunk):
                obj, msg = res[f's{start + k:05d}']
                if not obj:
                    failed[0] += 1
                    if failed[0] == 1:
                        print('compile failed:', (msg or '?').splitlines()[0])
                    continue
                out.append((score(obj), c))
            best = min(out)[0] if out else None
            print(f'  {label}{min(start + batch, len(combos))}/{len(combos)} compiled, best {best}', flush=True)
            if best and best[0] == 0:
                break
        return out

    if '--climb' in args:
        k = args.index('--climb')
        rounds = int(args[k + 1]) if k + 1 < len(args) and args[k + 1].isdigit() else 20
        first = evaluate([ident], 'current: ')
        if not first:
            sys.exit('the current text does not compile')
        current = cur_sc = first[0][0]
        cur, results = ident, list(first)
        side, seen = opt('--sideways', 3), {ident}
        for r in range(rounds):
            if cur_sc[0] == 0:
                break
            neigh = set()
            for g, (lo, hi) in enumerate(groups):
                p = list(cur[g])
                for a in range(len(p)):
                    for b in range(len(p)):
                        if a != b:
                            q = p[:]
                            q.insert(b, q.pop(a))
                            neigh.add(cur[:g] + (tuple(q),) + cur[g + 1:])
            neigh -= seen
            neigh = sorted(neigh)
            if len(neigh) > limit:
                neigh = rnd.sample(neigh, limit)
            seen.update(neigh)
            res = evaluate(neigh, f'round {r + 1}: ')
            results += res
            if not res or min(res)[0] > cur_sc or min(res)[0] == cur_sc and side <= 0:
                print(f'round {r + 1}: no move helps, best {cur_sc}')
                break
            if min(res)[0] == cur_sc:                # a plateau: step to an unseen equal order
                side -= 1
            cur_sc, cur = min(res)
            print(f'round {r + 1}: {cur_sc}')
            for (lo, hi), p in zip(groups, cur):
                print('    ' + ' / '.join(body[lo + i].strip() for i in p))
        results = sorted(set(results))
    else:
        ranges = [list(itertools.permutations(range(hi - lo + 1))) if math.factorial(hi - lo + 1) <= limit
                  else None for lo, hi in groups]
        if total <= limit:
            combos = list(itertools.product(*ranges))
        else:
            combos, seen = [ident], {ident}
            while len(combos) < limit:
                c = tuple(tuple(rnd.sample(range(hi - lo + 1), hi - lo + 1)) for lo, hi in groups)
                if c not in seen:
                    seen.add(c)
                    combos.append(c)
        print(f'{total} combinations, trying {len(combos)}')
        results = evaluate(combos)
        current = next((sc for sc, c in results if c == ident), None)
    failed = failed[0]
    if not results:
        sys.exit(f'no variant compiled ({failed} failed) - is WATCOM_ROOT set?')
    if failed:
        print(f'{failed} variants did not compile')
    results.sort()
    if '--equiv' in args:                        # keep only variants that behave like the original
        runs = opt('--equiv', 60)
        import equiv as E
        cand = results[:max(top * 3, 10)]
        units = {f'q{k:03d}': re.sub(r'#include "\.\./', '#include "', variant(c)) for k, (_, c) in enumerate(cand)}
        res = B.compile_batch(units, B.scratch('search_eq'))
        kept = []
        for k, (sc, c) in enumerate(cand):
            obj = res[f'q{k:03d}'][0]
            if obj and E.check(img, obj, variant(c), func, runs, out=lambda *a: None):
                kept.append((sc, c))
        print(f'{len(kept)} of the {len(cand)} best behave like the original ({runs} runs)')
        if not kept:
            sys.exit('no equivalent variant among the best')
        results = kept
    print(f'current: {current}')
    for sc, c in results[:top]:
        print(f'{sc}:')
        for (lo, hi), p in zip(groups, c):
            print('    ' + ' / '.join(body[lo + i].strip() for i in p))
    best_sc, best_c = results[0]
    if '--apply' in args:
        if current is None or best_sc < current:
            open(path, 'w', encoding='latin-1').write(variant(best_c))
            print(f'written to {path}')
        else:
            print('the current text is as good: not written')


if __name__ == '__main__':
    main()
