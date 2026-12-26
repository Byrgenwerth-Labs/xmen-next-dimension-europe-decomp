"""Compare every compiled function with the retail executable.

  compare.py              build what changed, compare everything, print the score
  compare.py --diff NAME  show one function side by side with the original
  compare.py --todo [N]   the N smallest functions not written yet (default 20)
  compare.py --lab ...    the same with the sister's source, compiled with this project's types and settings (build.py --lab)
  compare.py --places     write config/places.csv: where the variables stand that only functions which match otherwise show

This executable has no symbols and no debug records. What a name stands for comes from config/functions.csv, variables.csv and symbols.csv, which tools/extract.py writes.
A name that has no address yet isn't a difference by itself: such a function counts as OPEN, and --places takes the address from the functions that need it, if they agree.

A function matches when it has the original's length, every instruction is identical, and every address the
linker would fill in points at the same function, variable or constant as in the original. For a constant that
means the same contents: every byte of a string, float or table, and for a switch the same arm for every case.
The static variables declared inside a function are part of it, used or not: the same ones, with the original's size and
contents. DECLARE lines are about the other variables a file defines: size, initial contents, and whether they are
static. They need fixing, but they don't change a function's verdict or the exit code.

config/original_asm.csv lists functions that are assembly from the first to the last instruction. An identical one gets an ASM line and counts neither as
matched nor as different.

CONSTANTS lines are about a file's constants as a whole, its .rodata: every byte of it, in its order, and with nothing
missing between two files. They count for the exit code. Code that can't be reached leaves no instructions, so its texts
have no reader; only this shows whether they are there. A file is checked when all its functions are written, and what stands
between the files when all files are complete, but for places where the linker put a library between them. Constants that nothing in
the file refers to, such as the texts of a header's inline functions, only have to be in the game.
BEHIND lines come before that: what the original has between the last constant of a finished file and the first one of the next, when it isn't 0, for example a
`const int` of a header that src/ doesn't include. They don't count for the exit code. The next file's constants must be known, or begin with PxDebug.h's texts.

Functions go by their mangled names, so a wrong parameter type, a missing `const` or another class is a function that the original doesn't have. An inline
function of a header and a class's virtual table are weak: every file that uses them has a copy, and the linker kept the first. Such a function is compared
in whichever file config/functions.csv has it."""
import csv
import hashlib
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import demangle
import stabs

ROOT = build.ROOT
R_32, R_26, R_HI16, R_LO16, R_GPREL16, R_LITERAL = 2, 4, 5, 6, 7, 8
sext = lambda x: (x & 0xFFFF) - ((x & 0x8000) << 1)

GAP = 64                                                      # as far as behind() looks for the next file
FIRST_TEXT = b"PX_ASSERT( %s )\n\tfailed in %s(), line %d, file %s"      # the first one of PxDebug.h, which most files include


