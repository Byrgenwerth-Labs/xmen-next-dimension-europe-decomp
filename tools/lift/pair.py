"""pair.py: one of our functions beside the sister's, statement by statement.

Our program has no records, so the names of locals and the lines of the source are borrowed: the instructions of the two functions are aligned, and what the
sister's records say about an instruction holds for the one of ours beside it."""
import bisect
import collections
import contextlib
import difflib
import io
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import compare
import lift
import program

FLOATS = compare_floats = 38                                  # the number of $f0 in the records


def token(w, strict):
    """an instruction without its numbers; not strict: without its registers as well"""
    op = w >> 26
    if op in (2, 3):
        return op,
    if op == 0 or op in (16, 17, 18, 28):
        return (op, w) if strict else (op, w & 63, w >> 21 & 31 if op in (16, 17, 18) else 0)
    return (op, w >> 16) if strict else (op,) + ((w >> 16 & 31,) if op == 1 else ())


def aligned(a, b):
    """-> ([index in b of the same instruction, or None] for each one of a, how alike they are)"""
    ta, tb = [token(w, True) for w in a], [token(w, True) for w in b]
    out = [None] * len(a)
    if ta == tb:
        return list(range(len(a))), 1.0
    n = 0
    blocks = [(i, j, k) for i, j, k in difflib.SequenceMatcher(None, ta, tb, autojunk=False).get_matching_blocks() if k >= 3 or i + k == len(a) or i == j == 0]
    for i, j, k in blocks:
        for x in range(k):
            out[i + x] = j + x
        n += k
    la, lb, i0, j0 = [token(w, False) for w in a], [token(w, False) for w in b], 0, 0
    for i, j, k in blocks:                                    # what is left between them: by the kind of instruction
        if i > i0 and j > j0:
            for x, y, m in difflib.SequenceMatcher(None, la[i0:i], lb[j0:j], autojunk=False).get_matching_blocks():
                for z in range(m if m >= 2 else 0):
                    out[i0 + x + z] = j0 + y + z
                    n += 1
        i0, j0 = i + k, j + k
    return out, 2 * n / (len(a) + len(b))


def fields(w):
    """the registers of an instruction, in their fields: {field: "$s0"}"""
    op, R = w >> 26, lift.REG
    g = {21: "$" + R[w >> 21 & 31], 16: "$" + R[w >> 16 & 31], 11: "$" + R[w >> 11 & 31]}
    if op == 17:
        f = {16: f"$f{w >> 16 & 31}", 11: f"$f{w >> 11 & 31}", 6: f"$f{w >> 6 & 31}"}
        return {16: g[16], 11: f[11]} if (w >> 21 & 31) in (0, 4) else f
    if op in (49, 57):
        return {21: g[21], 16: f"$f{w >> 16 & 31}"}
    return g if op == 0 or op == 28 else {21: g[21], 16: g[16]}


def frame(words):
    return next((-compare.sext(w) for w in words[:30] if w >> 16 == 0x27BD and w & 0x8000), 0)


