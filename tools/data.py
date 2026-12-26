"""A variable with the values that it has in this program.

  data.py NAME            print its definition: the one of src/, or of the sister's source, with this program's values
  data.py --all --places  add to config/places.csv the addresses that the tables give for names without one
  data.py --all [-w]      every definition of src/ that has other values here: say which; -w puts the new values into src/

The sister's executable has the same values as her source, so a value that is the same in both programs keeps its word (an enumeration's constant, a sum); only the others are written
anew. What the program doesn't tell is marked with ??: an address where nothing known stands. An enumeration's constant is only used when its value here is known."""
import collections
import csv
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lift"))
import cpptypes
import demangle
import enums
import program

ROOT = program.ROOT
TOKEN = re.compile(r'\s+|//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[{},;()\[\]]|[^\s{},;()\[\]"\']+', re.S)


class Known:
    """what is known about the constants of enumerations here"""
    def __init__(self):
        with open(os.path.join(ROOT, "include", "types.h"), encoding="utf-8") as f:
            text = f.read()
        guesses = set(re.findall(r"^    (\w+) = -?\d+,?    // guess", text, re.M))
        self.of, self.value, self.number = {}, {}, {}
        self.described = {r["name"].split("__")[0] for r in program.read_table(os.path.join(ROOT, "config", "new_functions.csv"))}       # new functions with a prototype
        with open(os.path.join(program.SISTER, "include", "types.h"), encoding="utf-8") as f:
            for e, (_a, _b, rows) in enums.enumerations(f.read()).items():
                self.of.update({n: e for n, _v, _i in rows})  # hers: some are gone
        for e, (_a, _b, rows) in enums.enumerations(text).items():
            for n, v, _i in rows:
                self.of[n] = e
                self.number[n] = v
                if n not in guesses:
                    self.value.setdefault((e, v), n)


def parse(text, at):
    """the initialiser that begins at text[at]: ("list", [parts], start, end) or ("word", text, start, end)"""
    def word(i):
        start, end, depth = None, i, 0
        while True:
            m = TOKEN.match(text, i)
            t = m[0]
            if depth == 0 and t in ",}" or t == ";":
                return ("word", text[start:end], start, end), i
            depth += t in "([" if len(t) == 1 else 0
            depth -= t in ")]" if len(t) == 1 else 0
            if t.strip() and not t.startswith(("//", "/*")):
                start = m.start() if start is None else start
                end = m.end()
            i = m.end()

    def blank(i):
        while True:
            m = TOKEN.match(text, i)
            if not m or m[0].strip() and not m[0].startswith(("//", "/*")):
                return i
            i = m.end()

    def item(i):
        i = blank(i)
        if text[i] != "{":
            return word(i)
        start, parts = i, []
        i = blank(i + 1)
        while text[i] != "}":
            part, i = item(i)
            parts.append(part)
            i = blank(i)
            if text[i] == ",":
                i = blank(i + 1)
        return ("list", parts, start, i + 1), i + 1
    return item(at)


def leaves(ty, T, off=0, path=""):
    """[(path, offset, type)] of the single values, in order; a union's first member counts"""
    R = ty.res(T)
    if R[0] == "struct":
        kind, _m = ty.struct[R[1]]
        out = []
        for o, n, t, z in ty.layout(R[1])[0]:
            if n == "_vptr":
                continue
            out += leaves(ty, t, off + o, f"{path}.{n}")
            if kind == "union":
                break
        return out
    if R[0] == "arr":
        if ty.res(R[1])[:2] == ("base", "char"):
            return [(path, off, R)]
        z = ty.size(R[1])
        return [x for k in range(R[2] or 0) for x in leaves(ty, R[1], off + k * z, f"{path}[{k}]")]
    return [(path, off, R if T[0] != "enum" else T)]


def words(ty, T, node):
    """{path: its word in the initialiser}"""
    out = {}

    def fill(T, parts, i, path):
        R = ty.res(T)
        if i >= len(parts):
            return i
        if R[0] == "arr" and ty.res(R[1])[:2] == ("base", "char"):
            if parts[i][0] == "word":
                out[path] = parts[i]
                return i + 1
            if len(parts[i][1]) == 1 and parts[i][1][0][1].startswith('"'):
                out[path] = parts[i][1][0]
            else:
                out[path] = parts[i]
            return i + 1
        if R[0] in ("struct", "arr"):
            inner = parts[i][0] == "list"
            todo, k = (parts[i][1], 0) if inner else (parts, i)
            if R[0] == "struct":
                kind, _m = ty.struct[R[1]]
                for _o, n, t, _z in ty.layout(R[1])[0]:
                    k = fill(t, todo, k, f"{path}.{n}")
                    if kind == "union":
                        break
            else:
                for j in range(R[2] or len(todo)):
                    if k >= len(todo):
                        break
                    k = fill(R[1], todo, k, f"{path}[{j}]")
            return i + 1 if inner else k
        w = parts[i]
        while w[0] == "list" and len(w[1]) == 1:
            w = w[1][0]
        out[path] = w
        return i + 1
    fill(T, [node], 0, "")
    return out


