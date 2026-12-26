"""Write what the other tools and the source start from. This executable has no names, types or lines: they come from the sister's records, where config/assigned.csv and
config/assigned_data.csv (tools/assign.c) say that a function or variable of ours is one of hers.

  include/types.h           the sister's, with the changes of config/types_changed.csv (tools/layouts.py)
  include/functions.h       the prototypes of the functions that are here, and of new ones that config/new_functions.csv describes
  include/globals.h         the variables
  config/functions.csv      address, size, file, name, prototype; a function without a name is func_XXXXXXXX
  config/variables.csv      address, size, file, scope, name, declaration, and for a static of a function the function
  config/files.csv          the files, how they were compiled, and their names on the original's disk
  config/symbols.csv        address, size and name of everything that has a name, the libraries' functions included
  config/checks/check_types.cpp  compile-time proof that each class has the size and offsets of the comments in types.h
  config/checks/check_names.cpp  takes the address of each function: the compiler must give it the original's mangled name
  config/checks/check_names.txt  those names
"""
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
import layouts
import program
import stabs

ROOT = program.ROOT
NOTE = "// Written by tools/extract.py from the American build's records and the tables in config/. Do not edit.\n"


def config(name):
    path = os.path.join(ROOT, "config", name)
    return program.read_table(path) if os.path.exists(path) else []


