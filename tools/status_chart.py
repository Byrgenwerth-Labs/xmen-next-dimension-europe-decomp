"""status_chart.py [--check]: the progress map, docs/status.svg, the figures of the README's banners
(docs/readme/banner-dark.svg and banner-light.svg) and the line under the map in README.md.

Left: every function of config/functions.csv in address order, one cell each: green for matched, yellow-green for open
(its best version stands in notes/open/), grey for assembly in the original (config/original_asm.csv). Right: every
source file, its area its number of functions, filled from the bottom with its matched share.
It compiles nothing: a function counts as matched when it isn't open, which is what tools/compare.py proves.
config/status.json, where there is one, has what the tables don't say: "assembly_counted" (the total includes the
assembly) and "missing" (addresses of functions that are neither in src/ nor in notes/open/).
--check changes nothing and ends with exit code 1 if a file is out of date."""
import csv, html, json, math, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BACKGROUND, DONE, OPEN, OTHER, TEXT = '#0d1117', '#2ea043', '#a4a61d', '#59636e', '#f0f6fc'
FONT = 'font-family="Verdana,Geneva,sans-serif"'
WIDTH, CELL, COLUMNS, RIGHT_X, RIGHT_WIDTH, TOP = 1200, 3, 132, 426, 762, 66
FIGURE = re.compile(r'<g data-figure="(\w+)" data-end="([\d.]+)" data-advance="([\d.]+)" data-spacing="([\d.]+)"([^>]*)>'
                    r'.*?</g>', re.S)
BAR = re.compile(r'<rect data-bar="(\w+)" data-full="([\d.]+)"([^>]*?) width="[\d.]+"')


def path(*parts):
    return os.path.join(ROOT, *parts)


def table(name):
    if not os.path.exists(path('config', name)):
        return []
    with open(path('config', name), encoding='utf-8', newline='') as f:
        return list(csv.DictReader(f))


def plain(row):
    """The names under which notes/open/ can have a function: NAME, or CLASS_NAME for a method."""
    name = row['name']
    m = re.match(r'(.+?)__(?:C?(\d+)|F)', name)
    if not m or 'kind' not in row:
        return {name}
    if not m[2]:
        return {name, m[1]}
    owner = name[m.end():m.end() + int(m[2])]
    return {name, f'{owner}_{m[1]}'}


def functions():
    """[(address, size, file, state)], state one of matched, open, assembly; and whether the assembly is counted"""
    settings = {}
    if os.path.exists(path('config', 'status.json')):
        with open(path('config', 'status.json'), encoding='utf-8') as f:
            settings = json.load(f)
    assembly = {r['name'] for r in table('original_asm.csv')}
    folder = path('notes', 'open')
    waiting = {os.path.splitext(n)[0] for n in os.listdir(folder)} if os.path.isdir(folder) else set()
    waiting -= {'README'}
    missing, found, out = {int(a, 16) for a in settings.get('missing', [])}, set(), []
    for r in table('functions.csv'):
        if r.get('copy'):
            continue
        names, address = plain(r), int(r['address'], 16)
        found |= names & waiting
        state = 'open' if names & waiting or address in missing else 'assembly' if r['name'] in assembly else 'matched'
        out.append((address, int(r['size']), r['file'], state))
    if waiting - found:
        sys.exit('not in config/functions.csv: ' + ', '.join(sorted(waiting - found)))
    return sorted(out), settings.get('assembly_counted', False)


def share(part, whole):
    """A percentage that says 100 only when nothing is left."""
    return '100' if part == whole else f'{min(99.99, 100 * part / whole):.2f}'


def width_of(s, size, bold=False):
    groups = [('ijl|', .274), ('f ', .352), ('.,;\'', .364), ('t', .394), ('r', .427), ('/():-', .454),
              ('csz', .525), ('aekvxy', .6), ('bdgpqhnuo', .623), ('0123456789_', .636), ('w=', .818), ('m', .973)]
    return 1.05 * size * (1.12 if bold else 1) * sum(next((v for k, v in groups if c in k), .8) for c in s)


def squarify(items, x, y, w, h):
    """items: [(value, key)], largest first; returns [(key, x, y, w, h)]"""
    out, total = [], sum(v for v, _ in items)
    while items:
        scale, short, row, best = w * h / total, min(w, h), [], math.inf
        for v, k in items:
            trial = row + [(v * scale, k)]
            s = sum(a for a, _ in trial)
            worst = max(max(short * short * a / (s * s), s * s / (short * short * a)) for a, _ in trial)
            if worst > best:
                break
            row, best = trial, worst
        thick, pos = sum(a for a, _ in row) / short, 0
        for a, k in row:
            out.append((k, x, y + pos, thick, a / thick) if w >= h else (k, x + pos, y, a / thick, thick))
            pos += a / thick
        if w >= h:
            x, w = x + thick, w - thick
        else:
            y, h = y + thick, h - thick
        total -= sum(v for v, _ in items[:len(row)])
        items = items[len(row):]
    return out