class Data:
    def __init__(self):
        self.here, self.there = program.here(), program.there()
        with open(os.path.join(ROOT, "include", "types.h"), encoding="utf-8") as f:
            self.new = cpptypes.Types(text=f.read())
        self.old = cpptypes.Types(root=self.there.root)
        self.known = Known()
        self.unknown = 0
        self.learned = {}                                     # {(file, name): {address: who points at it}}: her table names something that has no address here yet
        self.functions = [{}, {}]
        for k, P in enumerate((self.here, self.there)):
            for f in P.funcs:
                self.functions[k][int(f["address"], 16)] = f["name"]

    def target(self, k, a):
        """what a pointer points at: ("text", ...), ("name", name, offset, declaration) or None"""
        P = (self.here, self.there)[k]
        if a in self.functions[k]:
            n = self.functions[k][a]
            d = demangle.demangle(n)
            return "function", (f"{d.cls}::{d.method}" if d.cls else d.method) if d and d.method else n
        v = P.variable(a)
        if v:
            return "name", v[0]["name"], v[1], v[0]["declaration"]
        t = P.text(a)
        if t is None and P.elf.read(a, 1) == b"\0" and k:
            t = ""
        if t is None and P.elf.read(a - 1, 1) == b"\0":       # texts for the screen have codes for the pad's buttons in them
            b = P.elf.read(a, 2000) or b""
            b = b[:b.find(b"\0")]
            if 0 < len(b) < 199 and all(c < 0x80 or c >= 0xA0 for c in b) and (any(32 <= c < 127 for c in b) or len(b) < 4 and max(b) < 32 or b[0] == 7):
                t = b.decode("latin-1")
        return ("text", t) if t is not None else None

    def value(self, k, a, T, ty):
        P = (self.here, self.there)[k]
        b = P.elf.read(a, ty.size(T)) or b"\0" * ty.size(T)
        if T[0] == "arr":
            return b
        if T[0] == "base" and T[1] == "float":
            return struct.unpack("<I", b)[0]
        return int.from_bytes(b, "little", signed=not (T[0] == "ptr" or T[0] == "base" and len(T) > 2 and T[2]))

    def same(self, a, b, T):
        if T[0] == "ptr" and a and b:
            x, y = self.target(0, a), self.target(1, b)
            if x and x[0] == "text" and y and y[0] != "text":  # numbers can look like a text
                x = None
            if y == ("text", "") and x is None:
                return self.here.elf.read(a, 1) == b"\0"
            if x is None and y and y[0] == "name" and not y[2]:
                v = self.there.variable(b)[0]
                self.learned.setdefault((v["file"] if v["scope"] else "", v["name"]), {}).setdefault(a, self.now)
            return x is not None and y is not None and x[:3] == y[:3]
        if T[0] == "arr":
            n = min(len(a), len(b))
            return a[:n] == b[:n] and not a[n:].strip(b"\0") and not b[n:].strip(b"\0")
        return a == b

    def write(self, v, T, word):
        """the value as a word; `word` is the one that stood there"""
        if T[0] == "ptr":
            if not v:
                return "NULL"
            x = self.target(0, v)
            if x and x[0] == "text" and self.new.res(T[1])[:2] != ("base", "char"):
                x = None
            if not x and word and word[1].startswith('"'):    # hers is a text there: so is this one, whatever codes it has
                b = self.here.elf.read(v, 2000) or b"\0"
                return quote(b[:b.find(b"\0")].decode("latin-1"))
            if not x:
                self.unknown += 1
                return f"?? 0x{v:X}"
            if x[0] == "text":
                return quote(x[1])
            if x[0] == "function":
                self.unknown += x[1].startswith("func_") and x[1] not in self.known.described
                return x[1]
            if x[1].startswith(("func_", "data_")):
                self.unknown += 1
            head = x[3].partition("=")[0]
            array = re.search(r"\b" + re.escape(x[1]) + r"\s*\[", head)
            if x[2]:
                n, t = self.new.parse(x[3]) if "{" not in x[3] else ("", None)
                z = self.new.size(self.new.res(t)[1]) if t and self.new.res(t)[0] == "arr" else 0
                if z and x[2] % z == 0:
                    return f"&{x[1]}[{x[2] // z}]" if self.new.res(self.new.res(t)[1])[0] != "ptr" else f"{x[1]} + {x[2] // z}"
                self.unknown += 1
                return f"?? {x[1]} + 0x{x[2]:X} bytes"
            return x[1] if array else "&" + x[1]
        if T[0] == "arr":
            t = v.rstrip(b"\0")
            if word and word[0] == "list" or any(c >= 0x7F or c < 32 and c not in (9, 10, 13) for c in t):
                return "{ " + ", ".join(str(c) for c in t or b"\0") + " }"
            return quote(t.decode("latin-1"))
        if T[0] == "base" and T[1] == "float":
            f = struct.unpack("<f", struct.pack("<I", v))[0]
            for n in range(1, 10):
                s = f"{f:.{n}g}"
                if struct.pack("<f", float(s)) == struct.pack("<I", v):
                    break
            if "e" in s and 1e-5 <= abs(f) < 1e8:
                s = repr(float(s))
            return (s if re.search(r"[.e]", s) else s + ".0") + "f"
        e = T[1] if T[0] == "enum" else self.known.of.get(word[1]) if word and word[0] == "word" else None
        if e:
            e = e if (e, v) in self.known.value else next((n for n, t in self.new.typedef.items() if t == ("enum", e)), e)
            if (e, v) in self.known.value:
                return self.known.value[e, v]
            if T[0] == "enum":
                return f"({e}) {v}" if v else "0"
        if T[0] == "base" and T[1] == "bool":
            return "true" if v else "false"
        if word and re.match(r"0x", str(word[1])):
            return f"0x{v & (1 << 8 * self.new.size(T)) - 1:X}"
        return str(v)

    def define(self, text, m, var, hers):
        """the definition with this program's values, or None when it has them already. m: the match of its head in `text`"""
        self.now = var["name"]
        node, end = parse(text, m.end())
        if not self.new.parse(var["declaration"])[1]:         # a type of a header that isn't ours
            return None
        Tn, To = self.new.parse(var["declaration"])[1], self.old.parse(hers["declaration"])[1]
        there = int(hers["address"], 16)
        here = int(var["address"], 16)
        old = words(self.old, To, node)
        a = {p: (o, T) for p, o, T in leaves(self.old, To)}
        new = leaves(self.new, Tn)
        out, edits, again = {}, [], [p for p, _o, _T in new] != list(a)
        row = lambda p: re.sub(r"\[\d+\]", "[]", p)
        usual = collections.defaultdict(collections.Counter)   # how the other rows write this member: which enumeration, or 0x
        for p, w in old.items():
            if w:
                usual[row(p)][(w[0], self.known.of.get(w[1]) if w[0] == "word" else str(w[1])[:2])] += 1
        example = {}
        for p, w in old.items():
            if w and (w[0], self.known.of.get(w[1]) if w[0] == "word" else str(w[1])[:2]) == usual[row(p)].most_common(1)[0][0]:
                example[row(p)] = w
        for p, o, T in new:
            v = self.value(0, here + o, T, self.new)
            w = old.get(p)
            if p in a and self.new.size(T) and (T[0] == a[p][1][0]):
                h = self.value(1, there + a[p][0], a[p][1], self.old)
                moved = w and w[0] == "word" and w[1] in self.known.of and self.known.number.get(w[1]) != v
                if self.same(v, h, T) and not moved:
                    out[p] = w and text[w[2]:w[3]]
                    continue
            s = self.write(v, T, w or v and example.get(row(p)))
            out[p] = s
            if w is None:
                again = again or bool(v.strip(b"\0") if isinstance(v, bytes) else v)
            else:
                edits.append((w[2], w[3], s))
        if not edits and not again:
            return None
        if not again:
            body = text[node[2]:node[3]]
            for x, y, s in sorted(edits, reverse=True):
                body = body[:x - node[2]] + s + body[y - node[2]:]
        else:
            body = self.lay_out(Tn, out)
        return re.sub(r"\[\w*\](?=[^=]*= *$)", lambda x: x[0], self.head(text[m.start():m.end()], var)) + body

    def head(self, head, var):
        """the beginning of the definition; an array has the size that it has here"""
        name = var["name"]
        ours = re.search(re.escape(name) + r"((?:\[[^\]]*\])*)", var["declaration"])
        return re.sub(r"\b" + re.escape(name) + r"((?:\[[^\]]*\])*)", lambda m: name + (ours[1] if ours and m[1] != ours[1] and not re.search(r"[A-Za-z]", m[1]) else m[1]), head, count=1)

    def lay_out(self, T, out):
        """a new initialiser, as the generated headers and the source have them"""
        def build(T, path):
            R = self.new.res(T)
            if path in out:
                return out[path] or "0"
            if R[0] == "struct":
                kind, _m = self.new.struct[R[1]]
                ms = [x for x in self.new.layout(R[1])[0] if x[1] != "_vptr"]
                return [build(t, f"{path}.{n}") for _o, n, t, _z in (ms[:1] if kind == "union" else ms)]
            rows = [build(R[1], f"{path}[{k}]") for k in range(R[2] or 0)]
            full = len(rows)
            while rows and zero(rows[-1]):
                rows.pop()
            if full - len(rows) > 3:                          # a value that isn't written is 0
                return rows or [["0"] if isinstance(build(R[1], f"{path}[0]"), list) else "0"]
            return rows + [build(R[1], f"{path}[{k}]") for k in range(len(rows), full)]

        def zero(x):
            return all(zero(y) for y in x) if isinstance(x, list) else x in ("0", "0.0f", "NULL", "false", '""')

        def flat(x):
            return x if isinstance(x, str) else "{ " + ", ".join(flat(y) for y in x) + " }"

        def lines(x, pad):
            s = flat(x)
            if isinstance(x, str) or len(s) + len(pad) <= 146 and (not x or isinstance(x[0], str)):
                return [pad + s]
            rows, row = [], ""
            for i, y in enumerate(x):
                comma = "," * (i < len(x) - 1)
                if isinstance(y, str):
                    if row and len(pad) + 4 + len(row) + len(y) + 2 > 148:
                        rows.append(pad + "    " + row.rstrip())
                        row = ""
                    row += y + comma + " "
                    continue
                if row:
                    rows.append(pad + "    " + row.rstrip())
                    row = ""
                inner = lines(y, pad + "    ")
                inner[-1] += comma
                rows += inner
            if row:
                rows.append(pad + "    " + row.rstrip())
            return [pad + "{"] + rows + [pad + "}"]
        s = "\n".join(lines(build(T, ""), ""))
        return s


