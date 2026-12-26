"""Read the GCC debug records (stabs inside ECOFF .mdebug) that are in the game, as GCC 2.95 writes them for C++.

units() yields, for every original source file: its types, its functions (return type, parameters, locals) and its variables.
Types.decl() spells a type as C++. What a record doesn't say is in the mangled names (demangle.py): `const`, and the parameters of a method
that is only declared."""
import collections
import re
import struct

N_GSYM, N_FUN, N_STSYM, N_LCSYM, N_RSYM, N_SO, N_LSYM, N_SOL, N_PSYM, N_LBRAC, N_RBRAC = (
    0x20, 0x24, 0x26, 0x28, 0x40, 0x64, 0x80, 0x84, 0xA0, 0xC0, 0xE0)


# ---------------------------------------------------------------- where a source file stands

# The debug info spells one folder in several ways (C:/Projects/PS2, C:/projects/PS2, C:/Projects/Ps2, /Projects/Paradox). Windows doesn't tell them apart.
SPELLED = {"ps2": "PS2", "maths": "Maths", "paradox": "Paradox", "tools": "Tools", "xmen3": "XMen3"}


def game_source(name):
    """Where a source file of the debug records stands under src/, or None when it isn't one of the game's"""
    m = re.match(r"(?:[Cc]:)?[\\/][Pp]rojects[\\/](.*)", name)
    if not m:
        return None
    parts = []
    for p in re.split(r"[\\/]+", m[1]):
        if p == "..":
            parts.pop()
        elif p != ".":
            parts.append(SPELLED.get(p.lower(), p))
    return "/".join(parts)


# Files of the game's projects that are public source: LZO 1.04's minilzo
PUBLIC = ("Tools/compress/minilzo.cpp",)


# ---------------------------------------------------------------- ELF

class Elf:
    """Just enough of a 32-bit little-endian ELF: sections, symbols, bytes by address."""

    def __init__(self, path):
        with open(path, "rb") as f:
            self.data = d = f.read()
        if d[:4] != b"\x7fELF":
            raise SystemExit(f"{path} is not an ELF file")
        off, = struct.unpack_from("<I", d, 32)
        ent, num, strx = struct.unpack_from("<HHH", d, 46)
        rows = [struct.unpack_from("<10I", d, off + i * ent) for i in range(num)]
        self.list = [(self.cstr(rows[strx][4] + r[0]), r) for r in rows]     # several sections share the name .DVP.overlay..
        self.sections = dict(self.list)

    def cstr(self, p):
        return self.data[p:self.data.index(b"\0", p)].decode("latin-1")

    def section(self, name):
        r = self.sections[name]
        return self.data[r[4]:r[4] + r[5]]

    def symbols(self, kinds=(1, 2)):
        """[(address, size, name, is_function, is_global)] from .symtab, by address"""
        r = self.sections[".symtab"]
        strs = self.list[r[6]][1][4]
        out = []
        for n, value, size, info, _o, shndx in struct.iter_unpack("<IIIBBH", self.data[r[4]:r[4] + r[5]]):
            if info & 15 in kinds and shndx and n:
                out.append((value, size, self.cstr(strs + n), info & 15 == 2, info >> 4 != 0))
        return sorted(out)

    def read(self, addr, size):
        for _n, r in self.list:
            if r[2] & 2 and r[1] != 8 and r[3] <= addr and addr + size <= r[3] + r[5]:
                p = r[4] + addr - r[3]
                return self.data[p:p + size]
        return None


def mdebug_files(elf):
    """[(file name as recorded, start address, [(stab code or None, value, string, index)])]"""
    sec = elf.sections[".mdebug"]
    d, base = elf.section(".mdebug"), sec[4]
    head = struct.unpack_from("<23I", d, 4)
    sym, strs, nfd, fds = head[8] - base, head[14] - base, head[17], head[18] - base
    for i in range(nfd):
        adr, rss, issb, _cb, isymb, csym = struct.unpack_from("<6I", d, fds + 72 * i)
        text = lambda o: d[strs + issb + o:d.index(b"\0", strs + issb + o)].decode("latin-1")
        recs, joined = [], ""
        for j in range(csym):
            iss, value, bits = struct.unpack_from("<III", d, sym + 12 * (isymb + j))
            idx = bits >> 12
            code = idx & 0xFF if idx & 0xFFF00 == 0x8F300 else None
            s = text(iss) if iss != 0xFFFFFFFF else ""
            if code is not None and s.endswith("\\"):        # long records continue in the next one
                joined += s[:-1]
                continue
            recs.append((code, value, joined + s if code is not None else s, idx))
            if code is not None:
                joined = ""
        so = [s for code, _value, s, _i in recs if code == N_SO and s]
        yield next((s for s in so if not s.endswith("/")), text(rss) if rss != 0xFFFFFFFF else ""), adr, recs


