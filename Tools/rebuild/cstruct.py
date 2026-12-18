"""The structs, prototypes and typed globals of src/, for tools that name what the code touches.

    python Tools/rebuild/cstruct.py STRUCT            the layout of struct STRUCT (offsets, sizes)
    python Tools/rebuild/cstruct.py STRUCT OFFSET     which field is at OFFSET (hex)

A small reader of the C in src/*.h and src/*.c (not a compiler): struct definitions with their
#pragma pack (1 inside "#pragma pack(1)" ... "#pragma pack()", natural alignment outside),
fields of the basic types, pointers, arrays, function pointers and nested structs; function
prototypes and definitions (return and parameter types); `extern` declarations of globals.
The first definition of a struct name wins (headers before .c files).
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
SRC = os.path.join(REPO, 'src')

BASE = {'char': 1, 'short': 2, 'int': 4, 'long': 4, 'float': 4, 'double': 8, 'void': 1}


class Type:
    """kind: 'base' (name, size, signed), 'ptr' (to), 'struct' (name), 'array' (of, n), 'fn'."""

    def __init__(self, kind, name=None, size=0, to=None, n=0, signed=True):
        self.kind, self.name, self.size, self.to, self.n, self.signed = kind, name, size, to, n, signed

    def __repr__(self):
        if self.kind == 'ptr':
            return f'{self.to!r} *'
        if self.kind == 'array':
            return f'{self.to!r}[{self.n}]'
        if self.kind == 'struct':
            return f'struct {self.name}'
        return self.name or self.kind


def strip_comments(text):
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group()), text, flags=re.S)
    return re.sub(r'//[^\n]*', '', text)


def base_type(words):
    """Type of a list of specifier words (no struct)."""
    ws = [w for w in words if w not in ('const', 'volatile', 'register', 'static', 'extern', '__far', '__near')]
    signed = 'unsigned' not in ws
    for b in ('char', 'short', 'long', 'float', 'double', 'void', 'int'):
        if b in ws:
            name = ('unsigned ' if not signed else 'signed ' if 'signed' in ws and b == 'char' else '') + b
            return Type('base', name, BASE[b], signed=signed)
    if 'unsigned' in ws or 'signed' in ws:
        return Type('base', 'unsigned' if not signed else 'int', 4, signed=signed)
    return Type('base', ' '.join(ws) or '?', 4)        # a typedef we do not know: 4 bytes


class Structs:
    def __init__(self):
        self.defs = {}                  # name -> [(offset, field name, Type)], size
        self.raw = {}                   # name -> (body text, pack)
        self.protos = {}                # function -> (Type, [(Type, name)])
        self.globals = {}               # name -> Type

    # ---- reading
    def read_tree(self, root=SRC):
        files = sorted(glob.glob(os.path.join(root, '*.h'))) + sorted(glob.glob(os.path.join(root, '*.c'))) + \
            sorted(glob.glob(os.path.join(root, 'wip', '*.c')))
        for f in files:
            self.read_text(open(f, encoding='latin-1').read())
        return self

    def read_text(self, text):
        text = strip_comments(text)
        pack = None
        pos = 0
        for m in re.finditer(r'#pragma\s+pack\s*\(\s*(\d*)\s*\)|\bstruct\s+(\w+)\s*\{', text):
            if m.group(1) is not None or m.group(0).startswith('#'):
                pack = int(m.group(1)) if m.group(1) else None
                continue
            name = m.group(2)
            i, d = m.end(), 1
            while d and i < len(text):
                d += {'{': 1, '}': -1}.get(text[i], 0)
                i += 1
            if name not in self.raw:
                self.raw[name] = (text[m.end():i - 1], pack)
        for m in re.finditer(r'^([A-Za-z_][\w \t\*]*?)\b(\w+)\s*\(([^;{}]*?)\)\s*(;|\{|\n\s+\w)', text, re.M):
            ret, name, params = m.group(1), m.group(2), m.group(3)
            if name in ('if', 'while', 'for', 'switch', 'return', 'sizeof') or ret.strip() in ('', 'return', 'else'):
                continue
            if name in self.protos and m.group(4) == ';':
                continue
            try:
                self.protos[name] = (self.parse_type(ret.split()), self.params(params))
            except Exception:
                pass
        for m in re.finditer(r'^extern\s+([^;()]+);', text, re.M):
            spec, decls = self.split_spec(m.group(1))
            for d in decls:
                t, n = self.declarator(spec, d)
                if n:
                    self.globals.setdefault(n, t)

    def split_spec(self, s):
        """'struct mobj *a, b[3]' -> (['struct', 'mobj'], ['*a', 'b[3]'])."""
        words = s.replace('*', ' * ').split()
        spec = []
        k = 0
        while k < len(words):
            w = words[k]
            if w == 'struct':
                spec += words[k:k + 2]
                k += 2
                continue
            if w in ('unsigned', 'signed', 'char', 'short', 'int', 'long', 'void', 'const', 'volatile',
                     'float', 'double', 'register', 'static', 'extern') or (not spec and k == 0):
                spec.append(w)
                k += 1
                continue
            break
        rest = ' '.join(words[k:])
        return spec, [x.strip() for x in rest.split(',') if x.strip()]

    def parse_type(self, words):
        words = [w for w in words if w]
        stars = sum(w.count('*') for w in words)
        words = [w.replace('*', '') for w in words if w.replace('*', '')]
        if 'struct' in words:
            t = Type('struct', words[words.index('struct') + 1])
        else:
            t = base_type(words)
        for _ in range(stars):
            t = Type('ptr', to=t)
        return t

    def declarator(self, spec, d):
        """Type and name of one declarator ('*p', 'a[3]', '(*fn)(int)')."""
        if '(' in d:
            m = re.search(r'\(\s*\*\s*(\w+)\s*\)', d)
            return Type('ptr', to=Type('fn')), (m.group(1) if m else None)
        m = re.match(r'^([\s*]*)(\w+)\s*((?:\[[^\]]*\]\s*)*)$', d)
        if not m:
            return None, None
        t = self.parse_type(spec)
        for _ in range(m.group(1).count('*')):
            t = Type('ptr', to=t)
        dims = re.findall(r'\[([^\]]*)\]', m.group(3))
        for dim in reversed(dims):
            try:
                n = int(eval(dim, {}, {})) if dim.strip() else 0
            except Exception:
                n = 0
            t = Type('array', to=t, n=n)
        return t, m.group(2)

    def params(self, s):
        out = []
        if s.strip() in ('', 'void'):
            return out
        depth, cur = 0, ''
        for ch in s + ',':
            if ch == ',' and depth == 0:
                p = cur.strip()
                cur = ''
                if p == '...':
                    continue
                if '(' in p:
                    m = re.search(r'\(\s*\*\s*(\w+)\s*\)', p)
                    out.append((Type('ptr', to=Type('fn')), m.group(1) if m else ''))
                    continue
                m = re.search(r'(\w+)\s*((?:\[[^\]]*\])*)$', p)
                words = p[:m.start()].replace('*', ' * ').split() if m else p.split()
                name = m.group(1) if m else ''
                if not words:                   # a type alone: 'int', 'char *'
                    words, name = p.replace('*', ' * ').split(), ''
                t = self.parse_type(words)
                if m and m.group(2):
                    t = Type('ptr', to=t)
                out.append((t, name))
                continue
            depth += {'(': 1, ')': -1}.get(ch, 0)
            cur += ch
        return out

    # ---- layout
    def size(self, t):
        if t is None:
            return 4
        if t.kind == 'base':
            return t.size
        if t.kind in ('ptr', 'fn'):
            return 4
        if t.kind == 'array':
            return self.size(t.to) * t.n
        if t.kind == 'struct':
            lay = self.layout(t.name)
            return lay[1] if lay else 0
        return 4

    def align(self, t):
        if t.kind == 'array':
            return self.align(t.to)
        if t.kind == 'struct':
            lay = self.layout(t.name)
            return max([self.align(f[2]) for f in lay[0]] or [1]) if lay else 1
        return min(self.size(t), 4) or 1

    def layout(self, name):
        if name in self.defs:
            return self.defs[name]
        if name not in self.raw:
            return None
        body, pack = self.raw[name]
        self.defs[name] = ([], 0)                       # recursion guard
        fields, off, maxal = [], 0, 1
        for decl in body.split(';'):
            decl = ' '.join(decl.split())
            if not decl or decl.startswith('#'):
                continue
            if '(' in decl:                              # a function pointer field
                m = re.search(r'\(\s*\*\s*(\w+)\s*\)', decl)
                spec, ds = [], []
                items = [(Type('ptr', to=Type('fn')), m.group(1) if m else '?')]
            else:
                spec, ds = self.split_spec(decl)
                items = [self.declarator(spec, d) for d in ds]
            for t, n in items:
                if t is None:
                    continue
                al = 1 if pack == 1 else min(self.align(t), pack or 4)
                maxal = max(maxal, al)
                off = (off + al - 1) // al * al
                fields.append((off, n, t))
                off += self.size(t)
        if pack != 1:
            off = (off + maxal - 1) // maxal * maxal
        self.defs[name] = (fields, off)
        return self.defs[name]

    def field_at(self, t, off, width=None):
        """Name of the field of struct type T at OFF: 'vel.angle', 'flags+1', 'pad48[1]'; None if
        T is not a known struct or OFF is outside."""
        if t is None or t.kind != 'struct':
            return None
        lay = self.layout(t.name)
        if not lay or off < 0 or (lay[1] and off >= lay[1]):
            return None
        best = None
        for fo, n, ft in lay[0]:
            if fo <= off < fo + max(self.size(ft), 1):
                best = (fo, n, ft)
        if not best:
            return None
        fo, n, ft = best
        rel = off - fo
        if ft.kind == 'struct':
            sub = self.field_at(ft, rel, width)
            return f'{n}.{sub}' if sub else n + (f'+{rel:#x}' if rel else '')
        if ft.kind == 'array':
            es = max(self.size(ft.to), 1)
            k, r = divmod(rel, es)
            if ft.to.kind == 'struct':
                sub = self.field_at(ft.to, r, width)
                return f'{n}[{k}]' + (f'.{sub}' if sub else '')
            return f'{n}[{k}]' + (f'+{r}' if r else '')
        return n + (f'+{rel}' if rel else '')

    def struct_at(self, t, off):
        """The innermost struct that starts exactly at OFF inside struct T (a lea of a nested struct
        or of an element of an array of structs), or None."""
        lay = self.layout(t.name) if t is not None and t.kind == 'struct' else None
        if not lay:
            return None
        for fo, n, ft in lay[0]:
            if fo <= off < fo + max(self.size(ft), 1):
                if ft.kind == 'struct':
                    return self.struct_at(ft, off - fo) or (ft if off == fo else None)
                if ft.kind == 'array' and ft.to.kind == 'struct':
                    r = (off - fo) % max(self.size(ft.to), 1)
                    return self.struct_at(ft.to, r) or (ft.to if r == 0 else None)
                return None
        return None

    def field_type(self, t, off):
        """Type of the field that starts at OFF (descending into nested structs), or None."""
        if t is None or t.kind != 'struct':
            return None
        lay = self.layout(t.name)
        if not lay:
            return None
        for fo, n, ft in lay[0]:
            if fo == off and ft.kind != 'struct':
                return ft
            if fo <= off < fo + self.size(ft):
                if ft.kind == 'struct':
                    return self.field_type(ft, off - fo)
                if ft.kind == 'array' and ft.to.kind == 'struct':
                    return self.field_type(ft.to, (off - fo) % max(self.size(ft.to), 1))
                return ft if fo == off else None
        return None


def main():
    s = Structs().read_tree()
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    name = sys.argv[1]
    lay = s.layout(name)
    if not lay:
        sys.exit(f'struct {name} not found')
    if len(sys.argv) > 2:
        print(s.field_at(Type('struct', name), int(sys.argv[2], 16)))
        return
    for off, n, t in lay[0]:
        print(f'  +{off:#05x} {s.size(t):4}  {t!r} {n}')
    print(f'size {lay[1]:#x}')


if __name__ == '__main__':
    main()