def quote(t):
    return '"' + "".join({"\n": "\\n", "\r": "\\r", "\t": "\\t", '"': '\\"', "\\": "\\\\"}.get(c) or (c if 32 <= ord(c) < 127 else f"\\{ord(c):03o}") for c in t) + '"'


HEAD = r"^(?:static |const |volatile )*[A-Za-z_][\w ]*?[ *]+\(?\*?{}\)?(?:\[[^\]]*\])*(?:\([^)]*\))? = "


def places(d, mine, hers):
    """add to config/places.csv what the tables point at"""
    for (f, n), v in mine.items():
        h = hers.get((f, n)) or hers.get(n)
        path = os.path.join(d.there.root, "src", h["file"]) if h else ""
        if os.path.exists(path):
            with open(path, encoding="utf-8", newline="") as g:
                text = g.read().replace("\r\n", "\n")
            m = re.search(HEAD.format(re.escape(n)), text, re.M)
            try:
                m and d.define(text, m, v, h)
            except Exception:                                 # main says so
                pass
    path = os.path.join(ROOT, "config", "places.csv")
    rows = program.read_table(path)
    known, new = {(r["file"], r["name"]) for r in rows}, 0
    # what stands between two known variables that are as far apart in both programs
    at, order = {}, sorted(d.there.vars, key=lambda v: int(v["address"], 16))
    for v in d.here.vars:
        h = hers.get((v["file"], v["name"])) or (hers.get(v["name"]) if not v["scope"] else None)
        if h and v["scope"] != "function":
            at[h["address"]] = int(v["address"], 16), v["name"]
    before, between = None, []
    for v in order:
        there = int(v["address"], 16)
        if v["address"] in at:
            here = at[v["address"]][0]
            if before and between and there - before[0] == here - before[1]:
                for b in between:
                    a = int(b["address"], 16) - before[0] + before[1]
                    f = b["file"] if b["scope"] else ""
                    z = int(b["size"])
                    if b["scope"] == "function" or (f, b["name"]) in known or a < before[1] + before[3]:
                        continue
                    if not any(d.there.elf.read(int(b["address"], 16), z) or b""):          # zeros look like any others
                        continue
                    if d.here.elf.read(a, z) != d.there.elf.read(int(b["address"], 16), z):
                        x = d.old.parse(b["declaration"])[1] if "{" not in b["declaration"] else None
                        if not x or "ptr" not in str(x):
                            continue
                    rows.append({"address": f"0x{a:08X}", "file": f, "name": b["name"], "function": "", "evidence": f"between {before[2]} and {at[v['address']][1]}, which are as far apart in both programs"})
                    known.add((f, b["name"]))
                    new += 1
            before, between = (there, here, at[v["address"]][1], int(v["size"])), []
        else:
            between.append(v)
    for (f, n), at in sorted(d.learned.items()):
        if len(at) == 1 and (f, n) not in known:
            a, who = next(iter(at.items()))
            rows.append({"address": f"0x{a:08X}", "file": f, "name": n, "function": "", "evidence": f"{who} points at it where the American one points at {n}"})
            new += 1
    with open(path, "w", encoding="utf-8", newline="") as g:
        w = csv.DictWriter(g, ["address", "file", "name", "function", "evidence"], lineterminator="\n")
        w.writeheader()
        w.writerows(sorted(rows, key=lambda r: r["address"]))
    print(f"config/places.csv: {new} new places from tables and neighbours")
    return 0