# ---------------------------------------------------------------- types

SHORT = {"long int": "long", "long unsigned int": "unsigned long", "long long int": "long long", "long long unsigned int": "unsigned long long",
         "short int": "short", "short unsigned int": "unsigned short", "__wchar_t": "wchar_t"}
PRIM = {"int", "char", "unsigned int", "signed char", "unsigned char", "float", "double", "long double", "bool", "void", "complex int", "complex float",
        "complex double", "complex long double", "__int128_t", "__uint128_t", "__vtbl_ptr_type"} | set(SHORT)
# In this release of the compiler `long long` has 128 bits
SIZE = {"char": 1, "signed char": 1, "unsigned char": 1, "short int": 2, "short unsigned int": 2, "int": 4, "unsigned int": 4, "bool": 4, "float": 4,
        "long int": 8, "long unsigned int": 8, "long long int": 16, "long long unsigned int": 16, "double": 8, "long double": 8, "__wchar_t": 4,
        "__int128_t": 16, "__uint128_t": 16, "__vtbl_ptr_type": 8}

Field = collections.namedtuple("Field", "name type offset bits access")                  # offset in bits; None: a static member, and bits is its mangled name
Base = collections.namedtuple("Base", "type offset virtual access")
Method = collections.namedtuple("Method", "name type args access const static index")     # args: as mangled, or the whole mangled name of a destructor
Record = collections.namedtuple("Record", "kind size bases fields methods vptr")         # vptr: its offset in bits when this very class has one
ACCESS = {"0": "private", "1": "protected", "2": "public"}


