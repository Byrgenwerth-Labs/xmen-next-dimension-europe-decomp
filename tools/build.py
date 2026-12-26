"""Compile src/ with the original compiler: build.py [FILE.cpp ...]   (default: every file that changed)
                                         build.py --types            (check every class's size and offsets, and every function's mangled name)
                                         build.py --lab              (compile the sister's source with this project's types and settings into build/lab; compare.py --lab compares it)
                                         build.py --sister           (compile the sister's source both ways into build/sister, for tools/assign.c)

The compiler and assembler are Windows programs and the preprocessor a Linux one; on Windows all of them run in WSL. Each build works in a temporary folder on
the Linux side. config/toolchain.json says where they are; the HH_COMPILERS environment variable overrides its folder.

HH_SRC and HH_BUILD name another source and output folder than src and build, HH_INCLUDE another folder than include: a copy in which a changed structure is tried out. HH_JOBS is the number of files compiled at once (default 6).

config/files.csv says which files are optimised: the others get -O0 in place of -O2.

An object is only used while it belongs to the current source: it ends with a fingerprint of the source, the headers and the compiler settings it was made
from. Edited, failed or half-written builds never match it. tools/cc.sh has the compile steps themselves."""
import csv
import hashlib
import io
import json
import os
import re
import shlex
import subprocess
import sys
import tarfile

TOP = ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LAB = "--lab" in sys.argv or os.environ.get("HH_LAB")
WAY = os.environ.get("HH_SISTER")          # "own": the sister's source with its own settings, "other": with -O2 and -O0 exchanged
with open(os.path.join(ROOT, "config", "game.json"), encoding="utf-8") as _f:
    SISTER = os.path.join(os.path.dirname(ROOT), json.load(_f)["sister"])
HOME = SISTER if WAY else ROOT             # whose headers and config/files.csv
SRC = os.path.join(SISTER if WAY or LAB else ROOT, os.environ.get("HH_SRC") or "src")
if LAB:
    os.environ["HH_LAB"], os.environ["HH_BUILD"] = "1", os.environ.get("HH_BUILD") or "build/lab"
BUILD = os.path.join(ROOT, "build", "sister", WAY) if WAY else os.path.join(ROOT, os.environ.get("HH_BUILD") or "build")
HEADERS = (".h", ".inl")
SETTINGS = ("cc", "as", "cpp", "cflags", "asflags")       # of toolchain.json, for cc.sh
WARM_MINUTES = 15                 # how long WSL stays up after the last build; starting it again takes seconds
MARK = b"\n#HH "


def linux_path(path):
    path = path if re.match(r"[A-Za-z]:", path) else os.path.abspath(path)
    m = re.match(r"([A-Za-z]):[\\/](.*)", path)
    return f"/mnt/{m[1].lower()}/" + m[2].replace("\\", "/") if m else path


def tree(folder, ends):
    out = []
    for top, _dirs, files in os.walk(folder):
        out += [os.path.relpath(os.path.join(top, f), folder).replace("\\", "/") for f in files if f.lower().endswith(ends)]
    return sorted(out)


def sources():
    return tree(SRC, ".cpp")


def obj_path(unit):
    return os.path.join(BUILD, "obj", unit[:-4] + ".o")


def toolchain():
    with open(os.path.join(ROOT, "config", "toolchain.json"), encoding="utf-8") as f:
        t = json.load(f)
    t["compilers"] = os.environ.get("HH_COMPILERS", t["compilers"])
    return t


def files():
    """{file: its row in config/files.csv}"""
    with open(os.path.join(HOME, "config", "files.csv"), encoding="utf-8", newline="") as f:
        return {row["file"]: row for row in csv.DictReader(f)}


def flags(tools, row):
    optimised = not row or row["optimised"] == "yes"
    if WAY:                                                      # her own build has no such setting
        tools = dict(tools, cflags=tools["cflags"].replace(" -fconserve-space", ""))
    return tools["cflags"] if optimised != (WAY == "other") else tools["cflags"].replace("-O2", "-O0")