def write(path, text):
    path = os.path.join(ROOT, path)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def table(path, head, rows):
    with open(os.path.join(ROOT, path), "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(head)
        w.writerows(rows)


def statics_of(sister):
    """{address of the sister's: the function} of the statics that are declared inside functions"""
    out = {}
    for _recorded, _adr, recs in stabs.mdebug_files(sister.elf):
        func = ""
        for code, value, s, _idx in recs:
            m = re.match(r"([^:]+):([FfV])", s) if code in (stabs.N_FUN, stabs.N_STSYM, stabs.N_LCSYM) else None
            if m and m[2] == "V":
                out[value] = func
            elif m and code == stabs.N_FUN:
                func = m[1]
    return out


def name_checks(rows, types):
    """[(mangled name, a declaration that takes the function's address)]"""
    out = []
    for r in rows:
        d = demangle.demangle(r["name"])
        if not d or not r["prototype"] or r["prototype"].startswith("inline ") or r["static"] or r["kind"] not in ("function", "method", "operator") or d.method == "main" or d.cls in types.elsewhere:
            continue
        full = (d.cls + "::" if d.cls else "") + d.method
        at = r["prototype"].find(full + "(")
        if at < 0:
            continue
        head, tail = r["prototype"][:at], r["prototype"][at + len(full):]
        if r["kind"] == "function":
            out.append((r["name"], f"{head}(*check{len(out)}){tail} = {d.method};"))
        elif r["name"] not in types.virtual:
            star = "*" if (d.cls, d.method) in types.static else f"{d.cls}::*"
            out.append((r["name"], f"{head}({star}check{len(out)}){tail} = &{full};"))
    return out


class Methods:
    """which methods types.h declares as virtual or static"""
    def __init__(self, text, rows):
        self.elsewhere = {d.cls for r in rows for d in [demangle.demangle(r["name"])] if d and d.cls and not re.search(rf"\b{d.cls}\b", text)}       # classes with a header of their own
        self.static, virtual, cls = set(), set(), ""
        for l in text.split("\n"):
            m = re.match(r"\s*(?:class|struct) (\w+)[^;]*\{$", l)
            cls = m[1] if m else cls
            m = re.match(r"\s+(static|virtual)\b.*?([~\w]+)\(", l)
            if m:
                (self.static if m[1] == "static" else virtual).add((cls, m[2]))
        self.virtual = {r["name"] for r in rows for d in [demangle.demangle(r["name"])] if d and any((c, d.method) in virtual for c in [d.cls] + (["VariableLink"] if d.cls == "VarLink" else []))}


def remark(line, variable, sources={}):
    """the declaration with the comment that stands behind the variable's definition in src/"""
    path = os.path.join(ROOT, "src", *variable["file"].split("/"))
    if path not in sources:
        sources[path] = open(path, encoding="utf-8").read() if os.path.isfile(path) else ""
    m = re.search(rf"^\w[\w *]*?\b{re.escape(variable['name'])}(\[[^\]\n]*\])*( = [^\n]*?)?[;{{] *// (.+)$", sources[path], re.M)
    return f"{line:<51s} // {m[3]}" if m else line


def main():
    sister = program.there()
    text = layouts.write_types()
    old, new = cpptypes.Types(root=sister.root), cpptypes.Types(text=text)

    # functions
    theirs = {(f["address"], f["name"]): f for f in sister.funcs}
    by_name = collections.defaultdict(list)
    for f in sister.funcs:
        by_name[f["name"]].append(f)
    written = {r["address"]: r for r in config("new_functions.csv")}        # what we know about new ones: a name and a prototype
    rows = []
    for a in config("assigned.csv"):
        f = theirs.get((a["sister"], a["name"])) or (by_name[a["name"]][0] if a["sister"] and by_name[a["name"]] else None)
        w = written.get(a["address"])
        rows.append({"address": a["address"], "size": a["size"], "file": a["file"], "static": f["static"] if f else "static" if w and (w["prototype"].startswith("static ") or w["name"].startswith("__static_initialization")) else "", "kind": f["kind"] if f else w["kind"] if w else "", "name": w["name"] if w else a["name"],
                     "prototype": w["prototype"] if w else f["prototype"] if f else "", "header": f["header"] if f else "", "optimised": "no" if a["optimised"] == "no" else "yes"})
    head = ["address", "size", "file", "static", "kind", "name", "prototype", "header"]
    table("config/functions.csv", head, [[r[k] for k in head] for r in rows])

    # files
    spelled = {f["file"]: f["spelled"] for f in sister.table("files.csv")}
    said = {}                                                 # an assert has the file's name on the original's disk
    elf = stabs.Elf(os.path.join(ROOT, "orig", program.GAME["exe"]))
    for m in re.finditer(rb"[Cc]:[/\\][Pp]rojects[/\\][\w/\\. -]+\.cpp(?=\0)", elf.data):
        own = stabs.game_source(m[0].decode())
        said.setdefault(own.lower(), m[0].decode())
    files = collections.OrderedDict()
    for r in rows:
        files.setdefault(r["file"], []).append(r)
    out = []
    for f, rs in files.items():
        slow = sum(r["optimised"] == "no" for r in rs)
        if f:
            out.append([rs[0]["address"], f, len(rs), sum(int(r["size"]) for r in rs), "no" if slow * 2 > len(rs) else "yes", said.get(f.lower()) or spelled.get(f) or "C:/Projects/" + f])
    for f, before in program.GAME["files without functions"].items():
        k = [r[1] for r in out].index(before) + 1
        out.insert(k, ["", f, 0, 0, "no" if f in program.GAME["unoptimised data"] else "yes", said.get(f.lower()) or spelled.get(f) or "C:/Projects/" + f])
    have = {f[1] for f in out}
    table("config/files.csv", ["address", "file", "functions", "bytes", "optimised", "spelled"], out)

    # variables
    inside, sizes = statics_of(sister), {}
    of = {int(v["address"], 16): v for v in sister.vars}
    moved_file = {f["file"]: next((r["file"] for r in rows if r["name"] == f["name"]), f["file"]) for f in reversed(sister.funcs) if f["file"] not in have}
    variables, others = [], []                                # others: names of the libraries
    found = [d for d in config("assigned_data.csv") if d["sure"] == "sure"]          # "likely" is only a hint: such a name waits for config/places.csv
    gone_files = {f["file"] for f in sister.funcs} - have - {f for f, g in moved_file.items() if g != f}          # none of their functions is here, so nothing of theirs is
    found = [d for d in found if of[int(d["sister"], 16)]["file"] not in gone_files]
    uses = lambda d: int(re.match(r"(\d*)", d["why"])[1] or 0)
    best = {}
    for d in found:                                           # two names for one place: the one that more code shows
        if d["address"] not in best or uses(d) > uses(best[d["address"]]):
            best[d["address"]] = d
    found = [d for d in found if best[d["address"]] is d]
    placed = {}
    for v in sister.vars:
        placed.setdefault((moved_file.get(v["file"], v["file"]), v["name"], inside.get(int(v["address"], 16), "") if v["scope"] == "function" else ""), v)
        if not v["scope"]:
            placed.setdefault(("", v["name"], ""), v)
    for p in config("places.csv"):                            # compare.py --places: what functions that match otherwise show
        v = placed.get((p["file"], p["name"], p["function"]))
        if v:
            found = [d for d in found if d["address"] != p["address"] and d["sister"] != v["address"]]         # two names for one place: a function that matches otherwise decides
            found.append({"address": p["address"], "sister": v["address"], "sure": "sure"})
        else:
            others.append([p["address"], 0, p["name"]])
    new_ones = {v["address"] for v in config("new_variables.csv")}              # a static of a function that belongs to the file here stands in this table, too
    found = [d for d in found if d["address"] not in new_ones]
    changed = {(c["file"], c["name"]): c["declaration"] for c in config("variables_changed.csv")}       # another size or type than the sister's
    moved_to = {(c["file"], c["name"]): c["to"] for c in config("variables_changed.csv") if c["to"]}   # another file defines it here
    done = set()
    for d in sorted(found, key=lambda d: d["address"]):
        v = of.get(int(d["sister"], 16))
        if not v or d["sister"] in done:
            continue
        done.add(d["sister"])
        size = int(v["size"])
        declaration = changed.get((moved_file.get(v["file"], v["file"]), v["name"]))
        if declaration:
            v = dict(v, declaration=declaration)
            T = new.parse(declaration)[1]
            count = lambda d: int(re.search(r"\[(\d+)\]", d)[1])
            size = new.size(T) if T else size // count(of[int(d["sister"], 16)]["declaration"]) * count(declaration)      # an array of a type that only its file has
        _n, T = old.parse(v["declaration"]) if "{" not in v["declaration"] else ("", None)
        if not declaration and T and old.size(T) == size:
            size = new.size(new.parse(v["declaration"])[1])
        sizes[int(d["address"], 16)] = size
        variables.append([d["address"], size, moved_to.get((v["file"], v["name"])) or moved_file.get(v["file"], v["file"]), v["scope"], v["name"], v["declaration"], inside.get(int(v["address"], 16), "") if v["scope"] == "function" else "", d["sure"]])
    for v in config("new_variables.csv"):                     # what this program has more than the sister, with names of ours
        sizes[int(v["address"], 16)] = int(v["size"])
        variables.append([v["address"], int(v["size"]), v["file"], v["scope"], v["name"], v["declaration"], v["function"], "ours"])
    variables.sort(key=lambda v: v[0])
    table("config/variables.csv", ["address", "size", "file", "scope", "name", "declaration", "function", "sure"], variables)
    places = sorted(sizes)
    over = [(a, b) for a, b in zip(places, places[1:]) if a + sizes[a] > b]
    if over:
        print(f"{len(over)} variables reach into the next one:")
        named = {int(v[0], 16): v for v in variables}
        for a, b in over[:40]:
            print(f"    0x{a:08X} {named[a][5]} has {sizes[a]} bytes, and {named[b][4]} follows after {b - a}")

    # symbols
    symbols = [[r["address"], r["size"], r["name"]] for r in rows] + [[v[0], v[1], v[4]] for v in variables]
    symbols += [[r["address"], r["size"], r["name"]] for r in config("library_names.csv")] + others
    symbols = [[a, int(n), name] for a, n, name in symbols]
    table("config/symbols.csv", ["address", "size", "name"], sorted(symbols))

    # headers
    guard = lambda name, body: f"{NOTE}#ifndef {name}\n#define {name}\n\n{body}\n#endif\n"
    seen, protos = set(), collections.OrderedDict()
    for r in rows:
        if r["prototype"] and r["kind"] in ("function", "C") and not r["static"] and r["name"] not in seen and r["name"] != "main" and not r["prototype"].startswith("inline "):
            seen.add(r["name"])
            protos.setdefault(r["header"] or r["file"], []).append(('extern "C" ' if r["kind"] == "C" else "") + r["prototype"] + ";")
    write("include/functions.h", guard("FUNCTIONS_H", '#include "types.h"\n\n' + "\n".join(f"// {s}\n" + "\n".join(v) + "\n" for s, v in protos.items())))
    gone = collections.OrderedDict()                          # for build.py --lab, which compiles the sister's source: her functions that aren't here
    for f in sister.funcs:
        if f["name"] not in seen and f["kind"] in ("function", "C") and not f["static"] and f["name"] != "main":
            gone.setdefault(f["name"], ('extern "C" ' if f["kind"] == "C" else "") + f["prototype"] + ";")
    with open(os.path.join(sister.root, "include", "types.h"), encoding="utf-8") as f:
        hers = {n: v for _a, _b, r in enums.enumerations(f.read()).values() for n, v, _i in r}
    have_now = {n for _a, _b, r in enums.enumerations(text).values() for n, _v, _i in r}
    lost = [f"{n} = {v}" for n, v in hers.items() if n not in have_now]
    write("build/gone_functions.h", "\n".join(gone.values()) + "\n" + (f"enum {{ {', '.join(lost)} }};\n" if lost else ""))
    lines, file, elsewhere = [], "", []
    with open(os.path.join(sister.root, "include", "globals.h"), encoding="utf-8") as f:
        body = f.read().split('#include "types.h"\n\n', 1)[1].rsplit("\n#endif", 1)[0]
    for l in body.split("\n"):
        m = re.match(r"(extern .*?;)\s*// 0x[0-9A-F]+$", l)
        if l.startswith("// ") and l.endswith((".cpp", ".CPP")) and not m:
            file = moved_file.get(l[3:], l[3:])
            l = "// " + file
        if m:
            l = m[1]
            own = changed.get((file, layouts.member_name(l.replace("extern ", ""))))
            l = f"extern {own};" if own else l
            to = moved_to.get((file, layouts.member_name(l.replace("extern ", ""))))
            if to:
                elsewhere.append((to, l))
                continue
        own = re.match(r"// (\w+): has this file's own (\w+),", l)
        if own and (own[2] in new.typedef or own[2] in new.struct):      # its type stands in types.h here
            v = next((v for v in variables if v[4] == own[1] and v[2] == file), None)
            l = f"extern {v[5]};" if v and not v[3] else l
        lines.append(l)
    for to, l in elsewhere:                                   # behind the last one of its new file
        k = lines.index("// " + to) + 1
        while lines[k] and not lines[k].startswith("// "):
            k += 1
        lines.insert(k, l)
    own_types = {t["type"] for t in config("new_types.csv")}      # only their own files can declare variables of these
    ours = [remark(f"extern {v['declaration']};", v) for v in config("new_variables.csv") if not v["scope"] and "::" not in v["declaration"] and v["declaration"].split()[0] not in own_types and f"extern {v['declaration']};" not in lines]
    write("include/globals.h", guard("GLOBALS_H", '#include "types.h"\n\n' + "\n".join(lines + (["// new in this release; most of the names are ours"] + ours + [""] if ours else []))))

    # checks
    checks = []
    with open(os.path.join(sister.root, "build", "check_types.cpp"), encoding="utf-8") as f:
        for l in f:
            m = re.match(r"(SIZE|OFFS)\(([\w:]+), (?:(\w+), )?(\d+)\)", l)
            if m:                                             # the same members, at their new places
                T = new.typedef.get(m[2].split("::")[-1])
                if T and m[1] == "SIZE":
                    checks.append(f"SIZE({m[2]}, {new.size(T)})")
                elif T:
                    at = next((x[0] for x in new.layout(new.res(T)[1])[0] if x[1] == m[3]), None)
                    if at is not None:
                        checks.append(f"OFFS({m[2]}, {m[3]}, {at})")
    names = name_checks(rows, Methods(text, rows))
    open_up = '#define class struct\n#define private public\n#define protected public\n'
    write("config/checks/check_types.cpp", open_up + '#include "globals.h"\n#include "functions.h"\n#define CAT2(a, b) a##b\n#define CAT(a, b) CAT2(a, b)\n'
          "#define SIZE(t, n) typedef char CAT(size_, __LINE__)[sizeof(t) == (n) ? 1 : -1];\n"
          "#define OFFS(t, m, n) typedef char CAT(offs_, __LINE__)[(unsigned int) &((t *) 0)->m == (n) ? 1 : -1];\n" + "\n".join(checks) + "\n")
    write("config/checks/check_names.cpp", open_up + '#include "functions.h"\n' + "\n".join(t for _n, t in names) + "\n")
    write("config/checks/check_names.txt", "\n".join(n for n, _t in names) + "\n")
    print(f"{len(rows)} functions in {len(out)} files, {len(variables)} variables, {len(checks)} layout checks, {len(names)} name checks")


if __name__ == "__main__":
    main()