def borrow(recs, base, a, new, b, at):
    """the sister's records of a function, for ours. a, b: the instructions; base, new: the addresses"""
    pos = [j for j in at]
    after = len(b)
    for i in range(len(a) - 1, -1, -1):
        after = pos[i] = after if pos[i] is None else pos[i]

    def move(adr):
        i = (adr - base) // 4
        return new + 4 * (pos[i] if 0 <= i < len(a) else len(b))

    fa, fb = frame(a), frame(b)
    slots, regs = collections.defaultdict(collections.Counter), collections.defaultdict(list)
    for i, j in enumerate(at):
        if j is None:
            continue
        x, y = a[i], b[j]
        if x >> 26 >= 9 and (x >> 21 & 31) in (29, 30) and x >> 16 != 0x27BD and x >> 26 not in (16, 17, 18, 28):
            slots[compare.sext(x)][compare.sext(y)] += 1
        for k, r in fields(x).items():
            regs[r].append((i, fields(y).get(k)))
    out, stack, waiting = [], [], []
    for adr, j, kind, what in recs:
        if kind in ("var", "par"):
            waiting.append(len(out))
            out.append([adr, j, kind, what])
            continue
        if kind == "{":
            stack.append((adr, waiting))
            waiting = []
        elif kind == "}" and stack:
            start, mine = stack.pop()
            for k in mine:
                out[k][3] = placed(out[k][3], (start - base) // 4, (adr - base) // 4, slots, regs, fa, fb)
        out.append([move(adr) if adr is not None else None, j, kind, what])
    for k in waiting:
        out[k][3] = placed(out[k][3], 0, len(a), slots, regs, fa, fb)
    for r in out:
        if r[2] == "par" and isinstance(r[3], tuple):
            r[3] = placed(r[3], 0, len(a), slots, regs, fa, fb)
    return [tuple(r) for r in out]


def placed(what, start, end, slots, regs, fa, fb):
    """(name, type, place) with the place where our function keeps this variable"""
    name, text, place = what
    if place.startswith("$"):
        c = collections.Counter(r for i, r in regs.get(place, ()) if start <= i <= end and r)
        return name, text, c.most_common(1)[0][0] if c else place
    try:
        off = int(place, 16) + fa
    except ValueError:
        return what
    if off in slots:
        return name, text, hex(slots[off].most_common(1)[0][0] - fb)
    near = [(abs(k - off), v.most_common(1)[0][0] - k) for k, v in slots.items() if off < k < off + 64]          # an array or a structure: by what is inside
    return name, text, hex(off + min(near)[1] - fb) if near else "-"


class Pair:
    """both lifters, made when they are needed"""
    def __init__(self):
        self.here, self.there = program.here(), program.there()
        self.rows = {r["address"]: r for r in program.read_table(os.path.join(program.ROOT, "config", "assigned.csv"))}
        self.lifters = {}
        self.optimised = [{f["file"]: f["optimised"] for f in P.table("files.csv")} for P in (self.here, self.there)]

    def lifter(self, P):
        lift.use_program(P)
        if P not in self.lifters:
            self.lifters[P] = lift.L2(P, {} if P is self.here else P.records())
        self.types = lift.TY
        return self.lifters[P]

    def text(self, P, f, words=None):
        """the statements of a function: [(source line, text)]"""
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            self.lifter(P).run(f)
        out, line = [], ""
        for l in buf.getvalue().split("\n")[2:]:
            if "\t" in l:
                p, t = l.split("\t", 1)
                line = p or line
                out.append((line, t))
            elif re.match(r"L[0-9a-f]+:$", l):
                out.append((None, l))
        return out

    def both(self, f):
        """-> (the sister's function or None, her statements, ours, how alike the instructions are)"""
        row = self.rows[f["address"]]
        g = self.there.by_addr.get(int(row["sister"], 16)) if row["sister"] else None
        if not g:
            return None, [], self.text(self.here, f), 0
        P, how = self.there, self.optimised
        if how[0].get(f["file"], "yes") != how[1].get(g["file"], "yes"):         # she has it compiled the other way
            Q = program.compiled(g["file"])
            P = Q if g["name"] in Q.start else P
        a, recs, base, like = P.words(g), P.records().get(int(g["address"], 16), []), int(g["address"], 16), 0
        b = self.here.words(f)
        at, like = aligned(a, b)
        self.lifter(self.here).rec[int(f["address"], 16)] = borrow(recs, base, a, int(f["address"], 16), b, at)
        ours = self.text(self.here, f)
        return g, self.text(P, g), ours, like


def plain(t):
    """a statement for the comparison: jumps and names of values without their addresses"""
    t = re.sub(r"\bL[0-9a-f]{3,6}\b", "L", t)
    t = re.sub(r"(?<=[\w)]/)\d+(?=[ \]])", "N", t)            # an index that was multiplied before: the size of the structure
    return re.sub(r"\b([rt])[0-9a-f]{1,4}\b", r"\1", t)


def differences(theirs, ours):
    """[(kind, her statements, our statements)]; kind: ' ' the same, '|' changed, '<' only there, '>' only here"""
    a, b = [x for x in theirs if x[0] is not None], [x for x in ours if x[0] is not None]
    m = difflib.SequenceMatcher(None, [plain(t) for _l, t in a], [plain(t) for _l, t in b], autojunk=False)
    out = []
    for op, i, i2, j, j2 in m.get_opcodes():
        if op == "equal":
            out += [(" ", [a[i + k]], [b[j + k]]) for k in range(i2 - i)]
        else:
            out.append(({"replace": "|", "delete": "<", "insert": ">"}[op], a[i:i2], b[j:j2]))
    return out
