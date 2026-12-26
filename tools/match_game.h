// match_game.h -- the retail game, one compiled unit, and whether a function in the second is the same as in the first
//
// The rules are the ones compare.py documents, written separately so that each program can check the other.

#ifndef MATCH_GAME_H
#define MATCH_GAME_H

#include <iconv.h>

#include "elf.h"
#include "match_dis.h"
#include "names.h"

enum { R_32 = 2, R_26 = 4, R_HI16 = 5, R_LO16 = 6, R_GPREL16 = 7, R_LITERAL = 8 };
enum { SEC_BSS = 8, SEC_REL = 9, SHN_COMMON = 0xFF00 };
enum { N_SO = 0x64, N_GSYM = 0x20, N_FUN = 0x24, N_STSYM = 0x26, N_LCSYM = 0x28, N_SOL = 0x84, N_RSYM = 0x40, N_LSYM = 0x80, N_PSYM = 0xA0, N_LBRAC = 0xC0, N_RBRAC = 0xE0 };

// ---------------------------------------------------------------- debug records

typedef struct {
    uint32_t addr;
    int line, number;                                        // number: its place among the records
    const char *header;                                      // the line is one of this file, from an inline function; NULL: of the function's own file
} Line;

typedef struct {
    uint32_t func, addr;
    const char *name;
    int number;
    char kind;                                               // 'p' a parameter, 'v' a variable, '{' and '}' of a marked block
} Event;

typedef struct {
    const char *func, *name;
    int offset;                                              // from the top of the stack frame, so negative
} Local;

typedef struct {
    const char *file, *func, *name;
    uint32_t addr;
} Inner;                                                     // a static variable declared inside a function

typedef struct {
    const char *file, *func, *name;                          // func: only for a static declared inside one
    uint32_t addr;                                           // 0 for a global: its record doesn't have it
    char kind;                                               // F function, G global, D static with a value, B without, R const
    char in_header;
} Defined;                                                   // what a file defines, in the order of its records

typedef struct {
    Line *lines;                                             // in address order
    int nlines;
    Local *locals;
    int nlocals;
    Inner *inner;
    int ninner;
    Defined *defined;
    int ndefined;
    Event *events;                                           // as recorded, and sorted by function
    int nevents;
} Debug;

static void *grow(void *p, int n, size_t each)
{
    if (n == 0 || (n >= 64 && !(n & (n - 1)))) {
        p = realloc(p, (size_t) (n ? 2 * n : 64) * each);
        if (!p) {
            die("out of memory");
        }
    }
    return p;
}

static char *copy(const char *s, size_t n)
{
    char *p = xalloc(n + 1);
    memcpy(p, s, n);
    return p;
}

// The end of a record's name, or NULL: a type can have :: in its name.
static const char *name_end(const char *s)
{
    for (; *s; s++) {
        if (s[0] == ':' && s[1] == ':') {
            s++;
        } else if (*s == ':') {
            return s;
        }
    }
    return NULL;
}

static int by_line_addr(const void *a, const void *b)
{
    const Line *x = a, *y = b;
    return x->addr != y->addr ? (x->addr < y->addr ? -1 : 1) : x->number - y->number;
}

static int by_function(const void *a, const void *b)
{
    const Event *x = a, *y = b;
    return x->func != y->func ? (x->func < y->func ? -1 : 1) : x->number - y->number;
}

static void add_defined(Debug *d, Defined v)
{
    d->defined = grow(d->defined, d->ndefined, sizeof *d->defined);
    d->defined[d->ndefined++] = v;
}

// Read the stabs that GCC keeps inside .mdebug.
static void debug_read(const Elf *e, Debug *d)
{
    const ElfSection *s = elf_section(e, ".mdebug");
    memset(d, 0, sizeof *d);
    if (!s || s->size < 96) {
        return;
    }
    const uint8_t *f = e->data, *h = f + s->offset;
    uint32_t syms = get32(h + 36), strs = get32(h + 60), nfd = get32(h + 72), fds = get32(h + 76);
    for (uint32_t i = 0; i < nfd; i++) {
        const uint8_t *fd = f + fds + 72 * i;
        const char *base = (const char *) f + strs + get32(fd + 8), *file = base + get32(fd + 4), *folder = "", *func = "";
        uint32_t in = 0;
        const uint8_t *sym = f + syms + 12 * get32(fd + 16);
        int continued = 0, in_header = 0;
        const char *own = "", *header = NULL;
        for (uint32_t j = 0, n = get32(fd + 20); j < n; j++, sym += 12) {
            uint32_t iss = get32(sym), value = get32(sym + 4), bits = get32(sym + 8), index = bits >> 12;
            const char *name = iss == 0xFFFFFFFF ? "" : base + iss, *colon;
            if ((index & 0xFFF00) != 0x8F300) {
                if ((bits & 63) == 5 && !strncmp(name, "$LM", 3) && index != 0xFFFFF) {
                    d->lines = grow(d->lines, d->nlines, sizeof *d->lines);
                    d->lines[d->nlines] = (Line) {value, (int) index, d->nlines, header};
                    d->nlines++;
                }
                continue;
            }
            int mark = index & 0xFF;
            if ((mark == N_LBRAC || mark == N_RBRAC) && func[0]) {
                d->events = grow(d->events, d->nevents, sizeof *d->events);
                d->events[d->nevents] = (Event) {in, value + get32(fd), "", d->nevents, mark == N_LBRAC ? '{' : '}'};
                d->nevents++;
            }
            if (mark == N_SO && name[0]) {
                if (name[strlen(name) - 1] == '/') {
                    folder = name;
                } else {
                    file = file_name(folder, name);
                    own = name;
                }
                header = NULL;
                continue;
            }
            if (mark == N_SOL) {                             // the file that the next records come from
                size_t n = strlen(name);
                in_header = n > 2 && strcasecmp(name + n - (n < 4 ? n : 4), GAME_SOURCE);
                header = strcmp(name, own) && strcmp(file_name(folder, name), file) ? name : NULL;
                continue;
            }
            int was = continued;
            continued = name[0] && name[strlen(name) - 1] == '\\';
            if (was || !(colon = name_end(name))) {
                continue;
            }
            char kind = colon[1];
            int code = index & 0xFF, stack = code == N_PSYM || code == N_LSYM;
            size_t len = (size_t) (colon - name);
            if ((code == N_FUN && (kind == 'F' || kind == 'f')) || (code == N_GSYM && kind == 'G')) {
                add_defined(d, (Defined) {file, NULL, copy(name, len), code == N_FUN ? value : 0, code == N_FUN ? 'F' : 'G', (char) in_header});
            } else if ((code == N_FUN || code == N_STSYM || code == N_LCSYM) && (kind == 'S' || kind == 'V')) {
                add_defined(d, (Defined) {file, kind == 'V' ? func : NULL, copy(name, len), value, code == N_STSYM ? 'D' : code == N_LCSYM ? 'B' : 'R', (char) in_header});
            }
            if (code == N_FUN && (kind == 'F' || kind == 'f')) {
                func = copy(name, len);
                in = value;
            } else if ((code == N_FUN || code == N_STSYM || code == N_LCSYM) && kind == 'V') {
                d->inner = grow(d->inner, d->ninner, sizeof *d->inner);
                d->inner[d->ninner++] = (Inner) {file, func, copy(name, len), value};
            } else if (code == N_RSYM && func[0]) {
                d->events = grow(d->events, d->nevents, sizeof *d->events);
                d->events[d->nevents] = (Event) {in, 0, copy(name, len), d->nevents, kind == 'P' ? 'p' : 'v'};
                d->nevents++;
            } else if (stack && func[0] && (kind == 'p' || kind == '(' || (kind >= '0' && kind <= '9'))) {
                d->locals = grow(d->locals, d->nlocals, sizeof *d->locals);
                d->locals[d->nlocals++] = (Local) {func, copy(name, len), (int) value};
                d->events = grow(d->events, d->nevents, sizeof *d->events);
                d->events[d->nevents] = (Event) {in, 0, d->locals[d->nlocals - 1].name, d->nevents, code == N_PSYM ? 'p' : 'v'};
                d->nevents++;
            }
        }
    }
    if (d->nlines) {
        qsort(d->lines, (size_t) d->nlines, sizeof *d->lines, by_line_addr);
    }
    if (d->nevents) {
        qsort(d->events, (size_t) d->nevents, sizeof *d->events, by_function);
    }
}

