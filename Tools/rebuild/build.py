"""Build SC3.EXE from src/*.c plus the not yet decompiled parts of your own SC3.EXE.

    python Tools/rebuild/build.py [--only-matching] [--compile-only] [-v]

Steps:
  1. compile every src/*.c with Watcom C/C++ 10.0a (wcc386, run in DOSBox-X);
  2. compare every public function of every object with the original bytes (fixup fields
     are not compared) and report it;
  3. cut the original into modules (delink.py), replacing the address ranges of the compiled
     modules (all of them, or with --only-matching only those that match byte for byte);
  4. link with wlink 10.0a, compare the result with the original and bind the original
     DOS/4GW loader -> build/SC3.EXE.

Environment:
  SC3_ROOT     directory with sc3_game/SC3.EXE (default: the repository root)
  WATCOM_ROOT  directory that contains WATCOM\\ (BINB\\WCC386.EXE, BIN\\WLINK.EXE, H\\)
  DOSBOX       DOSBox-X binary (default: dosbox-x from PATH or the macOS application)

Compiler flags: CFLAGS below; a source may override them with a first line
/* wcc386: <flags> */. Sources and headers must have DOS 8.3 names (the compiler is a DOS
program). Names for C code: src/names.csv (address, name, func|data) — see src/README.md.
"""
import csv
import glob
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
from delink import Image, delink          # noqa: E402
from lecmp import compare, bind            # noqa: E402
from le import LE                          # noqa: E402
from omf import parse, functions, code_segs # noqa: E402

CFLAGS = '-otxn -s -4r -zq'
SRC = os.path.join(REPO, 'src')
DATA = os.path.join(REPO, 'data', 'rebuild')
BUILD = os.path.join(REPO, 'build')
DOS83 = re.compile(r'^[a-z0-9_]{1,8}\.(c|h)$')
_SCRATCH = []


def scratch(name):
    """A work directory private to this process (build/tmp/PID/name), removed when it exits
    (kept with SC3_KEEP_TMP=1): parallel runs of try/search/permute/equiv/variants do not
    overwrite each other's compiles, so no per-agent mirror of the repository is needed."""
    if not _SCRATCH:
        _SCRATCH.append(os.path.join(BUILD, 'tmp', str(os.getpid())))
        if not os.environ.get('SC3_KEEP_TMP'):
            import atexit
            atexit.register(shutil.rmtree, _SCRATCH[0], True)
    return os.path.join(_SCRATCH[0], name)


def find_dosbox():
    for p in (os.environ.get('DOSBOX'), shutil.which('dosbox-x'),
              '/Applications/dosbox-x.app/Contents/MacOS/dosbox-x'):
        if p and os.path.exists(p):
            return p
    sys.exit('DOSBox-X not found: set DOSBOX')


def dosbox(mounts, batch, memsize=16):
    """Run a batch file in DOSBox-X without a window. mounts: {drive: host directory}.
    The 1994 DOS/4G extender of wcc386 page-faults with 64 MB; wlink needs more than 16 MB."""
    args = [find_dosbox(), '-silent', '-defaultconf', '-nopromptfolder',
            '-set', 'cpu cycles=max', '-set', f'dosbox memsize={memsize}']
    for drive, path in mounts.items():
        args += ['-c', f'mount {drive} "{os.path.realpath(path)}"']
    args += ['-c', batch, '-c', 'exit']
    subprocess.run(args, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=False)


def watcom_root():
    root = os.environ.get('WATCOM_ROOT')
    if not root or not os.path.exists(os.path.join(root, 'WATCOM', 'BINB', 'WCC386.EXE')):
        sys.exit('set WATCOM_ROOT to the directory that contains WATCOM\\BINB\\WCC386.EXE')
    return root


ENV = ('@echo off\r\nset WATCOM=C:\\WATCOM\r\nset PATH=C:\\WATCOM\\BINB;C:\\WATCOM\\BIN\r\n'
       'set INCLUDE=C:\\WATCOM\\H\r\nset DOS4G=QUIET\r\n')


def flags_of(text):
    m = re.match(r'\s*/\*\s*wcc386:(.*)\*/', text)
    return m.group(1).strip() if m else CFLAGS