def table(name):
    with open(os.path.join(ROOT, "config", name), encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


def proposed(funcs):
    """{(file, mangled name): forms} of the functions that match with a form that isn't decided yet (config/proposed.csv). The entry names the function, readable or mangled;
    one for a file or a variable has its functions behind "Needed by:" """
    if not os.path.exists(os.path.join(ROOT, "config", "proposed.csv")):
        return {}
    readable, out = {}, {}
    for f in funcs:
        d = demangle.demangle(f["name"])
        name = f["name"] if not d or not d.method else f"{d.cls}::{d.method}" if d.cls else d.method
        for n in {f["name"], name}:
            readable.setdefault(n, []).append((f["file"], f["name"]))
    for row in table("proposed.csv"):
        needed = row["evidence"].partition("Needed by: ")[2].rstrip(". ").split(", ")
        for n in needed if row["form"] in ("header", "volatile") else [row["function"]]:
            for key in readable.get(n, ()):
                if row["form"] != "header" or key[0] == row["function"]:
                    out.setdefault(key, []).append(row["form"])
    return out


def retail_path():
    """The executable that config/game.json names: in orig/ here, or in the checkout this git worktree belongs to. HH_EXE names another one, for the self-test"""
    if os.environ.get("HH_EXE"):
        return os.path.join(build.TOP, os.environ["HH_EXE"])
    with open(os.path.join(ROOT, "config", "game.json"), encoding="utf-8") as f:
        exe = json.load(f)["exe"]
    here = os.path.join(ROOT, "orig", exe)
    link = os.path.join(build.TOP, ".git")
    if not os.path.exists(here) and os.path.isfile(link):
        with open(link, encoding="utf-8") as f:
            main = f.read().split(":", 1)[1].strip().split("/.git/")[0]
        return os.path.join(main if os.name == "nt" else build.linux_path(main), os.path.relpath(ROOT, build.TOP), "orig", exe)
    return here


def is_branch(w):
    """A MIPS branch, with its distance in the low half"""
    op = w >> 26
    return 4 <= op <= 7 or 20 <= op <= 23 or op == 1 or op == 17 and w >> 21 & 31 == 8


def writes_register(w, reg):
    """Does the instruction write this register? A call leaves only $s0 to $s8, $gp and $sp as they were (writes_register of match_game.h)"""
    op, function = w >> 26, w & 63
    if op == 3 or op == 0 and function == 9:                 # jal, jalr
        return not 16 <= reg <= 23 and reg not in (28, 29, 30)
    if op in (0, 28):                                        # jr, syscall, break, sync, mthi and mtlo have no result
        return w >> 11 & 31 == reg and not (op == 0 and function in (8, 12, 13, 14, 15, 17, 19))
    from_unit = 16 <= op <= 18 and w >> 21 & 31 <= 2
    return (8 <= op <= 15 or op in (24, 25, 26, 27, 30, 55) or 32 <= op <= 39 or from_unit) and w >> 16 & 31 == reg


def where_next(code, k):
    """The instructions that can follow number k: behind the one in a jump's delay slot also the one where the jump goes"""
    jump = code[k - 1] if k else 0
    if jump >> 26 == 0 and jump & 63 == 8 or jump >> 26 == 2:                    # jr: back to the caller, or a switch; j: too far for a branch
        return ()
    if not is_branch(jump):
        return (k + 1,)
    always = jump >> 26 in (4, 20) and jump >> 16 & 1023 == 0 or jump >> 16 == 0x401              # b
    likely = jump >> 26 in (20, 21, 22, 23) or jump >> 26 in (1, 17) and jump >> 17 & 1           # beql: its delay slot belongs to the jump alone
    return (k + sext(jump),) if always or likely else (k + sext(jump), k + 1)


class Retail:
    def __init__(self):
        self.elf = stabs.Elf(retail_path())
        self.funcs = table("functions.csv")
        self.by_unit = {(f["file"], f["name"]): f for f in self.funcs}
        self.home = {(v["file"], v["name"]) for v in table("variables.csv") + self.funcs}
        self.addr, self.at, self.local, self.size, self.globals = {}, {}, {}, {}, {}
        self.anywhere = {}                                    # a function of a header: the linker kept the copy of one file
        for f in self.funcs:
            self.anywhere.setdefault(f["name"], f)
        listed = os.path.join(ROOT, "config", "original_asm.csv")
        self.assembly = {row["name"] for row in table("original_asm.csv")} if os.path.exists(listed) else set()
        self.proposed = proposed(self.funcs)
        self.kind = {int(v["address"], 16): kind_of(v["declaration"]) for v in table("variables.csv")}
        fixed = self.elf.sections[".rodata"]
        self.constants = self.elf.read(fixed[3], fixed[5])
        self.labels = set()                                   # {(address, name)}: a jump of an assembly body can lead to one
        for s in table("symbols.csv"):
            a = int(s["address"], 16)
            self.labels.add((a, s["name"]))
            self.addr.setdefault(s["name"], a)
            if s["name"] not in ("gcc2_compiled.", "__gnu_compiled_c"):
                self.at.setdefault(a, s["name"])
        for v in [v for v in table("variables.csv") if v["scope"] in ("file", "function")] + [f for f in self.funcs if f["static"]]:
            self.local.setdefault((v["file"], v["name"]), []).append(int(v["address"], 16))
        for v in table("variables.csv"):
            self.size[int(v["address"], 16)] = int(v["size"])
            if v["scope"] in ("", "class"):
                self.globals.setdefault(v["name"], int(v["address"], 16))
        for f in self.funcs:
            self.size[int(f["address"], 16)] = int(f["size"])
            if not f["static"]:
                self.globals.setdefault(f["name"], int(f["address"], 16))
        own = {f["address"] for f in self.funcs} | {v["address"] for v in table("variables.csv")}
        self.library = {}
        for x in table("symbols.csv"):
            if x["address"] not in own:
                self.globals.setdefault(x["name"], int(x["address"], 16))
                self.library[int(x["address"], 16)] = x["name"]
        self.addr.update(self.globals)
        self.global_at = set(self.globals.values())
        self.gp = struct.unpack_from("<I", self.elf.section(".reginfo"), 20)[0] if ".reginfo" in self.elf.sections else 0
        self.inner = self.local_statics()
        self.inner_at = {(k.split("|")[0], k.split("|")[2], a) for k, v in self.inner.items() for a in v}
        code = self.elf.sections[".text"]
        self.code = range(code[3], code[3] + code[5])
        self.empty = {(v["file"], v["name"]) for v in table("variables.csv") if v["size"] == "0"}        # int x[] = { };
        self.inner_of = {}
        for k in self.inner:
            file, func, name = k.split("|")
            self.inner_of.setdefault((file, func), []).append(name)

    def local_statics(self):
        """{"file|function|name": [addresses]} of the static variables declared inside functions, in the order of their addresses"""
        out = {}
        for v in table("variables.csv"):
            if v["function"]:
                out.setdefault(f"{v['file']}|{v['function']}|{v['name']}", []).append(int(v["address"], 16))
        return out

    def name(self, a):
        return self.at.get(a, f"0x{a:X}")

    def library_between(self, unit, after):
        """Did the linker put a library between these two files? Then functions that aren't the studio's stand between theirs"""
        ends = [int(f["address"], 16) + int(f["size"]) for f in self.funcs if f["file"] == unit]
        starts = [int(f["address"], 16) for f in self.funcs if f["file"] == after]
        own = {int(f["address"], 16) for f in self.funcs}
        return bool(ends and starts) and any(max(ends) <= a < min(starts) and a not in own for a in self.library)

    def bytes(self, a, n):
        """n bytes of the running game's memory at the start: zeros where the file has none"""
        d = self.elf.read(a, n)
        if d is None and any(r[1] == 8 and r[2] & 2 and r[3] <= a and a + n <= r[3] + r[5] for _n, r in self.elf.list):
            return bytes(n)
        return d


def table_name(name, known=set()):
    """func_00106E98__Fi for a function that config/functions.csv has as func_00106E98, because nobody has entered its parameters yet: the same one"""
    m = re.match(r"(func_[0-9A-F]{8})__", name)
    if not m:
        return name
    if not known:
        known.update(f["name"] for f in table("functions.csv"))
    return m[1] if name not in known and m[1] in known else name


class ObjFile:
    """The parts of a compiled object that matter here."""

    def __init__(self, d):
        off, = struct.unpack_from("<I", d, 32)
        ent, num, strx = struct.unpack_from("<HHH", d, 46)
        raw = [struct.unpack_from("<10I", d, off + i * ent) for i in range(num)]
        text = lambda p: d[p:d.index(b"\0", p)].decode("latin-1")
        self.names = [text(raw[strx][4] + r[0]) for r in raw]
        self.data = [b"" if r[1] == 8 else d[r[4]:r[4] + r[5]] for r in raw]
        self.align = [max(r[8], 1) for r in raw]
        self.number = {n: i for i, n in reversed(list(enumerate(self.names)))}
        self.syms, self.rel = [], {}
        for i, r in enumerate(raw):
            if r[1] == 2:
                for n, value, size, info, _o, sec in struct.iter_unpack("<IIIBBH", self.data[i]):
                    self.syms.append((table_name(text(raw[r[6]][4] + n)) if n else "", value, size, info & 15, info >> 4, sec))
        for i, r in enumerate(raw):
            if r[1] == 9:                                     # {offset: (type, symbol)} of the section it applies to
                self.rel[self.names[r[7]]] = {o: (info & 0xFF, self.syms[info >> 8]) for o, info in struct.iter_unpack("<II", self.data[i])}

    def section(self, name):
        return self.data[self.number[name]] if name in self.number else b""


class Obj:
    """One compiled unit. `real` is the object itself. `named` is the same code assembled with every constant and
    static visible by name, so that its relocations say what the source refers to and not just "section + offset".
    Only names are taken from it. Offsets come from `real`: when a static is reached through $gp with an offset that
    isn't 0, the assembler writes that offset less the static's address into `named`."""

    def __init__(self, unit, retail):
        self.unit, self.r = unit, retail
        d = build.read(build.obj_path(unit))
        at = d.rindex(build.MARK)
        extra = json.loads(d[at + len(build.MARK):])
        self.real, self.named = ObjFile(d[:extra["object"]]), ObjFile(d[extra["object"]:at])
        self.sizes, self.strings, self.owner = extra["sizes"], set(extra["strings"]), extra["owner"]
        self.give_inline_statics()
        self.name_what_sn_does_not()
        self.code = self.real.section(".text")
        self.rel = self.named.rel.get(".text", {})
        self.where = {s[0]: s for s in self.named.syms if s[0] and s[5]}
        text = self.real.number.get(".text", -1)              # SN's assembler leaves an empty section out: a file with nothing but data
        self.local = {s[0] for s in self.real.syms if s[0] and s[3] in (0, 1, 2) and not s[4]}         # what is static here
        self.funcs = [(self.starter(n), v, s) for n, v, s, typ, _b, sec in self.real.syms if typ == 2 and sec == text]
        self.trouble = self.check_twins()
        self.unplaced = {}                                    # {function: {name: {address}}}: names without an address, and where the instructions say they are
        self.place = {}                                       # {where .rodata starts in the original, by a reference: the lowest offset that says so}

    def starter(self, name):
        """The function that constructs a file's objects has the name of the first thing in the file, so it can have another one while something is missing"""
        m = re.match(r"_GLOBAL_\$([ID])\$", name)
        mine = [n for u, n in self.r.by_unit if u == self.unit and n.startswith(m[0])] if m else []
        return mine[0] if len(mine) == 1 else name

    def give_inline_statics(self):
        """The compiler writes the statics of an inline function where it reads it, and the function itself at the end of the file, so `owner` says that they belong
        to the function in between. When the original has no such static there and has one in a single other function of this file, it is that one's."""
        for label, func in list(self.owner.items()):
            base = label.partition(".")[0]
            others = [k.split("|")[1] for k in self.r.inner if k.startswith(self.unit + "|") and k.split("|")[2] == base]
            if len(others) == 1 and others[0] != func:
                self.owner[label] = others[0]

    def name_what_sn_does_not(self):
        """SN's assembler reaches a variable of .sdata as "section + offset" even in `named`, and a switch table names the labels in it, where Sony's
        says ".text + offset". Give the first its name back, and the second its offset"""
        text = next((s for s in self.named.syms if s[3] == 3 and s[5] == self.named.number.get(".text")), None)
        gp0 = struct.unpack_from("<i", self.real.section(".reginfo"), 20)[0]
        for sec, rel in self.named.rel.items():
            for off, (typ, sym) in list(rel.items()):
                if typ == R_GPREL16 and sym[3] == 3:
                    at = sext(int.from_bytes(self.real.section(sec)[off:off + 4], "little")) + gp0
                    inside = [s for s in self.named.syms if s[0] and s[3] != 3 and s[5] == sym[5] and s[1] <= at]
                    if inside:
                        rel[off] = typ, max(inside, key=lambda s: s[1])
                elif typ == R_32 and re.match(r"\$L\d", sym[0]) and text and sym[5] == text[5]:
                    rel[off] = typ, text
                    n = self.named.number[sec]
                    self.named.data[n] = self.named.data[n][:off] + self.real.section(sec)[off:off + 4] + self.named.data[n][off + 4:]

    def check_twins(self):
        """The two assemblies must be the same code, or the names can't be trusted."""
        lost = [s[0] for s in self.real.syms if re.search(r"^[A-Za-z_]\w*\.\d+$", s[0]) and s[0] not in self.owner]
        if lost:
            return f"can't tell which function {lost[0]} belongs to"
        a, b = self.code, self.named.section(".text")
        ra, rb = self.real.rel.get(".text", {}), self.rel
        for n in (".data", ".sdata", ".rodata", ".lit4", ".lit8", ".sbss", ".bss"):
            if len(self.real.section(n)) != len(self.named.section(n)):
                return f"the named assembly has another {n} than the real one"
        if len(a) != len(b) or {o: t for o, (t, _s) in ra.items()} != {o: t for o, (t, _s) in rb.items()}:
            return "the named assembly differs from the real one"
        for i in range(0, len(a), 4):
            if a[i:i + 4] != b[i:i + 4]:
                mask = 0xFC000000 if ra.get(i, (0,))[0] == R_26 else 0xFFFF0000
                if i not in ra or (int.from_bytes(a[i:i + 4], "little") ^ int.from_bytes(b[i:i + 4], "little")) & mask:
                    return "the named assembly differs from the real one"
        return None

    def functions(self):
        return self.funcs

    def is_weak(self, name):
        """an inline function of a header, or a virtual table: this file's copy isn't the one that the linker kept"""
        return any(s[0] == name and s[4] == 2 for s in self.real.syms)

    def left_out(self):
        """The game's functions that the source defines and the object doesn't have: the compiler drops a static one that nothing calls"""
        with open(os.path.join(build.SRC, self.unit), encoding="utf-8") as f:
            defined = re.findall(r"^static [\w][\w *]*?\b(\w+)\([^;{}]*\)\n\{", f.read(), re.M)
        have = {f[0] for f in self.funcs}
        static = {(demangle.demangle(name) or demangle.Name(None, name, [], False, "")).method: name for unit, name in self.r.by_unit if unit == self.unit and self.r.by_unit[unit, name]["static"]}
        return [n for n in defined if n in static and static[n] not in have]

    def offset(self, secname, off, sym, value):
        """The real object has `value` in the address field at secname+off: how far is that from `sym`, a symbol of
        `named`?  None when the two objects don't say the same thing."""
        name, start, _size, typ, _bind, sec = self.real.rel.get(secname, {}).get(off, (0, ("", 0, 0, -1, 0, 0)))[1]
        if typ != 3:
            return value if name == sym[0] else None          # the symbol itself
        if not 0 < sym[5] < 0xFF00 or self.named.names[sym[5]] != self.real.names[sec]:
            return None
        return start + value - sym[1]                         # both count from the start of the section

    # ------------------------------------------------------------ what an address means

    def retail_address(self, name, func):
        """Where the original has the variable or function this unit calls `name`, or None"""
        base, _, number = name.partition(".")
        if number.isdigit():                                  # GCC's name for a static inside a function
            owner = self.owner.get(name, func)                # a function can have several of one name, in blocks of its own: count them
            mine = sorted(int(n.partition(".")[2]) for n, f in self.owner.items() if f == owner and n.partition(".")[0] == base)
            theirs = self.r.inner.get(f"{self.unit}|{owner}|{base}") or []
            k = mine.index(int(number)) if int(number) in mine else 0
            return theirs[k] if k < len(theirs) else None
        inside = [a for a in self.r.local.get((self.unit, name), []) if (self.unit, name, a) not in self.r.inner_at]
        known = self.r.globals.get(name)
        if name in self.local:                                # static here: not the same thing as a global of another file
            return inside[0] if inside else known if (self.unit, name) in self.r.home else None
        if known is not None:                                 # global here: never this file's static of the same name
            return known
        if inside and (name in self.where or (self.unit, name) in self.r.by_unit):       # or a static function not written yet
            return inside[0]
        return None

    def label_address(self, obj, sym, have=None):
        """Where the original has a label inside a function's assembly, a symbol of .text without a type, or None. This follows from its place in our
        function and the original's address of that function, never from its name: a jump that leads to another place than the original's stays a
        difference, whatever the label is called. A label of data that an assembly body sets aside is found by its name, when the original has one of
        this name and the same bytes there. Sony's library and the game have the same function, and so the same label twice: then it is the one at `have`."""
        name, value, _size, typ, _bind, sec = sym
        if typ != 0 or not name or name[0] in "$." or not 0 < sec < 0xFF00:
            return None
        if obj.names[sec] == ".data":
            data = obj.section(".data")
            data = data[value:min([v for _n, v, _s, t, _b, e in obj.syms if e == sec and t != 3 and v > value] + [len(data)])]
            places = sorted(a for a, n in self.r.labels if n == name and data and self.r.bytes(a, len(data)) == data)
            return have if have in places else places[0] if places else None
        if obj.names[sec] != ".text":
            return None
        for n, start, size, t, _b, s in obj.syms:
            f = self.r.by_unit.get((self.unit, n)) if t == 2 and s == sec and start <= value < start + size else None
            if f:
                return int(f["address"], 16) + value - start
        return None

    def points_at(self, sym, addend, have, func):
        """Is `have`, an address in the retail game, what our symbol + addend stands for?  -> (bool, description)"""
        name, value, _size, typ, _bind, sec = sym
        secname = self.named.names[sec] if 0 < sec < 0xFF00 else ""
        if typ == 3 and secname in (".lit4", ".lit8", ".rodata"):        # a float or double the assembler set aside
            n = 4 if secname == ".lit4" else 8
            ours, theirs = self.named.section(secname)[value + addend:][:n], self.r.bytes(have, n)
            show = lambda b: f"{struct.unpack('<f' if n == 4 else '<d', b)[0]:.{9 if n == 4 else 17}g}" if b and len(b) == n else "nothing"
            if ours == theirs and secname == ".rodata":
                self.found(have, value + addend)
            return ours == theirs, show(ours) + ("" if ours == theirs else f", original has {show(theirs)}")
        if typ == 3 or name.startswith("$"):
            return self.same_constant(name, secname, addend, have, func)
        a = self.label_address(self.named, sym, have - addend)
        if a is None:
            a = self.retail_address(name, func)
        text = name + (f"{addend:+#x}" if addend else "")
        if a is None and self.free(have - addend, name):
            self.unplaced.setdefault(func, {}).setdefault(self.owned(name, func), set()).add(have - addend)
            return True, text + f" (no address yet; here 0x{have - addend:X})"
        if a is None:
            return False, text + " (no address is known)"
        if a + addend == have and secname == ".rodata":
            self.found(a, value)
        return a + addend == have, text

    def free(self, a, name):
        """can this be the place of a name that has none? Not when something else stands there"""
        known = self.r.at.get(a, "")
        return (not known or known.startswith("func_")) and (a in self.r.code) == bool(re.search(r"__(\d|[CFQ])", name[1:]) or a in self.r.code)

    def owned(self, name, func):
        """a static of a function: "name.12" -> ("name", the function); anything else: (name, "")"""
        base, _, number = name.partition(".")
        return (base, self.owner.get(name, func)) if number.isdigit() else (name, "")

    def same_constant(self, name, secname, addend, have, func):
        size = self.sizes.get(name)
        if not size or not 0 <= addend < size:
            return False, f"{name or secname}{addend:+#x} (outside any constant)"
        start = self.where[name][1]
        same, text = self.same_bytes(secname, start, size, have - addend, func, "text" if name in self.strings else "")
        if same and secname == ".rodata":
            self.found(have - addend, start)
        ours = self.named.section(secname)[start:start + size]
        if secname not in self.named.rel or not any(start <= o < start + size for o in self.named.rel[secname]):
            text = text or show_bytes(ours, "text" if name in self.strings else "")
        return same, text or "table"

    def same_bytes(self, secname, start, size, have, func, kind=""):
        """Compare `size` bytes of one of our sections with the retail game at `have`, following pointers.
        kind: how to show a difference; see show_bytes()"""
        ours, theirs = self.named.section(secname)[start:start + size].ljust(size, b"\0"), self.r.bytes(have, size)
        if theirs is None:
            return False, f"0x{have:X} is not in the game"
        rel = {o - start: r for o, r in self.named.rel.get(secname, {}).items() if start <= o < start + size}
        i = 0
        while i < size:
            if i not in rel:
                if ours[i] != theirs[i]:
                    if rel:
                        return False, f"byte {i} of the table differs"
                    if kind == "text":
                        return False, f"{show_bytes(ours, kind)}, original has {show_bytes(theirs, kind)}"
                    k = i // 4 * 4
                    return False, f"{show_bytes(ours[k:k + 4], kind)} at byte {k}, original has {show_bytes(theirs[k:k + 4], kind)}"
                i += 1
                continue
            typ, sym = rel[i]
            word = struct.unpack_from("<I", theirs, i)[0]
            addend = self.offset(secname, start + i, sym, struct.unpack_from("<i", self.real.section(secname), start + i)[0])
            if typ != R_32 or addend is None:
                return False, f"entry {i // 4} of the table can't be checked"
            if sym[3] == 3 and self.named.names[sym[5]] == ".text":          # a switch table: which arm, counted from the function's start
                f, mine = self.r.by_unit.get((self.unit, func)), next((s for n, s, _z in self.funcs if n == func), None)
                ok = f and mine is not None and word - int(f["address"], 16) == sym[1] + addend - mine
                text = f"entry {i // 4} goes to +{sym[1] + addend - (mine or 0):#x}, original to +{word - int(f['address'], 16) if f else 0:#x}"
            else:
                ok, text = self.points_at(sym, addend, word, func)
                text = f"entry {i // 4} is {text}" + ("" if ", original has " in text else f", original has {self.r.name(word)}")
            if not ok:
                return False, text
            i += 4
        return True, ""

    # ------------------------------------------------------------ constants as a whole

    def found(self, address, offset):
        """The original has the constant at `offset` of our .rodata at this address"""
        self.place[address - offset] = min(offset, self.place.get(address - offset, offset))

    def is_complete(self):
        return {n for n, _v, _s in self.funcs} >= {name for unit, name in self.r.by_unit if unit == self.unit}

    def constants(self, differ):
        """-> (where this unit's .rodata starts in the original, or None when that isn't known; the first thing that is wrong
        with it, or ""). Call it behind compare() and variables(): the references they followed say where it starts.
        differ: the functions that don't match. The arms of their switches may well stand elsewhere, so they are left out."""
        ours = self.real.section(".rodata")
        self.end = None
        if not ours:
            return None, ""
        self.unread = b""
        if not self.place:
            if differ or self.named.rel.get(".rodata"):
                return None, "nothing that matches refers to them, so their place in the original isn't known"
            self.unread = ours                                # only texts of a header's inline functions that this file doesn't call
            return None, "" if ours in self.r.constants else "nothing in the file refers to them, and the game has no such constants"
        n = self.real.number[".rodata"]                       # the zeros behind the last named constant only fill up the section
        last = max((value + size for _n, value, size, _t, _b, sec in self.real.syms if sec == n and size), default=0)
        if last and len(ours) - last < self.real.align[n] and not ours[last:].strip(b"\0"):
            ours = ours[:last]
        base = min(self.place, key=self.place.get)            # where they disagree, something is missing or too much between them
        self.end = base + len(ours)
        theirs, rel, i = self.r.bytes(base, len(ours)), self.named.rel.get(".rodata", {}), 0
        if theirs is None:
            return base, f"0x{base:X} is not in the game"
        while i < len(ours):
            if i not in rel:
                if ours[i] != theirs[i]:
                    return base, self.other_constant(i, ours, theirs)
                i += 1
                continue
            sym, word = rel[i][1], struct.unpack_from("<I", theirs, i)[0]
            addend = self.offset(".rodata", i, sym, struct.unpack_from("<i", ours, i)[0])
            if addend is None:
                return base, f"the address at +{i:#x} can't be checked"
            if sym[3] == 3 and self.named.names[sym[5]] == ".text":          # an entry of a switch table
                at = sym[1] + addend
                name, start = max(((n, s) for n, s, _z in self.funcs if s <= at), key=lambda f: f[1], default=("", 0))
                f = self.r.by_unit.get((self.unit, name))
                ok, text = name in differ or bool(f) and int(f["address"], 16) + at - start == word, f"{name}+{at - start:#x}"
            else:
                ok, text = self.points_at(sym, addend, word, None)
            if not ok:
                known = self.r.at.get(word) or (f"0x{word:X}" if self.r.elf.read(word, 4) else show_constant(theirs[i:]))
                return base, f"the address at +{i:#x} is {text}" + ("" if ", original has " in text else f", original has {known}")
            i += 4
        return base, ""

    def other_constant(self, i, ours, theirs):
        """The constant with byte i, and what the original has in its place"""
        for name, start, _size, _typ, _bind, sec in self.where.values():
            size = self.sizes.get(name, 0)
            if sec < 0xFF00 and self.named.names[sec] == ".rodata" and start <= i < start + size:
                if name in self.strings and (start == 0 or not theirs[start - 1]):
                    return f"{show_bytes(ours[start:start + size], 'text')} at +{start:#x}, original has {show_constant(theirs[start:])}"
                break
        i -= i % 4
        return f"{show_bytes(ours[i:i + 4])} at +{i:#x}, original has {show_bytes(theirs[i:i + 4])}"

    # ------------------------------------------------------------ functions

    def low_halves(self, ours, start, h, sym):
        """The low halves that the upper half h can reach: those of its symbol whose register still has its value when the code gets there, also after a `move` or with an index added"""
        found, seen, todo = [], {}, [(k, 1 << (ours[h] >> 16 & 31)) for k in where_next(ours, h)]
        while todo:
            k, regs = todo.pop()
            if not 0 <= k < len(ours) or not regs & ~seen.get(k, 0):
                continue
            regs = seen[k] = regs | seen.get(k, 0)
            w = ours[k]
            if self.rel.get(start + 4 * k) == (R_LO16, sym) and regs >> (w >> 21 & 31) & 1:
                found.append(k)
            copies = w >> 26 == 0 and w & 0x7FF in (0x21, 0x2D) and (regs >> (w >> 21 & 31) | regs >> (w >> 16 & 31)) & 1          # addu, daddu; `move` is one of them
            regs = sum(1 << r for r in range(1, 32) if regs >> r & 1 and not writes_register(w, r)) | (1 << (w >> 11 & 31) if copies else 0)
            if regs:
                todo += [(n, regs) for n in where_next(ours, k)]
        return found

    def upper_half(self, ours, start, i, sym):
        """The upper half that the register of the low half i has when one reads the code backwards, whatever the jumps do, or None: for a place that only a switch leads to"""
        reg = ours[i] >> 21 & 31
        for k in range(i - 1, -1, -1):
            if self.rel.get(start + 4 * k) == (R_HI16, sym) and ours[k] >> 16 & 31 == reg:
                return k
            if ours[k] & 0xFC1FFFFF == reg << 11 | 0x2D and ours[k] >> 21 & 31:                  # move reg,other
                reg = ours[k] >> 21 & 31
            elif writes_register(ours[k], reg):
                return None
        return None

    def compare(self, name, start, size):
        """-> (state, list of (retail word, our word, note)) ; state: 'match', 'differs' or 'no original'"""
        f = self.r.by_unit.get((self.unit, name))
        if not f and self.is_weak(name):
            return "copy", []
        if not f:
            return "no original", []
        base, length = int(f["address"], 16), int(f["size"])
        want = struct.unpack(f"<{length // 4}I", self.r.elf.read(base, length))
        ours = struct.unpack(f"<{size // 4}I", self.code[start:start + size])
        gp0 = struct.unpack_from("<i", self.real.section(".reginfo"), 20)[0]         # what $gp offsets into this file's own data count from
        rel, high, waiting = {}, {}, []                       # index -> (type, symbol, index of the high half, of the low half)
        uppers = [(off - start) // 4 for off in sorted(self.rel) if start <= off < start + size and self.rel[off][0] == R_HI16]
        reaches = {h: self.low_halves(ours, start, h, self.rel[start + 4 * h][1]) for h in uppers}
        followed = {l: h for h in uppers for l in reaches[h]}                 # one upper half may serve several low ones, and several upper ones a low one
        for off in sorted(o for o in self.rel if start <= o < start + size):
            typ, sym = self.rel[off]
            i = (off - start) // 4
            if typ == R_HI16:
                if reaches[i]:
                    rel[i] = (R_LO16, sym, i, min(reaches[i]))
                else:
                    waiting.append((i, sym))
                high[sym] = i
            elif typ == R_LO16 and i in followed:
                rel[i] = (typ, sym, followed[i], i)
            elif typ == R_LO16:                               # the way through the code doesn't say it (behind a switch, for example): the last one with its register, or the last one
                back = self.upper_half(ours, start, i, sym)
                if back is not None:
                    rel[i] = (typ, sym, back, i)
                    continue
                mine = [h for h, s in waiting if s == sym]
                own = [h for h in mine if ours[h] >> 16 & 31 == ours[i] >> 21 & 31]   # two addresses in one symbol: the register tells
                for h in own or mine:
                    rel[h] = (typ, sym, h, i)
                waiting = [h for h in waiting if h[0] not in (own or mine)]
                rel[i] = (typ, sym, own[-1] if own else high.get(sym), i)
            else:
                rel[i] = (typ, sym, i, i)
        for h, sym in waiting:
            # nothing is known to read it: the next low half of its symbol, or behind a jump back the one where the jump goes
            back = range(h + sext(ours[h - 1]), h) if h and is_branch(ours[h - 1]) else ()
            low = next((i for i in (*range(h + 1, len(ours)), *back) if i in rel and rel[i][0] == R_LO16 and rel[i][1] == sym and rel[i][3] == i), None)
            rel[h] = (R_LO16, sym, h, low) if low is not None else (R_HI16, sym, None, h)
            if low is not None and rel[low][2] is None and ours[h] >> 16 & 31 == ours[low] >> 21 & 31:
                rel[low] = (R_LO16, sym, h, low)              # the loop is entered at its end: no other high half comes before
        rows, good = [], len(want) == len(ours) and not self.trouble
        for i in range(max(len(want), len(ours))):
            w = want[i] if i < len(want) else None
            o = ours[i] if i < len(ours) else None
            note = ""
            if w is None or o is None:
                good = False
                note = "length"
            elif i in rel:
                typ, sym, h, l = rel[i]
                mask = 0xFC000000 if typ == R_26 else 0xFFFF0000
                have = addend = None
                if w & mask != o & mask:
                    good, note = False, "differs"
                else:
                    if typ == R_26:
                        have, addend = ((base + 4 * i) & 0xF0000000) | (w & 0x3FFFFFF) << 2, (o & 0x3FFFFFF) << 2
                    elif typ in (R_GPREL16, R_LITERAL):
                        real = self.real.rel[".text"][start + 4 * i][1]
                        local = real[3] == 3 or not real[4] and real[5]              # the section, or with SN's assembler a static of this file
                        have, addend = self.r.gp + sext(w), sext(o) + (gp0 if local else 0)
                    elif typ == R_LO16 and h is not None and l < len(want):
                        have, addend = ((want[h] & 0xFFFF) << 16) + sext(want[l]), ((ours[h] & 0xFFFF) << 16) + sext(ours[l])
                        addend = (addend + 0x80000000) % 0x100000000 - 0x80000000    # as an int; t[i - 7] is negative already
                    if addend is not None:
                        addend = self.offset(".text", start + 4 * i, sym, addend)
                    if have is None or addend is None:
                        same, note = False, "! an address that can't be checked"
                    else:
                        same, note = self.points_at(sym, addend, have, name)
                        if not same:
                            theirs = self.r.name(have) + (" at another place, of another file, or static in this one and not defined yet" if note == self.r.name(have) else "")
                            note = f"! points at {note}" + ("" if ", original" in note else f", original at {theirs}")
                    good = good and same
            elif w != o:
                good, note = False, "differs"
            rows.append((w, o, note))
        if self.trouble:
            rows.append((None, None, "! " + self.trouble))
        for label, owner in self.owner.items():
            wrong = self.wrong_static(label) if owner == name else ""
            if wrong:
                good = False
                rows.append((None, None, f"! static {label.partition('.')[0]}: {wrong}"))
        have = {label.partition(".")[0] for label, owner in self.owner.items() if owner == name}
        for base in self.r.inner_of.get((self.unit, name), []):
            if base not in have:
                rows.append((None, None, f"static {base}: the sister declares it in this function"))
        return ("open" if good and self.unplaced.get(name) else "match" if good else "differs"), rows

    # ------------------------------------------------------------ variables

    def wrong_static(self, name):
        """What is wrong with the size or contents of a variable that this unit defines, or \"\""""
        sym = next(s for s in self.real.syms if s[0] == name)
        a = self.retail_address(name, None)
        if a is None:
            return ""                                         # nothing is known about it: see unplaced
        mine, theirs = sym[2] or self.sizes.get(name, 0), self.r.size.get(a, 0)
        if (self.unit, name) in self.r.empty:                 # what stands at its address is the next variable
            return f"has {mine} bytes, and the original's is empty" if mine else ""
        if mine and theirs and mine != theirs:
            return f"has {mine} bytes, original has {theirs}"
        size = theirs or mine
        if sym[5] >= 0xFF00 or self.real.names[sym[5]] in (".bss", ".sbss"):
            return "has initial values in the original" if size and any(self.r.bytes(a, size) or b"\1") else ""
        same, text = self.same_bytes(self.named.names[self.where[name][5]], self.where[name][1], size, a, self.owner.get(name), self.r.kind.get(a, ""))
        return "" if same else "initial value: " + text

    def variables(self):
        """[(name, what is wrong)] for what this unit defines outside its functions"""
        out = []
        for name, value, size, typ, bind, sec in self.real.syms:
            if not name or name[0] in "$." or typ == 3 or not sec or name in ("gcc2_compiled.", "__gnu_compiled_c", "__gnu_compiled_cplusplus") or name in self.owner:
                continue
            label = self.label_address(self.real, (name, value, size, typ, bind, sec))
            if label is not None:                             # this program has no names for the labels of its assembly
                continue
            a = self.retail_address(name, None)
            if a is not None and sec < 0xFF00 and self.real.names[sec] == ".rodata":           # a const table. No function of its own file has to refer to it
                self.found(a, value)
            if a is not None and (self.r.globals.get(name) == a) != bool(bind):      # by name: the linker's _fbss has the address of a static
                out.append((name, "is static in the original" if bind else "is not static in the original"))
            if a is None or typ != 2 and sec != self.real.number.get(".text"):
                wrong = self.wrong_static(name)
                if wrong:
                    out.append((name, wrong))
                if a is not None and (self.unit, name) not in self.r.home and bind != 2 and any(n == name for _u, n in self.r.home):
                    out.append((name, "is defined in another file in the original"))
        return out


def write_places(places, r):
    """config/places.csv: the names that every function which needs them puts at one address, where nothing else stands"""
    path, old = os.path.join(ROOT, "config", "places.csv"), []
    if os.path.exists(path):
        old = [row for row in table("places.csv")]
    known, new, no = {(row["file"], row["name"], row["function"]) for row in old}, [], 0
    taken = {}
    for key, at in places.items():
        for a in at:
            taken.setdefault(a, set()).add(key)
    for (file, name, func), at in sorted(places.items()):
        a, who = next(iter(at.items()))
        if len(at) > 1 or len(taken[a]) > 1:                  # they contradict each other
            no += 1
            print(f"  NO PLACE {name}: " + "; ".join(f"0x{a:X} in {', '.join(w[:3])}" + (f", like {', '.join(k[1] for k in taken[a] if k[1] != name)}" if len(taken[a]) > 1 else "") for a, w in sorted(at.items())))
        elif (file, name, func) not in known:
            new.append({"address": f"0x{a:08X}", "file": file, "name": name, "function": func, "evidence": f"{len(who)} function{'s' * (len(who) > 1)} identical otherwise: {', '.join(sorted(who)[:4])}"})
    with open(path, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, ["address", "file", "name", "function", "evidence"], lineterminator="\n")
        w.writeheader()
        w.writerows(sorted(old + new, key=lambda row: row["address"]))
    print(f"config/places.csv: {len(new)} new places, {len(old)} known before, {no} names that the functions put at several places")


def show_bytes(b, kind=""):
    """A constant as a person would like to see it; kind: "text", "float", "int" or "" when the type isn't known"""
    if kind == "text":
        s = b.rstrip(b"\0").decode("cp932", "backslashreplace")
        return json.dumps(s, ensure_ascii=(sys.stdout.encoding or "").lower() not in ("utf-8", "cp932"))
    if kind in ("float", "int") and len(b) >= 4:
        v = struct.unpack_from(f"<{len(b) // 4}{kind[0]}", b)
        return ", ".join(f"{x:.9g}" if kind == "float" else str(x) for x in v[:8]) + (", ..." if len(v) > 8 else "")
    return "0x" + b[::-1].hex() if len(b) == 4 else b[:32].hex(" ", 4) + ("..." if len(b) > 32 else "")


def show_constant(b):
    """What stands at the start of b, when nothing says what it is: a text if it reads like one"""
    text = b.split(b"\0")[0]
    try:
        if len(text) > 1 and all(c.isprintable() or c in "\n\t\r" for c in text.decode("cp932")):
            return show_bytes(text, "text")
    except UnicodeDecodeError:
        pass
    return show_bytes(b[:4])


def kind_of(declaration):
    """How to show a variable's contents, from its declaration"""
    if "*" in declaration:
        return ""
    if re.search(r"\b(float|RwReal)\b", declaration):
        return "float"
    if re.search(r"\bchar\b.*\[", declaration):
        return "text"
    return "int" if re.search(r"\b(int|RwInt32|RwBool|BOOL|long)\b", declaration) else ""


VECTOR1 = "vaddbc vsubbc vmaddbc vmsubbc vmaxbc vminibc vmulbc 28:vmulq vmaxi vmuli vminii vaddq vmaddq vaddi vmaddi vsubq vmsubq vsubi vmsubi vadd vmadd vmul vmax vsub vmsub vopmsub vmini"
VECTOR2 = ("vaddabc vsubabc vmaddabc vmsubabc vitof0 vitof4 vitof12 vitof15 vftoi0 vftoi4 vftoi12 vftoi15 vmulabc vmulaq vabs vmulai vclipw vaddaq vmaddaq vaddai vmaddai vsubaq vmsubaq "
           "vsubai vmsubai vadda vmadda vmula 44:vsuba vmsuba vopmula vnop vmove vmr32 56:vdiv vsqrt vrsqrt vwaitq")
QUADS = {(40, 18): "pextuw", (8, 18): "pextlw", (9, 14): "pcpyld", (41, 14): "pcpyud", (41, 18): "por", (41, 9): "pmtlo", (9, 9): "pmflo"}


def vector_names(text):
    """opcode -> name; a name with bc stands for four opcodes, one for each field of the last operand"""
    names, n = {}, 0
    for x in text.split():
        if ":" in x:
            n, x = int(x.split(":")[0]), x.split(":")[1]
        for f in "xyzw" if x.endswith("bc") else [""]:
            names[n] = x[:-2] + f if f else x
            n += 1
    return names


def vector_unit(w, reg, names1=vector_names(VECTOR1), names2=vector_names(VECTOR2)):
    """an instruction of vector unit 0, or None"""
    rs, ft, fs, fd, fn = w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
    if rs in (1, 2, 5, 6):
        return f"{ {1: 'qmfc2', 2: 'cfc2', 5: 'qmtc2', 6: 'ctc2'}[rs] }{'.i' if w & 1 else ''} ${reg[ft]}, {'$vf' if rs in (1, 5) else '$vi'}{fs}"
    if rs == 8:
        return None
    n = names1.get(fn) if fn < 60 else names2.get(fd << 2 | fn & 3)
    if not n:
        return None
    to = "." + "".join(c for k, c in enumerate("xyzw") if w >> 24 - k & 1)
    side = "xyzw"[w & 3]
    if n in ("vnop", "vwaitq"):
        return n
    if n in ("vdiv", "vsqrt", "vrsqrt"):                     # fields fsf and ftf instead of a target
        return f"{n} $Q, " + (f"$vf{fs}{'xyzw'[w >> 21 & 3]}, " if n != "vsqrt" else "") + f"$vf{ft}{'xyzw'[w >> 23 & 3]}"
    if n == "vclipw":
        return f"vclipw.xyz $vf{fs}, $vf{ft}w"
    if n in ("vabs", "vmove", "vmr32") or n[:5] in ("vitof", "vftoi"):
        return f"{n}{to} $vf{ft}, $vf{fs}"
    target = "$ACC" if fn >= 60 else f"$vf{fd}"
    last = f"${n[-1].upper()}" if n[-1] in "qi" and n != "vmini" else f"$vf{ft}{side if n[-1] in 'xyzw' and n != 'vmax' else ''}"
    return f"{n}{to} {target}, $vf{fs}, {last}"


def disassembler():
    try:
        import capstone
    except ImportError:
        return lambda w, a: ""
    md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS64 | capstone.CS_MODE_LITTLE_ENDIAN)
    reg = "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split()
    quad = {30: "lq", 31: "sq", 54: "lqc2", 62: "sqc2"}       # the EE's own, which capstone takes for something else
    second = {0: "madd", 1: "maddu", 16: "mfhi1", 17: "mthi1", 18: "mflo1", 19: "mtlo1", 24: "mult1", 25: "multu1", 26: "div1", 27: "divu1", 32: "madd1", 33: "maddu1"}
    floats = {24: "adda.s", 25: "suba.s", 26: "mula.s", 28: "madd.s", 29: "msub.s", 30: "madda.s", 31: "msuba.s", 22: "rsqrt.s", 40: "max.s", 41: "min.s"}

    def show(w, a):
        op, rt = w >> 26, w >> 16 & 31
        if op in quad:
            return f"{quad[op]} ${reg[rt] if op < 32 else f'vf{rt}'}, {hex(sext(w)) if sext(w) else ''}(${reg[w >> 21 & 31]})"
        rs, rd, sa, fn = w >> 21 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
        if op == 18 and vector_unit(w, reg):
            return vector_unit(w, reg)
        if op == 28 and (fn, sa) in QUADS:
            n = QUADS[fn, sa]
            return f"{n} ${reg[rd if n != 'pmtlo' else rs]}" + (f", ${reg[rs]}, ${reg[rt]}" if n[:3] in ("pex", "pcp", "por") else "")
        if op == 16 and w >> 25 & 1 and fn in (56, 57):
            return "ei" if fn == 56 else "di"
        if op == 0 and fn in (24, 25) and rd:                 # the EE's multiplication with three registers
            return f"{'mult' if fn == 24 else 'multu'} ${reg[rd]}, ${reg[rs]}, ${reg[rt]}"
        if op == 28 and fn in second:                         # the second multiplier and the sums of products
            m = second[fn]
            return f"{m} ${reg[rd]}" if m[:2] == "mf" else f"{m} ${reg[rs]}" if m[:2] == "mt" else f"{m} ${reg[rs]}, ${reg[rt]}" if m[:3] == "div" else f"{m} ${reg[rd]}, ${reg[rs]}, ${reg[rt]}"
        if op == 17 and rs == 16 and fn == 4:                 # the operand stands where others have the second one
            return f"sqrt.s $f{sa}, $f{rt}"
        if op == 17 and rs == 16 and fn in floats:
            m = floats[fn]
            return f"{m} $f{rd}, $f{rt}" if m[-3:] == "a.s" else f"{m} $f{sa}, $f{rd}, $f{rt}"
        return next((f"{m} {o}" for _a, _s, m, o in md.disasm_lite(struct.pack("<I", w), a)), "?")
    return show


def behind(r, objs, blocks):
    """[(unit, address, what stands there)]: the words that aren't 0 between a finished file's last constant and the next file's first one"""
    starts = [b[0] for b in blocks] + [min(o.place, key=o.place.get) for o in objs if o.place and not o.is_complete()]
    out = []
    for _start, end, _align, unit in blocks:
        near = [a for a in starts if end <= a <= end + GAP] + [a for a in range((end + 7) // 8 * 8, end + GAP, 8) if r.bytes(a, len(FIRST_TEXT)) == FIRST_TEXT]
        left = r.bytes(end, min(near) - end) if near else b""
        if left.strip(b"\0"):
            words = struct.unpack(f"<{len(left) // 4}i", left[len(left) % 4:])
            while not words[-1]:
                words = words[:-1]
            out.append((unit, end, ", ".join(map(str, words)) if all(abs(w) < 1 << 20 for w in words) else show_constant(left.lstrip(b"\0"))))
    return out


def main():
    args = [a for a in sys.argv[1:] if a != "--lab"]
    if args[:1] != ["--todo"] and not build.sources():
        print(f"no .cpp files in {build.SRC}")
        return 2
    r = Retail()
    written = set()
    built = args[:1] == ["--todo"] or build.build()
    objs = [Obj(u, r) for u in build.sources() if os.path.exists(build.obj_path(u))]
    if args[:1] == ["--diff"]:
        dis = disassembler()
        for o in objs:
            for name, start, size in o.functions():
                if name == args[1]:
                    state, rows = o.compare(name, start, size)
                    print(f"{o.unit} {name}: {state}")
                    for i, (w, x, note) in enumerate(rows):
                        t = lambda v: f"{v:08x} {dis(v, 4 * i):30.30s}" if v is not None else " " * 39
                        print(f"{'*' if note in ('differs', 'length') or note.startswith('!') else ' '} {4 * i:4x}  {t(w)} | {t(x)} {note if note not in ('differs', 'length') else ''}")
                    return 0 if state == "match" else 1
        print("not compiled:" if built else "its file does not compile:", args[1])
        return 1
    undecided = size_undecided = 0
    bad = matched = size_ok = assembly = size_asm = wrong_data = waiting = size_open = missing = 0
    places = {}                                               # {(file, name, function): {address: [functions]}}
    wrong_constants = set()
    blocks, unread = [], {}                                   # (start in the original, end, alignment, unit); {unit: constants that nothing refers to}
    for o in objs:
        differ = set()
        for name, start, size in o.functions():
            written.add((o.unit, name))
            if args[:1] == ["--todo"]:
                continue
            state, rows = o.compare(name, start, size)
            if state == "copy":
                continue
            if state in ("open", "match"):
                for (n, f), at in o.unplaced.get(name, {}).items():
                    for a in at:
                        places.setdefault((o.unit if n in o.local or f else "", n, f), {}).setdefault(a, []).append(name)
            if state == "open":
                waiting += 1
                size_open += size
                print(f"  OPEN    {o.unit:20s} {name}  (identical, but nothing says yet where these stand: {', '.join(sorted(n for n, _f in o.unplaced[name]))})")
                continue
            if state == "no original" and not o.r.by_unit.get((o.unit, name)):
                missing += 1                                  # hers, and not ours
                continue
            if state == "match" and name in r.assembly:
                state = "asm"
                assembly += 1
                size_asm += size
            elif state == "match" and (o.unit, name) in r.proposed:
                state = "waits"
                undecided += 1
                size_undecided += size
                print(f"  WAITS   {o.unit:20s} {name}  (identical, with a form that isn't decided yet: {', '.join(r.proposed[o.unit, name])})")
                continue
            elif state == "match":
                matched += 1
                size_ok += size
            else:
                bad += 1
                differ.add(name)
            wrong = sum(n in ("differs", "length") or n.startswith("!") for _w, _o, n in rows)
            print(f"  {'MATCH  ' if state == 'match' else 'ASM    ' if state == 'asm' else 'DIFFERS' if rows else 'UNKNOWN'} {o.unit:20s} {name}"
                  + ("" if state == "match" else "  (identical; assembly in the original, counted apart)" if state == "asm" else f"  ({wrong} of {len(rows)} instructions)" if rows else "  (no such function in the original file)"))
        for name in o.left_out() if args[:1] != ["--todo"] else ():
            bad += 1
            print(f"  ABSENT  {o.unit:20s} {name}: it is in src/, but nothing in the file calls it, so the compiler left it out and nothing was compared")
        if args[:1] != ["--todo"]:
            for name, text in o.variables():
                wrong_data += 1
                print(f"  DECLARE {o.unit:20s} {name}: {text}")
            if o.is_complete():
                base, text = o.constants(differ)
                if text:
                    wrong_constants.add(o.unit)
                    print(f"  CONSTANTS {o.unit:18s} {text}")
                if base is not None:
                    blocks.append((base, o.end, o.real.align[o.real.number[".rodata"]], o.unit))
                elif o.end is None and o.real.section(".rodata") and o.unread:
                    unread[o.unit] = o.unread
    if {f["file"] for f in r.funcs} <= {o.unit for o in objs if o.is_complete()}:        # each must start where the one before ends
        blocks.sort()
        order = [f["file"] for f in table("files.csv")]
        for (_a, end, _n, unit), (start, _b, align, after) in zip(blocks, blocks[1:] + [(None, 0, 1, "")]):
            # The files between these two, whose constants nothing refers to, have their place here, in the order of the files
            for u in order[order.index(unit) + 1:order.index(after) if after else len(order)]:
                at, b = (end + 7) // 8 * 8, unread.get(u)
                if b and (start is None or at + len(b) <= start) and r.bytes(at, len(b)) == b:
                    end = at + len(unread.pop(u))
            if start is None:
                break
            over = end - start
            left = r.bytes(end, -over).strip(b"\0") if over < 0 else b""          # what stands there; zeros fill up to the next file
            if over < 0 and r.library_between(unit, after):                       # a library's constants, then
                continue
            if left or over > 0 or (end + align - 1) // align * align != start:
                wrong_constants.add(unit)
                print(f"  CONSTANTS {unit:18s} " + (f"they run into those of {after}, by {over} bytes" if over > 0 else
                                                   f"{-over} bytes are missing at the end, 0x{end:X} to 0x{start:X}, before {after}" + (f"; the original has {show_constant(left)} there" if left else "")))
        for u, b in unread.items():
            wrong_constants.add(u)
            print(f"  CONSTANTS {u:18s} nothing refers to them, and between the files next to this one the original doesn't have these {len(b)} bytes")
    elif args[:1] != ["--todo"]:
        for unit, at, text in behind(r, objs, blocks):
            print(f"  BEHIND  {unit:20s} the original has {text} at 0x{at:X}, behind this file's last constant")
    if args[:1] == ["--todo"]:
        left = sorted((int(f["size"]), f["file"], f["prototype"]) for f in r.funcs if (f["file"], f["name"]) not in written and int(f["size"]))
        for s, u, p in left[:int(args[1]) if len(args) > 1 else 20]:
            print(f"{s:6d} bytes  {u:20s} {p}")
        return 0
    total = sum(int(f["size"]) for f in r.funcs)
    if args[:1] == ["--places"]:
        write_places(places, r)
    print(f"{matched} of {len(r.funcs)} functions match ({size_ok:,} of {total:,} bytes, {100 * size_ok / total:.2f}%)" + (f"; {assembly} more are assembly in the original, and identical ({size_asm:,} bytes)" if assembly else "")
          + (f"; {undecided} more are identical, but wait for a decision ({size_undecided:,} bytes)" if undecided else "")
          + (f"; {waiting} more are identical, but wait for addresses ({size_open:,} bytes)" if waiting else "")
          + (f"; {bad} do not match" if bad else "") + (f"; {missing} aren't in this program" if missing else "")
          + (f"; {wrong_data} wrong declaration{'s' * (wrong_data > 1)}" if wrong_data else "")
          + (f"; the constants of {len(wrong_constants)} file{'s' * (len(wrong_constants) > 1)} differ" if wrong_constants else "") + ("" if built else "; some files do not compile"))
    return 1 if bad or wrong_constants or not built else 0


if __name__ == "__main__":
    sys.exit(main())