def read(path):
    with open(path, "rb") as f:
        return f.read()


class Inputs:
    """The headers and settings every unit depends on, and each unit's fingerprint."""

    def __init__(self):
        self.tools, self.rows = toolchain(), files()
        top = os.path.join(ROOT, os.environ.get("HH_INCLUDE") or os.path.join(HOME, "include"))
        self.files = {"include/" + n: read(os.path.join(top, n)).replace(b"\r\n", b"\n") for n in tree(top, HEADERS)}
        self.files.update({"src/" + n: read(os.path.join(SRC, n)).replace(b"\r\n", b"\n") for n in tree(SRC, HEADERS)})
        if LAB:                                                  # her source calls functions that this program doesn't have
            self.files["include/functions.h"] = self.files["include/functions.h"].replace(b"\n#endif\n", b"\n" + read(os.path.join(ROOT, "build", "gone_functions.h")) + b"\n#endif\n")
        self.script = read(os.path.join(TOP, "tools", "cc.sh")).replace(b"\r\n", b"\n").decode("utf-8")
        with open(os.path.abspath(__file__), "rb") as f:         # this script writes part of each object
            self.script += "# " + hashlib.sha256(f.read()).hexdigest()
        self.common = hashlib.sha256(json.dumps(self.tools, sort_keys=True).encode() + hashlib.sha256(self.script.encode()).digest())
        for n, text in sorted(self.files.items()):
            self.common.update(f"{n} {len(text)}\n".encode() + text)

    def unit(self, unit):
        """(source text, fingerprint, name on the original's disk, flags)"""
        text, row = read(os.path.join(SRC, unit)).replace(b"\r\n", b"\n"), self.rows.get(unit)
        if LAB:
            text = headers(unit, resized(unit, without(text, left_out().get(unit, []))))
        if WAY == "other" or LAB:                                       # -O2 takes a label and the jump to it apart, and the assembler refuses them (WaitPipelineInactive)
            text = re.sub(rb'"bc(0f|2t) (DMAACTIVE|VU1ACTIVE)\\n"', rb'"nop\\n"', text)
        spelled, opt = row["spelled"] if row else "C:/Projects/" + unit, flags(self.tools, row)
        h = self.common.copy()
        h.update(f"{unit} {spelled} {opt}\0".encode() + text)
        return text, h.hexdigest(), spelled, opt


def left_out():
    """{file: [functions]} of the sister's source that don't compile with this project's types: the lab goes on without them"""
    try:
        with open(os.path.join(BUILD, "left_out.json"), encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError):
        return {}


def spans(text):
    """[(first line, last line, the head)] of what stands at the left margin with a body or a value, counted from 1"""
    out, lines, start = [], text.decode("latin-1").split("\n"), None
    for i, l in enumerate(lines, 1):
        if start is None and re.match(r"[A-Za-z][^()]*= .*;(\s*//.*)?$", l):
            out.append((i, i, l))
        elif start is None and (l == "{" or re.match(r"[A-Za-z].*= \{$", l)):
            start = i
            while l == "{" and start > 1 and lines[start - 2].strip() and not re.match(r"[*/}#]", lines[start - 2]):
                start -= 1
        elif start is not None and re.match(r"\};?", l):
            out.append((start, i, " ".join(lines[start - 1:start + 1])))
            start = None
    return out


def without(text, heads):
    """the source with these functions as empty lines, so that the others keep their line numbers, and these variables without their value"""
    lines = text.decode("latin-1").split("\n")
    for a, b, head in spans(text):
        if head in heads:
            value = re.match(r"([^=(]*\S) = ", lines[a - 1])
            lines[a - 1:b] = [value[1] + ";" if value else ""] + [""] * (b - a)
    return "\n".join(lines).encode("latin-1")


