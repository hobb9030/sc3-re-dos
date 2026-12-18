"""Finish a source file after fitting: split it, declare, build, check the drafts, document.

    python Tools/rebuild/finalize.py src/FILE.c [NAME.c ...] [--wip wip/W.c] [--title TEXT]
                                     [--runs N] [--readme] [--no-build] [--no-equiv]

1. split.py's plan: runs of matching functions -> one file each (NAME.c ..., by default FILE.c,
   then FILE2.c, FILE3.c ... in 8.3), the rest -> the draft (--wip, default wip/<FILE>wip.c).
2. Every new file and the draft get prototypes of the functions of the module that they call
   but that now live in another file: without them wcc386 calls an undeclared function, which
   silently changes the code of the caller (argument and result conversions).
3. Header comments: "<title>, SC3.EXE <range>: <functions>." for the files and
   "<title>, drafts: <functions>." for the draft; the title is --title or the words before
   "SC3.EXE" in the comment of FILE.
4. The full build (build.py), the result and the differing functions.
5. equiv.py on every function of the draft (--runs, default 300): verdict and the share of the
   original instructions executed.
6. The rows of src/README.md for the new files and for the behaviour table; printed, and with
   --readme added at the end of the two tables.
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                     # noqa: E402
import split as S                     # noqa: E402

README = os.path.join(B.SRC, 'README.md')


def signature(text, start, end):
    """The declaration of a definition: everything before its '{', without a leading comment."""
    m = re.match(r'(?:\s*/\*.*?\*/)?\s*([^{]*?\))\s*\{', text[start:end], re.S)
    return ' '.join(m.group(1).split()) + ';' if m else None


def defined_names(text):
    return [n for n, _, _ in S.definitions(text)]


def add_prototypes(path, protos):
    """Declare in PATH the functions of PROTOS ({name: prototype}) that it uses but neither
    defines nor declares. The prototypes go right before the first definition."""
    text = open(path, encoding='latin-1').read()
    defs = S.definitions(text)
    if not defs:
        return []
    mine = {n for n, _, _ in defs}
    first = min(s for _, s, _ in defs)
    pre = text[:first]
    body = text[first:]
    need = []
    for n, p in protos.items():
        if n in mine:
            continue
        if re.search(r'\b%s\s*\([^;{)]*\)\s*;' % re.escape(n), pre):      # already declared
            continue
        if re.search(r'\b%s\s*\(' % re.escape(n), body) or re.search(r'\b%s\b' % re.escape(n), body):
            need.append(p)
    if not need:
        return []
    pre = pre.rstrip('\n') + '\n' + '\n'.join(need) + '\n\n'
    open(path, 'w', encoding='latin-1').write(pre + body)
    return need


FLAGS = re.compile(r'\s*/\*\s*wcc386:.*?\*/\n')


def title_of(text, given):
    if given:
        return given
    f = FLAGS.match(text)
    if f:
        text = text[f.end():]
    m = re.match(r'\s*/\*\s*(.*?)\*/', text, re.S)
    if not m:
        return ''
    t = ' '.join(m.group(1).split())
    k = t.find('SC3.EXE')
    t = t[:k] if k >= 0 else t.split('.')[0]
    return t.strip().rstrip(',:;').strip()


def set_header(path, head):
    """Replace the leading comment by HEAD; a first line /* wcc386: flags */ stays."""
    text = open(path, encoding='latin-1').read()
    f = FLAGS.match(text)
    flags = text[:f.end()] if f else ''
    text = text[len(flags):]
    m = re.match(r'\s*/\*.*?\*/\n', text, re.S)
    rest = text[m.end():] if m else text
    lines = S.wrap(head)
    open(path, 'w', encoding='latin-1').write(flags + '\n   '.join(lines) + rest)


def auto_names(base, n):
    """FILE.c, FILE2.c, FILE3.c ...; a base that already ends in a digit (projimp2) continues
    from it (projimp2.c, projimp3.c)."""
    out = []
    m = re.match(r'(.*?)(\d+)$', base)
    if m and n > 1:
        stem, first = m.group(1), int(m.group(2))
        for k in range(n):
            suf = str(first + k)
            out.append(stem[:8 - len(suf)] + suf + '.c')
        return out
    for k in range(n):
        if k == 0:
            out.append(base[:8] + '.c')
        else:
            suf = str(k + 1)
            out.append(base[:8 - len(suf)] + suf + '.c')
    return out


def run(cmd, timeout=None):
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, cwd=B.REPO)
        return p.stdout + p.stderr
    except subprocess.TimeoutExpired:
        return 'timeout'


def insert_rows(lines, header_re, rows):
    """Add ROWS at the end of the markdown table whose header line matches HEADER_RE."""
    for k, line in enumerate(lines):
        if re.match(header_re, line):
            e = k
            while e + 1 < len(lines) and lines[e + 1].startswith('|'):
                e += 1
            return lines[:e + 1] + rows + lines[e + 1:]
    return lines + rows


def main():
    args = sys.argv[1:]
    if not args or args[0].startswith('--'):
        sys.exit(__doc__)
    path = args[0]
    opt = {}
    names = []
    k = 1
    while k < len(args):
        a = args[k]
        if a in ('--wip', '--title', '--runs'):
            opt[a] = args[k + 1]
            k += 2
        elif a.startswith('--'):
            opt[a] = True
            k += 1
        else:
            names.append(a)
            k += 1
    text, defs, funcs, runs, keep, nxt, group = S.plan(path)
    S.describe(funcs, runs, keep, nxt, group)
    base = os.path.splitext(os.path.basename(path))[0]
    if not names:
        names = auto_names(base, len(runs))
    if len(names) != len(runs):
        sys.exit(f'{len(runs)} runs, {len(names)} file names given')
    for n in names:
        if not B.DOS83.match(n):
            sys.exit(f'{n}: not an 8.3 lower-case name')
        target = os.path.join(B.SRC, n)
        if os.path.exists(target) and os.path.abspath(target) != os.path.abspath(path):
            sys.exit(f'{n}: already exists in src/ - choose another name')
    wip = opt.get('--wip') or os.path.join('wip', (base[:5] + 'wip')[:8] + '.c')
    title = title_of(text, opt.get('--title'))
    protos = {}
    for n, s, e in defs:
        p = signature(text, s, e)
        if p:
            protos[n] = p

    created = S.write(path, text, defs, runs, keep, names, None, wip)
    print('written: ' + ', '.join(created))
    # every definition of FILE must land in one of the files (a function the plan does not know -
    # missing from functions.csv - used to vanish)
    written = set()
    for c in created:
        written |= {n for n, _, _ in S.definitions(open(os.path.join(B.SRC, c), encoding='latin-1').read())}
    lost = [n for n, _, _ in defs if n not in written]
    if lost:
        print('WARNING: not written anywhere (copy them by hand): ' + ', '.join(lost))

    # prototypes and headers
    for r, name in zip(runs, names):
        p = os.path.join(B.SRC, name)
        added = add_prototypes(p, protos)
        if added:
            print(f'{name}: declared ' + ', '.join(re.search(r'(\w+)\s*\(', x).group(1) for x in added))
        rng = f'SC3.EXE 0x{r[0]["addr"]:05X}-0x{r[-1]["next"] - 1:05X}'
        set_header(p, f'/* {title + ", " if title else ""}{rng}: ' + ', '.join(f['name'] for f in r) + '. */\n')
    if keep:
        p = os.path.join(B.SRC, wip)
        added = add_prototypes(p, protos)
        if added:
            print(f'{wip}: declared ' + ', '.join(re.search(r'(\w+)\s*\(', x).group(1) for x in added))
        kr = ', '.join(f'{f["name"]} (0x{f["addr"]:05X})' for f in keep)
        set_header(p, f'/* {title + ", " if title else ""}drafts: {kr}. */\n')

    # full build
    if '--no-build' not in opt:
        out = run([sys.executable, '-I', os.path.join(HERE, 'build.py')])
        diff = [x for x in out.splitlines() if 'differing code in' in x or ': differs' in x]
        last = [x for x in out.splitlines() if 'IMAGE' in x or 'image differs' in x]
        print('build: ' + (last[-1].split(' ->')[0] if last else out.strip().splitlines()[-1] if out.strip() else '?'))
        for x in diff:
            print('  ' + x.strip())

    # drafts
    behaviour = []
    if keep and '--no-equiv' not in opt:
        n = opt.get('--runs', '300')
        for f in keep:
            out = run([sys.executable, '-I', os.path.join(HERE, 'equiv.py'), os.path.join('src', wip), f['name'],
                       '--runs', n], timeout=600)
            line = out.strip().splitlines()[-1] if out.strip() else '?'
            m = re.search(r'(\d+)% of the original', line)
            print(f'  {f["name"]}: {line}')
            behaviour.append((f['name'], m.group(1) + '%' if m else line))

    # README rows
    nmatch = sum(len(r) for r in runs)
    rows = []
    if runs:
        files = ', '.join(f'`{n}`' for n in names)
        ranges = ', '.join(f'0x{r[0]["addr"]:05X}–0x{r[-1]["next"] - 1:05X}' for r in runs)
        rows.append(f'| {files} | {ranges}: {title or "?"} — {nmatch} functions | match |')
    if keep:
        rows.append(f'| `{wip}` | ' + ', '.join(f'`{f["name"]}`' for f in keep) + ' | draft |')
    brows = [f'| `{nm}` | `{wip}` | {pc} |' for nm, pc in behaviour]
    print('\nREADME rows:\n' + '\n'.join(rows + brows))
    if '--readme' in opt:
        lines = open(README, encoding='utf-8').read().split('\n')
        lines = insert_rows(lines, r'\| file \| original \| state \|', rows)
        if brows:
            lines = insert_rows(lines, r'\| function \| file \| instructions executed \|', brows)
        open(README, 'w', encoding='utf-8').write('\n'.join(lines))
        print('added to src/README.md')


if __name__ == '__main__':
    main()
