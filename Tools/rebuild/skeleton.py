"""The start of a C file for a range of functions: declarations ready, bodies to write.

    python Tools/rebuild/skeleton.py LO HI [-o src/FILE.c] [--title TEXT]

For the functions of [LO, HI) (hex; Ghidra's and the ones it missed) it writes:
  * a header comment "<title>, SC3.EXE LO-HI: ..." (English, the repository's rule);
  * #include of the headers of src/ that define the structs the declarations below use;
  * a prototype for every function the range calls outside itself - the one of src/ (a
    definition wins over a declaration), else Ghidra's signature turned into a comment for you
    to fix - and for the range's own functions called before their definition;
  * an `extern` for every global the range refers to - the declaration found in src/, else
    `extern char dat_xxxxxx[];` with the string it points to, if any;
  * one empty definition per function with its address, size, Ghidra's signature and the
    prototype from src/ when one exists (calls into the range from written code define it).
Without -o the text goes to stdout. An existing file is never overwritten.
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import build as B                                          # noqa: E402
from find_missed import load_img, candidates               # noqa: E402
from module_brief import c_sources, ghidra_sigs, string_at  # noqa: E402
from cstruct import Structs                                 # noqa: E402


def struct_homes():
    """{struct name: header file name} for the structs defined in src/*.h."""
    out = {}
    for f in sorted(os.listdir(B.SRC)):
        if f.endswith('.h'):
            for m in re.finditer(r'\bstruct\s+(\w+)\s*\{', open(os.path.join(B.SRC, f), encoding='latin-1').read()):
                out.setdefault(m.group(1), f)
    return out


def all_prototypes():
    """{function: (prototype, file)}: its definition in src/ (outside wip first), else the declaration
    most files agree on - declarations differ between files (argument names, sometimes types)."""
    proto = re.compile(r'^([A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{]*\))\s*(;|\n(?:[ \t]+(?:[^\n;{}()]+;[ \t]*)+\n)*\{)', re.M)
    defs, decls = {}, {}
    for d in (B.SRC, os.path.join(B.SRC, 'wip')):
        for f in sorted(os.listdir(d)):
            if not f.endswith(('.c', '.h')):
                continue
            rel = os.path.relpath(os.path.join(d, f), B.SRC)
            for m in proto.finditer(open(os.path.join(d, f), encoding='latin-1').read()):
                sig = ' '.join(m.group(1).split())
                if m.group(2) in ('if', 'while', 'for', 'switch', 'return'):
                    continue
                if m.group(3) != ';':
                    if m.group(2) not in defs or defs[m.group(2)][1].startswith('wip'):
                        defs[m.group(2)] = (sig, rel)
                else:
                    decls.setdefault(m.group(2), {}).setdefault(sig, []).append(rel)
    out = {n: max(v.items(), key=lambda kv: len(kv[1])) for n, v in decls.items()}
    out = {n: (sig, files[0]) for n, (sig, files) in out.items()}
    out.update(defs)
    return out


def declared_in(header):
    text = open(os.path.join(B.SRC, header), encoding='latin-1').read()
    return set(re.findall(r'\b(\w+)\s*\([^;{}]*\)\s*;', text)) | set(re.findall(r'\b(\w+)\s*(?:\[[^\]]*\])*\s*;', text))


def main():
    args = sys.argv[1:]
    if len(args) < 2:
        sys.exit(__doc__)
    lo, hi = int(args[0], 16), int(args[1], 16)
    out = args[args.index('-o') + 1] if '-o' in args else None
    if out and os.path.exists(out):
        sys.exit(f'{out} exists: not overwritten')
    title = args[args.index('--title') + 1] if '--title' in args else 'TODO title'
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    img = load_img()
    funcs_c, data_c = c_sources()
    gsig = ghidra_sigs()
    name = lambda a: img.fnames.get(a, 'sub_%06x' % a)
    missed = {a for a, _ in candidates(img, lo, hi)}
    starts = sorted({a for a in img.starts if lo <= a < hi} | {a for a in missed if lo <= a < hi})
    allstarts = sorted(set(img.starts) | missed)
    own = {name(a) for a in starts}

    calls, data = [], []
    for k, a in enumerate(starts):
        nxt = [s for s in allstarts if s > a]
        end = min(nxt[0] if nxt else hi, img.ends.get(a, hi) if a in img.ends else hi)
        for i in md.disasm(img.le.read(a, max(end - a, 1)), a):
            if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x'):
                t = int(i.op_str, 16)
                if t in img.fnames or t in img.starts or not lo <= t < hi:
                    if name(t) not in calls:
                        calls.append(name(t))
            for f in range(i.size):
                fx = img.fixups.get(i.address + f)
                if fx and img.dbase <= fx[1] < img.dbase + img.dvs + 0x40000 and fx[1] not in data:
                    data.append(fx[1])

    homes = struct_homes()
    headers = set()
    protos = []
    allp = all_prototypes()
    for n in calls:
        if n in allp:
            sig = allp[n][0]
            for s in re.findall(r'struct\s+(\w+)', sig):
                if s in homes:
                    headers.add(homes[s])
            if n in own and n in funcs_c and funcs_c[n][1] == 'def':
                continue
            protos.append((n, sig + ';'))
        elif n not in own:
            a = next((x for x, nm in img.fnames.items() if nm == n), None)
            protos.append((n, f'/* TODO: {n} - Ghidra: {gsig.get(a, "?")} */'))
    externs, pending_h = [], []
    for t in sorted(data):
        dn = img.dnames.get(t)
        decl = data_c.get(dn) if dn else None
        if decl and decl[0].endswith('.h'):
            pending_h.append((decl[0], f'extern {decl[1]};'))
        elif decl:
            externs.append(f'extern {decl[1]};')
            for s in re.findall(r'struct\s+(\w+)', decl[1]):
                if s in homes:
                    headers.add(homes[s])
        else:
            nm = dn or 'dat_%06x' % t
            txt = string_at(img, t)
            externs.append(f'extern char {nm}[];' + (f'                 /* "{txt[:40]}" */' if txt else ''))

    for h, e in pending_h:                     # declared in a header: include it unless it is new
        if h in headers or h == 'mship.h':
            headers.add(h)
        else:
            externs.append(e)
    known = set()
    for h in headers:
        known |= declared_in(h)
    protos = [p for n, p in protos if n not in known]
    externs = [e for e in externs if not re.search(r'\b(\w+)\s*(?:\[[^\]]*\])*;', e) or
               re.search(r'\b(\w+)\s*(?:\[[^\]]*\])*;', e).group(1) not in known]
    lines = [f'/* {title}, SC3.EXE 0x{lo:X}-0x{hi - 1:X}: ' + ', '.join(name(a) for a in starts) + '. */']
    if any('abs(' in p for p in protos):
        lines.append('#include <stdlib.h>')
    for h in sorted(headers):
        lines.append(f'#include "{h}"')
    lines.append('')
    lines += externs
    if externs:
        lines.append('')
    lines += protos
    lines.append('')
    for k, a in enumerate(starts):
        n = name(a)
        nxt = min([s for s in allstarts if s > a] + [hi])
        src = funcs_c.get(n)
        head = src[2] if src else f'void {n}(void)'
        lines.append(f'/* {a:#07x}, {nxt - a} bytes; Ghidra: {gsig.get(a, "missed by Ghidra")} */')
        lines.append(head)
        lines.append('{')
        lines.append('}')
        lines.append('')
    text = re.sub(r'\n{3,}', '\n\n', '\n'.join(lines)).rstrip('\n') + '\n'
    if out:
        open(out, 'w', encoding='latin-1').write(text)
        print(f'written {out}: {len(starts)} functions, {len(protos)} prototypes, {len(externs)} globals')
    else:
        print(text)


if __name__ == '__main__':
    main()