def resized(unit, text):
    """the source with the variables of config/variables_changed.csv declared as they are in this program"""
    with open(os.path.join(ROOT, "config", "variables_changed.csv"), encoding="utf-8", newline="") as f:
        rows = [r for r in csv.DictReader(f) if r["file"] == unit and "{" not in r["declaration"]]
    text = text.decode("latin-1")
    for r in rows:
        head = r"^((?:static |const |volatile )*)[A-Za-z_][\w ]*?[ *]+\(?\*?" + re.escape(r["name"]) + r"\)?(?:\[[^\]\n]*\])*(?:\([^)\n]*\))?( = |;)"
        text = re.sub(head, lambda m: m[1] + r["declaration"] + m[2], text, count=1, flags=re.M)
    return text.encode("latin-1")


def headers(unit, text):
    """the source with the includes of config/headers_changed.csv, in one line so that the others keep their numbers"""
    with open(os.path.join(ROOT, "config", "headers_changed.csv"), encoding="utf-8", newline="") as f:
        for r in csv.DictReader(f):
            line = f'#include "{r["header"]}"\n'.encode()
            if r["file"] == unit and r["change"] == "remove":
                text = text.replace(line, b"\n", 1)
            elif r["file"] == unit and line not in text:
                last = list(re.finditer(rb'^#include .*\n', text, re.M))[-1]
                text = text[:last.end()] + line + re.sub(rb"^\n", b"", text[last.end():], count=1)
    return text


def leave_out(log):
    """note the functions that the errors of a compile are in -> how many are new"""
    known, new = left_out(), 0
    by = {spelled(u): u for u in sources()}
    for name, line in re.findall(r"^(\S+?):(\d+): (?!warning|implicit decl|\s|In |\(Each)", log, re.M):
        u = by.get(name)
        if not u:
            continue
        head = next((h for a, b, h in spans(read(os.path.join(SRC, u)).replace(b"\r\n", b"\n")) if a <= int(line) <= b), None)
        if head and head not in known.setdefault(u, []):
            known[u].append(head)
            new += 1
    save(os.path.join(BUILD, "left_out.json"), json.dumps(known, indent=1).encode())
    return new


def spelled(unit, rows={}):
    if not rows:
        rows.update(files())
    return rows[unit]["spelled"] if unit in rows else "C:/Projects/" + unit


def fingerprint(path):
    try:
        data = read(path)
    except OSError:
        return None
    at = data.rfind(MARK)
    return json.loads(data[at + len(MARK):])["key"] if at >= 0 else None


def wsl(script, data=b""):
    """Run a bash script on the Linux side, with data on its standard input."""
    cmd = ["wsl.exe", "-e", "bash", "-s"] if os.name == "nt" else ["bash", "-s"]
    # the braces make bash read the whole script before running it, so what follows is left for tar
    r = subprocess.run(cmd, input=("{\n" + script + "\nexit\n}\n").encode() + data, capture_output=True)
    return r.returncode, r.stdout, r.stderr.replace(b"\0", b"").decode("utf-8", "replace").strip()


def keep_warm():
    """A shell line that keeps WSL running for a while. One small process, which ends by itself."""
    if os.name != "nt":
        return ""
    return f"""W=/tmp/hh-warm-$(id -u); touch "$W"          # whoever has the lock does the waiting
setsid nohup flock -n "$W" bash -c 'while [ -n "$(find "$0" -mmin -{WARM_MINUTES})" ]; do sleep 30; done' "$W" >/dev/null 2>&1 </dev/null &"""


def settings(t):
    """The lines that hand toolchain.json to tools/cc.sh"""
    return f"compilers={t['compilers']}; " + "; ".join(f"{k}={shlex.quote(t.get(k, ''))}" for k in SETTINGS)