def main():
    d = Data()
    src = os.path.join(ROOT, "src")
    mine = {(v["file"], v["name"]): v for v in d.here.vars if v["scope"] != "function"}
    hers = {}
    for v in d.there.vars:
        if v["scope"] != "function":
            hers.setdefault((v["file"], v["name"]), v)
            hers.setdefault(v["name"], v)
    if "--all" not in sys.argv:
        for (f, n), v in mine.items():
            if n == sys.argv[1]:
                h = hers.get((f, n)) or hers.get(n)
                for folder in (src, os.path.join(d.there.root, "src")):
                    path = os.path.join(folder, f if folder == src else h["file"])
                    if os.path.exists(path):
                        with open(path, encoding="utf-8", newline="") as g:
                            text = g.read().replace("\r\n", "\n")
                        m = re.search(HEAD.format(re.escape(n)), text, re.M)
                        if m:
                            new = d.define(text, m, v, h)
                            print((new or text[m.start():parse(text, m.end())[0][3]]) + ";")
                            return 0
                print(f"{v['declaration']};    // no value in the source")
                return 0
        print(f"{sys.argv[1]}: no variable of this name has a known address here")
        return 1
    if "--places" in sys.argv:
        return places(d, mine, hers)
    done = left = 0
    for (f, n), v in mine.items():
        path = os.path.join(src, f)
        h = hers.get((f, n)) or hers.get(n)
        if not h or not os.path.exists(path):
            continue
        with open(path, encoding="utf-8", newline="") as g:
            text = g.read().replace("\r\n", "\n")
        m = re.search(HEAD.format(re.escape(n)), text, re.M)
        if not m:
            continue
        before = d.unknown
        try:
            new = d.define(text, m, v, h)
        except Exception as e:                                # a form that this tool doesn't know
            print(f"{f} {n}: {type(e).__name__} {e}")
            left += 1
            continue
        if new is None:
            continue
        if "-w" in sys.argv and d.unknown == before:
            end = parse(text, m.end())[0][3]
            with open(path, "w", encoding="utf-8", newline="\n") as g:
                g.write(text[:m.start()] + new + text[end:])
            done += 1
        else:
            left += 1
        print(f"{f} {n}: {'written' if '-w' in sys.argv and d.unknown == before else 'other values here'}{'' if d.unknown == before else f', {d.unknown - before} unknown'}")
    for r in program.read_table(os.path.join(ROOT, "config", "variables_changed.csv")):
        path = os.path.join(src, r["file"])                   # a definition without a value has its new size and type, too
        if "{" in r["declaration"] or not os.path.exists(path):
            continue
        with open(path, encoding="utf-8", newline="") as g:
            text = g.read()
        head = HEAD.format(re.escape(r["name"]))[:-3] + ";"
        new = re.sub(head, lambda m: re.match(r"(?:static |const |volatile )*", m[0])[0] + r["declaration"] + ";", text, count=1, flags=re.M)
        if new != text and "-w" in sys.argv:
            with open(path, "w", encoding="utf-8", newline="\n") as g:
                g.write(new)
    print(f"{done} written, {left} left")
    return 0


if __name__ == "__main__":
    sys.exit(main())