class Types:
    """The type table of one source file. A node is a tuple: ("ref", number), ("ptr", node), ("record", Record), ("enum", [(name, value)]) and so on."""

    NUMBER = re.compile(r"\d+")
    parameters = {}            # {(class, member) or a typedef's name: "int, float"} for pointers to functions, whose parameters aren't recorded

    static_members = {}        # {mangled name: (bytes, is it in .rodata)}: the records have a table among them without its length, and never say const

    outer = {}                 # {a class inside another: that one}
    # Array types that had an alignment attribute. No record says so, but the attribute gives the typedef an array type of its own, with another number than a plain
    # array of the same shape (float x[4]) has in the same file; without one they share it. For the first three no use of the number stands at an offset that contradicts it,
    # and the code agrees: g_Start_Taunt.vecPos_Player[ii][0] in Press_Start_To_Join adds the member's offset last, which the compiler does only when the type is aligned
    # to more than its element. So their number means the typedef wherever it occurs (`own_number`).
    # Sony's are from libvu0.h, where they have the attribute; here only their names prove their use, because plain arrays have the same numbers.
    own_number = ("pxVec4f", "pxVec4i", "pxMatrix44")
    aligned = dict.fromkeys(own_number + ("sceVu0IVECTOR", "sceVu0FVECTOR", "sceVu0FMATRIX"), 16)

    def __init__(self):
        self.t = {}            # number -> node
        self.name = {}         # number -> ("typedef" | "tag", name)
        self.alias = {}        # number of an array type -> the name in `aligned` that it stands for
        self.xrefs = set()     # the tags it only refers to
        self.owner = None      # what is being spelled: a key of `parameters`

    def parse(self, s, i=0):
        c = s[i]
        if c.isdigit():
            m = self.NUMBER.match(s, i)
            n, i = int(m.group(0)), m.end()
            if i < len(s) and s[i] == "=":
                self.t[n], i = self.parse(s, i + 1)
                if self.t[n] == ("ref", n):                  # "22=22": void
                    self.t[n] = ("void",)
            return ("ref", n), i
        if c == "@":
            if s[i + 1].isdigit():                           # a pointer to a member: class, type
                cls, j = self.parse(s, i + 1)
                n, j = self.parse(s, j + 1)
                return ("member", cls, n), j
            return self.parse(s, s.index(";", i) + 1)        # an attribute, "@s32;"
        if c == "-":                                         # a built-in type, bool
            return ("range",), s.index(";", i) + 1
        if c == "r":
            j = i
            for _ in range(3):
                j = s.index(";", j) + 1
            return ("range",), j
        if c in "*&fkB":
            n, j = self.parse(s, i + 1)
            return ({"*": "ptr", "&": "reference", "f": "func", "k": "const", "B": "volatile"}[c], n), j
        if c == "#":
            if s[i + 1] == "#":
                n, j = self.parse(s, i + 2)
                return ("method", None, n, None), j + 1
            cls, j = self.parse(s, i + 1)
            ret, j = self.parse(s, j + 1)
            args = []
            while s[j] == ",":
                n, j = self.parse(s, j + 1)
                args.append(n)
            return ("method", cls, ret, args), j + 1
        if c == "x":
            j = s.index(":", i)
            self.xrefs.add(("xref", s[i + 1], s[i + 2:j]))
            return ("xref", s[i + 1], s[i + 2:j]), j + 1
        if c == "a":
            _idx, j = self.parse(s, i + 1) if s[i + 1] != "r" else (None, i + 2)
            _idx, j = self.parse(s, j)                       # "ar1;0;24;2": an array over a range of type 1
            m = re.compile(r";(-?\d+);(-?\d+);").match(s, j)
            lo, hi = (int(x, 8) if len(x) > 1 and x[0] == "0" else int(x) for x in m.groups())
            elt, j = self.parse(s, m.end())
            return ("array", (-1 if hi == 0xFFFFFFFF else hi) - lo + 1, elt), j
        if c == "e":
            j, vals = i + 1, []
            while s[j] != ";":
                k = s.index(",", j)
                n, v = s[j:k].rsplit(":", 1)
                vals.append((n, int(v)))
                j = k + 1
            return ("enum", vals), j + 1
        if c in "su":
            return self.parse_record(s, i)
        raise ValueError(f"stab type {s[i:i + 40]!r}")

    def parse_record(self, s, i):
        m = self.NUMBER.match(s, i + 1)
        size, j, bases, fields, methods, vptr = int(m.group(0)), m.end(), [], [], [], None
        if s[j] == "!":
            m = re.compile(r"!(\d+),").match(s, j)
            j = m.end()
            for _ in range(int(m[1])):
                virtual, access = s[j] == "1", ACCESS[s[j + 1]]
                m = re.compile(r"(\d+),").match(s, j + 2)
                n, j = self.parse(s, m.end())
                bases.append(Base(n, int(m[1]), virtual, access))
                j += 1
        while s[j] != ";":
            k = s.index(":", j)
            n = s[j:k]
            if s[k + 1] == ":":
                j = k + 2
                while s[j] != ";":
                    typ, j = self.parse(s, j)
                    k = s.index(";", j + 1)
                    args, access, cv, kind = s[j + 1:k], ACCESS[s[k + 1]], s[k + 2], s[k + 3]
                    j, index = k + 4, None
                    if kind == "*":
                        m = re.compile(r"(\d+);").match(s, j)
                        index = int(m[1])
                        _context, j = self.parse(s, m.end())
                        j += 1
                    methods.append(Method(n, typ, args, access, cv in "BD", kind == "?", index))
                j += 1
                continue
            access, k = "public", k + 1
            if s[k] == "/":
                access, k = ACCESS[s[k + 1]], k + 2
            typ, k = self.parse(s, k)
            if s[k] == ":":
                j = s.index(";", k)
                fields.append(Field(n, typ, None, s[k + 1:j], access))
                j += 1
                continue
            m = re.compile(r",(\d+)(?:,(\d+))?;").match(s, k)
            j = m.end()
            if n.startswith("$vf"):
                vptr = int(m[1])
            else:
                fields.append(Field(n, typ, int(m[1]), int(m[2]), access))
        j += 1
        if s[j:j + 1] == "~":                                # which class the pointer to the virtual table came from
            j = s.index(";", j) + 1
        return ("record", Record("union" if s[i] == "u" else "struct", size, bases, fields, methods, vptr)), j

    def define(self, stab):
        """A 'name:t...' or 'name:T...' record. A C++ class has "Tt": its tag is a type name as well.  -> (number, name, kinds)"""
        n, rest = re.match(r"((?:[^:]|::)*):(.*)", stab, re.S).groups()
        kinds = re.match(r"[tT]+", rest).group(0)
        node, _i = self.parse(rest, len(kinds))
        if n.strip():
            if "T" in kinds:
                self.name[node[1]] = ("tag", n)
            elif node[1] not in self.name:
                self.name[node[1]] = ("typedef", n)
                if n in self.own_number:
                    self.alias[self.t[node[1]][1]] = n
        return node[1], n, kinds

    # -- following references
    def strip(self, node):
        """the type behind numbers and typedefs"""
        while node[0] == "ref" and node[1] in self.t and not (self.name.get(node[1], (0, ""))[1] in PRIM):
            node = self.t[node[1]]
        return node

    def unnamed(self, node):
        """the type behind numbers that have no name of their own"""
        while node[0] == "ref" and node[1] not in self.name and node[1] in self.t:
            node = self.t[node[1]]
        return node

    def primitive(self, node):
        """the name of a basic type, or None"""
        node = self.strip(node)
        return self.name[node[1]][1] if node[0] == "ref" and node[1] in self.name else None

    def bits(self, node):
        """size in bits, to tell bit-fields from ordinary members"""
        node = self.strip(node)
        p = self.primitive(node)
        if p in SIZE:
            return SIZE[p] * 8
        k = node[0]
        return {"ptr": 32, "reference": 32, "enum": 32}.get(k) or (node[1].size * 8 if k == "record" else self.bits(node[1]) if k in ("const", "volatile") else None)

    # -- C++ spelling
    def decl(self, node, name="", used=None, depth=0):
        """used: a set that collects (kind, name, needs its definition) of the types it takes"""
        k = node[0]
        put = lambda base: (base + " " + name).rstrip() if not name.startswith("[") else base + name
        again = lambda n, nm: self.decl(n, nm, used, depth)
        if k == "ref":
            if node[1] in self.name:
                kind, n = self.name[node[1]]
                if n in ("__builtin_va_list", "__gnuc_va_list"):         # GCC's first name for plain void *
                    return "void *" + name
                if n in PRIM:
                    return put({"__int128_t": "long128", "__uint128_t": "u_long128"}.get(n) or SHORT.get(n, n))
                if used is not None:
                    used.add((kind, n, True))
                return put(self.qualified(n))
            if node[1] in self.alias:
                if used is not None:
                    used.add(("typedef", self.alias[node[1]], True))
                return put(self.alias[node[1]])
            return again(self.t.get(node[1], ("void",)), name)
        if k == "void":
            return put("void")
        if k in ("const", "volatile"):
            return again(node[1], (k + " " + name).rstrip()) if self._shape(node[1]) == "ptr" else k + " " + again(node[1], name)
        if k == "xref":
            if used is not None:
                used.add(("tag", node[2], True))
            return put(node[2])                              # in C++ the tag is enough; types.h declares each one at its top
        if k in ("ptr", "reference"):
            u, star = None if used is None else set(), "*" if k == "ptr" else "&"
            named = node[1][0] == "ref" and (node[1][1] in self.name or node[1][1] in self.alias)
            wrap = not named and self._shape(node[1]) in ("func", "array", "method")
            out = self.decl(node[1], f"({star}{name})" if wrap else star + name, u, depth)
            if used is not None:                             # behind a pointer a class needs no definition
                used |= {(a, b, False) for a, b, _c in u}
            return out
        if k == "func":
            return again(node[1], f"{name}({self.parameters.get(self.owner, '')})")
        if k == "member":
            return again(node[2], f"{self.decl(node[1])}::{name}")
        if k == "array":
            return again(node[2], f"{name}[{node[1]}]")
        if k == "enum":
            return put("enum { " + ", ".join(f"{n} = {v}" for n, v in node[1]) + " }")
        if k == "record":
            return put(node[1].kind + " " + self.body(node[1], used, depth))
        raise ValueError(f"can't spell {node!r}")

    def qualified(self, name):
        return f"{self.outer[name]}::{name}" if name in self.outer else name

    def _shape(self, node):
        return self.unnamed(node)[0]

    def body(self, rec, used=None, depth=0, attrs=(), methods=(), owner="", access="public"):
        """The braces and members; attrs: {member index: text to put before its semicolon}; methods: [(access, declaration)] to put behind the members;
        access: the one that holds at the start, private in a `class`"""
        ind, out, members = "    " * (depth + 1), ["{"], {f.name for f in rec.fields}

        def section(wanted):
            nonlocal access
            if wanted != access:
                access = wanted
                out.append("    " * depth + access + ":")
        for i, f in enumerate(rec.fields):
            section(f.access)
            self.owner = (owner, f.name)
            if f.offset is None:
                text, (size, fixed) = self.decl(f.type, f.name, set(), depth + 1), self.static_members.get(f.bits, (0, False))
                node = self.strip(f.type)
                if node[0] == "array" and size and self.bits(node[2]):
                    text = text.replace("[0]", f"[{size * 8 // self.bits(node[2])}]", 1)
                out.append(f"{ind}static {'const ' if fixed else ''}{text};")
                continue
            full = self.bits(f.type)
            bf = f" : {f.bits}" if full and f.bits != full and rec.kind == "struct" and self.strip(f.type)[0] not in ("array", "record") else ""
            text = self.decl(f.type, f.name, used, depth + 1)
            if text.split(" ")[0] in members:                # a class that a member has its name from: `struct _atexit *_atexit`
                text = "struct " + text
            line = f"{ind}{text}{bf}{attrs[i] if i in attrs else ''};"
            out.append(f"{line:<52}// 0x{f.offset // 8:X}" if depth == 0 and rec.kind == "struct" else line)
        self.owner = None
        for wanted, text in methods:
            section(wanted)
            out.append(f"{ind}{text}")
        return "\n".join(out + ["    " * depth + "}"])