def compile_check(name):
    """The assembly of config/checks/NAME.cpp, or the messages when it doesn't compile.  -> (assembly or "", messages)"""
    t = toolchain()
    with open(os.path.join(TOP, "tools", "cc.sh"), encoding="utf-8") as f:
        script = f.read()
    code, out, err = wsl(f"""{script}
D=$(mktemp -d /dev/shm/hh.XXXXXX) || exit 2; trap 'rm -rf "$D"' EXIT; P={shlex.quote(linux_path(ROOT))}
{settings(t)}
hh_setup || exit 2
{keep_warm()}
cp "$P"/include/*.h "$P/config/checks/{name}.cpp" "$D/"; cd "$D"
hh_preprocess {name}.cpp check.i >&2 && hh_cc1 check.i check.s "-O0 -G0 -fno-exceptions" >&2 && cat check.s""")
    return out.decode("latin-1") if code == 0 else "", err


def check_types():
    """config/checks/check_types.cpp only compiles when every size and offset in types.h is right; the pointers of check_names.cpp give the functions' mangled names"""
    asm, log = compile_check("check_types")
    lines = read(os.path.join(ROOT, "config", "checks", "check_types.cpp")).decode("utf-8").split("\n")
    errors = [int(m) for m in re.findall(r"check_types\.cpp:(\d+): (?:size of array|.*negative)", log)]
    for n in errors:
        print("wrong layout:", lines[n - 1])
    if not asm and not errors:
        print(log)
    total = len([l for l in lines if l.startswith(("SIZE(", "OFFS("))])
    print(f"{total - len(errors) if asm or errors else 0} of {total} layout checks pass")
    names, name_log = compile_check("check_names")
    want = read(os.path.join(ROOT, "config", "checks", "check_names.txt")).decode("utf-8").split()
    have = set(re.findall(r"^\t\.word\t([^\s,]+)$", names, re.M))
    missing = [n for n in want if n not in have]
    if not names:
        print(name_log[:3000])
    else:
        for n in missing[:20]:
            print("no function of this name:", n)
    print(f"{len(want) - len(missing)} of {len(want)} functions get their mangled name")
    return bool(asm) and not errors and not missing and total > 0


def constants(asm):
    """What the compiler's output says about its data:
    {label: bytes} of every constant and variable, [labels] of the strings, {label: function} of statics inside one"""
    sizes, strings, owner = {}, [], {}
    label, data, before, waiting = None, False, False, []
    for line in asm.split("\n"):
        m = re.match(r"\t\.(\w+)[ \t]*(.*)", line)
        if m:
            word, rest = m.groups()
            if word == "previous":
                data, label = before, None
            elif word in ("text", "section", "data", "rdata", "sdata"):
                before = data
                data = word in ("data", "rdata", "sdata") or word == "section" and bool(re.match(r"\.s?(data|rdata|rodata|bss)", rest))
                label = None
            elif word in ("comm", "lcomm"):
                name, size = rest.split(",")[:2]
                sizes[name.strip()] = int(size)
            elif word == "ent":                              # GCC writes a function's statics just before the function
                owner.update((n, rest.strip()) for n in waiting)
                waiting = []
            elif label and word in ("ascii", "asciz", "string"):
                text = rest[rest.index('"') + 1:rest.rindex('"')]
                sizes[label] += len(re.sub(rb"\\([0-7]{1,3}|.)", b".", text.encode("latin-1"))) + (word != "ascii")
                strings.append(label)
            elif label and word in ("byte", "half", "word", "dword", "octa", "float", "double"):
                sizes[label] += {"byte": 1, "half": 2, "word": 4, "float": 4, "octa": 16}.get(word, 8) * len(re.split(r",", re.split(r"[ \t]+#", rest)[0]))
            elif label and word == "space":
                sizes[label] += int(re.match(r"\d+", rest)[0])
        elif data and re.match(r"[$A-Za-z_][^ \t]*:", line):
            label = line[:line.index(":")]
            sizes[label] = 0
            if re.search(r"\.\d+$", label):
                waiting.append(label)
    return sizes, sorted(set(strings)), owner


def save(path, data):
    """Write a file so that nobody ever sees half of it."""
    os.makedirs(os.path.dirname(path), exist_ok=True)
    part = f"{path}.{os.getpid()}"
    with open(part, "wb") as f:
        f.write(data)
    os.replace(part, path)


