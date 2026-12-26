"""What is known about a function or a source file, to start writing it.

  show.py NAME            our function beside the sister's, statement by statement: what is the same, what has changed, what only one of them has
  show.py -d NAME         only the differences, each with the statement in front of it
  show.py -i NAME         the instructions of ours, with the names of what they use
  show.py -s NAME         the sister's instructions, with the lines and variables of her records
  show.py XMen3/SOURCE/Gamecode/AI.cpp    that file's variables and functions, in their order

NAME is a mangled name, a readable one (PhysicsGroupArray::GetGroupNode) or an address. The statements come from tools/lift: a reading aid, only `match` decides. $x is a value that
comes from more than one place, tN a value that is used more than once, rN the result of a call, x@ the value that x had before, MEMw(...) a place without a member. The number in front
is the line of the sister's source; ours is borrowed from her through the instructions that both have. A new function has only our side.
"""
import bisect
import csv
import os
import pickle
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import compare
import demangle
import stabs

REG = "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split()
FIRST_FLOAT = 38                  # the number of $f0 in the records: as in the other games of SN's compiler


def register(n):
    return "$" + REG[n] if n < 32 else f"$f{n - FIRST_FLOAT}" if FIRST_FLOAT <= n < FIRST_FLOAT + 32 else "-"


def debug_records(elf):
    """{function address: [(address, order, kind, what)]}: its lines, blocks and variables, in the order of the records.
    kind "line": (line, header or ""); "var": (name, type text, place); "{" and "}" of a block"""
    sec = elf.sections[".mdebug"]
    d, base = elf.section(".mdebug"), sec[4]
    head = struct.unpack_from("<23I", d, 4)
    sym, strs, nfd, fds = head[8] - base, head[14] - base, head[17], head[18] - base
    out, starts = {}, []
    for i in range(nfd):
        adr, _rss, issb, _cb, isymb, csym = struct.unpack_from("<6I", d, fds + 72 * i)
        own, header, ty, cur, long_one = None, "", stabs.Types(), None, ""
        for j in range(csym):
            iss, value, bits = struct.unpack_from("<III", d, sym + 12 * (isymb + j))
            idx = bits >> 12
            code = idx & 0xFF if idx & 0xFFF00 == 0x8F300 else None
            at = strs + issb + iss
            s = d[at:d.index(b"\0", at)].decode("latin-1") if iss != 0xFFFFFFFF else ""
            if code is not None:
                if s.endswith("\\"):
                    long_one += s[:-1]
                    continue
                s, long_one = long_one + s, ""
            if code == stabs.N_SO and s:
                if not s.endswith("/"):
                    own = stabs.game_source(s)
                    if not own:
                        break
            elif code == stabs.N_SOL:
                name = stabs.game_source(s) or s
                header = "" if name == own else name
            elif s.startswith("$LM") and idx != 0xFFFFF:
                out.setdefault("lines", []).append((value, j, "line", (idx, header)))
            elif code == stabs.N_FUN and re.match(r"(?:[^:]|::)*:[Ff]", s):
                try:
                    ty.parse(s, re.match(r"(?:[^:]|::)*:[Ff]", s).end())            # its type can be defined here
                except (ValueError, IndexError, AttributeError, KeyError):
                    pass
                cur = out.setdefault(value, [])
                starts.append(value)
            elif code in (stabs.N_LSYM, stabs.N_RSYM, stabs.N_PSYM, stabs.N_GSYM, stabs.N_STSYM, stabs.N_LCSYM):
                m = re.match(r"((?:[^:]|::)*):([A-Za-z\d#*@])", s)
                if not m:
                    continue
                n, c = m.groups()
                at = m.end() - (c.isdigit() or c in "#*@")
                try:
                    if c in "tT":
                        ty.define(s)
                        continue
                    node, _ = ty.parse(s, at)
                except (ValueError, IndexError, AttributeError, KeyError):
                    continue
                if cur is not None and code in (stabs.N_LSYM, stabs.N_RSYM, stabs.N_PSYM):
                    place = register(value) if code == stabs.N_RSYM else f"{struct.unpack('<i', struct.pack('<I', value))[0]:#x}"
                    cur.append((None, j, "par" if code == stabs.N_PSYM or c in "Pa" else "var", (n, ty.decl(node, n), place)))
            elif code in (stabs.N_LBRAC, stabs.N_RBRAC) and cur is not None:
                cur.append((value + adr, j, "{" if code == stabs.N_LBRAC else "}", None))
    starts.sort()
    for rec in sorted(out.pop("lines", []), key=lambda t: t[:2]):
        k = bisect.bisect_right(starts, rec[0]) - 1
        if k >= 0:
            out[starts[k]].append(rec)
    return out


