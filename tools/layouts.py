"""The structures of this program: those of the sister's include/types.h, with the changes of config/types_changed.csv.

There is no debug info here. A structure is taken over as it is until functions show that a member stands elsewhere (tools/lift/moved.py asks them); then
config/types_changed.csv gets a line: the structure, what is done (insert, after, remove, replace, append, prepend; add: a structure that only this release has, whole; front: it has to stand in front of the one
in the column of the member), the member that it is done to, the new declaration, and the evidence.

  layouts.py              write include/types.h, and say how many of the offsets that the functions show it has
  layouts.py -v           the same, with each offset that is wrong
  layouts.py --votes      write config/member_votes.csv as well: for each member the offset in the American build, the one here, and the functions that say so
"""
import collections
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lift"))
import cpptypes
import enums
import program

OFFSET = re.compile(r"\s*// 0x[0-9A-F]+( bytes)?\s*$")
WIDTH = 52                                                    # where the sister's comments begin


def blocks(lines):
    """{name: (first line, last line)} of the classes at the left margin"""
    out, start = {}, None
    for i, l in enumerate(lines):
        if start is None:
            if re.match(r"(typedef )?(class|struct|union)\b[^;]*\{(\s*//.*)?$", l):
                start = i
        elif l.startswith("}"):
            m = re.match(r"(?:typedef )?(?:class|struct|union) (\w+)", lines[start])
            n = re.match(r"\}\s*(?:__attribute__\s*\(\(.*?\)\)\s*)?(\w+)?", l)
            if m:
                out[m[1]] = start, i
            if n and n[1]:
                out[n[1]] = start, i
            start = None
    return out


def member_name(line):
    """the name that a line at the margin of a class declares, or ''"""
    s = re.sub(r"//.*", "", line).strip()
    if not s or re.match(r"(public|private|protected):|friend\b|virtual\b|static\b|typedef\b", s):
        return ""
    m = re.search(r"\(\*\s*(\w+)(?:\[[^\]]*\])*\)\s*\(", s) or re.match(r"\}\s*(\w+)", s)
    if m:
        return m[1]
    if "(" in re.sub(r"__attribute__\s*\(\(.*?\)\)", "", s):
        return ""                                             # a method
    m = re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?(?:__attribute__\s*\(\(.*?\)\)\s*)?;$", s)
    return m[1] if m else ""


def find_member(lines, start, end, path):
    """(first line, last line) of a member; path: "name", or "outer.name" inside a structure without a name of its own"""
    names, pad = path.split("."), 4
    for k, name in enumerate(names):
        i, found = start + 1, None
        while i < end:
            l = lines[i]
            if len(l) - len(l.lstrip()) == pad and l.strip():
                j = i
                if l.rstrip().endswith("{"):
                    while not (lines[j].startswith(" " * pad + "}")):
                        j += 1
                if member_name(lines[j]) == name:
                    found = i, j
                    break
                i = j
            i += 1
        if not found:
            raise SystemExit(f"config/types_changed.csv: no member {path}")
        start, end = found
        pad += 4
    return start, end


def read_changes():
    path = os.path.join(program.ROOT, "config", "types_changed.csv")
    return program.read_table(path) if os.path.exists(path) else []


def methods(lines, sister):
    """config/new_functions.csv has methods with other parameters than the sister's, and methods that only this release has: write them into their classes"""
    path = os.path.join(program.ROOT, "config", "new_functions.csv")
    rows = program.read_table(path) if os.path.exists(path) else []
    hers = {(f["address"], f["name"]): f["prototype"] for f in sister.funcs}
    here = [(a["address"], hers.get((a["sister"], a["name"]), "")) for a in program.read_table(os.path.join(program.ROOT, "config", "assigned.csv"))]
    was, order = dict(here), {a: i for i, (a, _p) in enumerate(here)}
    now = {r["address"]: r["prototype"] for r in rows}

    def inside(prototype):                                    # -> (class, the declaration as it stands in the class)
        m = re.match(r"((?:[^(]*[ *&])?)(\w+)::(~?\w+\(.*)$", prototype)
        return (m[2], m[1] + m[3] + ";") if m else ("", "")

    def line_of(cls, text):
        at = blocks(lines).get(cls)
        return next((i for i in range(at[0], at[1]) if re.sub(r"\s*//.*", "", lines[i]).strip() == text), None) if at and text else None

    for r in rows:
        cls, text = inside(r["prototype"])
        if cls not in blocks(lines):                          # no method, or a class that stands in a header of its own
            continue
        at = line_of(*inside(was.get(r["address"], "")))
        if at is not None:
            lines[at] = "    " + text
            continue
        before = None                                         # a new one goes behind the one that stands in front of it in the program
        for a, p in reversed(here[:order[r["address"]]]):
            before = line_of(*inside(now.get(a, p))) if inside(now.get(a, p))[0] == cls else None
            if before is not None:
                break
        lines.insert(before + 1 if before is not None else blocks(lines)[cls][1], "    " + text)