def chart(rows, line):
    lines = math.ceil(len(rows) / COLUMNS)
    tall = max(lines * CELL, 240)
    height = TOP + tall + 14
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{WIDTH}" height="{height}" viewBox="0 0 {WIDTH} {height}">',
           '<defs>']
    colours = {'matched': DONE, 'open': OPEN, 'assembly': OTHER}
    for state, colour in colours.items():
        out.append(f'<pattern id="c-{state}" width="3" height="3" patternUnits="userSpaceOnUse"><rect width="2.4" '
                   f'height="2.4" fill="{colour}"/></pattern>')
    out += ['</defs>', f'<rect width="{WIDTH}" height="{height}" fill="{BACKGROUND}"/>']
    out.append(f'<text x="12" y="26" font-size="13" fill="{TEXT}" {FONT}>Every function, in address order</text>')
    out.append(f'<text x="12" y="50" font-size="11" fill="{TEXT}" {FONT}>{html.escape(line)}</text>')
    title = 'Every source file, sized by its functions'
    out.append(f'<text x="{RIGHT_X}" y="26" font-size="13" fill="{TEXT}" {FONT}>{title}</text>')
    x = RIGHT_X + width_of(title, 13) + 20
    for state, label in (('matched', 'matched'), ('open', 'open'), ('assembly', 'assembly in the original')):
        if any(r[3] == state for r in rows):
            out.append(f'<rect x="{x:.1f}" y="16" width="11" height="11" fill="{colours[state]}"/>'
                       f'<text x="{x + 15:.1f}" y="26" font-size="11" fill="{TEXT}" {FONT}>{label}</text>')
            x += 31 + width_of(label, 11)
    out.append(f'<g transform="translate(12,{TOP})">')
    for n in range(lines):
        states = [r[3] for r in rows[n * COLUMNS:(n + 1) * COLUMNS]]
        c = 0
        while c < len(states):
            e = c
            while e < len(states) and states[e] == states[c]:
                e += 1
            out.append(f'<rect x="{c * CELL}" y="{n * CELL}" width="{(e - c) * CELL}" height="{CELL}" '
                       f'fill="url(#c-{states[c]})"/>')
            c = e
    out.append('</g>')
    files = {}
    for _, _, name, state in rows:
        files.setdefault(name, []).append(state)
    items = sorted(((len(s), n) for n, s in files.items()), reverse=True)
    for name, bx, by, bw, bh in squarify(items, RIGHT_X, TOP, RIGHT_WIDTH, tall):
        states, bottom = files[name], by + bh
        for state in ('matched', 'open', 'assembly'):
            h = bh * states.count(state) / len(states)
            if h:
                bottom -= h
                out.append(f'<rect x="{bx:.1f}" y="{bottom:.1f}" width="{bw:.1f}" height="{h:.1f}" '
                           f'fill="{colours[state]}"/>')
        out.append(f'<rect x="{bx:.1f}" y="{by:.1f}" width="{bw:.1f}" height="{bh:.1f}" fill="none" '
                   f'stroke="{BACKGROUND}" stroke-width="{2 if min(bw, bh) > 8 else 1}"/>')
        short = os.path.basename(name)
        for label, size in ((f'{short} {states.count("matched")}/{len(states)}', 11), (short, 11), (short, 9)):
            if width_of(label, size, True) + 10 <= bw and bh >= size + 9:
                out.append(f'<text x="{bx + 6:.1f}" y="{by + size + 4:.1f}" font-size="{size}" font-weight="bold" '
                           f'fill="{TEXT}" {FONT}>{html.escape(label)}</text>')
                break
    return '\n'.join(out + ['</svg>']) + '\n'


def fill_banner(svg, values):
    """The banner with its figures. values: key to (text, share). Each character is a <use> of a glyph in the banner."""
    def figure(m):
        text, end, advance, spacing = values[m[1]][0], float(m[2]), float(m[3]), float(m[4])
        x, uses = end - (len(text) * advance - spacing), []
        for c in text:
            if c != ' ':
                uses.append(f'<use href="#figure-glyph-{ord(c):x}" x="{x:.1f}"/>')
            x += advance
        return (f'<g data-figure="{m[1]}" data-end="{m[2]}" data-advance="{m[3]}" data-spacing="{m[4]}"{m[5]}>'
                f'{"".join(uses)}</g>')
    svg = FIGURE.sub(figure, svg)
    return BAR.sub(lambda m: f'<rect data-bar="{m[1]}" data-full="{m[2]}"{m[3]} '
                             f'width="{max(6, float(m[2]) * values[m[1]][1]):.1f}"', svg)


def main():
    rows, assembly_counted = functions()
    counted = [r for r in rows if assembly_counted or r[3] != 'assembly']
    done = [r for r in counted if r[3] == 'matched']
    code, code_done = sum(r[1] for r in counted), sum(r[1] for r in done)
    line = (f'{len(done):,} of {len(counted):,} functions matched ({share(len(done), len(counted))}%), '
            f'{code_done:,} of {code:,} bytes ({share(code_done, code)}%).')
    group = lambda n: f'{n:,}'.replace(',', ' ')
    values = {'functions': (f'{group(len(done))} / {group(len(counted))}', len(done) / len(counted)),
              'code': (f'{share(code_done, code)} %', code_done / code)}
    new = {path('docs', 'status.svg'): chart(rows, line.split(' (')[0])}
    for theme in ('dark', 'light'):
        name = path('docs', 'readme', f'banner-{theme}.svg')
        with open(name, encoding='utf-8', newline='') as f:
            new[name] = fill_banner(f.read(), values)
    with open(path('README.md'), encoding='utf-8', newline='') as f:
        new[path('README.md')] = re.sub(r'(<!-- status:figures -->)[^\n]*', lambda m: m[1] + line, f.read())
    stale = []
    for name, text in new.items():
        old = None
        if os.path.exists(name):
            with open(name, encoding='utf-8', newline='') as f:
                old = f.read()
        if old is None or old.replace('\r\n', '\n') != text.replace('\r\n', '\n'):
            stale.append(os.path.relpath(name, ROOT))
            if '--check' not in sys.argv:
                with open(name, 'w', encoding='utf-8', newline='') as f:
                    f.write(text)
    print(line)
    if '--check' in sys.argv and stale:
        sys.exit('out of date, run tools/status_chart.py: ' + ', '.join(stale))


if __name__ == '__main__':
    main()