def compile_batch(units, outdir):
    """Compile {base name (8.3, no extension): C text} in one DOSBox run; headers come from src/.
    Returns {base: (obj path or None, compiler messages)}."""
    shutil.rmtree(outdir, ignore_errors=True)
    os.makedirs(outdir)
    lines = [ENV, 'D:\r\n']
    for base, text in units.items():
        b = base.upper()
        open(os.path.join(outdir, b + '.C'), 'w', encoding='latin-1', newline='\r\n').write(text)
        lines.append(f'wcc386 {b}.C {flags_of(text)} -i=E:\\ -fo={b}.OBJ > {b}.ERR\r\n')
    open(os.path.join(outdir, 'CC.BAT'), 'w', newline='').write(''.join(lines))
    dosbox({'c': watcom_root(), 'd': outdir, 'e': SRC}, 'D:\\CC.BAT')
    res = {}
    for base in units:
        b = base.upper()
        obj, err = os.path.join(outdir, b + '.OBJ'), os.path.join(outdir, b + '.ERR')
        msg = open(err, encoding='latin-1').read() if os.path.exists(err) else ''
        msg = '\n'.join(x for x in msg.splitlines() if x.strip() and 'WATCOM' not in x)
        res[base] = (obj if os.path.exists(obj) else None, msg)
    return res


def compile_sources(sources):
    units = {os.path.splitext(os.path.basename(s))[0]: open(s, encoding='latin-1').read() for s in sources}
    res = compile_batch(units, os.path.join(BUILD, 'cc'))
    objs = {}
    for src in sources:
        obj, msg = res[os.path.splitext(os.path.basename(src))[0]]
        if not obj:
            print(f'{os.path.basename(src)}: compile failed\n{msg}')
            continue
        if msg:
            print(f'{os.path.basename(src)}:\n{msg}')
        objs[src] = obj
    return objs


def resolve(img, public):
    """Address of a public symbol of a compiled module: name_ (watcall) or _name (cdecl)."""
    base = public[:-1] if public.endswith('_') and not public.startswith('_') else public.lstrip('_')
    m = re.fullmatch(r'sub_([0-9a-f]{6})', base)
    if m:
        return int(m.group(1), 16)
    # names that start with '_' themselves (_dos_setvect_, __GETDS): try the forms in turn
    cands = [base]
    if public.endswith('_'):
        cands.append(public[:-1])
    if public.startswith('_'):
        cands.append(public[1:])
    cands.append(public)
    for c in cands:
        for a, n in img.fnames.items():
            if n == c:
                return a
    return None


def symbol_addr(img, sym):
    """Address of any external symbol of a compiled module (data first, then functions)."""
    if sym.startswith('_'):
        base = sym[1:]
        m = re.fullmatch(r'dat_([0-9a-f]{6})', base)
        if m:
            return int(m.group(1), 16)
        for a, n in img.dnames.items():
            if n == base:
                return a
    return resolve(img, sym)


def check_fixups(img, seg, off, length, a, origin, statics=None):
    """Compare the relocation targets of one function with the original. Returns problems.
    STATICS: {name: offset in the code segment} of the module's static data in _TEXT (-zc)."""
    bad = []
    statics = statics or {}
    for o, (kind, tgt, disp) in sorted(seg.targets.items()):
        if not off <= o < off + length or kind == 'other' or tgt is None:
            continue
        va = a + o - off
        if kind == 'abs':
            want = img.fixups.get(va, (None, None))[1]
        else:
            raw = img.le.read(va, 4)
            want = (va + 4 + int.from_bytes(raw, 'little', signed=True)) & 0xFFFFFFFF
        if tgt[0] == 'seg':
            if tgt[1] != '_TEXT':
                bad.append(f'+{o - off:#x}: refers to the module\'s own {tgt[1]} (not checked)')
                continue
            got = origin + disp
        elif tgt[1] in statics:
            got = origin + statics[tgt[1]] + disp
        else:
            base = symbol_addr(img, tgt[1])
            if base is None:
                bad.append(f'+{o - off:#x}: unknown symbol {tgt[1]}')
                continue
            got = base + disp
        if want is None:
            bad.append(f'+{o - off:#x}: relocation to {got:x}, none in the original')
        elif got & 0xFFFFFFFF != want:
            bad.append(f'+{o - off:#x}: {tgt[1]}{disp:+#x} = {got:x}, original {want:x}')
    return bad


