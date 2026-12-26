"""Which value do the constants of the enumerations have in this program?

The sister's source, compiled with this project's types (build.py --lab), stands beside this program's instructions and tables. Where the two load another number at the
same place, and her function names a constant with her number, that is a vote for the constant's value here; where they load the same one, it is a vote that nothing moved.

  values.py           add to config/enum_votes.csv: enumeration, constant, the sister's value, ours, and who says so
  values.py -s        print them as stretches with the same distance
"""
import collections
import csv
import difflib
import os
import re
import struct
import sys

os.environ["HH_LAB"] = "1"
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import build
import compare
import demangle
import enums
import program


def head(name):
    d = demangle.demangle(name)
    if not d or not d.method:
        return name
    return f"{d.cls}::{d.cls}" if d.kind == "constructor" else f"{d.cls}::{d.method}" if d.cls else d.method


def bodies(unit):
    """{readable name: its text}, and {variable: the text of its value}"""
    text = build.read(os.path.join(build.SRC, unit)).replace(b"\r\n", b"\n")
    lines = text.decode("latin-1").split("\n")
    code, data = collections.defaultdict(list), {}
    for a, b, h in build.spans(text):
        body = re.sub(r'//.*|"(\\.|[^"\\])*"', "", "\n".join(lines[a - 1:b]))
        m = re.match(r"[^(=]*?(\w+)(\[[^\]]*\])*\s*=", lines[a - 1])
        if m:
            data[m[1]] = body
        else:
            m = re.match(r"[\w ]+\(\*(\w+)\(", h) or re.search(r"([\w~]+(?:::[~\w]+)?)\s*\(", h)
            if m:
                code[m[1]].append(body)
    return code, data


def shape(w):
    """an instruction without its number, and a call without its target"""
    return w >> 26 if w >> 26 in (2, 3) else w >> 16


def main():
    r = compare.Retail()
    where = collections.defaultdict(list)                     # {constant: [(enumeration, the value that the lab was compiled with)]}
    hers = {}
    with open(os.path.join(program.ROOT, "include", "types.h"), encoding="utf-8") as f:
        text = f.read()
        now, guesses = enums.enumerations(text), set(re.findall(r"^    (\w+) = -?\d+,?    // guess", text, re.M))
    with open(os.path.join(program.SISTER, "include", "types.h"), encoding="utf-8") as f:
        for e, (_a, _b, rows) in enums.enumerations(f.read()).items():
            hers.update({(e, n): v for n, v, _i in rows})
    for e, (_a, _b, rows) in now.items():
        for n, v, _i in rows:
            if (e, n) in hers:
                where[n].append((e, v))
    votes = collections.defaultdict(dict)

    def vote(text, pairs, who, weight=1.0):
        used = collections.defaultdict(set)
        for w in set(re.findall(r"\b[A-Za-z_]\w*\b", text)):
            for e, v in where.get(w, ()):
                used[v & 0xffffffff].add((e, w))
        plain = {int(x, 0) for x in re.findall(r"(?<![\w.])(?:0x[0-9A-Fa-f]+|\d+)(?![\w.])", text)}
        for v, who_has in used.items():                       # of two with the same number, the one whose value is known
            if len(who_has) > 1:
                used[v] = {x for x in who_has if x[1] not in guesses} or who_has
        for k, w in pairs:
            if len(used.get(k, ())) == 1 and k not in plain and k > 1:
                e, n = next(iter(used[k]))
                votes[e, n, hers[e, n], w][who] = weight

    for u in build.sources():
        if not os.path.exists(build.obj_path(u)):
            continue
        o = compare.Obj(u, r)
        code, data = bodies(u)
        for name, start, size in o.functions():
            f, text = r.by_unit.get((u, name)), code.get(head(name), [])
            if not f or len(text) != 1:
                continue
            a = struct.unpack(f"<{size // 4}I", o.code[start:start + size])
            b = struct.unpack(f"<{int(f['size']) // 4}I", r.elf.read(int(f["address"], 16), int(f["size"])))
            linked = {(k - start) // 4 for k in o.rel}
            m = difflib.SequenceMatcher(None, [shape(w) for w in a], [shape(w) for w in b], autojunk=False)
            pairs, blocks = set(), m.get_matching_blocks()
            sure = 3.0 if len(blocks) == 2 and blocks[0][2] == len(a) == len(b) else 1.0 if sum(n for _i, _j, n in blocks) > 0.9 * max(len(a), len(b)) else 0.3          # one that is the same but for its numbers is the best witness, one that has changed much a bad one
            for i, j, n in blocks:
                for k in range(n):
                    if a[i + k] >> 26 in (9, 10, 11, 13, 14) and i + k not in linked and (n > 3 or n == len(a)):
                        pairs.add((a[i + k] & 0xffff, b[j + k] & 0xffff))
            vote(text[0], pairs, f["name"].split("__")[0], sure)
        for name, value, size, _typ, _bind, sec in o.real.syms:
            base = name.partition(".")[0]
            if base not in data or not 0 < sec < 0xFF00 or o.real.names[sec] not in (".data", ".sdata", ".rodata"):
                continue
            at = o.retail_address(name, None)
            size = size or o.sizes.get(name, 0)
            if at is None or not size:
                continue
            ours, theirs = o.real.section(o.real.names[sec])[value:value + size], r.bytes(at, size)
            linked = o.real.rel.get(o.real.names[sec], {})
            for form, n in (("<I", 4), ("<H", 2)):
                pairs = {(struct.unpack_from(form, ours, k)[0], struct.unpack_from(form, theirs, k)[0]) for k in range(0, size - n + 1, n) if theirs and value + k // 4 * 4 not in linked}
                far = [w - k for k, w in sorted(pairs) if k]
                near = sum(abs(a - b) <= 3 for a, b in zip(far, far[1:]))
                vote(data[base], pairs, base, 3.0 if len(far) < 2 or near > 0.7 * (len(far) - 1) else 0.2)          # else the rows have another order here
    path = os.path.join(program.ROOT, "config", "enum_votes.csv")
    for v in program.read_table(path) if os.path.exists(path) else []:         # what an earlier look showed still holds: this one can't see a constant that shares its number
        votes.setdefault((v["enumeration"], v["constant"], int(v["american"]), int(v["here"])), {w: float(v["votes"]) / len(v["who"].split()) for w in v["who"].split()})
    rows = sorted([e, n, k, w, round(sum(who.values()), 1), " ".join(sorted(who, key=lambda x: (-who[x], x))[:8])] for (e, n, k, w), who in votes.items())
    rows.sort(key=lambda x: (x[0], x[2], -x[4]))
    with open(path, "w", encoding="utf-8", newline="") as g:
        w = csv.writer(g, lineterminator="\n")
        w.writerow(["enumeration", "constant", "american", "here", "votes", "who"])
        w.writerows(rows)
    if "-s" in sys.argv:
        for e in dict.fromkeys(x[0] for x in rows):
            mine = [x for x in rows if x[0] == e]
            if all(x[2] == x[3] for x in mine):
                continue
            print(f"{e}: {len({x[1] for x in mine})} constants")
            run = []
            for x in mine + [None]:
                if run and (x is None or x[3] - x[2] != run[-1][3] - run[-1][2]):
                    a, b = run[0], run[-1]
                    print(f"    {a[2]:5d} {a[1]} to {b[2]} {b[1]}: {a[3] - a[2]:+d}   ({len(run)} constants, {sum(y[4] for y in run)} votes; {a[5][:60]})")
                    run = []
                if x:
                    run.append(x)


if __name__ == "__main__":
    main()
