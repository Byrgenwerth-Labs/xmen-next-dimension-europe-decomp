"""progress_report.py [--version | FILE]: the progress as an objdiff report (version 2, JSON), which bytematch.dev reads

It compiles nothing and needs no game: like tools/status_chart.py it takes every function from config/functions.csv, and
one counts as matched when it isn't open, which is what tools/compare.py proves. .github/workflows/progress.yml runs it
after each push and hands the report on.
Unlike the chart it counts every function of the program, libraries included: the functions of named/ with the state that
tools/named.py found (config/named.csv), and those that nobody has written yet as not matched (config/left_out.csv). The
categories "Game code" and "Libraries" tell them apart.
An open function gets the share of its instructions that are right, as the first lines of its file in notes/open/ say,
but never 100; without a number there it gets 0. Assembly of the original is left out, or counts as not matched where
status_chart.py counts it. The files that tools/link.py found to come out of the linker identical, code, constants and
variables (config/linked.csv), are marked as linked.
--version prints the name of the version, that of the game's executable."""
import json, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import status_chart as chart

EQUAL = re.compile(r'(?:OPEN:|bytes\):) matches\b|a form that matches|instructions are right|Differs: nothing')
COUNT = re.compile(r'([\d,]+) of ([\d,]+) instructions( are the same)?')


def version():
    name = 'SLUS_205.68'                                        # a project without config/game.json
    if os.path.exists(chart.path('config', 'game.json')):
        with open(chart.path('config', 'game.json'), encoding='utf-8') as f:
            name = json.load(f)['exe']
    return re.sub(r'\.(elf|debug)$', '', name)


def nearly():
    """{name in notes/open/: per cent of the instructions that are right}"""
    out, folder = {}, chart.path('notes', 'open')
    for name in os.listdir(folder) if os.path.isdir(folder) else []:
        with open(os.path.join(folder, name), encoding='utf-8', errors='replace') as f:
            top = ' '.join(line.strip(' /*\n') for line in f.readlines()[:12])
        m, right = COUNT.search(top), 0
        if EQUAL.search(top):
            right = 1
        elif m:
            part = int(m[1].replace(',', '')) / int(m[2].replace(',', ''))
            right = part if m[3] else 1 - part
        out[os.path.splitext(name)[0]] = min(99.99, max(0, 100 * right))
    return out


def readable(name):
    """The name of a C++ function as the source has it, or None for one that isn't mangled"""
    try:
        import demangle
        n = demangle.demangle(name)
        if not n:
            return None
        method = {'constructor': n.cls, 'destructor': f'~{n.cls}'}.get(n.kind, n.method)
        return (f'{n.cls}::' if n.cls else '') + f"{method}({', '.join(demangle.spell(a) for a in n.args)})" + \
            (' const' if n.const else '')
    except (ImportError, ValueError):                           # a type that the reader doesn't know
        return None


OWN = re.compile(r"the game's own|the studio's own: assembly")   # code in config/left_out.csv that is no library


def rest():
    """The functions outside src/: those of named/, and those that aren't written: [(unit, category, source file, function)]"""
    out = []
    for r in chart.table('named.csv'):
        right = 100 if r['state'] == 'match' else min(99.99, float(r.get('right') or 0))
        folder, name = r['file'].split('/')[1], os.path.splitext(r['file'].split('/', 1)[1])[0]
        library = folder not in ('kjsys', 'Libraries')
        out.append(('libraries/' * library + name, 'library' if library else 'game', r['file'], r, right))
    seen = {int(r['address'], 16) for r in chart.table('named.csv')}
    for r in chart.table('left_out.csv') or chart.table('library_names.csv'):
        if int(r['address'], 16) in seen:
            continue
        what = r.get('what') or 'Sony, C library, minilzo'
        library = not OWN.match(what)
        what = re.sub(r"^the (game|studio)'s own: ", '', what)
        out.append((f"{'libraries/' * library}{what}/not written yet", 'library' if library else 'game', None, r, 0))
    return out