def new_types(text, changes):
    """the sister's types.h with the changes, offsets worked out again"""
    lines = text.split("\n")
    methods(lines, program.there())
    changed = set()
    for c in changes:
        if c["change"] == "add":                              # a structure that the sister's types.h doesn't have: the declaration is all of it
            lines = [l for l in lines if not l.startswith(f"// {c['structure']}: ")]
            end = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
            lines[end:end] = c["declaration"].replace("\\n", "\n").split("\n") + [""]
            changed.add(c["structure"])
            continue
        at = blocks(lines).get(c["structure"])
        if not at:
            raise SystemExit(f"config/types_changed.csv: no structure {c['structure']}")
        if c["change"] == "front":                            # the other one has a member of this type now
            end = at[1] + 1
            while re.match(r"typedef \w+ \w+;", lines[end]):
                end += 1
            part = lines[at[0]:end]
            del lines[at[0]:end]
            k = blocks(lines)[c["member"]][0]
            lines[k:k] = part
            continue
        changed.add(c["structure"])
        pad = "    " * (1 + c["member"].count("."))
        new = [pad + x for x in c["declaration"].replace("\\n", "\n").split("\n")] if c["declaration"] else []
        what = c["change"]
        if what in ("append", "prepend"):
            k = at[1] if what == "append" else at[0] + 1
            lines[k:k] = new
            continue
        first, last = find_member(lines, *at, c["member"])
        if what == "insert":                                  # in front of the member
            lines[first:first] = new
        elif what == "after":
            lines[last + 1:last + 1] = new
        elif what == "remove":
            del lines[first:last + 1]
        elif what == "replace":
            lines[first:last + 1] = new
        else:
            raise SystemExit(f"config/types_changed.csv: what is '{what}'?")
    old = cpptypes.Types(text=text)
    # every structure that has a changed one inside has moved as well
    where = blocks(lines)
    tag = lambda n: old.res(old.typedef[n])[1] if n in old.typedef else n
    moved = {tag(n) for n in changed}
    added = {c["structure"] for c in changes if c["change"] == "add"}

    def holds(T, seen=()):
        T = old.res(T)
        if T[0] == "arr":
            return holds(T[1], seen)
        if T[0] != "struct" or T[1] in seen:
            return False
        return T[1] in moved or any(holds(m[1], seen + (T[1],)) for m in old.struct.get(T[1], ("", []))[1])

    touched = {n: at for n, at in where.items() if n in added or holds(("struct", tag(n)))}
    for n, (a, b) in touched.items():
        if "packed" in lines[b] or "packed" in lines[a]:
            raise SystemExit(f"{n} is packed: work it out by hand")
        for i in range(a, b + 1):
            lines[i] = OFFSET.sub("", lines[i])
    new = cpptypes.Types(text="\n".join(lines))
    for n, (a, b) in touched.items():
        T = new.res(new.typedef[n]) if n in new.typedef else ("struct", n)
        members, size, _al = new.layout(T[1])
        note(lines, a, b, members, new)
        lines[b] = f"{lines[b]}    // 0x{size:X} bytes"
    return "\n".join(lines), {tag(n) for n in touched}


def note(lines, a, b, members, ty):
    """write the offset behind each member"""
    left = [m for m in members]
    for i in range(a + 1, b):
        l = lines[i]
        if len(l) - len(l.lstrip()) != 4 or l.rstrip().endswith("{"):
            continue
        name = member_name(l)
        hit = next((m for m in left if m[1] == name), None) if name else None
        if hit:
            left = left[left.index(hit) + 1:]
            lines[i] = f"{l:<{WIDTH}s}{'' if len(l) < WIDTH else '    '}// 0x{hit[0]:X}" if not l.startswith("    }") else f"{l}// 0x{hit[0]:X}"