def inlined_lines(files, records):
    """{function address: the lines of its own file that an inline function of that file gave}. files: {function address: file}

    The records don't mark such a line. This is the proof: a function's own lines are one stretch of the file, up to its last line. So a line isn't the
    function's own when another function has code from a line between the two. (That would also be so for an inline function with a record of its own that
    the other one calls, but then the two have lines in common, and such a pair isn't used.) An inline function right in front of the only function that
    calls it isn't found this way. The last record of each file is a line at the address of its first function, which has nothing to do with it."""
    lines, out = {}, {}
    for start, name in files.items():
        found = [(a, j, what) for a, j, kind, what in records.get(start, []) if kind == "line"]
        last = max(found)[1] if found else 0
        own = {what[0] for _a, j, what in found if not what[1] and j <= last}
        if own:
            lines.setdefault(name, []).append((start, own))
    for functions in lines.values():
        for start, own in functions:
            last = max(own)
            between = [n for _s, other in functions if not own & other for n in other if n < last]
            out[start] = {n for n in own if between and n < max(between)}
    return out


def inline_names():
    """{header: [(first line, last line, name)]} of config/inlines.csv"""
    out, path = {}, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "config", "inlines.csv")
    if os.path.exists(path):
        with open(path, encoding="utf-8") as f:
            for row in csv.DictReader(f):
                out.setdefault(row["header"], []).append((int(row["first"]), int(row["last"]), row["name"]))
    return out


def listing(r, f, records):
    dis, base, size, inlines = compare.disassembler(), int(f["address"], 16), int(f["size"]), inline_names()
    code = r.elf.read(base, size)
    words = struct.unpack(f"<{size // 4}I", code)
    targets = {base + 4 * i + 4 + (compare.sext(w) << 2) for i, w in enumerate(words) if compare.is_branch(w)} | {(w & 0x3FFFFFF) << 2 for w in words if w >> 26 == 2}
    lines = {}
    for a, _j, kind, what in records:
        if kind == "line":
            lines.setdefault(a, []).append(what)
    opens, closes, waiting, depth = {}, {}, [], 0
    for a, _j, kind, what in records:
        if kind == "var":
            waiting.append(what)
        elif kind == "{":
            opens.setdefault(a, []).append((depth, waiting))
            waiting, depth = [], depth + 1
        elif kind == "}":
            depth -= 1
            closes.setdefault(a, []).append(depth)
    for n, text, place in [what for _a, _j, kind, what in records if kind == "par"]:
        print(f"    {text + ';':44s}// parameter {place}")
    for n, text, place in waiting:
        print(f"    {text + ';':44s}// {place}")

    def place_of(line, header):
        name = next((n for a, b, n in inlines.get(header or f["file"], []) if a <= line <= b), "")
        if not header:
            return f"{line}{' ' + name if name else ''}"
        return f"{os.path.basename(header)}:{line}{' ' + name if name else ''}"

    high, now = {}, ""
    for i, w in enumerate(words):
        a = base + 4 * i
        op, rs, rt, note = w >> 26, w >> 21 & 31, w >> 16 & 31, ""
        for deep in closes.get(a, []):
            print("   " + "  " * deep + "}")
        for deep, variables in opens.get(a, []):
            print("   " + "  " * deep + "{ " + "; ".join(f"{t} {p}" for _n, t, p in variables))
        here = lines.get(a, [])
        if here:
            now = place_of(*here[-1])
            skipped = [place_of(*x) for x in here[:-1] if x != here[-1]]
            now += f" [{', '.join(dict.fromkeys(skipped))}]" if skipped else ""
        if op == 3:
            note = r.name(w << 2 & 0xFFFFFFC)
        elif op == 15:
            high[rt] = (w & 0xFFFF) << 16
        elif op >= 9 and rs == 28:
            where = r.gp + compare.sext(w)
            note = r.name(where)
        elif op >= 9 and rs in high:
            note = r.at.get(high[rs] + compare.sext(w), "")
            if not note and r.elf.read(high[rs] + compare.sext(w), 4) is not None:
                note = f"0x{high[rs] + compare.sext(w):X}"
            where = high[rs] + compare.sext(w)
        written = rt if op >= 8 and op < 40 and op not in (15, 17, 18) else w >> 11 & 31 if op == 0 else None
        if written is not None:
            high.pop(written, None)
        if note and op == 49 and r.elf.read(where, 4):
            note += f" = {struct.unpack('<f', r.elf.read(where, 4))[0]:.9g}f"
        elif op == 15 and i + 1 < len(words):
            value = struct.unpack("<f", struct.pack("<I", (w & 0xFFFF) << 16))[0]
            nxt = next((x for x in words[i + 1:i + 8] if x >> 26 == 17 and x >> 21 & 31 == 4 and x >> 16 & 31 == rt), None)
            note = f"{value:.9g}f" if nxt is not None else ""
        print(f"{'L' if a in targets else ' '} {a:06x}  {dis(w, a).replace('$', ''):34s} {'; ' + note if note else '':38s} | {now}")
        now = '"' if now else ""
    for a in sorted(x for x in closes if x >= base + size):
        for deep in closes[a]:
            print("   " + "  " * deep + "}")