def build(units=None):
    """Compile the given units, or every one whose object is missing or out of date.  -> True when all compiled"""
    inputs = Inputs()
    todo = {}
    for u in units or sources():
        text, key, spelled, opt = inputs.unit(u)
        if units or fingerprint(obj_path(u)) != key:
            todo[u] = text, key, spelled, opt
            if os.path.exists(obj_path(u)):
                os.remove(obj_path(u))               # a failed compile must not leave the old object behind
    if not todo:
        return True
    buf = io.BytesIO()                               # what is compiled is exactly what was fingerprinted
    with tarfile.open(fileobj=buf, mode="w", format=tarfile.USTAR_FORMAT) as tar:
        for name, text in list(inputs.files.items()) + [("src/" + u, v[0]) for u, v in todo.items()] + [("units", "".join(f"{u}\0{v[2]}\0{v[3]}\0" for u, v in todo.items()).encode())]:
            info = tarfile.TarInfo(name)
            info.size = len(text)
            tar.addfile(info, io.BytesIO(text))
    script = f"""{inputs.script}
{settings(inputs.tools)}
D=$(mktemp -d /dev/shm/hh.XXXXXX) || exit 2; trap 'rm -rf "$D"' EXIT
hh_setup || exit 2
{keep_warm()}
tar -x -C "$D" && cd "$D/src" && hh_links || exit 2
xargs -0 -P {int(os.environ.get('HH_JOBS') or 6)} -n 3 bash -c 'hh_compile "$1" "$2" "$3"' _ < ../units
find . -type f \\( -name '*.o' -o -name '*.s' -o -name '*.log' \\) -printf '%P\\0' | tar -c --null -T - -f - """
    code, out, err = wsl(script, buf.getvalue())
    back = {}
    if code == 0:
        with tarfile.open(fileobj=io.BytesIO(out)) as tar:
            back = {m.name: tar.extractfile(m).read() for m in tar if m.isfile()}
    failed, logs = [], ""
    for u, (_text, key, _spelled, _opt) in todo.items():
        stem = u[:-4]
        log = back.get(stem + ".log", b"").decode("utf-8", "replace").strip()
        if log:
            print(log)
            logs += log + "\n"
        if stem + ".o" not in back or stem + ".sym.o" not in back:
            failed.append(u)
            continue
        sizes, strings, owner = constants(back[stem + ".s"].decode("latin-1"))
        extra = {"key": key, "object": len(back[stem + ".o"]), "symbolic": len(back[stem + ".sym.o"]), "sizes": sizes, "strings": strings, "owner": owner}
        save(obj_path(u), back[stem + ".o"] + back[stem + ".sym.o"] + MARK + json.dumps(extra).encode())
    if err:
        print(err)
    if failed and LAB and leave_out(logs):                   # once more, without the functions that have the errors
        return build(units and failed)
    if failed:
        print("build failed: " + " ".join(failed[:10]) + (f" and {len(failed) - 10} more" if len(failed) > 10 else ""))
    else:
        print(f"compiled {len(todo)} file{'s' * (len(todo) != 1)}")
    return not failed


def build_sister():
    """Both ways. What doesn't compile with the other setting is left out: tools/assign.c then goes by the sister's executable alone"""
    good = [subprocess.run([sys.executable, os.path.abspath(__file__)], env=dict(os.environ, HH_SISTER=way)).returncode == 0 for way in ("own", "other")]
    return all(good)


if __name__ == "__main__":
    sys.argv = [a for a in sys.argv if a != "--lab"]
    if sys.argv[1:] == ["--sister"]:
        sys.exit(0 if build_sister() else 1)
    if sys.argv[1:] == ["--types"]:
        sys.exit(0 if check_types() else 1)
    sys.exit(0 if build([re.sub(r"^src/", "", u.replace("\\", "/")) for u in sys.argv[1:]] or None) else 1)
