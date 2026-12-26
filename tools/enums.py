"""The enumerations of this program: those of the sister, with the values that they have here.

A constant's value shows in the functions and tables that use it (tools/lift/values.py asks them). The order of an enumeration stays the same, constants were only put in and taken out, so
the distance between her value and ours is the same over long stretches. config/enums_changed.csv says where it changes. Two enumerations stand in the program as tables of names:
config/enums_from_texts.csv says where, and they are read from there, with the names of the new constants.

config/enums_by_hand.csv has single constants: another value, or none for one that is gone.

  enums.py            work config/enums_changed.csv out again from config/enum_votes.csv
"""
import collections
import csv
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import program

CHANGED = os.path.join(program.ROOT, "config", "enums_changed.csv")
BY_HAND = os.path.join(program.ROOT, "config", "enums_by_hand.csv")
TEXTS = os.path.join(program.ROOT, "config", "enums_from_texts.csv")


def enumerations(text):
    """{name: (first line, last line, [(constant, value, line)])}"""
    out, name = {}, None
    for i, l in enumerate(text.split("\n")):
        m = re.match(r"enum (\w+) \{$", l)
        if m:
            name, start, rows = m[1], i, []
        elif name and l.startswith("}"):
            out[name] = start, i, rows
            name = None
        elif name:
            m = re.match(r"    (\w+) = (-?\d+)", l)
            if m:
                rows.append((m[1], int(m[2]), i))
    return out


def chain(votes):
    """the votes that fit together: values rise with hers, and a new distance costs something"""
    votes = sorted(votes)                                     # (hers, ours, weight, constant, who)
    best = []
    for i, (k, w, z, _n, _f) in enumerate(votes):
        top, back = z - min(2.5, 0.05 * abs(w - k)) * (w != k), None
        for j in range(i):
            K, W = votes[j][:2]
            if K < k and W < w:
                far = abs((w - k) - (W - K))
                s = best[j][0] + z - (0 if not far else min(2.5, 0.6 + 0.05 * far))
                if s > top:
                    top, back = s, j
        best.append((top, back))
    out, i = [], max(range(len(votes)), key=lambda i: best[i][0]) if votes else None
    while i is not None:
        out.append(votes[i])
        i = best[i][1]
    return out[::-1]


def work_out():
    """config/enums_changed.csv from config/enum_votes.csv"""
    by = collections.defaultdict(list)
    for r in program.read_table(os.path.join(program.ROOT, "config", "enum_votes.csv")):
        by[r["enumeration"]].append((int(r["american"]), int(r["here"]), float(r["votes"]), r["constant"], r["who"]))
    known = {r["enumeration"] for r in program.read_table(TEXTS)}
    rows = []
    for e, votes in sorted(by.items()):
        if e in known:
            continue
        good, before, run = chain(votes), None, []
        for v in good + [None]:
            if run and (v is None or v[1] - v[0] != run[-1][1] - run[-1][0]):
                if before is not None or run[0][1] != run[0][0]:
                    n = sum(x[2] for x in run)
                    who = " ".join(dict.fromkeys(" ".join(x[4] for x in run).split()[:3]))
                    rows.append([e, run[0][3], run[0][1], run[0][1] - run[0][0], before or "", f"{len(run)} constant{'s' * (len(run) > 1)}, {n:g} votes: {who}"])
                before, run = run[-1][3], []
            if v:
                run.append(v)
    with open(CHANGED, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["enumeration", "constant", "value", "distance", "behind", "evidence"])
        w.writerows(rows)
    print(f"config/enums_changed.csv: {len(rows)} changes in {len({r[0] for r in rows})} enumerations")


def texts(address, count):
    """the names in a table of pointers to texts"""
    elf = program.here().elf
    names = []
    for a in struct.unpack(f"<{count}I", elf.read(address, 4 * count)):
        t = elf.read(a, 80)
        t = t[:t.index(b"\0")].decode()
        if t.startswith("\\"):                                 # the constant of a file is its path
            film = re.match(r"\\FRONT\\MOVIES\\(PAL|NTSC)\\(.*)\.PSS$", t)
            t = f"CDFILE_PSXDATA_MOVIES_{film[1]}_{film[2]}_STR" if film else "FILE_" + t[1:]
            t = re.sub(r"[^A-Z0-9_]", "_", t.upper())
        names.append(t)
    return names


