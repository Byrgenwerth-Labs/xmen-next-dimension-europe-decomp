"""places.py [FILE.cpp...]: where the original's instructions show the statements without effect in the unoptimised files: an if, else or for loop with nothing under it (`empty`),
and code behind a return, break or continue (`return`). Such a place may stand in the source where the original shows it (AGENTS.md, R17), and config/accepted.csv lists it with its address.

Prints an entry for each function that has one: the address of the jump that leads over nothing, or of the first instruction that nothing reaches. Without FILE all of src/ (or HH_SRC),
with --missing only the functions that the list doesn't have, or has with another number. The function must match: its own places are found in our object, by its lines."""
import csv
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import compare
import demangle
import show
import stabs

LEAVES = re.compile(r"\s*(?:return\b[^;]*|break|continue|goto \w+);\s*(?://.*)?$")
COMMENT = re.compile(r"\s*(?://.*)?$")


def find(text):
    """[(form, first line, last line, what)] of a source file, lines counted from 1"""
    lines, out = text.split("\n"), []
    for i, line in enumerate(lines):
        if line.rstrip().endswith("{") or re.search(r"\{\s*//[^{}]*$", line):
            end = i + 1
            while end < len(lines) and COMMENT.match(lines[end]):
                end += 1
            if end < len(lines) and re.match(r"\s*\}", lines[end]):
                start = i
                while start and not re.search(r"\b(?:if|else|for|while|switch|do)\b|^\S", lines[start]):
                    start -= 1
                word = re.search(r"\belse\s*\{?\s*(?://.*)?$|\bif\b|\bfor\b", lines[start])
                if word:                                     # the line of `} else if (` belongs to the next test already
                    last = end if re.match(r"\s*\}\s*else\b", lines[end]) and not word[0].startswith("else") else end + 1
                    out.append(("empty", start + 1, last, "else" if word[0].startswith("else") else word[0]))
        if LEAVES.match(line) and not re.search(r"\b(?:if|else|for|while)\b", line):
            above = i - 1
            while above and COMMENT.match(lines[above]):
                above -= 1
            under_a_test = not re.search(r"[;{}:]\s*(?://.*)?$", lines[above])
            after = i + 1
            while after < len(lines) and COMMENT.match(lines[after]):
                after += 1
            if not under_a_test and after < len(lines) and not re.match(r"\s*(?:\}|case\b|default\b|\w+:(?!:))", lines[after]):
                out.append(("return", after + 1, after + 1, line.strip().split("//")[0].strip()))
    return out


def main():
    missing = "--missing" in sys.argv
    asked = [a for a in sys.argv[1:] if a != "--missing"]
    optimised = {row["file"]: row["optimised"] != "no" for row in compare.table("files.csv")}
    with open(os.path.join(build.ROOT, "config", "accepted.csv"), encoding="utf-8") as f:
        listed = {(r["function"], r["form"]): r["text"] for r in csv.DictReader(f)}
    r, dis = compare.Retail(), compare.disassembler()
    spell = lambda a: dis(struct.unpack("<I", r.bytes(a, 4))[0], a)
    original = {(f["file"], f["name"]): int(f["address"], 16) for f in r.funcs}
    for unit in asked or build.sources():
        path = os.path.join(build.ROOT, os.environ.get("HH_SRC", "src"), unit)
        if optimised.get(unit, True) or not os.path.exists(path):
            continue
        with open(path, encoding="latin-1", newline="") as f:
            places = find(f.read().replace("\r\n", "\n"))
        if not places or not build.build([unit]):
            continue
        obj = stabs.Elf(build.obj_path(unit))
        records = show.debug_records(obj)
        found = {}
        for address, _size, name, is_function, _g in obj.symbols():
            if not is_function or (unit, name) not in original or name.startswith("__static_init"):     # its lines are those of the variables, all over the file
                continue
            d = demangle.demangle(name)
            plain = (d.cls + "::" if d.cls else "") + d.method if d and d.method else name
            lines = sorted((a, what[0]) for a, _j, kind, what in records.get(address, []) if kind == "line" and not what[1])
            own = [n for _a, n in lines]
            for form, first, last, what in places:
                if not own or not min(own) <= first <= max(own):
                    continue
                move = original[unit, name] - address
                if form == "return":
                    at = [a for a, n in lines if n >= first][:1]
                    if at:
                        found.setdefault((plain, form), []).append((what, at[0] + move, spell(at[0] + move)))
                    continue
                inside = [k for k, (_a, n) in enumerate(lines) if (n < last if what == "else" else first <= n <= last)]
                if not inside:
                    continue
                k = max(inside, key=lambda k: (lines[k][1], k)) if what == "else" else inside[-1]
                a, end = lines[k][0] + move, (lines[k + 1][0] if k + 1 < len(lines) else lines[k][0] + 64) + move
                jumps = [(b, text) for b in range(a, end, 4) for text in [spell(b)] if re.match(r"b\w* |j ", text)]
                if what != "else":                           # the test, not the way around an else behind it
                    jumps = [j for j in jumps if not j[1].startswith("b ")] or jumps
                if not jumps:                                # the jump over nothing may stand on the line before, right in front of this one
                    jumps = [(b, text) for b in (a - 8, a - 4) for text in [spell(b)] if text.replace(" ", "") == f"b{a:#x}"]
                found.setdefault((plain, form), []).append((what, *(jumps[-1] if jumps else (a, "?"))))
        for (plain, form), got in found.items():
            text = str(len(got))
            if not missing or listed.get((plain, form)) != text:
                print(f'{plain},{form},{text},"' + "; ".join(f"{what}: 0x{a:X} {' '.join(ins.split())}" for what, a, ins in got) + '"')


if __name__ == "__main__":
    main()
