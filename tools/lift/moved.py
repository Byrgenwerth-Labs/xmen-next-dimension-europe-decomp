"""moved.py: which members of the structures stand at another offset here than in the sister, and which structures have another size.

The lifter follows the sister's instructions with the types of its debug info. Beside every number it carries the one that our program has at the same place, so that
each access to a member says where the member stands here. Every pair of functions in config/assigned.csv is a witness.

  moved.py            write build/moved.csv: structure, member path, the sister's offset, ours, and the functions that say so;
                      and build/moved_values.csv: the same for the constants of enumerations
"""
import collections
import csv
import difflib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import compare
import lift
import program


class N(int):
    """a number of the sister's, and beside it ours: None when we have no counterpart"""
    def __new__(cls, v, e=None):
        x = int.__new__(cls, v)
        x.e = e
        return x


def _both(name):
    f = getattr(int, name)

    def op(a, b):
        r = f(a, b)
        if r is NotImplemented:
            return r
        x, y = (a.e if isinstance(a, N) else int(a)), (b.e if isinstance(b, N) else int(b))
        if x is None or y is None or "shift" in name and not 0 <= (x if name[2] == "r" and name[3] in "lr" else y) < 64:
            return N(r)
        e = f(x, y)
        return N(r, e if abs(e) < 1 << 40 else None)
    return op


for _n in "add radd sub rsub mul rmul and rand or ror xor rxor lshift rlshift rshift rrshift floordiv mod".split():
    setattr(N, f"__{_n}__", _both(f"__{_n}__"))
N.__neg__ = lambda s: N(-int(s), None if s.e is None else -s.e)
N.__hash__ = int.__hash__
ours = lambda x: x.e if isinstance(x, N) else int(x)


def signed(c):
    e = ours(c)
    f = lambda v: None if v is None else (v & 0xFFFFFFFF) - (0x100000000 if v & 0x80000000 else 0)
    return N(f(int(c)), f(e))


def sext(w):
    f = lambda v: None if v is None else compare.sext(v)
    return N(f(int(w)), f(ours(w)))


def token(w, base, i):
    """an instruction without its numbers"""
    op = w >> 26
    if op in (2, 3):
        return op,
    if compare.is_branch(w):
        return op, w >> 16
    if op >= 8 and op not in (16, 17, 18, 28):
        return op, w >> 16
    return op, w


def aligned(a, b):
    """[index in b of the same instruction, or None] for each one of a"""
    ta, tb = [token(w, 0, i) for i, w in enumerate(a)], [token(w, 0, i) for i, w in enumerate(b)]
    if ta == tb:
        return list(range(len(a))), 1.0
    out, m = [None] * len(a), difflib.SequenceMatcher(None, ta, tb, autojunk=False)
    n = 0
    for i, j, k in m.get_matching_blocks():
        if k >= 4 or k and (i == 0 or i + k == len(a)):       # fewer in a row can be a coincidence
            for x in range(k):
                out[i + x] = j + x
            n += k
    return out, 2 * n / (len(a) + len(b))


class Moved(lift.L2):
    """the lifter, with a note for each member it meets"""
    def __init__(s, P, records, where):
        super().__init__(P, records)
        s.where, s.notes = where, collections.defaultdict(set)              # where: {address of a variable of the sister's: ours}
        s.numbers = collections.defaultdict(set)              # {(enumeration, her value, ours): functions}

    def run(s, f, words=None):
        s.pairs = words
        super().run(f)

    def go(s):
        if s.pairs:
            s.words = [N(w, e) for w, e in zip(s.words, s.pairs)]
        super().go()

    def show(s):
        pass

    def symb(s, v):
        r = super().symb(v)
        if r is not v and r.terms and r.terms[0][0].sym:
            at = next(a for a in (int(v.c) - int(r.c),))
            e = ours(v.c)
            r.c = N(int(r.c), e - s.where[at] if e is not None and at in s.where else None)
            r.terms[0][0].neg = "global"
        return r

    def addr(s, v, size, want=None):
        r = super().addr(v, size, want)
        if r[1] is None or not s.last:
            return r
        v = s.symb(v)
        base = None
        for i, (a, k) in enumerate(v.terms):
            if k == 1 and a.t is not None and (a.sym or lift.TY.res(a.t)[0] in ("ptr", "arr")):
                if base is None or a.sym:
                    base = i
        if base is None:
            return r
        a = v.terms[base][0]
        if a.sym and a.neg != "global":
            return r                                          # on the stack
        T = lift.TY.res(a.t)
        if not a.sym:
            T = lift.TY.res(T[1])
        off, rest = v.c, v.terms[:base] + v.terms[base + 1:]
        e = ours(off)
        while T[0] == "arr":
            z = lift.TY.size(T[1])
            T = lift.TY.res(T[1])
            if T[0] == "struct":
                for _x, k in rest:
                    if int(k) == z and ours(k):
                        s.notes[T[1], "", z, ours(k)].add(s.fn["name"])
        if T[0] != "struct" or e is None:
            return r
        z = lift.TY.size(T)
        if 0 <= int(off) < z:
            path = s.path(T, int(off), size)
            s.notes[T[1], path, int(off), e].add(s.fn["name"])
        return r

    def enumerator(s, name, c, t):
        e = ours(c)
        if s.last and e is not None:
            s.numbers[name, int(signed(c)), ours(signed(c))].add(s.fn["name"])
        return super().enumerator(name, c, t)

    def path(s, T, off, size):
        """the members on the way to this offset: a.b[2].c"""
        out = ""
        for _ in range(12):
            T = lift.TY.res(T)
            if T[0] == "struct":
                best = None
                for o, n, t, z in lift.TY.layout(T[1])[0]:
                    if o <= off < o + max(z, 1) and (best is None or size and z >= size and lift.TY.size(best[2]) < size):
                        best = o, n, t
                if best is None:
                    return out + f"+{off}"
                out += ("." if out else "") + (best[1] or "-")
                off -= best[0]
                T = best[2]
            elif T[0] == "arr" and lift.TY.size(T[1]):
                z = lift.TY.size(T[1])
                out += f"[{off // z}]"
                off %= z
                T = T[1]
            else:
                return out + (f"+{off}" if off else "")
        return out