def apply(text):
    """types.h with this program's values"""
    lines = text.split("\n")
    changes = collections.defaultdict(list)
    for r in program.read_table(CHANGED) if os.path.exists(CHANGED) else []:
        changes[r["enumeration"]].append(r)
    for e, (start, end, rows) in sorted(enumerations(text).items(), key=lambda x: -x[1][0]):
        table = next((r for r in (program.read_table(TEXTS) if os.path.exists(TEXTS) else []) if r["enumeration"] == e), None)
        if table:
            lines[start + 1:end] = from_texts(rows, texts(int(table["address"], 16), int(table["count"])))
            continue
        if e not in changes:
            continue
        hers = {n: v for n, v, _i in rows}
        steps = [(hers[c["constant"]], int(c["distance"]), hers.get(c["behind"], None)) for c in changes[e]]
        for n, v, i in rows:
            base = n.replace("_START_RESET", "_START")
            reset = n.endswith("_START_RESET") and base in hers
            v = hers[base] if reset else v
            far, unsure = 0, False
            for k, d, last in steps:
                if v >= k:
                    far = d
                elif last is not None and v > last or last is None and v < k:
                    unsure = True                             # between the last one with the old distance and the first one with the new
                    nxt = k + d
                    if v + far >= nxt:                        # more were taken out than this one can stand in front of
                        far = nxt - 1 - v
                    break
                else:
                    break
            lines[i] = f"    {n} = {v + far - reset}" + ("," if lines[i].rstrip().split("//")[0].rstrip().endswith(",") else "") + ("    // guess" if unsure else "")
    hand = {(r["enumeration"], r["constant"]): r["value"] for r in (program.read_table(BY_HAND) if os.path.exists(BY_HAND) else [])}
    gone = set()
    for e, (_start, _end, rows) in enumerations("\n".join(lines)).items():
        for n, _v, i in rows:
            if (e, n) in hand:
                lines[i] = re.sub(r"= -?\d+(,?).*", f"= {hand[e, n]}\\1", lines[i])
                if not hand[e, n]:
                    gone.add(i)
        for (own, n), v in hand.items():                      # new ones: behind the last one with a smaller value
            if own == e and v and n not in {r[0] for r in rows}:
                i = max((x for x in rows if x[1] < int(v)), key=lambda x: x[1])[2]
                lines[i] += f"\n    {n} = {v},    // our name; new in this release"
    return "\n".join(l for i, l in enumerate(lines) if i not in gone)


SPELLED = {"FILE_FRONT_BIN": "CDFILE_PSXDATA_FRONT_BIN", "FILE_MOVIE_BIN": "CDFILE_PSXDATA_MOVIE_BIN", "FILE_PRACTICE_BIN": "CDFILE_PSXDATA_PRACTICE_BIN",
           "FILE_IOP_IOPRP243_IMG": "FILE_IOP_IOP_IMG", "FILE_IOP_MCMAN_IRX": "FILE_IOP_MCMEM_IRX"}          # the five whose constant isn't their path in the American build


def as_hers(names, old):
    """the constants of the films end in _STR or in _PSS, which their names don't tell: the sister's constant decides"""
    other = lambda n: n[:-4] + ("_PSS" if n.endswith("_STR") else "_STR")
    names = [SPELLED.get(n, n) for n in names]
    return [other(n) if n.startswith("CDFILE_") and n not in old and other(n) in old else n for n in names]


def from_texts(rows, names):
    """the enumeration as the table of names has it. The borders between the groups (X_START_SOUND, X_END_SOUND) aren't in the table: they follow from the names"""
    old = {n for n, _v, _i in rows}
    names = as_hers(names, old)
    at, out = {n: i for i, n in enumerate(names)}, []
    borders = collections.defaultdict(list)
    for n, v, _i in rows:
        if n in at:
            continue
        m = re.match(r"(\w+?)_(START|END)_SOUND$", n)
        if m:
            mine = [i for i, x in enumerate(names) if x.startswith(m[1] + "_")]
            if mine:
                borders[min(mine) if m[2] == "START" else max(mine) + 1].append(n)
                continue
        if v < 0:
            borders[v].append(n)
    for v in sorted(x for x in borders if x < 0):
        out += [f"    {n} = {v}," for n in borders[v]]
    for i, n in enumerate(names):
        out += [f"    {b} = {i}," for b in borders.get(i, ())] + [f"    {n} = {i}," + ("" if n in old else "    // new in this release")]
    out += [f"    {b} = {len(names)}," for b in borders.get(len(names), ())]
    out[-1] = out[-1].replace(",", "", 1)
    return out


if __name__ == "__main__":
    work_out()