def measures(functions, units, linked, percent=lambda part, whole: round(100 * part / whole, 4) if whole else 0):
    size, done = sum(f['bytes'] for f in functions), [f for f in functions if f['percent'] == 100]
    code = sum(f['bytes'] for f in done)
    return {'fuzzy_match_percent': percent(sum(f['bytes'] * f['percent'] / 100 for f in functions), size),
            'total_code': str(size), 'matched_code': str(code), 'matched_code_percent': percent(code, size),
            'total_functions': len(functions), 'matched_functions': len(done),
            'matched_functions_percent': percent(len(done), len(functions)),
            'complete_code': str(sum(f['bytes'] for f in linked)), 'complete_code_percent': percent(sum(f['bytes'] for f in linked), size),
            'total_units': units, 'complete_units': len({f['file'] for f in linked})}


def report():
    rows, assembly_counted = chart.functions()
    records = {(int(r['address'], 16), r['file']): r for r in chart.table('functions.csv')}
    share, files = nearly(), {}
    for address, size, file, state in rows:
        if state == 'assembly' and not assembly_counted:
            continue
        r = records[address, file]
        right = 100 if state == 'matched' else 0 if state == 'assembly' else \
            max((share[n] for n in chart.plain(r) if n in share), default=0)
        f = {'name': r['name'], 'bytes': size, 'percent': right, 'address': address, 'file': file}
        files.setdefault(file, []).append(f)
    whole, units = {r['file'] for r in chart.table('linked.csv') if r['linked'] == 'yes'}, []
    for file, functions in sorted(files.items()):
        listed = []
        for f in functions:
            about = {'virtual_address': str(f['address'])}
            if 'kind' in records[f['address'], file] and readable(f['name']):
                about['demangled_name'] = readable(f['name'])
            listed.append({'name': f['name'], 'size': str(f['bytes']), 'fuzzy_match_percent': round(f['percent'], 4),
                           'metadata': about})
        units.append({'name': os.path.splitext(file)[0], 'measures': measures(functions, 1, functions if file in whole else []), 'functions': listed,
                      'metadata': {'complete': file in whole, 'source_path': f'src/{file}', 'progress_categories': ['game']}})
    kinds, others = {'game': [f for functions in files.values() for f in functions], 'library': []}, {}
    for unit, kind, source, r, right in rest():
        f = {'name': r['name'], 'bytes': int(r['size']), 'percent': right, 'address': int(r['address'], 16), 'file': unit}
        kinds[kind].append(f)
        others.setdefault((unit, kind, source), []).append(f)
    count = {'game': len(units), 'library': 0}
    for (unit, kind, source), functions in sorted(others.items(), key=lambda x: x[0][0]):
        count[kind] += 1
        listed = [{'name': f['name'], 'size': str(f['bytes']), 'fuzzy_match_percent': round(f['percent'], 4), 'metadata': {
            'virtual_address': str(f['address']), **({'demangled_name': readable(f['name'])} if re.search(r'__\d|__[FQC]', f['name']) and readable(f['name']) else {})}}
            for f in sorted(functions, key=lambda f: f['address'])]
        units.append({'name': unit, 'measures': measures(functions, 1, []), 'functions': listed, 'metadata': {
            'complete': False, **({'source_path': source} if source else {}), 'progress_categories': [kind]}})
    linked = [f for f in kinds['game'] if f['file'] in whole]
    everything = kinds['game'] + kinds['library']
    return {'version': 2, 'measures': measures(everything, len(units), linked), 'units': units, 'categories': [
        {'id': k, 'name': name, 'measures': measures(kinds[k], count[k], linked if k == 'game' else [])}
        for k, name in (('game', 'Game code'), ('library', 'Libraries')) if kinds[k]]}


if __name__ == '__main__':
    if sys.argv[1:] == ['--version']:
        print(version())
    elif len(sys.argv) == 2:
        os.makedirs(os.path.dirname(os.path.abspath(sys.argv[1])), exist_ok=True)
        done = report()
        with open(sys.argv[1], 'w', encoding='utf-8', newline='\n') as f:
            json.dump(done, f, separators=(',', ':'))
        m = done['measures']
        print(f"{version()}: libraries included: {m['matched_functions']} of {m['total_functions']} functions, "
              f"{m['matched_code']} of {m['total_code']} bytes; linked: {m['complete_units']} of {m['total_units']} files, {m['complete_code']} bytes")
    else:
        sys.exit(__doc__)