def place(ty, name, path):
    """(offset, type) of a member path like a.b[2].c in a structure, or None"""
    T, off = ("struct", name) if name in ty.struct else ty.typedef.get(name, ("struct", name)), 0
    for part in re.findall(r"[\w$-]+|\[\d+\]|\+\d+", path):
        R = ty.res(T)
        if part[0] == "[":
            if R[0] != "arr":
                return None
            off, T = off + int(part[1:-1]) * ty.size(R[1]), R[1]
        elif part[0] == "+":
            off += int(part[1:])
        elif R[0] == "struct":
            hit = next((m for m in ty.layout(R[1])[0] if (m[1] or "-") == part), None)
            if not hit:
                return None
            off, T = off + hit[0], hit[2]
        else:
            return None
    return off, T


def votes():
    """{structure: {path: {our offset: (functions with the same instructions, others, names)}}} from build/moved.csv"""
    out = collections.defaultdict(lambda: collections.defaultdict(dict))
    for r in program.read_table(os.path.join(program.ROOT, "build", "moved.csv")):
        if r["path"]:
            out[r["structure"]][r["path"], int(r["sister"])][int(r["here"])] = int(r["same_shape"]), int(r["changed"]), r["functions"]
    return out


def check(text, verbose):
    ty = cpptypes.Types(text=text)
    good = bad = 0
    for name, paths in sorted(votes().items()):
        wrong = []
        for (path, there), at in sorted(paths.items(), key=lambda k: k[0][1]):
            here, (same, changed, who) = max(at.items(), key=lambda k: (3 * k[1][0] + k[1][1], -abs(k[0] - there)))
            have = place(ty, name, path)
            if have and have[0] == here:
                good += 1
            else:
                bad += 1
                wrong.append(f"    {path[:56]:56s} there {there:#x} here {here:#x} ({here - there:+d}), types.h {have[0] if have else -1:#x}   {same}+{changed} {who[:70]}")
        if wrong and verbose:
            print(f"{name}: {len(wrong)} of {len(paths)}")
            print("\n".join(wrong[:verbose]))
    print(f"types.h has {good} of the {good + bad} offsets that the functions show")


def write_types():
    """write include/types.h -> its text"""
    with open(os.path.join(program.SISTER, "include", "types.h"), encoding="utf-8") as f:
        text = f.read()
    text, touched = new_types(enums.apply(text), read_changes())
    text = f"// The types of the American build with the changes of config/types_changed.csv and config/enums_changed.csv, written by tools/layouts.py. Do not edit.\n" + text.split("\n", 1)[1]
    path = os.path.join(program.ROOT, "include", "types.h")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print(f"{len(read_changes())} changes; {len(touched)} structures are different")
    return text


def write_votes(text):
    ty, out = cpptypes.Types(text=text), []
    for name, paths in sorted(votes().items()):
        if re.match(r"anon|\.", name):
            continue
        members = {}                                          # an array counts once
        for (path, there), at in paths.items():
            for here, (same, changed, who) in at.items():
                have = place(ty, name, path)
                key = re.sub(r"\[\d+\]", "[]", path), here - there
                old = members.get(key)
                if old:
                    old[0] = min(old[0], (there, here))
                    old[1] |= set(who.split())
                    old[2] = max(old[2], same)
                    old[3] = max(old[3], changed)
                    old[4] = old[4] or bool(have and have[0] == here)
                else:
                    members[key] = [(there, here), set(who.split()), same, changed, bool(have and have[0] == here)]
        for (path, far), ((there, here), who, same, changed, agrees) in sorted(members.items(), key=lambda m: m[1][0]):
            out.append([name, path, f"0x{there:X}", f"0x{here & 0xffffffff:X}", f"{far:+d}", same, changed, "yes" if agrees else "no", " ".join(sorted(who)[:4])])
    path = os.path.join(program.ROOT, "config", "member_votes.csv")
    with open(path, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["structure", "member", "american", "here", "moved", "same_instructions", "changed_functions", "in_types_h", "functions"])
        w.writerows(out)
    print(f"config/member_votes.csv: {len(out)} rows for {len({r[0] for r in out})} structures, {sum(r[4] != '+0' and r[7] == 'yes' for r in out)} members that have moved")


def main():
    text = write_types()
    if "--votes" in sys.argv:
        write_votes(text)
    if os.path.exists(os.path.join(program.ROOT, "build", "moved.csv")):
        check(text, (int(sys.argv[2]) if len(sys.argv) > 2 else 12) if "-v" in sys.argv else 0)


if __name__ == "__main__":
    main()