def beside(pair, f, only):
    """our function and the sister's"""
    import pair as pairs
    g, theirs, ours, like = pair.both(f)
    row = pair.rows[f["address"]]
    print(f"// {f['file'] or 'file unknown'}  {f['address']}  {f['size']} bytes" + ("" if f["prototype"] else "  (nothing known but the code)"))
    if g:
        print(f"// the sister's: {g['address']}  {g['size']} bytes, {100 * like:.0f}% of the instructions alike; {row['sure']}: {row['why']}")
    print(f"{'static ' if f['static'] else ''}{f['prototype'] or f['name']}")
    if not g:
        for _line, text in ours:
            print(("" if _line is None else "    ") + text)
        return
    wide, last = 78, None
    cut = lambda t: t if len(t) <= wide else t[:wide - 3] + "..."
    if theirs and [t for _l, t in ours if _l is not None] == [t for _l, t in theirs if _l is not None]:
        print("// the same statements")
    for kind, a, b in pairs.differences(theirs, ours):
        if kind == " ":
            last = a[0]
            if not only:
                print(f"  {a[0][0]:>6s} {a[0][1]}")
            continue
        if only and last:
            print(f"  {last[0]:>6s} {last[1]}")
        for x in a:
            print(f"- {x[0]:>6s} {x[1]}")
        for x in b:
            print(f"+ {x[0]:>6s} {x[1]}")
        if only:
            print()
        last = None


def main():
    want = sys.argv[1:]
    mode = next((a for a in want if re.match(r"-[dis]$", a)), "")
    want = [a for a in want if a != mode]
    if not want:
        print(__doc__)
        return
    import program
    P = program.there() if mode == "-s" else program.here()
    plain = {}
    for f in P.funcs:
        d = demangle.demangle(f["name"])
        if d:
            plain.setdefault((d.cls + "::" if d.cls else "") + (d.method or "~" * (d.kind == "destructor") + d.cls), []).append(f)
    pair = None
    for arg in want:
        if arg.lower().endswith(".cpp"):
            for v in P.vars:
                if v["file"] == arg:
                    print(f"{v['address']}  {'static ' if v['scope'] in ('file', 'function') else ''}{v['declaration']};")
            for f in P.funcs:
                if f["file"] == arg:
                    print(f"{f['address']}  {f['size']:>6s} bytes  {f['static'] + ' ' if f['static'] else ''}{f['prototype'] or f['name']}")
            continue
        found = [f for f in P.funcs if f["name"] == arg] or plain.get(arg) or [f for f in P.funcs if re.match(r"(0x)?[0-9A-Fa-f]{5,8}$", arg) and int(f["address"], 16) == int(arg, 16)]
        if not found:
            print(f"{arg}: not one of the game's functions")
        for f in found:
            if mode in ("-i", "-s"):
                print(f"// {f['file']}  {f['address']}  {f['size']} bytes\n{'static ' if f['static'] else ''}{f['prototype'] or f['name']}")
                listing(P, f, P.records().get(int(f["address"], 16), []))
            else:
                if not pair:
                    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lift"))
                    import pair as pairs
                    pair = pairs.Pair()
                beside(pair, f, mode == "-d")


if __name__ == "__main__":
    main()