def check_module(img, obj, verbose):
    """Compare every function of a compiled module. Returns (matching, {address: name}, code segment, lines)."""
    mod = parse(open(obj, 'rb').read())[0]
    seg, funcs = functions(mod)
    (si, _), = code_segs(mod)
    statics = {n: o for n, s, o in mod.lpubs if s == si}
    lines, pubs, ok = [], {}, True
    origin = None
    for name, off, length in funcs:
        a = resolve(img, name)
        if a is None:
            lines.append(f'  {name}: unknown function (add it to src/names.csv)')
            ok = False
            continue
        pubs[a] = name
        if origin is None:
            origin = a - off
        orig = img.le.read(a, length)
        masked = {x - off for x in seg.fix if off <= x < off + length}
        diff = [i for i in range(length) if i not in masked and seg.data[off + i] != orig[i]]
        place = '' if a - off == origin else f', offset in module {off:#x} != {a - origin:#x}'
        fixbad = check_fixups(img, seg, off, length, a, origin, statics)
        hard = [x for x in fixbad if 'not checked' not in x]
        state = 'match' if not diff and not place and not hard else \
            f'{len(diff)} bytes differ{place}' + (f', {len(hard)} wrong relocations' if hard else '')
        ok = ok and state == 'match'
        lines.append(f'  {a:06x} {name:32} {length:5}  {state}')
        if diff and verbose:
            lines.append(f'      first differences at +{[hex(i) for i in diff[:8]]}')
        for x in fixbad if verbose else hard:
            lines.append(f'      {x}')
    if mod.segs and any(s.size for s in mod.segs.values() if s.cls.upper() != 'CODE'):
        lines.append('  note: the module has data of its own; it is placed after the original data')
    return ok, pubs, seg, lines, origin


def load_names():
    path = os.path.join(SRC, 'names.csv')
    out = []
    if os.path.exists(path):
        for r in csv.DictReader(open(path, encoding='utf-8')):
            out.append((r['kind'], int(r['addr'], 16), r['name']))
    return out


def main():
    verbose = '-v' in sys.argv
    root = os.environ.get('SC3_ROOT', REPO)
    exe = os.path.join(root, 'sc3_game', 'SC3.EXE')
    if not os.path.exists(exe):
        sys.exit(f'{exe} not found: set SC3_ROOT')
    sources = sorted(glob.glob(os.path.join(SRC, '*.c')))
    for s in sources + glob.glob(os.path.join(SRC, '*.h')):
        if not DOS83.match(os.path.basename(s)):
            sys.exit(f'{os.path.basename(s)}: source names must be DOS 8.3, lower case')
    img = Image(exe, os.path.join(DATA, 'functions.csv'), os.path.join(DATA, 'flowrefs.csv'), load_names())

    objs = compile_sources(sources)
    repl = []
    nmatch = nfunc = 0
    for src, obj in objs.items():
        ok, pubs, seg, lines, origin = check_module(img, obj, verbose)
        print(f'{os.path.basename(src)}: ' + ('MATCH' if ok else 'differs'))
        print('\n'.join(lines))
        nfunc += len(pubs)
        nmatch += sum(1 for x in lines if x.endswith('match'))
        if pubs and (ok or '--only-matching' not in sys.argv):
            repl.append((obj, pubs, bytes(seg.data), seg.fix, origin))
    print(f'functions in C: {nfunc}, matching byte for byte: {nmatch}')
    if '--compile-only' in sys.argv:
        return

    out = os.path.join(BUILD, 'obj')
    shutil.rmtree(out, ignore_errors=True)
    wanted = set()
    for obj in objs.values():
        for mod in parse(open(obj, 'rb').read()):
            wanted |= {e for e in mod.exts if re.fullmatch(r'_dat_[0-9a-f]{6}', e)}
    for w in delink(img, out, repl, wanted=wanted):
        print('warning:', w)
    open(os.path.join(out, 'LINK.BAT'), 'w', newline='').write(ENV + 'D:\r\nwlink @SC3.LNK > LINK.LOG\r\n')
    dosbox({'c': watcom_root(), 'd': out}, 'D:\\LINK.BAT', memsize=64)
    log = open(os.path.join(out, 'LINK.LOG'), encoding='latin-1').read().strip()
    if log:
        print(log)
    if not os.path.exists(os.path.join(out, 'SC3.EXE')):
        sys.exit('link failed')
    orig, new = LE(exe), LE(os.path.join(out, 'SC3.EXE'))
    print('compare with the original:')
    ok, code_diff = compare(orig, new)
    if code_diff:
        funcs = sorted({img.chunk_of(a) for a in code_diff})
        print('  differing code in:', ', '.join(img.fnames.get(a, 'sub_%06x' % a) for a in funcs[:20]))
    bind(orig, new, os.path.join(BUILD, 'SC3.EXE'))
    print(('IDENTICAL IMAGE' if ok else 'image differs') + f' -> {os.path.join(BUILD, "SC3.EXE")}')


if __name__ == '__main__':
    main()
