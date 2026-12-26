"""Read the mangled names of GCC 2.95 (its old way, not the one of GCC 3).

demangle(name) -> Name, or None for a name that isn't mangled (extern "C", or a static variable).

    Set_Arcade_Opponent_Order__Fv                       a function of its own
    GetGroupNode__17PhysicsGroupArrayi18_PHYSIC_GROUP_TYPE   a method; the class counts as type 0 for the T and N codes
    __7VarLink, _$_7VarLink                             constructor, destructor
    __vc__8pjjVec4fi                                    operator[]

The types come as nodes like those of stabs.py, but with their names in them: ("name", "char"), ("ptr", node), ("const", node) ..."""
import collections
import re

Name = collections.namedtuple("Name", "cls method args const kind")          # kind: "function", "method", "constructor", "destructor", "operator"
BASIC = {"v": "void", "b": "bool", "c": "char", "s": "short", "i": "int", "l": "long", "x": "long long", "f": "float", "d": "double", "r": "long double", "w": "wchar_t"}
OPERATORS = {"as": "=", "nw": " new", "dl": " delete", "vn": " new[]", "vd": " delete[]", "ml": "*", "dv": "/", "md": "%", "pl": "+", "mi": "-", "eq": "==", "ne": "!=",
             "lt": "<", "gt": ">", "le": "<=", "ge": ">=", "nt": "!", "vc": "[]", "cl": "()", "apl": "+=", "ami": "-=", "amu": "*=", "aml": "*=", "adv": "/=", "ad": "&", "or": "|",
             "er": "^", "aa": "&&", "oo": "||", "pp": "++", "mm": "--", "ls": "<<", "rs": ">>", "rf": "->", "co": "~"}


class Reader:
    def __init__(self, s, types=()):
        self.s, self.i, self.types = s, 0, list(types)

    def number(self):
        m = re.compile(r"\d+").match(self.s, self.i)
        self.i = m.end()
        return int(m[0])

    def index(self):
        """the number of a T or N code: one digit, or more with a _ behind them"""
        m = re.compile(r"(\d\d+)_|(\d)").match(self.s, self.i)
        self.i = m.end()
        return int(m[1] or m[2])

    def class_name(self):
        if self.s[self.i] == "Q":
            m = re.compile(r"Q(?:_(\d+)_|(\d))").match(self.s, self.i)
            self.i = m.end()
            return "::".join(self.class_name() for _ in range(int(m[1] or m[2])))
        n = self.number()
        self.i += n
        return self.s[self.i - n:self.i]

    def type(self):
        c = self.s[self.i]
        if c.isdigit() or c == "Q":
            return ("name", self.class_name())
        self.i += 1
        if c == "T":
            return self.types[self.index()]
        if c == "G":                                         # a class that is passed by value
            return self.type()
        if c in "PRCV":
            return ({"P": "ptr", "R": "reference", "C": "const", "V": "volatile"}[c], self.type())
        if c in "US":
            _k, n = self.type()
            return ("name", {"U": "unsigned ", "S": "signed "}[c] + n)
        if c == "I":                                         # an integer by its size in bits, in hexadecimal: "I80" is the 128-bit one
            m = re.compile(r"_([0-9a-f]+)_|([0-9a-f]{2})").match(self.s, self.i)
            self.i = m.end()
            return ("name", f"int{int(m[1] or m[2], 16)}")
        if c == "A":
            m = re.compile(r"(\d*)_").match(self.s, self.i)
            self.i = m.end()
            return ("array", int(m[1]) + 1 if m[1] else 0, self.type())         # the name has the highest index
        if c == "F":
            inner = Reader(self.s, self.types)
            inner.i = self.i
            args = inner.arguments("_")
            self.i = inner.i + 1
            return ("func", self.type(), args)
        if c in BASIC:
            return ("name", BASIC[c])
        raise ValueError(f"mangled type {self.s[self.i - 1:]!r} in {self.s!r}")

    def arguments(self, end=""):
        out = []
        while self.i < len(self.s) and self.s[self.i] != end:
            c = self.s[self.i]
            if c == "N":
                self.i += 1
                count = self.index()
                new = [self.types[self.index()]] * count
            elif c == "e":
                self.i += 1
                new = [("name", "...")]
            else:
                new = [self.type()]
            out += new
            self.types += new
        return [] if out == [("name", "void")] else out


def demangle(name):
    if name.startswith("_GLOBAL_$"):                         # made by the compiler, "_GLOBAL_$I$" and the name of the file's first function or variable
        return None
    m = re.match(r"_[$.]_(.*)", name)
    if m:
        return Name(Reader(m[1]).class_name(), None, [], False, "destructor")
    for m in re.finditer(r"__(?=[CSV]*(?:\d|Q[\d_])|F)", name):
        head, rest = name[:m.start()], name[m.end():]
        if name[m.end():m.end() + 1] == "F":
            if not head:
                continue
            r = Reader(rest[1:])
            try:
                return Name(None, head, r.arguments(), False, "function") if rest[1:] else None
            except (ValueError, AttributeError, IndexError, TypeError):
                continue
        flags = re.match(r"[CSV]*", rest)[0]
        r = Reader(rest[len(flags):])
        try:
            cls = r.class_name()
            r.types.append(("name", cls))
            args = r.arguments()
        except (ValueError, AttributeError, IndexError, TypeError):
            continue
        if len(cls) == 0:
            continue
        operator = re.fullmatch(r"__(\w{2,3})", head)
        if operator and operator[1] in OPERATORS:
            return Name(cls, "operator" + OPERATORS[operator[1]], args, "C" in flags, "operator")
        return Name(cls, head or None, args, "C" in flags, "method" if head else "constructor")
    return None


def spell(node, name=""):
    """A type of a mangled name as C++, with `name` in its place"""
    k = node[0]
    if k == "name":
        return (node[1] + " " + name).rstrip() if not name.startswith("[") else node[1] + name
    if k in ("ptr", "reference"):
        star = "*" if k == "ptr" else "&"
        return spell(node[1], f"({star}{name})" if node[1][0] in ("func", "array") else star + name)
    if k in ("const", "volatile"):
        return spell(node[1], (k + " " + name).rstrip()) if node[1][0] == "ptr" else k + " " + spell(node[1], name)
    if k == "array":
        return spell(node[2], f"{name}[{node[1] or ''}]")
    if k == "func":
        return spell(node[1], f"{name}({', '.join(spell(a) for a in node[2])})")
    raise ValueError(node)
