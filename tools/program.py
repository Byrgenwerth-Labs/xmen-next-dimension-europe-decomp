"""The two programs that the tools compare: this one, and its sister, whose executable has all names, types and lines (config/game.json says which).

  here(), there()     a Program each: tables, executable, names of addresses
"""
import bisect
import csv
import json
import os
import pickle
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stabs

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
with open(os.path.join(ROOT, "config", "game.json"), encoding="utf-8") as _f:
    GAME = json.load(_f)
SISTER = os.path.join(os.path.dirname(ROOT), GAME["sister"])


def read_table(path):
    with open(path, encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


class Program:
    def __init__(self, root, exe):
        self.root, self.path = root, os.path.join(root, "orig", exe)
        self.elf = stabs.Elf(self.path)
        self.funcs = self.table("functions.csv")
        self.vars = self.table("variables.csv")
        self.by_name = {f["name"]: f for f in self.funcs}
        self.by_addr = {int(f["address"], 16): f for f in self.funcs}
        self.at = {}
        for s in self.table("symbols.csv"):
            if s["name"] not in ("gcc2_compiled.", "__gnu_compiled_c"):
                self.at.setdefault(int(s["address"], 16), s["name"])
        for f in self.funcs:
            self.at[int(f["address"], 16)] = f["name"]
        self.gp = struct.unpack_from("<I", self.elf.section(".reginfo"), 20)[0] if ".reginfo" in self.elf.sections else 0
        self.starts = sorted(int(v["address"], 16) for v in self.vars)
        self.var_at = {int(v["address"], 16): v for v in self.vars}

    def table(self, name):
        return read_table(os.path.join(self.root, "config", name))

    def name(self, a):
        return self.at.get(a, f"0x{a:X}")

    def words(self, f):
        size = int(f["size"])
        return struct.unpack(f"<{size // 4}I", self.elf.read(int(f["address"], 16), size))

    def variable(self, a):
        """the row of the variable that has this address inside, and how far inside; or None"""
        i = bisect.bisect_right(self.starts, a) - 1
        if i >= 0:
            v = self.var_at[self.starts[i]]
            if a - self.starts[i] < max(int(v["size"]), 1):
                return v, a - self.starts[i]
        return None

    def text(self, a):
        """the text that stands at this address, or None"""
        d = self.elf.read(a, 1)
        out = b""
        while d and d != b"\0" and len(out) < 300:
            out += d
            d = self.elf.read(a + len(out), 1)
        return out.decode("latin-1") if out and all(32 <= c < 127 or c in (9, 10, 13) or c >= 0xA0 for c in out) else None

    def records(self):
        """The debug records of each function (show.debug_records), kept in build/ because reading them takes seconds; nothing for a program without them"""
        import show
        if ".mdebug" not in self.elf.sections:
            return {}
        path = os.path.join(ROOT, "build", "sister", "records.cache")
        key = (self.path, os.path.getsize(self.path), os.path.getmtime(show.__file__), os.path.getmtime(stabs.__file__))
        try:
            with open(path, "rb") as f:
                have, records = pickle.load(f)
            if have == key:
                return records
        except (OSError, EOFError, pickle.PickleError, ValueError):
            pass
        records = show.debug_records(self.elf)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "wb") as f:
            pickle.dump((key, records), f)
        return records


_made = {}


def here():
    return _made.setdefault("here", None) or _made.__setitem__("here", Program(ROOT, GAME["exe"])) or _made["here"]


def there():
    if not os.path.isfile(os.path.join(SISTER, "orig", GAME["sister_exe"])):
        sys.exit(f"This needs the project of the American build, with its executable, as {SISTER} (README.md, \"With the American build\")")
    return _made.setdefault("there", None) or _made.__setitem__("there", Program(SISTER, GAME["sister_exe"])) or _made["there"]