def named_enum(tag):
    """an enumeration without a name of its own goes by its typedef's"""
    return next((n for n, T in lift.TY.typedef.items() if T == ("enum", tag)), tag)


def main():
    P, Q = program.there(), None
    rows = program.read_table(os.path.join(program.ROOT, "config", "assigned.csv"))
    data = program.read_table(os.path.join(program.ROOT, "config", "assigned_data.csv"))
    where = {int(d["sister"], 16): int(d["address"], 16) for d in data if d["sure"] == "sure"}
    elf = lift.compare.stabs.Elf(os.path.join(program.ROOT, "orig", program.GAME["exe"]))
    lift.s32, lift.sx = signed, sext
    how = [{f["file"]: f["optimised"] for f in Q.table("files.csv")} for Q in (program.here(), P)]
    lifters, notes, numbers = {}, collections.defaultdict(set), collections.defaultdict(set)

    def lifter(Q):
        lift.use_program(Q)
        if Q not in lifters:
            lifters[Q] = Moved(Q, Q.records(), where)
            lifters[Q].notes, lifters[Q].numbers = notes, numbers
        return lifters[Q]
    done = failed = 0
    for x in rows:
        f = P.by_addr.get(int(x["sister"], 16)) if x["sister"] else None
        if not f or x["state"] == "new":
            continue
        Q = P
        if how[0].get(x["file"], "yes") != how[1].get(f["file"], "yes"):         # she has it compiled the other way
            Q = program.compiled(f["file"])
            if f["name"] not in Q.start:
                continue
        l = lifter(Q)
        n = int(x["size"])
        b = compare.struct.unpack(f"<{n // 4}I", elf.read(int(x["address"], 16), n))
        a = Q.words(f)
        at, like = aligned(a, b)
        if like < 0.5:
            continue
        try:
            l.run(f, [None if k is None else b[k] for k in at])
            done += 1
        except Exception as e:                                # the lifter is a reading aid: it doesn't know every form
            failed += 1
            print(f["name"], type(e).__name__, e, file=sys.stderr)
    named = {}                                               # a structure without a name of its own goes by its typedef's
    for n, T in lift.TY.typedef.items():
        if T and T[0] == "struct":
            named.setdefault(T[1], n)
    state = {x["name"]: x["state"] for x in rows if x["sister"]}
    with open(os.path.join(program.ROOT, "build", "moved.csv"), "w", encoding="utf-8", newline="") as g:
        w = csv.writer(g, lineterminator="\n")
        w.writerow(["structure", "path", "sister", "here", "same_shape", "changed", "functions"])
        for (t, p, o, e), who in sorted(notes.items(), key=lambda k: (k[0][0], k[0][2], k[0][3])):
            exact = [n for n in who if state.get(n) in ("same", "names", "numbers")]
            w.writerow([named.get(t, t), p, o, e, len(exact), len(who) - len(exact), " ".join(sorted(who, key=lambda n: (n not in exact, n))[:12])])
    with open(os.path.join(program.ROOT, "build", "moved_values.csv"), "w", encoding="utf-8", newline="") as g:
        w = csv.writer(g, lineterminator="\n")
        w.writerow(["enumeration", "constant", "sister", "here", "same_shape", "changed", "functions"])
        lift.use_program(P)
        for (t, o, e), who in sorted(numbers.items()):
            exact = [n for n in who if state.get(n) in ("same", "names", "numbers")]
            w.writerow([named_enum(t), lift.TY.enum.get(t, {}).get(o, ""), o, e, len(exact), len(who) - len(exact), " ".join(sorted(who, key=lambda n: (n not in exact, n))[:12])])
    print(f"{done} functions followed, {failed} not; {len(notes)} offsets")


if __name__ == "__main__":
    main()
