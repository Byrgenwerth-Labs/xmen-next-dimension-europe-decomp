#!/usr/bin/env python3
"""The variables and blocks that the debug info records, ours beside the original's: a function can match and still lack a local, a block or an inline function.

    python tools/records.py                          every function in src/: only those that differ
    python tools/records.py FILE.cpp [NAME ...]      one file, or some of its functions (readable or mangled names)
    -a                                               the ones that agree, too

Of a pair, the records in front of the first difference are left out but for three. In optimised code a variable without a register has no record, but its block has: "{ }"."""
import os
import sys

import build
import compare
import demangle
import show
import stabs

AROUND = 14                                              # how many records behind the first difference are shown


def flat(records):
    return [kind if kind in "{}" else f"{what[1]} {what[2]}" for _a, _n, kind, what in sorted(records, key=lambda r: r[1]) if kind != "line"]


def readable(name):
    d = demangle.demangle(name)
    return (d.cls + "::" if d.cls else "") + (d.method or d.kind) if d else name


def main():
    args = [a for a in sys.argv[1:] if a != "-a"]
    known = build.sources()
    units = [args[0].replace("\\", "/").removeprefix("src/")] if args else known
    units = [next((s for s in known if s.endswith("/" + u)), u) for u in units]                         # arcade.cpp is enough
    if units[0] not in known:
        print(f"not in {build.SRC}: {units[0]}")
        return 2
    if not build.build(units if args else None):
        return 2
    retail = compare.Retail()
    original = show.cached_records(retail.elf, compare.retail_path())
    same = other = 0
    for unit in units:
        elf = stabs.Elf(build.obj_path(unit))
        records = show.debug_records(elf)
        ours = {name: address for address, _size, name, is_function, _global in elf.symbols() if is_function}
        for f in retail.funcs:
            if f["file"] != unit or f["name"] not in ours or args[1:] and not {f["name"], readable(f["name"])} & set(args[1:]):
                continue
            theirs, mine = flat(original.get(int(f["address"], 16), [])), flat(records.get(ours[f["name"]], []))
            same += mine == theirs
            other += mine != theirs
            if mine == theirs and "-a" not in sys.argv:
                continue
            first = next((i for i, (a, b) in enumerate(zip(theirs, mine)) if a != b), min(len(theirs), len(mine)))
            start = 0 if mine == theirs else max(0, first - 3)
            end = None if mine == theirs else first + AROUND
            print(f"{unit} {readable(f['name'])}" + (": the same" if mine == theirs else f": record {first + 1} of {len(theirs)}, ours has {len(mine)}"))
            for who, r in (("original", theirs), ("ours", mine))[:1 if mine == theirs else 2]:
                print(f"  {who + ':':9s} {'... ' * (start > 0)}{'; '.join(r[start:end])}")
    print(f"{same} of {same + other} functions with the same records")
    return 0


if __name__ == "__main__":
    sys.exit(main())