class Compiled:
    """The sister with one of her files as it comes out when it is compiled the other way (build/sister/other, by build.py --sister): for the files that are optimised here
    and not there, or the other way round. It has the instructions, with the addresses of her executable filled in, and the records that the compiler wrote."""
    ROOM = 0x01000000                                         # where the object's own data stands: behind the memory that the game uses

    def __init__(self, file):
        import compare
        import show
        import build
        self.sister = there()
        self.__dict__.update({k: v for k, v in self.sister.__dict__.items() if k not in ("elf",)})
        path = os.path.join(ROOT, "build", "sister", "other", "obj", os.path.splitext(file)[0] + ".o")
        with open(path, "rb") as f:
            d = f.read()
        at = d.rindex(build.MARK)
        extra = json.loads(d[at + len(build.MARK):])
        self.real, self.named = compare.ObjFile(d[:extra["object"]]), compare.ObjFile(d[extra["object"]:at])
        part = stabs.Elf.__new__(stabs.Elf)                   # the records are read like those of an executable
        part.data = d[:extra["object"]]
        off, = struct.unpack_from("<I", part.data, 32)
        ent, num, strx = struct.unpack_from("<HHH", part.data, 46)
        rows = [struct.unpack_from("<10I", part.data, off + i * ent) for i in range(num)]
        part.list = [(part.cstr(rows[strx][4] + r[0]), r) for r in rows]
        part.sections = dict(part.list)
        records = show.debug_records(part)
        self.start = {n: (v, s) for n, v, s, t, _b, _e in self.real.syms if t == 2}
        self.file, self.places, self.owner = file, {}, extra["owner"]
        at = self.ROOM
        for i, n in enumerate(self.named.names):              # the data sections, one behind the other
            if n in (".rodata", ".data", ".sdata", ".lit4", ".lit8", ".bss", ".sbss"):
                self.places[n] = at
                at += (len(self.named.data[i]) + 63) // 16 * 16
        self.statics = {}
        for v in self.sister.vars:
            if v["file"] == file:
                self.statics.setdefault(v["name"], int(v["address"], 16))
        self.named_at = {n: a for a, n in reversed(self.sister.at.items())}
        self.memory = {}
        for n, base in self.places.items():
            code = bytearray(self.named.section(n))
            for o, (typ, sym) in self.named.rel.get(n, {}).items():
                a = self.address(sym, struct.unpack_from("<i", code, o)[0]) if typ == 2 else None
                struct.pack_into("<I", code, o, (a or 0) & 0xFFFFFFFF)
            self.memory[n] = base, bytes(code)
        self.elf = Overlay(self.sister.elf, self.memory.values())
        self.shifted = {}
        for name, (v, _s) in self.start.items():
            f = self.sister.by_name.get(name)
            if f:
                move = int(f["address"], 16) - v
                self.shifted[int(f["address"], 16)] = [(None if a is None else a + move, j, k, w) for a, j, k, w in records.get(v, [])]

    def address(self, sym, addend):
        """where a symbol of the object stands in the sister, or in the room behind her"""
        name, value, _size, typ, _bind, sec = sym
        where = self.named.names[sec] if 0 < sec < 0xFF00 else ""
        if where == ".text":                                  # an arm of a switch, or a function
            at = value + addend
            name, start = max(((n, v) for n, (v, _s) in self.start.items() if v <= at), key=lambda x: x[1], default=("", 0))
            f = self.sister.by_name.get(name)
            return int(f["address"], 16) + at - start if f else None
        base = name.partition(".")[0]
        if base and base[0] != "$" and typ != 3:
            f = self.sister.by_name.get(name)
            v = self.statics.get(base) if where or name in self.statics else None
            if f or v:
                return (int(f["address"], 16) if f else v) + addend
            a = self.named_at.get(name)
            if a:
                return a + addend
        return self.places[where] + value + addend if where in self.places else None

    def words(self, f):
        """the instructions of one of its functions, with addresses"""
        start, size = self.start[f["name"]]
        code, rel, high = bytearray(self.named.section(".text")[start:start + size]), self.named.rel.get(".text", {}), {}
        w = lambda o: struct.unpack_from("<I", code, o - start)[0]

        def put(o, v):
            struct.pack_into("<I", code, o - start, v)
        signed = lambda v: (v & 0xFFFF) - ((v & 0x8000) << 1)
        for o in sorted(o for o in rel if start <= o < start + size):
            typ, sym = rel[o]
            if typ == 4:
                put(o, w(o) & 0xFC000000 | (self.address(sym, 0) or 0) >> 2 & 0x3FFFFFF)
            elif typ == 5:
                high.setdefault(sym, []).append(o)
            elif typ == 6:
                a = self.address(sym, signed(w(o))) or 0
                for h in high.get(sym, []):
                    put(h, w(h) & 0xFFFF0000 | (a + 0x8000 >> 16) & 0xFFFF)
                put(o, w(o) & 0xFFFF0000 | a & 0xFFFF)
        return struct.unpack(f"<{size // 4}I", code)

    def records(self):
        return self.shifted

    def name(self, a):
        return self.at.get(a, f"0x{a:X}")


class Overlay:
    """an executable with more memory behind it"""
    def __init__(self, elf, more):
        self.elf, self.more = elf, list(more)
        self.list, self.sections = elf.list, elf.sections

    def read(self, a, n):
        for base, d in self.more:
            if base <= a and a + n <= base + len(d):
                return d[a - base:a - base + n]
        return self.elf.read(a, n)


_compiled = {}


def compiled(file):
    if file not in _compiled:
        _compiled[file] = Compiled(file)
    return _compiled[file]
