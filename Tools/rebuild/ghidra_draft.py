"""Ghidra's decompilation of a module, with our names, as the first draft of its C.

    python Tools/rebuild/ghidra_draft.py ADDRESS [-o FILE]

Finds the code module that contains ADDRESS (data/rebuild/modules.csv) and the functions Ghidra
missed in it (find_missed.py), then runs Ghidra headless on the project read-only with
ghidra/DraftC.java: the names of src/names.csv are applied, the missed functions created, every
function given Watcom's register convention with the arguments of its prototype in src/, and
every function of the module is decompiled into build/draft/<start>.c (or FILE). The output is
Ghidra's text - a draft to write src/ from, never to commit.

Environment: GHIDRA_HOME (default ~/tools/ghidra_12.1.4_PUBLIC), GHIDRA_PROJECT = the project
directory and name separated by a colon (default: ../work/ghidra/proj:Game next to the
repository).
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                                   # noqa: E402
from find_missed import load_img, candidates        # noqa: E402
from module_brief import module_of, c_sources      # noqa: E402
import re                                           # noqa: E402


TYPE_WORDS = {'int', 'unsigned', 'signed', 'short', 'long', 'char', 'void', 'struct', 'const', 'volatile'}


def cls(t):
    """Width class of a C type for Ghidra: s8 u8 s16 u16 32, p for a pointer."""
    import protos_infer as P
    t = ' '.join(t.split())
    if '*' in t or '(' in t:
        return 'p'
    return P.c_class(t)


def write_infer(path):
    """address, result class, classes of EAX EDX EBX ECX - read off the callers (protos_infer.py)."""
    import protos_infer as P
    prog = P.Prog()
    res, argc, body, nsite = P.infer(prog)
    with open(path, 'w') as w:
        for a in sorted(nsite):
            c, _ = P.verdict_result(res[a], body.get(a, P.Counter()))
            args = [P.majority(argc[a][r], min_n=2, share=0.8) or '' for r in P.ARGS]
            w.write(f'{a:x}\t{c or ""}\t{",".join(args)}\n')


def write_protos(path):
    """name, 1 if it returns void, argument names, result class, argument classes - from the
    prototypes in src/."""
    funcs, _ = c_sources()
    with open(path, 'w') as w:
        for name, (f, kind, sig) in sorted(funcs.items()):
            m = re.match(r'(.*?)\b' + name + r'\s*\((.*)\)$', sig)
            if not m:
                continue
            ret, args = m.group(1).strip(), m.group(2).strip()
            void = '1' if ret.split()[-1:] == ['void'] and '*' not in ret else '0'
            names = []
            classes = []
            if '...' in args:
                continue
            if args and args != 'void':
                parts, depth, cur = [], 0, ''
                for ch in args + ',':
                    if ch == ',' and depth == 0:
                        parts.append(cur.strip())
                        cur = ''
                        continue
                    depth += {'(': 1, ')': -1}.get(ch, 0)
                    cur += ch
                for a in parts:
                    n = re.search(r'\(\s*\*\s*(\w+)\s*\)', a) or re.search(r'(\w+)\s*(\[.*\])?$', a)
                    nm = n.group(1) if n else ''
                    if not nm or nm in TYPE_WORDS or nm in names or len(a.split()) < 2 and '(' not in a:
                        nm = f'arg{len(names) + 1}'
                    names.append(nm)
                    t = a[:n.start(1)] + a[n.end(1):] if n and n.group(1) == nm else a
                    classes.append(cls(t))
            rc = '' if void == '1' else cls(re.sub(r'\b(static|extern|__cdecl|near|far)\b', '', ret))
            w.write(f'{name}\t{void}\t{",".join(names)}\t{rc}\t{",".join(classes)}\n')


def main():
    addr = int(sys.argv[1], 16)
    lo, hi, mname, kind = module_of(addr)
    out = sys.argv[sys.argv.index('-o') + 1] if '-o' in sys.argv else \
        os.path.join(B.BUILD, 'draft', f'{lo:06x}.c')
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    missed = [a for a, _ in candidates(load_img(), lo, hi)]
    protos = os.path.join(B.BUILD, 'draft', 'protos.tsv')
    os.makedirs(os.path.dirname(protos), exist_ok=True)
    write_protos(protos)
    infer = os.path.join(B.BUILD, 'draft', 'infer.tsv')
    write_infer(infer)
    ghidra = os.environ.get('GHIDRA_HOME', os.path.expanduser('~/tools/ghidra_12.1.4_PUBLIC'))
    proj = os.environ.get('GHIDRA_PROJECT',
                          os.path.join(os.path.dirname(B.REPO), 'work', 'ghidra', 'proj') + ':Game')
    pdir, pname = proj.rsplit(':', 1)
    cmd = [os.path.join(ghidra, 'support', 'analyzeHeadless'), pdir, pname, '-process', 'SC3.EXE',
           '-noanalysis', '-readOnly', '-scriptPath', os.path.join(HERE, 'ghidra'),
           '-postScript', 'DraftC.java', os.path.join(B.SRC, 'names.csv'), os.path.abspath(out),
           f'{lo:x}', f'{hi:x}', protos, ','.join(f'{a:x}' for a in missed) or '-', infer]
    print(f'module {mname} {lo:06x}-{hi:06x}, {len(missed)} missed functions; running Ghidra...')
    r = subprocess.run(cmd, capture_output=True, text=True)
    log = r.stdout + r.stderr
    for line in log.splitlines():
        if 'DraftC.java>' in line or 'ERROR' in line:
            print(line)
    if not os.path.exists(out) or r.returncode:
        sys.exit(log[-3000:])
    print(f'-> {out}')


if __name__ == '__main__':
    main()