// The first record at or after an address.
static int first_line(const Debug *d, uint32_t addr)
{
    int lo = 0, hi = d->nlines;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (d->lines[mid].addr < addr) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

// The events of a function; *n: how many.
static const Event *function_events(const Debug *d, uint32_t func, int *n)
{
    int lo = 0, hi = d->nevents;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (d->events[mid].func < func) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    for (*n = 0; lo + *n < d->nevents && d->events[lo + *n].func == func;) {
        ++*n;
    }
    return d->events + lo;
}

// The source line an instruction came from, or 0. *header: the file of that line when it isn't the function's own, else NULL
static int debug_line_in(const Debug *d, uint32_t addr, uint32_t start, const char **header)
{
    int lo = 0, hi = d->nlines;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (d->lines[mid].addr <= addr) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    int found = lo && d->lines[lo - 1].addr >= start;
    *header = found ? d->lines[lo - 1].header : NULL;
    return found ? d->lines[lo - 1].line : 0;
}

static int debug_line(const Debug *d, uint32_t addr, uint32_t start)
{
    const char *header;
    return debug_line_in(d, addr, start, &header);
}

// ---------------------------------------------------------------- the retail game

typedef struct {
    const char *name;
    uint32_t addr;
} Global;

typedef struct {
    const char *file, *spelled;                              // spelled: its name on the original's disk, C:/Projects/...
    int functions, optimised;
} FileRow;                                                   // a row of files.csv

typedef struct {
    Elf elf;
    Debug debug;
    HhRow *funcs, *vars;
    int nfuncs, nvars;
    Global *globals;                                         // by name
    int nglobals;
    FileRow *files;
    int nfiles;
} Game;

static Game game;

static int by_global(const void *a, const void *b)
{
    return strcmp(((const Global *) a)->name, ((const Global *) b)->name);
}

static const Global *find_global(const char *name)
{
    return game.nglobals ? bsearch(&(Global) {name, 0}, game.globals, (size_t) game.nglobals, sizeof *game.globals, by_global) : NULL;
}

// The global names of the executable. A common variable (type information, a static member without a value) lost its size and its binding in the
// symbol table: it counts when nothing else has its name.
static void read_globals(void)
{
    const Elf *e = &game.elf;
    game.globals = xalloc((size_t) (e->nsymbols + 1) * sizeof *game.globals);
    for (int i = 0; i < e->nsorted; i++) {                   // by name
        const ElfSymbol *s = &e->symbols[e->by_name[i]];
        if (s->bind) {
            if (game.nglobals && !strcmp(game.globals[game.nglobals - 1].name, s->name)) {
                if (s->addr < game.globals[game.nglobals - 1].addr) {          // two files have a copy of a header's function: the linker takes the first one
                    game.globals[game.nglobals - 1].addr = s->addr;
                }
            } else {
                game.globals[game.nglobals++] = (Global) {s->name, s->addr};
            }
        }
    }
    Global *made = xalloc((size_t) (e->nsymbols + 1) * sizeof *made);
    int n = 0;
    for (int i = 0, next; i < e->nsorted; i = next) {
        const char *name = e->symbols[e->by_name[i]].name;
        int count = 0;
        uint32_t at = 0;
        for (next = i; next < e->nsorted && !strcmp(e->symbols[e->by_name[next]].name, name); next++) {
            const ElfSymbol *s = &e->symbols[e->by_name[next]];
            if (!s->bind && s->type == ELF_NOTYPE && !s->size) {
                count++;
                at = s->addr;
            }
        }
        for (int k = 0; count == 1 && k < game.nvars; k++) {
            count += game.vars[k].is_static && !strcmp(game.vars[k].name, name);
        }
        if (count == 1 && !find_global(name)) {
            made[n++] = (Global) {name, at};
        }
    }
    memcpy(game.globals + game.nglobals, made, (size_t) n * sizeof *made);
    game.nglobals += n;
    qsort(game.globals, (size_t) game.nglobals, sizeof *game.globals, by_global);
    free(made);
}

static void read_files(void)
{
    char *text = read_file(hh_path("config/files.csv"), NULL), *f[8];
    if (!text) {
        die("can't read config/files.csv (run python tools/extract.py)");
    }
    csv_next(&text, f, 8);                                   // address,file,functions,bytes,optimised,spelled
    for (int got; (got = csv_next(&text, f, 8)) > 0;) {
        if (got >= 6) {
            game.files = grow(game.files, game.nfiles, sizeof *game.files);
            game.files[game.nfiles++] = (FileRow) {f[1], f[5], atoi(f[2]), !strcmp(f[4], "yes")};
        }
    }
}

static const FileRow *file_row(const char *file)
{
    for (int i = 0; i < game.nfiles; i++) {
        if (!strcmp(game.files[i].file, file)) {
            return &game.files[i];
        }
    }
    return NULL;
}

// The names of this program stand in config/: functions.csv and variables.csv have what is known of the game's own, symbols.csv the libraries' functions as well
static void read_names(void)
{
    char *text = read_file(hh_path("config/symbols.csv"), NULL), *f[3];
    int room = 0, n = 0;
    for (const char *p = text; p && *p; p++) {
        room += *p == '\n';
    }
    ElfSymbol *list = xalloc((size_t) (room + game.nfuncs + game.nvars + 1) * sizeof *list);
    for (int k = 0; k < 2; k++) {
        const HhRow *t = k ? game.vars : game.funcs;
        for (int i = 0, count = k ? game.nvars : game.nfuncs; i < count; i++) {
            list[n++] = (ElfSymbol) {.name = t[i].name, .addr = t[i].addr, .size = t[i].size, .type = k ? ELF_OBJECT : ELF_FUNC, .bind = !t[i].is_static, .section = 1};
            if (t[i].function[0]) {
                game.debug.inner = grow(game.debug.inner, game.debug.ninner, sizeof *game.debug.inner);
                game.debug.inner[game.debug.ninner++] = (Inner) {t[i].file, t[i].function, t[i].name, t[i].addr};
            }
        }
    }
    int own = n;
    for (int got = text ? csv_next(&text, f, 3) : 0; got && (got = csv_next(&text, f, 3)) > 0;) {
        uint32_t addr = got == 3 ? (uint32_t) strtoul(f[0], NULL, 16) : 0;
        int known = !addr;
        for (int i = 0; i < own && !known; i++) {
            known = list[i].addr == addr || (list[i].bind && !strcmp(list[i].name, f[2]));     // the game has a copy of its own of some functions of Sony's
        }
        if (!known) {
            list[n++] = (ElfSymbol) {.name = f[2], .addr = addr, .size = (uint32_t) atoi(f[1]), .type = ELF_FUNC, .bind = 1, .section = 1};
        }
    }
    elf_names(&game.elf, list, n);
}

static void game_open(void)
{
    const char *path = game_exe();
    if (!elf_open(&game.elf, path)) {
        die("%s", elf_error);
    }
    game.funcs = hh_table("functions", &game.nfuncs);
    game.vars = hh_table("variables", &game.nvars);
    read_names();
    read_files();
    read_globals();
}

static const HhRow *game_function(const char *unit, const char *name)
{
    for (int i = 0; i < game.nfuncs; i++) {
        if (!strcmp(game.funcs[i].name, name) && (!unit || !strcmp(game.funcs[i].file, unit))) {
            return &game.funcs[i];
        }
    }
    return NULL;
}

static int is_inner(const char *file, const char *name, uint32_t addr)
{
    for (int i = 0; i < game.debug.ninner; i++) {
        const Inner *v = &game.debug.inner[i];
        if (v->addr == addr && !strcmp(v->file, file) && !strcmp(v->name, name)) {
            return 1;
        }
    }
    return 0;
}

// Bytes of the game's memory when it starts; zeros where the file has none. NULL outside it.
static const uint8_t *game_bytes(uint32_t addr, uint32_t size)
{
    static uint8_t zeros[32 << 20];                          // as large as the memory of the console, for the largest buffers
    const uint8_t *p = elf_at(&game.elf, addr, size);
    const ElfSection *s = p ? NULL : elf_section_at(&game.elf, addr);
    return p ? p : s && s->type == SEC_BSS && addr + size <= s->addr + s->size && size <= sizeof zeros ? zeros : NULL;
}

static const char *game_name(uint32_t addr)
{
    static char text[4][300];
    static int turn;
    char *out = text[turn++ & 3];
    const ElfSymbol *s = elf_symbol_at(&game.elf, addr);
    if (!s) {
        snprintf(out, sizeof text[0], "0x%X", addr);
    } else if (s->addr == addr) {
        return s->name;
    } else {
        snprintf(out, sizeof text[0], "%s+0x%X", s->name, addr - s->addr);
    }
    return out;
}

// ---------------------------------------------------------------- one compiled unit

typedef struct {
    uint32_t off;
    int type;
    const ElfSymbol *sym;
} Reloc;

typedef struct {
    const char *name;
    uint32_t size;
    int is_text;                                             // written with .ascii
    const char *func;                                        // the function a static is declared in, or NULL
} Datum;                                                     // a constant or variable in the compiler's output

enum { KIND_NONE, KIND_TEXT, KIND_FLOAT, KIND_INT };         // how to show contents

typedef struct {
    const char *unit;                                        // "ai/ai_cmn.c"
    // See tools/cc.sh. Only names are taken from `named`. Offsets come from `real`: when a static is reached through $gp
    // with an offset that isn't 0, the assembler writes that offset less the static's address into `named`.
    Elf real, named;
    int real_section[64];                                    // the section of `real` with the name of each one of `named`
    Debug debug;
    Reloc *rel[64];                                          // relocations of each section of `named`
    int nrel[64];
    Reloc *real_rel[64];                                     // and of the same section of `real`
    int real_nrel[64];
    Datum *data;
    int ndata;
    const ElfSection *text;
    uint32_t gp0;
    const char *trouble;
    struct Place {
        uint32_t base, offset;
    } *place;                                                // where .rodata starts in the original, by a reference: the lowest offset that says so
    int nplace;
} Unit;

static int by_offset(const void *a, const void *b)
{
    const Reloc *x = a, *y = b;
    return x->off < y->off ? -1 : x->off > y->off;
}

static const Datum *unit_datum(const Unit *u, const char *name)
{
    static const Datum none;
    for (int i = 0; i < u->ndata; i++) {
        if (!strcmp(u->data[i].name, name)) {
            return &u->data[i];
        }
    }
    return &none;
}

// GCC calls a static inside a function "name.7": the length of "name", or 0 when it isn't one.
static size_t inner_name(const char *name)
{
    const char *dot = strchr(name, '.');
    return dot && dot[1] && strspn(dot + 1, "0123456789") == strlen(dot + 1) ? (size_t) (dot - name) : 0;
}

// The original has the constant at `offset` of our .rodata at this address.
static void found_constant(const Unit *unit, uint32_t addr, uint32_t offset)
{
    Unit *u = (Unit *) unit;                                 // only a note about it
    for (int i = 0; i < u->nplace; i++) {
        if (u->place[i].base == addr - offset) {
            u->place[i].offset = offset < u->place[i].offset ? offset : u->place[i].offset;
            return;
        }
    }
    u->place = grow(u->place, u->nplace, sizeof *u->place);
    u->place[u->nplace++] = (struct Place) {addr - offset, offset};
}

static const Reloc *find_reloc(const Reloc *list, int n, uint32_t off)
{
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (list[mid].off < off) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo < n && list[lo].off == off ? &list[lo] : NULL;
}

static const Reloc *reloc_at(const Unit *u, int section, uint32_t off)
{
    return find_reloc(u->rel[section], u->nrel[section], off);
}

// `value` is what the real object has in the address field that relocation r of `named` is for. How far is that from r's
// symbol? 0 when the two objects don't say the same thing.
static int real_offset(const Unit *u, int section, const Reloc *r, int32_t value, int32_t *offset)
{
    const Reloc *q = find_reloc(u->real_rel[section], u->real_nrel[section], r->off);
    if (!q || q->type != r->type) {
        return 0;
    }
    if (q->sym->type != ELF_SECTION) {                       // the symbol itself. SN's assembler has the names of statics, too
        *offset = q->type == R_GPREL16 && !q->sym->bind && q->sym->section ? value + (int32_t) u->gp0 : value;
        return !strcmp(q->sym->name, r->sym->name);
    }
    if (!r->sym->section || r->sym->section >= 64 || u->real_section[r->sym->section] != q->sym->section) {
        return 0;
    }
    if (q->type == R_GPREL16 || q->type == R_LITERAL) {
        value += (int32_t) u->gp0;
    }
    *offset = (int32_t) (q->sym->addr + (uint32_t) value - r->sym->addr);        // both count from the start of the section
    return 1;
}

static Datum *add_datum(Unit *u, const char *name, size_t n, uint32_t size)
{
    u->data = grow(u->data, u->ndata, sizeof *u->data);
    u->data[u->ndata] = (Datum) {.name = copy(name, n), .size = size};
    return &u->data[u->ndata++];
}

// Sum the directives after each label of the compiler's output. It writes a function's statics just before the function.
static void read_data(Unit *u, char *text)
{
    int in_data = 0, before = 0, waiting = 0;
    Datum *at = NULL;
    for (char *line = text, *next; line && *line; line = next) {
        if ((next = strchr(line, '\n'))) {
            *next++ = 0;
        }
        char word[16] = "";
        int used = 0;
        if (sscanf(line, "\t.%15[a-z]%n", word, &used) == 1) {
            const char *rest = line + used + strspn(line + used, " \t");
            int section = !strcmp(word, "section");
            if (!strcmp(word, "previous")) {
                in_data = before;
                at = NULL;
            } else if (section || !strcmp(word, "data") || !strcmp(word, "rdata") || !strcmp(word, "sdata") || !strcmp(word, "text")) {
                before = in_data;
                const char *n = section ? rest + (rest[0] == '.') : word;
                n += n[0] == 's';
                in_data = !strncmp(n, "data", 4) || !strncmp(n, "rdata", 5) || !strncmp(n, "rodata", 6) || !strncmp(n, "bss", 3);
                at = NULL;
            } else if (!strcmp(word, "comm") || !strcmp(word, "lcomm")) {
                size_t n = strcspn(rest, ",");
                add_datum(u, rest, n, (uint32_t) atoi(rest + n + 1));
            } else if (!strcmp(word, "ent")) {
                for (; waiting < u->ndata; waiting++) {
                    if (inner_name(u->data[waiting].name)) {
                        u->data[waiting].func = copy(rest, strcspn(rest, " \t"));
                    }
                }
            } else if (at && (!strcmp(word, "ascii") || !strcmp(word, "asciz") || !strcmp(word, "string"))) {
                at->is_text = 1;
                at->size += strcmp(word, "ascii") != 0;
                for (const char *p = strchr(rest, '"') + 1, *end = strrchr(p, '"'); p < end; at->size++) {
                    if (*p != '\\') {
                        p++;
                    } else if (p[1] >= '0' && p[1] <= '7') {
                        p++;
                        for (int k = 0; k < 3 && *p >= '0' && *p <= '7'; k++) {
                            p++;
                        }
                    } else {
                        p += 2;
                    }
                }
            } else if (at && !strcmp(word, "space")) {
                at->size += (uint32_t) atoi(rest);
            } else if (at) {
                uint32_t each = !strcmp(word, "byte") ? 1 : !strcmp(word, "half") ? 2 : !strcmp(word, "word") || !strcmp(word, "float") ? 4
                    : !strcmp(word, "dword") || !strcmp(word, "double") ? 8 : !strcmp(word, "octa") ? 16 : 0, n = 1;
                for (const char *p = rest; *p && *p != '#'; p++) {
                    n += *p == ',';
                }
                at->size += each * n;
            }
        } else if (in_data && line[0] && !strchr(" \t#", line[0]) && strchr(line, ':')) {
            at = add_datum(u, line, (size_t) (strchr(line, ':') - line), 0);
        }
    }
}

static uint32_t reloc_mask(int type)
{
    return type == R_26 ? 0xFC000000 : 0xFFFF0000;
}

static Reloc *read_relocs(const Elf *e, int section, int *count)
{
    const ElfSection *r = &e->sections[section];
    int n = *count = (int) (r->size / 8);
    Reloc *list = xalloc((size_t) n * sizeof *list);
    for (int k = 0; k < n; k++) {
        const uint8_t *p = e->data + r->offset + 8 * k;
        list[k] = (Reloc) {get32(p), (int) (get32(p + 4) & 0xFF), &e->symbols[get32(p + 4) >> 8]};
    }
    qsort(list, (size_t) n, sizeof *list, by_offset);
    return list;
}

// SN's assembler reaches a variable of .sdata as "section + offset" even in the named assembly, and a switch table names the labels in it, where
// Sony's says ".text + offset". Give the first its name back, and the second its offset.
static void name_what_sn_does_not(Unit *u, int section)
{
    const ElfSection *real = u->real_section[section] ? &u->real.sections[u->real_section[section]] : NULL, *named = &u->named.sections[section];
    for (int k = 0; real && k < u->nrel[section]; k++) {
        Reloc *r = &u->rel[section][k];
        if (r->off + 4 > real->size) {
            continue;
        }
        if (r->type == R_GPREL16 && r->sym->type == ELF_SECTION) {
            uint32_t at = (uint32_t) (int16_t) get32(u->real.data + real->offset + r->off) + u->gp0;
            const ElfSymbol *best = NULL;
            for (int i = 0; i < u->named.nsymbols; i++) {
                const ElfSymbol *s = &u->named.symbols[i];
                if (s->name[0] && s->type != ELF_SECTION && s->section == r->sym->section && s->addr <= at && (!best || s->addr >= best->addr)) {
                    best = s;
                }
            }
            r->sym = best ? best : r->sym;
        } else if (r->type == R_32 && !strncmp(r->sym->name, "$L", 2) && isdigit((unsigned char) r->sym->name[2])) {
            for (int i = 0; i < u->named.nsymbols; i++) {
                const ElfSymbol *s = &u->named.symbols[i];
                if (s->type == ELF_SECTION && s->section == r->sym->section) {
                    r->sym = s;
                    memcpy((uint8_t *) u->named.data + named->offset + r->off, u->real.data + real->offset + r->off, 4);
                    break;
                }
            }
        }
    }
}

// The statics of an inline function are written where the compiler reads it, the function itself at the end of the file: read_data gave them to the function in between.
// When the original has no such static there and has one in a single other function of the file, it is that one's.
static void give_inline_statics(Unit *u)
{
    for (int i = 0; i < u->ndata; i++) {
        Datum *d = &u->data[i];
        size_t len = d->func ? inner_name(d->name) : 0;
        const Inner *other = NULL;
        int here = 0, others = 0;
        for (int k = 0; len && k < game.debug.ninner; k++) {
            const Inner *v = &game.debug.inner[k];
            if (!strcmp(v->file, u->unit) && !strncmp(v->name, d->name, len) && !v->name[len]) {
                here += !strcmp(v->func, d->func);
                others++;
                other = v;
            }
        }
        if (!here && others == 1) {
            d->func = other->func;
        }
    }
}

// Load what tools/cc.sh made of a file: UNIT.o, UNIT.sym.o and UNIT.s, one after the other behind a line with their sizes.
static Unit *unit_open(const char *unit, const char *path)
{
    Unit *u = xalloc(sizeof *u);
    u->unit = unit;
    size_t size;
    char *all = read_file(path, &size), *s;
    unsigned long n[3] = {0}, head = 0;
    if (!all || sscanf(all, "%lu %lu %lu %lu", &head, &n[0], &n[1], &n[2]) != 4 || head + n[0] + n[1] + n[2] != size) {
        die("%s is damaged: delete it", path);
    }
    if (!elf_read(&u->real, path, (uint8_t *) all + head, n[0]) || !elf_read(&u->named, path, (uint8_t *) all + head + n[0], n[1])) {
        die("%s", elf_error);
    }
    s = all + head + n[0] + n[1];
    read_data(u, s);
    give_inline_statics(u);
    debug_read(&u->real, &u->debug);
    const ElfSection *info = elf_section(&u->real, ".reginfo");
    u->gp0 = info ? get32(u->real.data + info->offset + 20) : 0;       // what $gp offsets into this file's own data count from
    for (int i = 0; i < u->named.nsections && i < 64; i++) {
        for (int k = 0; k < u->real.nsections; k++) {
            if (!strcmp(u->named.sections[i].name, u->real.sections[k].name)) {
                u->real_section[i] = k;
            }
        }
    }
    for (int i = 0; i < u->named.nsections && i < 64; i++) {
        if (u->named.sections[i].type == SEC_REL && u->named.sections[i].info < 64) {
            uint32_t to = u->named.sections[i].info;
            u->rel[to] = read_relocs(&u->named, i, &u->nrel[to]);
            u->real_rel[to] = u->real_section[i] ? read_relocs(&u->real, u->real_section[i], &u->real_nrel[to]) : NULL;
            name_what_sn_does_not(u, (int) to);
        }
    }
    u->text = elf_section(&u->named, ".text");
    const ElfSection *real = elf_section(&u->real, ".text");
    static const char *const data[] = {".data", ".sdata", ".rodata", ".lit4", ".lit8", ".sbss", ".bss"};
    for (int i = 0; i < 7; i++) {
        const ElfSection *a = elf_section(&u->named, data[i]), *b = elf_section(&u->real, data[i]);
        if ((a ? a->size : 0) != (b ? b->size : 0)) {
            u->trouble = "the named assembly has other data than the real one";
        }
    }

    for (int i = 0; i < u->real.nsymbols; i++) {
        const char *name = u->real.symbols[i].name;
        if (name[0] != '$' && inner_name(name) && !unit_datum(u, name)->func) {
            u->trouble = "can't tell which function a static variable belongs to";
        }
    }

    // Both assemblies must be the same code, or the names can't be trusted.
    int t = (int) (u->text - u->named.sections);
    const ElfSection *rr = elf_section(&u->real, ".rel.text");
    if (!real || real->size != u->text->size || (rr ? (int) (rr->size / 8) : 0) != u->nrel[t]) {
        u->trouble = "the named assembly differs from the real one";
    }
    for (int k = 0; !u->trouble && k < u->nrel[t]; k++) {
        const uint8_t *p = u->real.data + rr->offset + 8 * k;
        const Reloc *n = reloc_at(u, t, get32(p));
        if (!n || n->type != (int) (get32(p + 4) & 0xFF)) {
            u->trouble = "the named assembly has other relocations than the real one";
        }
    }
    for (uint32_t off = 0; !u->trouble && off < real->size; off += 4) {
        uint32_t a = get32(u->real.data + real->offset + off), b = get32(u->named.data + u->text->offset + off);
        const Reloc *n = a != b ? reloc_at(u, t, off) : NULL;
        if (a != b && (!n || ((a ^ b) & reloc_mask(n->type)))) {
            u->trouble = "the named assembly differs from the real one";
        }
    }
    return u;
}

// Is the name static in this unit?
static int unit_static(const Unit *u, const char *name)
{
    for (int i = 0; i < u->real.nsymbols; i++) {
        const ElfSymbol *s = &u->real.symbols[i];
        if (!s->bind && s->type <= ELF_FUNC && s->section && !strcmp(s->name, name)) {
            return 1;
        }
    }
    return 0;
}

// Where the original has what this unit calls `name`. func: the function that asks, for a static whose owner isn't known. 0 when it has no such thing.
static int retail_address(const Unit *u, const char *name, const char *func, uint32_t *addr)
{
    size_t n = inner_name(name);
    if (n) {
        const char *owner = unit_datum(u, name)->func;
        owner = owner ? owner : func;
        int before = 0;                                      // a function can have several of one name, in blocks of its own: count them
        for (int i = 0; owner && i < u->ndata; i++) {
            const Datum *d = &u->data[i];
            before += d->func && !strcmp(d->func, owner) && inner_name(d->name) == n && !strncmp(d->name, name, n) && atoi(d->name + n + 1) < atoi(name + n + 1);
        }
        for (int i = 0; owner && i < game.debug.ninner; i++) {
            const Inner *v = &game.debug.inner[i];
            if (!strncmp(v->name, name, n) && !v->name[n] && !strcmp(v->func, owner) && !strcmp(v->file, u->unit) && !before--) {
                *addr = v->addr;
                return 1;
            }
        }
        return 0;
    }
    const Global *global = find_global(name);
    int at_home = 0, inside = 0, written = 0;
    uint32_t here = 0;                                       // the original's static of this name in this file
    for (int k = 0; k < 2; k++) {
        const HhRow *t = k ? game.vars : game.funcs;
        for (int i = 0, count = k ? game.nvars : game.nfuncs; i < count; i++) {
            if (!strcmp(t[i].name, name) && !strcmp(t[i].file, u->unit)) {
                at_home = 1;
                written |= !k;
                if (t[i].is_static && !is_inner(u->unit, name, t[i].addr) && (!inside || k)) {
                    here = inside && k ? here : t[i].addr;
                    inside = 1;
                }
            }
        }
    }
    if (unit_static(u, name)) {                              // not the same thing as a global of another file
        *addr = inside ? here : global ? global->addr : 0;
        return inside || (global && at_home);
    }
    if (global) {                                            // never this file's static of the same name
        *addr = global->addr;
        return 1;
    }
    *addr = here;                                            // a static that is global here (DECLARE says so), or a static function that isn't written yet
    return inside && (written || elf_symbol(&u->named, name));
}

// ---------------------------------------------------------------- constants

// How to show a variable's contents, from its declaration.
static int kind_of(uint32_t addr)
{
    for (int i = 0; i < game.nvars; i++) {
        if (game.vars[i].addr == addr) {
            const char *d = game.vars[i].text, *c = strstr(d, "char ");
            return strchr(d, '*') ? KIND_NONE : strstr(d, "float ") || strstr(d, "RwReal ") ? KIND_FLOAT : c && strchr(c, '[') ? KIND_TEXT
                : strstr(d, "int ") || strstr(d, "RwInt32 ") || strstr(d, "BOOL ") || strstr(d, "long ") ? KIND_INT : KIND_NONE;
        }
    }
    return KIND_NONE;
}

static void show_bytes(const uint8_t *b, uint32_t size, int kind, char *out, size_t room)
{
    size_t at = 0;
    out[0] = 0;
    if (kind == KIND_TEXT) {
        while (size && !b[size - 1]) {
            size--;
        }
        char in[200], conv[700], *ip = in, *op = conv;
        size_t il = 0, ol = sizeof conv - 1;
        for (uint32_t i = 0; i < size && il < sizeof in - 2; i++) {
            if (b[i] < 32) {
                in[il++] = '\\';
                in[il++] = b[i] == '\n' ? 'n' : b[i] == '\t' ? 't' : b[i] == '\r' ? 'r' : b[i] == 27 ? 'e' : '?';
            } else {
                in[il++] = (char) b[i];
            }
        }
        iconv_t cd = iconv_open("UTF-8", "CP932");
        int ok = cd != (iconv_t) -1 && iconv(cd, &ip, &il, &op, &ol) != (size_t) -1;
        *op = 0;
        if (cd != (iconv_t) -1) {
            iconv_close(cd);
        }
        if (ok) {
            snprintf(out, room, "\"%s\"", conv);
            return;
        }
    } else if (kind != KIND_NONE && size >= 4) {
        for (uint32_t i = 0; i + 4 <= size && i < 32 && at + 20 < room; i += 4) {
            float f;
            memcpy(&f, b + i, 4);
            at += (size_t) (kind == KIND_FLOAT ? snprintf(out + at, room - at, "%s%.9g", i ? ", " : "", f)
                                               : snprintf(out + at, room - at, "%s%d", i ? ", " : "", (int) get32(b + i)));
        }
        return;
    } else if (size == 4) {
        snprintf(out, room, "0x%08x", get32(b));
        return;
    }
    for (uint32_t i = 0; i < size && i < 32 && at + 8 < room; i++) {
        at += (size_t) snprintf(out + at, room - at, "%s%02x", i && !(i & 3) ? " " : "", b[i]);
    }
}

static const uint8_t *unit_bytes(const Unit *u, int section)
{
    const ElfSection *s = &u->named.sections[section];
    return s->type == SEC_BSS ? NULL : u->named.data + s->offset;
}

static int nwaiting;                                         // how many names of the function that is being compared have no address yet
static char waiting[1000];                                   // the names

// Can this be the place of a name that has none? Not when something else stands there
static int is_free(uint32_t addr)
{
    const ElfSymbol *s = elf_symbol_at(&game.elf, addr);
    return !s || s->addr != addr || !strncmp(s->name, "func_", 5);
}

static int points_at(const Unit *u, const ElfSymbol *sym, int32_t addend, uint32_t have, const char *func, char *note, size_t room);

// `size` bytes of our section against the game's memory at `have`, following pointers.
static int same_bytes(const Unit *u, int section, uint32_t start, uint32_t size, uint32_t have, const char *func, int kind, char *note, size_t room)
{
    const ElfSection *in_real = &u->real.sections[u->real_section[section]];
    const uint8_t *all = unit_bytes(u, section), *theirs = game_bytes(have, size);
    uint32_t limit = u->named.sections[section].size;
    if (!theirs) {
        snprintf(note, room, "0x%X is not in the game", have);
        return 0;
    }
    int pointers = 0;
    for (uint32_t i = 0; i < size; i++) {
        const Reloc *r = i % 4 ? NULL : reloc_at(u, section, start + i);
        if (r) {
            pointers = 1;
            uint32_t word = get32(theirs + i);
            int32_t addend;
            char inside[400] = "";
            if (r->type != R_32 || !real_offset(u, section, r, (int32_t) get32(u->real.data + in_real->offset + start + i), &addend)) {
                snprintf(note, room, "entry %u of the table can't be checked", i / 4);
                return 0;
            }
            if (r->sym->type == ELF_SECTION && &u->named.sections[r->sym->section] == u->text) {     // a switch table
                const HhRow *f = func ? game_function(u->unit, func) : NULL;
                const ElfSymbol *mine = func ? elf_symbol(&u->real, func) : NULL;
                uint32_t to = r->sym->addr + (uint32_t) addend - (mine ? mine->addr : 0);
                if (!f || !mine || word - f->addr != to) {
                    snprintf(note, room, "switch entry %u goes to +%x, original to +%x", i / 4, to, word - (f ? f->addr : 0));
                    return 0;
                }
            } else if (!points_at(u, r->sym, addend, word, func, inside, sizeof inside)) {
                snprintf(note, room, strstr(inside, ", original has ") ? "entry %u is %s" : "entry %u is %s, original has %s", i / 4, inside, game_name(word));
                return 0;
            }
            i += 3;
        } else if ((all && start + i < limit ? all[start + i] : 0) != theirs[i]) {
            char a[300], b[300];
            uint8_t mine[128] = {0};
            uint32_t from = kind == KIND_TEXT ? 0 : i / 4 * 4, n = kind == KIND_TEXT ? size : size - from < 4 ? size - from : 4;
            n = n > sizeof mine ? sizeof mine : n;
            for (uint32_t k = 0; all && k < n && start + from + k < limit; k++) {
                mine[k] = all[start + from + k];
            }
            show_bytes(mine, n, kind, a, sizeof a);
            show_bytes(theirs + from, n, kind, b, sizeof b);
            if (pointers) {
                snprintf(note, room, "byte %u of the table differs", i);
            } else if (kind == KIND_TEXT) {
                snprintf(note, room, "%s, original has %s", a, b);
            } else {
                snprintf(note, room, "%s at byte %u, original has %s", a, from, b);
            }
            return 0;
        }
    }
    if (!pointers && all && start + size <= limit) {
        show_bytes(all + start, size, kind, note, room);
    } else {
        snprintf(note, room, "table");
    }
    return 1;
}

// A label inside a function's assembly, a symbol of .text without a type. Its address in the original follows from its place in our function and the original's address of that
// function, never from its name: a jump that leads to another place than the original's stays a difference, whatever the label is called.
// A label of data that an assembly body sets aside is found by its name, when the original has one of this name and the same bytes there. Sony's library and the game
// have the same function, and so the same label twice: then it is the one at `have`, or the first.
static int label_address(const Unit *u, const Elf *elf, const ElfSymbol *s, uint32_t have, uint32_t *addr)
{
    if (s->type != ELF_NOTYPE || !s->name[0] || strchr("$.", s->name[0]) || !s->section || s->section >= SHN_COMMON) {
        return 0;
    }
    if (!strcmp(elf->sections[s->section].name, ".data")) {
        uint32_t end = elf->sections[s->section].size;
        for (int i = 0; i < elf->nsymbols; i++) {
            const ElfSymbol *next = &elf->symbols[i];
            if (next->section == s->section && next->type != ELF_SECTION && next->addr > s->addr && next->addr < end) {
                end = next->addr;
            }
        }
        int found = 0;
        for (int i = 0; i < game.elf.nsymbols; i++) {
            uint32_t at = game.elf.symbols[i].addr;
            const uint8_t *theirs = end > s->addr && !strcmp(game.elf.symbols[i].name, s->name) ? game_bytes(at, end - s->addr) : NULL;
            if (theirs && !memcmp(theirs, elf->data + elf->sections[s->section].offset + s->addr, end - s->addr) && (!found || at == have || (*addr != have && at < *addr))) {
                *addr = at;
                found = 1;
            }
        }
        return found;
    }
    if (strcmp(elf->sections[s->section].name, ".text")) {
        return 0;
    }
    for (int i = 0; i < elf->nsymbols; i++) {
        const ElfSymbol *f = &elf->symbols[i];
        const HhRow *row = f->type == ELF_FUNC && f->section == s->section && f->addr <= s->addr && s->addr < f->addr + f->size ? game_function(u->unit, f->name) : NULL;
        if (row) {
            *addr = row->addr + (s->addr - f->addr);
            return 1;
        }
    }
    return 0;
}

// Does the game's address `have` stand for our symbol + addend?  `note` says what ours is.
static int points_at(const Unit *u, const ElfSymbol *sym, int32_t addend, uint32_t have, const char *func, char *note, size_t room)
{
    const char *section = sym->section && sym->section < SHN_COMMON ? u->named.sections[sym->section].name : "";
    if (sym->type == ELF_SECTION && (!strcmp(section, ".lit4") || !strcmp(section, ".lit8") || !strcmp(section, ".rodata"))) {
        // a float or double that the assembler set aside; the compiler's own constants have names here
        uint32_t n = !strcmp(section, ".lit4") ? 4 : 8, at = sym->addr + (uint32_t) addend;
        const uint8_t *a = at + n <= u->named.sections[sym->section].size ? unit_bytes(u, sym->section) + at : NULL, *b = game_bytes(have, n);
        double v[2] = {0, 0};
        for (int k = 0; k < 2; k++) {
            const uint8_t *p = k ? b : a;
            float f;
            if (p && n == 4) {
                memcpy(&f, p, 4);
                v[k] = f;
            } else if (p) {
                memcpy(&v[k], p, 8);
            }
        }
        int same = a && b && !memcmp(a, b, n);
        if (same && !strcmp(section, ".rodata")) {
            found_constant(u, have, at);
        }
        if (same) {
            snprintf(note, room, "%.*g", n == 4 ? 9 : 17, v[0]);
        } else {
            snprintf(note, room, "%.*g, original has %.*g", n == 4 ? 9 : 17, v[0], n == 4 ? 9 : 17, v[1]);
        }
        return same;
    }
    if (sym->type == ELF_SECTION || sym->name[0] == '$') {
        const Datum *d = unit_datum(u, sym->name);
        uint32_t size = d->size;
        if (!size || addend < 0 || (uint32_t) addend >= size) {
            snprintf(note, room, "%s%+d (outside any constant)", sym->name[0] ? sym->name : section, addend);
            return 0;
        }
        int same = same_bytes(u, sym->section, sym->addr, size, have - (uint32_t) addend, func, d->is_text ? KIND_TEXT : KIND_NONE, note, room);
        if (same && !strcmp(section, ".rodata")) {
            found_constant(u, have - (uint32_t) addend, sym->addr);
        }
        return same;
    }
    uint32_t a = 0;
    int known = label_address(u, &u->named, sym, have - (uint32_t) addend, &a) || retail_address(u, sym->name, func, &a);
    size_t n = inner_name(sym->name);
    int at = snprintf(note, room, "%.*s", n ? (int) n : 200, sym->name);
    if (addend) {
        at += snprintf(note + at, room - (size_t) at, addend < 0 ? "-0x%X" : "+0x%X", (unsigned) (addend < 0 ? -addend : addend));
    }
    if (!known) {
        int open = is_free(have - (uint32_t) addend);
        snprintf(note + at, room - (size_t) at, open ? " (no address yet; here 0x%X)" : " (no address is known)", (unsigned) (have - (uint32_t) addend));
        size_t len = strlen(waiting);
        if (open && !strstr(waiting, note)) {
            snprintf(waiting + len, sizeof waiting - len, "%s%s", len ? ", " : "", note);
        }
        nwaiting += open;
        return open;
    }
    if (a + (uint32_t) addend == have && !strcmp(section, ".rodata")) {
        found_constant(u, a, sym->addr);
    }
    return a + (uint32_t) addend == have;
}

// ---------------------------------------------------------------- one function

typedef struct {
    uint32_t want, ours;
    const Reloc *rel;                                        // of our instruction
    int high, low;                                           // the lui and the instruction that complete our address
    uint32_t have;                                           // the retail address, when rel is set and it could be read
    int same;
    char note[240];                                          // what our address is, and what the original's is
} Row;

typedef struct {
    const Unit *unit;
    const HhRow *retail;
    int is_copy;                                             // of a header's inline function, or a virtual table: the linker kept another file's
    const char *name;
    const uint32_t *want, *ours;                             // instructions
    int nwant, nours;
    uint32_t start;                                          // of ours, in .text
    Row *rows;                                               // the straight comparison: max(nwant, nours) of them
    int same;                                                // the verdict
    int wrong;                                               // rows that differ
    char statics[600];                                       // what is wrong with the static variables declared inside
    const char *waits;                                       // the names without an address that it uses, or NULL
} Pair;

static int32_t sext16(uint32_t w)
{
    return (int16_t) w;
}

// Does the instruction write this register? A call leaves only $s0 to $s8, $gp and $sp as they were.
static int writes_register(uint32_t w, int reg)
{
    int op = (int) (w >> 26), function = (int) (w & 63), rt = (int) (w >> 16 & 31), rd = (int) (w >> 11 & 31);
    if (op == 3 || (op == 0 && function == 9)) {             // jal, jalr
        return !(reg >= 16 && reg <= 23) && reg != 28 && reg != 29 && reg != 30;
    }
    if (op == 0 || op == 28) {                               // jr, syscall, break, sync, mthi and mtlo have no result
        return rd == reg && !(op == 0 && (function == 8 || (function >= 12 && function <= 15) || function == 17 || function == 19));
    }
    int loads = (op >= 32 && op <= 39) || op == 26 || op == 27 || op == 30 || op == 55;
    int from_unit = op >= 16 && op <= 18 && (w >> 21 & 31) <= 2;
    return ((op >= 8 && op <= 15) || op == 24 || op == 25 || loads || from_unit) && rt == reg;
}

// The instructions that can follow number k, at most two: behind the one in a jump's delay slot also the one where the jump goes.
static int where_next(const uint32_t *code, int k, int next[2])
{
    uint32_t jump = k ? code[k - 1] : 0, op = jump >> 26;
    if ((op == 0 && (jump & 63) == 8) || op == 2) {          // jr: back to the caller, or a switch; j: too far for a branch
        return 0;
    }
    if (!is_branch(jump)) {
        next[0] = k + 1;
        return 1;
    }
    int always = ((op == 4 || op == 20) && !(jump >> 16 & 1023)) || jump >> 16 == 0x401;                      // b
    int likely = (op >= 20 && op <= 23) || ((op == 1 || op == 17) && (jump >> 17 & 1));                       // beql: its delay slot belongs to the jump alone
    next[0] = k + sext16(jump);
    next[1] = k + 1;
    return always || likely ? 1 : 2;
}

// The upper half h gives itself to each low half that it can reach: those of its symbol whose register still has its value when the code gets there, also after a `move` or with
// an index added. Returns the first of them, or -1.
static int follow_half(const Unit *u, uint32_t start, const uint32_t *code, int n, int h, int *upper)
{
    int t = (int) (u->text - u->named.sections), first = -1, ntodo = 0, next[2];
    const Reloc *r = reloc_at(u, t, start + 4 * (uint32_t) h);
    uint32_t *seen = calloc((size_t) n, sizeof *seen);
    struct { int k; uint32_t regs; } *todo = malloc(((size_t) n * 64 + 2) * sizeof *todo);                    // each visit adds a register to one of n places, and two places to go to
    for (int i = where_next(code, h, next); i-- > 0;) {
        todo[ntodo].k = next[i];
        todo[ntodo++].regs = 1u << (code[h] >> 16 & 31);
    }
    while (ntodo) {
        int k = todo[--ntodo].k;
        uint32_t regs = todo[ntodo].regs, left = 0;
        if (k < 0 || k >= n || !(regs & ~seen[k])) {
            continue;
        }
        regs = seen[k] |= regs;
        uint32_t w = code[k], from = regs >> (w >> 21 & 31) & 1;
        const Reloc *q = reloc_at(u, t, start + 4 * (uint32_t) k);
        if (q && q->type == R_LO16 && q->sym == r->sym && from) {
            upper[k] = h;
            first = first < 0 || k < first ? k : first;
        }
        for (int reg = 1; reg < 32; reg++) {
            left |= (regs >> reg & 1) && !writes_register(w, reg) ? 1u << reg : 0;
        }
        if (w >> 26 == 0 && ((w & 0x7FF) == 0x21 || (w & 0x7FF) == 0x2D) && (from || (regs >> (w >> 16 & 31) & 1))) {         // addu, daddu; `move` is one of them
            left |= 1u << (w >> 11 & 31);
        }
        for (int i = left ? where_next(code, k, next) : 0; i-- > 0;) {
            todo[ntodo].k = next[i];
            todo[ntodo++].regs = left;
        }
    }
    free(seen);
    free(todo);
    return first;
}

// The upper half that the register of the low half i has when one reads the code backwards, whatever the jumps do, or -1: for a place that only a switch leads to.
static int upper_half(const Unit *u, uint32_t start, const uint32_t *code, int i)
{
    int t = (int) (u->text - u->named.sections);
    uint32_t reg = code[i] >> 21 & 31;
    const Reloc *r = reloc_at(u, t, start + 4 * (uint32_t) i);
    for (int k = i - 1; k >= 0; k--) {
        const Reloc *q = reloc_at(u, t, start + 4 * (uint32_t) k);
        if (q && q->type == R_HI16 && q->sym == r->sym && (code[k] >> 16 & 31) == reg) {
            return k;
        }
        if ((code[k] & 0xFC1FFFFF) == (reg << 11 | 0x2D) && (code[k] >> 21 & 31)) {              // move reg,other
            reg = code[k] >> 21 & 31;
        } else if (writes_register(code[k], (int) reg)) {
            return -1;
        }
    }
    return -1;
}

// Find, for each of our instructions with a relocation, the two halves of its address.
static void pair_halves(const Unit *u, uint32_t start, int n, int (*half)[2])
{
    int t = (int) (u->text - u->named.sections);
    const uint32_t *code = (const uint32_t *) (const void *) (u->real.data + elf_section(&u->real, ".text")->offset + start);
    for (int i = 0; i < n; i++) {
        half[i][0] = half[i][1] = -1;
    }
    int *upper = malloc(((size_t) n + 1) * sizeof *upper);
    for (int i = 0; i < n; i++) {
        upper[i] = -1;
    }
    for (int i = 0; i < n; i++) {                            // one upper half may serve several low ones, and several upper ones a low one
        const Reloc *r = reloc_at(u, t, start + 4 * (uint32_t) i);
        int low = r && r->type == R_HI16 ? follow_half(u, start, code, n, i, upper) : -1;
        if (low >= 0) {
            half[i][0] = i;
            half[i][1] = low;
        }
    }
    for (int i = 0; i < n; i++) {
        const Reloc *r = reloc_at(u, t, start + 4 * (uint32_t) i);
        if (!r) {
            continue;
        }
        if (r->type == R_LO16 && upper[i] < 0) {
            upper[i] = upper_half(u, start, code, i);
        }
        if (r->type == R_LO16 && upper[i] >= 0) {
            half[i][0] = upper[i];
            half[i][1] = i;
        } else if (r->type == R_LO16) {                      // the way through the code doesn't say it (behind a switch, for example)
            int last = -1, own = -1;                         // two addresses in one symbol: the register tells which half is ours
            for (int h = i - 1; h >= 0 && own < 0; h--) {
                const Reloc *q = reloc_at(u, t, start + 4 * (uint32_t) h);
                if (q && q->type == R_HI16 && q->sym == r->sym) {
                    last = last < 0 ? h : last;
                    if ((code[h] >> 16 & 31) == (code[i] >> 21 & 31) && half[h][1] < 0) {
                        own = h;
                    }
                }
            }
            half[i][1] = i;
            half[i][0] = own >= 0 ? own : last;
            if (half[i][0] >= 0 && half[half[i][0]][1] < 0) {
                half[half[i][0]][0] = half[i][0];
                half[half[i][0]][1] = i;
            }
        } else if (r->type != R_HI16) {
            half[i][0] = half[i][1] = i;
        }
    }
    free(upper);
    for (int h = 0; h < n; h++) {                            // one that nothing is known to read: the next low half of its symbol
        const Reloc *q = reloc_at(u, t, start + 4 * (uint32_t) h);
        for (int i = h + 1; q && q->type == R_HI16 && half[h][1] < 0 && i < n; i++) {
            const Reloc *r = reloc_at(u, t, start + 4 * (uint32_t) i);
            if (r && r->type == R_LO16 && r->sym == q->sym) {
                half[h][0] = h;
                half[h][1] = i;
            }
        }
    }
    for (int h = 1; h < n; h++) {                            // one behind a jump back: its low half is where the jump goes
        const Reloc *q = reloc_at(u, t, start + 4 * (uint32_t) h);
        if (!q || q->type != R_HI16 || half[h][1] >= 0 || !is_branch(code[h - 1])) {
            continue;
        }
        for (int i = h + sext16(code[h - 1]); i >= 0 && i < h && half[h][1] < 0; i++) {
            const Reloc *r = reloc_at(u, t, start + 4 * (uint32_t) i);
            if (r && r->type == R_LO16 && r->sym == q->sym) {
                half[h][0] = h;
                half[h][1] = i;
                if (half[i][0] < 0 && (code[h] >> 16 & 31) == (code[i] >> 21 & 31)) {
                    half[i][0] = h;                          // the loop is entered at its end: no other high half comes before
                }
            }
        }
    }
}

// Does our instruction i, which has relocation r, mean the same address as the original's?
// want_hi/want_lo are the original's words that correspond to the halves.
static int same_address(const Unit *u, const Reloc *r, uint32_t base, int i, uint32_t w, uint32_t o, const uint32_t *want_half, const uint32_t *our_half,
                        const char *func, uint32_t *have, char *note, size_t room)
{
    int32_t addend;
    if ((w ^ o) & reloc_mask(r->type)) {
        return 0;
    }
    switch (r->type) {
    case R_26:
        *have = ((base + 4 * (uint32_t) i) & 0xF0000000) | (w & 0x3FFFFFF) << 2;
        addend = (int32_t) ((o & 0x3FFFFFF) << 2);
        break;
    case R_GPREL16:
    case R_LITERAL:
        *have = game.elf.gp + (uint32_t) sext16(w);
        addend = sext16(o);
        break;
    case R_HI16:
    case R_LO16:
        if (!want_half || !our_half) {
            snprintf(note, room, "an address that can't be checked");
            return 0;
        }
        *have = (want_half[0] << 16) + (uint32_t) sext16(want_half[1]);
        addend = (int32_t) ((our_half[0] << 16) + (uint32_t) sext16(our_half[1]));
        break;
    default:
        snprintf(note, room, "relocation type %d", r->type);
        return 0;
    }
    if (!real_offset(u, (int) (u->text - u->named.sections), r, addend, &addend)) {
        snprintf(note, room, "an address that can't be checked");
        return 0;
    }
    if (points_at(u, r->sym, addend, *have, func, note, room)) {
        return 1;
    }
    if (!strstr(note, ", original ")) {
        size_t n = strlen(note);
        const char *theirs = game_name(*have);
        snprintf(note + n, room - n, ", original has %s%s", theirs, strcmp(note, theirs) ? "" : " at another place, of another file, or static in this one and not defined yet");
    }
    return 0;
}

// What is wrong with the size or contents of a variable this unit defines. 1 when something is, and says so in `note`.
static int wrong_static(const Unit *u, const char *name, char *note, size_t room)
{
    const ElfSymbol *s = elf_symbol(&u->real, name), *here = elf_symbol(&u->named, name);
    uint32_t a = 0, theirs = 0, mine = s->size ? s->size : unit_datum(u, name)->size;
    if (!retail_address(u, name, NULL, &a)) {
        return 0;                                            // nothing is known about it
    }
    for (int k = 0; k < game.nvars; k++) {                   // `int x[] = { };`: what stands at its address is the next variable
        if (!game.vars[k].size && !strcmp(game.vars[k].name, name) && !strcmp(game.vars[k].file, u->unit)) {
            snprintf(note, room, "has %u bytes, and the original's is empty", mine);
            return mine != 0;
        }
    }
    for (int k = 0; k < game.elf.nsymbols; k++) {
        const ElfSymbol *q = &game.elf.symbols[k];
        if (q->addr == a && q->section && (q->type == ELF_OBJECT || q->type == ELF_FUNC) && q->size > theirs) {
            theirs = q->size;
        }
    }
    for (int k = 0; !theirs && k < game.nvars; k++) {        // the symbol table has no size for some statics
        theirs = game.vars[k].addr == a ? game.vars[k].size : 0;
    }
    if (mine && theirs && mine != theirs) {
        snprintf(note, room, "has %u bytes, original has %u", mine, theirs);
        return 1;
    }
    uint32_t size = theirs ? theirs : mine;
    if (s->section >= SHN_COMMON || u->real.sections[s->section].type == SEC_BSS) {
        const uint8_t *b = game_bytes(a, size);
        int any = size && !b;
        for (uint32_t k = 0; b && k < size; k++) {
            any |= b[k];
        }
        snprintf(note, room, "has initial values in the original");
        return any;
    }
    int n = snprintf(note, room, "initial value: ");
    return !same_bytes(u, here->section, here->addr, size, a, unit_datum(u, name)->func, kind_of(a), note + n, room - (size_t) n);
}

// The function that constructs a file's objects has the name of the first thing in the file, so it can have another one while something is missing
static const char *starter(const Unit *u, const char *name)
{
    const char *found = NULL;
    int n = 0;
    for (int i = 0; !strncmp(name, "_GLOBAL_$", 9) && i < game.nfuncs; i++) {
        if (!strncmp(game.funcs[i].name, name, 11) && !strcmp(game.funcs[i].file, u->unit)) {
            found = game.funcs[i].name;
            n++;
        }
    }
    return n == 1 ? found : name;
}

static Pair *compare(const Unit *u, const ElfSymbol *f)
{
    Pair *p = xalloc(sizeof *p);
    p->unit = u;
    p->name = f->name;
    p->retail = game_function(u->unit, starter(u, f->name));
    p->start = f->addr;
    p->nours = (int) (f->size / 4);
    p->ours = (const uint32_t *) (const void *) (u->real.data + elf_section(&u->real, ".text")->offset + f->addr);
    if (!p->retail) {
        p->is_copy = f->bind == 2;
        return p;
    }
    nwaiting = 0;
    waiting[0] = 0;
    p->nwant = (int) (p->retail->size / 4);
    p->want = (const uint32_t *) (const void *) elf_at(&game.elf, p->retail->addr, p->retail->size);
    if (!p->want) {
        die("%s is not in the game's code", f->name);
    }
    int t = (int) (u->text - u->named.sections), n = p->nwant > p->nours ? p->nwant : p->nours;
    int (*half)[2] = xalloc((size_t) p->nours * sizeof *half + 8);
    pair_halves(u, p->start, p->nours, half);
    p->rows = xalloc((size_t) n * sizeof *p->rows);
    for (int i = 0; i < n; i++) {
        Row *r = &p->rows[i];
        if (i >= p->nwant || i >= p->nours) {
            p->wrong++;
            continue;
        }
        uint32_t w = r->want = p->want[i], o = r->ours = p->ours[i];
        r->rel = reloc_at(u, t, p->start + 4 * (uint32_t) i);
        r->high = half[i][0];
        r->low = half[i][1];
        if (!r->rel) {
            r->same = w == o;
        } else {
            int whole = r->high >= 0 && r->low >= 0 && r->high < p->nwant && r->low < p->nwant;
            uint32_t wh[2], oh[2];
            if (whole) {
                wh[0] = p->want[r->high], wh[1] = p->want[r->low];
                oh[0] = p->ours[r->high], oh[1] = p->ours[r->low];
            }
            r->same = same_address(u, r->rel, p->retail->addr, i, w, o, whole ? wh : NULL, whole ? oh : NULL, p->name, &r->have, r->note, sizeof r->note);
        }
        p->wrong += !r->same;
    }
    for (int i = 0; i < u->ndata; i++) {
        char note[500];
        const Datum *d = &u->data[i];
        size_t at = strlen(p->statics);
        if (d->func && !strcmp(d->func, p->name) && wrong_static(u, d->name, note, sizeof note)) {
            snprintf(p->statics + at, sizeof p->statics - at, "  static %.*s: %s\n", (int) inner_name(d->name), d->name, note);
            p->wrong++;
        }
    }
    for (int i = 0; i < game.debug.ninner; i++) {            // the ones the original has and ours doesn't
        const Inner *v = &game.debug.inner[i];
        int have = strcmp(v->func, p->name) || strcmp(v->file, u->unit);
        for (int k = 0; k < u->ndata && !have; k++) {
            const Datum *d = &u->data[k];
            size_t len = d->func && !strcmp(d->func, p->name) ? inner_name(d->name) : 0;
            have = len && !strncmp(d->name, v->name, len) && !v->name[len];
        }
        if (!have) {
            size_t at = strlen(p->statics);
            snprintf(p->statics + at, sizeof p->statics - at, "  static %s: the sister declares it in this function\n", v->name);
        }
    }
    p->same = !p->wrong && p->nwant == p->nours && !u->trouble;
    if (nwaiting) {
        p->waits = strdup(waiting);
    }
    free(half);
    return p;
}

#endif