Func = collections.namedtuple("Func", "name addr static ret params locals header")     # name: mangled; header: the one that defines it, or ""


def units(elf, everything=False):
    """(file name, start address, Types, [(number, name, kinds) of the type records], [Func], [(variable, type, scope, address)])
    scope: "" for a global, "file" or "function" for a static. Only the game's own files, unless `everything`"""
    for recorded, adr, recs in mdebug_files(elf):
        src = game_source(recorded)
        if not src and not everything:
            continue
        ty, order, funcs, glob, cur, header = Types(), [], [], [], None, ""
        signed = lambda v: struct.unpack("<i", struct.pack("<I", v))[0]
        for code, value, s, _idx in recs:
            if code in (N_SO, N_SOL) and s and not s.endswith("/"):
                header = game_source(s) or s
                header = "" if header == (src or recorded) else header
            m = re.match(r"((?:[^:]|::)*):([A-Za-z(\d#*@])", s) if code is not None and ":" in s else None
            if not m or code in (N_SO, N_SOL):
                continue
            n, c = m.groups()
            at = m.end() - 1
            if code == N_LSYM and c in "tT":
                order.append(ty.define(s))
            elif code == N_FUN and c in "Ff":
                cur = Func(n, value, c == "f", ty.parse(s, at + 1)[0], [], [], header)
                funcs.append(cur)
            elif code == N_PSYM and c in "pv":
                cur.params.append((n, ty.parse(s, at + 1)[0], signed(value)))
            elif code == N_RSYM and c in "Pa":               # a parameter that has a register; "a": a structure passed by its address
                node, _ = ty.parse(s, at + 1)
                if all(p[0] != n for p in cur.params):
                    cur.params.append((n, node, None))
            elif code == N_RSYM and c == "r":
                cur.locals.append((n, ty.parse(s, at + 1)[0], None))
            elif code == N_LSYM and (c.isdigit() or c in "#*@"):
                cur.locals.append((n, ty.parse(s, at)[0], signed(value)))
            elif code in (N_GSYM, N_STSYM, N_LCSYM) and c in "GSV":
                glob.append((n, ty.parse(s, at + 1)[0], {"G": "", "S": "file", "V": "function"}[c], value))
            elif code is not None:
                raise ValueError(f"{recorded}: record {code:#x} {s[:80]!r}")
        yield src or recorded, adr, ty, order, funcs, glob
