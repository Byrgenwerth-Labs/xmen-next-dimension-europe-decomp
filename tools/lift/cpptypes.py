"""cpptypes.py: the classes, enumerations and typedefs of include/types.h, with their layouts, for lift.py. Offsets and sizes come from the comments in types.h,
which are the recorded ones; only structures inside others are laid out here."""
import os, re
BASE = {'char': 1, 'short': 2, 'int': 4, 'long': 8, 'float': 4, 'double': 8, 'void': 1, 'bool': 4, 'long long': 16}
TOKEN = r'[A-Za-z_][\w$]*|0[xX][0-9a-fA-F]+|\d+|@@|[^\s]'
VPTR = 'MEFile', 'VariableLink'                                 # the classes with a virtual table of their own: the pointer to it stands behind the members
WORDS = ('unsigned', 'signed', 'char', 'short', 'int', 'long', 'float', 'double', 'void')


class Types:
    def __init__(s, root=None, text=None):
        if text is None:
            with open(root + '/include/types.h', encoding='utf-8') as f:
                text = f.read()
        s.typedef, s.struct, s.enum, s.fixed, s.anon, s.cache = {}, {}, {}, {}, 0, {}
        s.align = {}                                        # of a typedef, a class, or a member ('@16') with an attribute
        lines = []
        depth = 0
        for l in text.split('\n'):
            if l.startswith(('#', 'template', '//')) or re.match(r'\s*(public|private|protected):', l):
                continue
            m = re.search(r'// 0x([0-9A-F]+)( bytes)?\s*$', l)
            body = re.sub(r'//.*', '', l).rstrip()
            plain = re.sub(r'__attribute__\s*\(\(.*?\)\)', '', body)
            if depth >= 1 and not m and (re.match(r'\s*(static|friend|virtual)\b', body) or '(' in plain and not plain.partition('(')[2].lstrip().startswith('*')):      # a method
                continue
            if re.match(r'typedef Px\w+<', body):
                n = re.search(r'(\w+);', body)[1]
                s.typedef[n] = ('struct', n)
                continue
            depth += body.count('{') - body.count('}')
            lines.append(body + (f" @@ {int(m[1], 16)}" if m and not m[2] else f" @@ {int(m[1], 16)}" if m else ''))
        t = '\n'.join(lines)
        t = re.sub(r'__attribute__\s*\(\(aligned\((\d+)\)\)\)', r' ATTR_A\1 ', t)
        t = re.sub(r'__attribute__\s*\(\(\w+\)\)', ' ', t)
        t = re.sub(r'(?m)^typedef float (\w+) __attribute__\(\(mode\(TI\)\)\)', r'typedef long long \1', t)      # four floats in one register: 16 bytes, as long128
        s.typedef['long128'] = s.typedef['u_long128'] = ('base', 'long long', False)
        for w, n in re.findall(r'^(?:typedef )?(class|struct|union|enum) (\w+)', t, re.M):
            s.typedef.setdefault(n, ('enum' if w == 'enum' else 'struct', n))
        for w, n in re.findall(r'^\s+(class|struct|union) (\w+) \{', t, re.M):
            s.typedef.setdefault(n, ('struct', n))
        s.tk, s.i = re.findall(TOKEN, t), 0
        while s.i < len(s.tk):
            s.decl()
        s.struct['__vtbl_entry'] = 'struct', [('delta', ('base', 'short', False), None, 0), ('index', ('base', 'short', False), None, 2), ('pfn', ('ptr', ('func', ('base', 'int', False))), None, 4)]
        s.typedef['__vtbl_ptr_type'] = 'struct', '__vtbl_entry'
        s.fixed['__vtbl_entry'] = 8
        for n in VPTR:
            kind, mem = s.struct[n]
            s.struct[n] = kind, mem + [('_vptr', ('ptr', ('struct', '__vtbl_entry')), None, None)]

    def peek(s, k=0):
        return s.tk[s.i + k] if s.i + k < len(s.tk) else ''

    def next(s):
        s.i += 1
        return s.tk[s.i - 1]

    def spec(s):
        words, T, td = [], None, False
        while True:
            p = s.peek()
            if p == 'typedef':
                td = True
                s.next()
            elif p in ('const', 'volatile', 'extern', 'static', 'register', 'inline', 'virtual'):
                s.next()
            elif p in ('struct', 'union', 'class') and T is None:
                s.next()
                tag = s.next() if s.peek() not in ('{',) else None
                bases = []
                if s.peek() == ':':
                    while s.peek() != '{':
                        w = s.next()
                        if w in s.struct:
                            bases.append(('', ('struct', w), None, 0))
                if s.peek() == '{':
                    s.next()
                    if not tag:
                        s.anon += 1
                        tag = f'anon{s.anon}'
                    mem = bases
                    while s.peek() not in ('}', ''):
                        mem = mem + s.decl()
                    s.next()
                    s.struct[tag] = p, mem
                T = 'struct', tag
                if s.peek().startswith('ATTR_A'):
                    s.align[tag] = int(s.next()[6:])
            elif p == 'enum' and T is None:
                s.next()
                tag = s.next() if s.peek() != '{' else None
                if s.peek() == '{':
                    s.next()
                    v, e = 0, {}
                    while s.peek() != '}':
                        n = s.next()
                        if s.peek() == '=':
                            s.next()
                            sign = 1
                            if s.peek() == '-':
                                s.next()
                                sign = -1
                            v = sign * int(s.next(), 0)
                        e.setdefault(v, n)
                        if e[v].startswith('NUM_'):
                            e[v] = n
                        v += 1
                        if s.peek() == ',':
                            s.next()
                    s.next()
                    if not tag:
                        s.anon += 1
                        tag = f'anone{s.anon}'
                    s.enum[tag] = e
                T = 'enum', tag
            elif p in WORDS:
                words.append(s.next())
            elif T is None and not words and (p in s.typedef or p == 'bool'):
                s.next()
                while s.peek() == ':' and s.peek(1) == ':':
                    s.i += 2
                    p = s.next()
                T = s.typedef.get(p, ('base', 'bool', False))
                T = ('named', p, T) if T[0] == 'base' or p in s.align else T
            else:
                break
        if words:
            w = [x for x in words if x not in ('unsigned', 'signed')]
            T = 'base', next((x for x in ('char', 'short', 'double', 'float', 'void') if x in w), 'long long' if w.count('long') > 1 else 'long' if 'long' in w else 'int'), 'unsigned' in words
        return T, td

    def declarator(s, T):
        """-> name, type, alignment"""
        while s.peek() in ('*', '&', 'const', 'volatile'):
            if s.next() in '*&':
                T = 'ptr', T
        name, inner, align = '', None, 0
        if s.peek() == '(' and s.peek(1) in ('*', '&', '('):
            s.next()
            start, d = s.i, 1
            while d:
                x = s.next()
                d += (x == '(') - (x == ')')
            inner = start, s.i - 1
        elif re.match(r'[A-Za-z_]', s.peek() or '1') and not s.peek().startswith('ATTR_'):
            name = s.next()
        dims, fn = [], False
        while s.peek() in ('[', '(') or s.peek().startswith('ATTR_A'):
            p = s.next()
            if p.startswith('ATTR_A'):
                align = int(p[6:])
            elif p == '[':
                e = ''
                while s.peek() != ']':
                    e += s.next()
                s.next()
                dims.append(int(e, 0) if e else 0)
            else:
                d = 1
                while d:
                    x = s.next()
                    d += (x == '(') - (x == ')')
                fn = True
        for d in reversed(dims):
            T = 'arr', T, d
        if fn:
            T = 'func', T
        if inner:
            i, tk = s.i, s.tk
            s.i, s.tk = inner[0], s.tk[:inner[1]] + [';']
            name, T, _a = s.declarator(T)
            s.tk, s.i = tk, i
        return name, T, align

    def decl(s):
        T, td = s.spec()
        out = []
        if T is None:
            s.next()
            return out
        if s.peek().startswith('ATTR_A'):
            s.next()
        while s.peek() == '@@':
            s.fixed[T[1]] = int((s.next(), s.next())[1])
        if s.peek() == ';':
            s.next()
            if s.peek() == '@@':                             # the size, behind a class; or the offset of a member without a name
                s.next()
                n = int(s.next())
                if T[0] == 'struct' and not T[1].startswith('anon'):
                    s.fixed[T[1]] = n
                else:
                    return [('', T, None, n)]
            return [('', T, None, None)] if T[0] == 'struct' and T[1].startswith('anon') else []
        while True:
            n, D, align = s.declarator(T)
            bits = None
            if s.peek() == ':':
                s.next()
                bits = int(s.next(), 0)
            if s.peek().startswith('ATTR_A'):
                align = int(s.next()[6:])
            if td:
                s.typedef[n] = D
                if align:
                    s.align[n] = align
            else:
                if align:
                    s.align[f'@{align}'] = align
                    D = 'named', f'@{align}', D
                out.append((n, D, bits, None))
            if s.peek() == ',':
                s.next()
                continue
            while s.peek() not in (';', ''):
                s.next()
            if s.peek():
                s.next()
            if s.peek() == '@@':
                s.next()
                off = int(s.next())
                if td:
                    if D[0] == 'struct':
                        s.fixed[D[1]] = off
                else:
                    out[-1] = out[-1][:3] + (off,)
            return out

    def res(s, T):
        while T and T[0] == 'named':
            T = T[2]
        return T

    def size(s, T):
        return s.sa(T)[0]

    def sa(s, T):
        if T[0] == 'named':
            z, a = s.sa(T[2])
            return z, max(a, s.align.get(T[1], 1))
        k = T[0]
        if k in ('ptr', 'enum', 'func'):
            return 4, 4
        if k == 'base':
            return BASE[T[1]], BASE[T[1]]
        if k == 'arr':
            z, a = s.sa(T[1])
            return z * T[2], a
        return s.layout(T[1])[1:]

    def layout(s, tag):
        """([(offset, name, type, size)], size, alignment)"""
        if tag in s.cache:
            return s.cache[tag]
        if tag not in s.struct:
            return [], s.fixed.get(tag, 0), 1
        kind, mem = s.struct[tag]
        off = bit = big = 0
        al, out = s.align.get(tag, 1), []
        for n, T, bits, at in mem:
            z, a = s.sa(T)
            al = max(al, a)
            if kind == 'union':
                out.append((0, n, T, z))
                big = max(big, z)
                continue
            if bits is not None:
                if at is not None and bit // 8 != at and bit % 8 == 0:
                    bit = at * 8
                if bit // (z * 8) != (bit + bits - 1) // (z * 8):
                    bit = (bit + z * 8 - 1) // (z * 8) * (z * 8)
                out.append((at if at is not None else bit // 8, n, T, (bits + 7) // 8, bit, bits))
                bit += bits
                off = (bit + 7) // 8
                continue
            o = at if at is not None else (off + a - 1) // a * a
            off = o + z
            bit = off * 8
            out.append((o, n, T, z))
        size = s.fixed.get(tag) or ((big if kind == 'union' else off) + al - 1) // al * al or 1
        r = s.cache[tag] = [x[:4] for x in out], size, al
        return r

    def parse(s, text):
        """a declaration -> (name, type)"""
        tk, i = s.tk, s.i
        s.tk, s.i = re.findall(TOKEN, re.sub(r'//[^\n]*', '', text)) + [';'], 0
        T, _td = s.spec()
        r = s.declarator(T)[:2] if T else ('', None)
        s.tk, s.i = tk, i
        return r
