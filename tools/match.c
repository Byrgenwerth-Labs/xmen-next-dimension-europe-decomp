// match.c -- compile what changed and compare it with the retail game: the quick loop while writing a function
//
//   match NAME...        the function's verdict and, when it differs, what differs, statement by statement
//   match -a NAME        every instruction, not only the statements that differ
//   match FILE.cpp...    one line for each function in those files
//   match                every file, and the score
//
// NAME is the mangled name (Update__7VarLinkv), the readable one (VarLink::Update) or a method's name alone (Update). When it is the name of several
// functions, match lists them.
//
// Below a MATCH come notes on how the original was written, from its line records. They never change the verdict.
//   structure: another form of source: a `for`, an early return, a value in a declaration. One line each, with the fitting form
//   layout: statements that share a line in the original. The project's layout is free, so there is nothing to do
//
// Behind the functions of a whole file come lines about its variables and constants.
//   ABSENT, CONSTANTS: as in compare.py; they count like a function that differs
//   DECLARE: wrong size, contents or linkage; compare.py has these lines too, and there as here they change no verdict
//   VALUE: only one of the two versions gives the variable an initial value, and `= 0` counts as one
//   ORDER: the original defines it in another place: between other functions, or before or behind another variable
//
//   -l       every file: the functions with a note on structure, and those that don't match. Without it a whole run
//            lists every function and only counts the notes
//   -s DIR   the source folder (default: src, or HH_SRC)        -j N   files compiled at once (default 6, or HH_JOBS)
//
// Objects are kept in build/match, named after the contents of everything they were made from, so an outdated one can't be used.

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <time.h>

#include "match_values.h"
#include "match_constants.h"

enum { CACHE_MAX = 300, EXTENSION = sizeof GAME_SOURCE - 1 };

// ---------------------------------------------------------------- sources and objects

typedef struct {
    char *name;                                              // "XMen3/SOURCE/Gamecode/AI.cpp"
    const char *spelled, *flags;                             // its name on the original's disk, and the compiler's options
    char *text;                                              // as the compiler gets it
    size_t size;
    char *object;                                            // the file with what became of it
    int stale, failed;
} Source;

static Source *sources;
static int nsources;
static char *source_dir;
static char *cc_script, *toolchain;
static char *headers[64], *header_text[64];
static size_t header_size[64];
static int nheaders;

// One string out of config/toolchain.json.
static const char *setting(const char *key)
{
    char want[64];
    snprintf(want, sizeof want, "\"%s\"", key);
    char *p = strstr(toolchain, want), *end;
    if (!p || !(p = strchr(p + strlen(want), '"')) || !(end = strchr(++p, '"'))) {
        return "";
    }
    return copy(p, (size_t) (end - p));
}

// The game's texts are ASCII, and so is src/. Line ends as the compiler gets them.
static char *recode(const char *name, char *text, size_t *size)
{
    size_t out = 0;
    int line = 1;
    for (size_t i = 0; i < *size; i++) {
        line += text[i] == '\n';
        if (text[i] & 0x80) {
            die("%s:%d: a character that isn't ASCII", name, line);
        }
        if (text[i] != '\r' || text[i + 1] != '\n') {
            text[out++] = text[i];
        }
    }
    text[out] = 0;
    *size = out;
    return text;
}

typedef struct {
    uint64_t a, b;
} Hash;

static void hash(Hash *h, const void *data, size_t n)
{
    const uint8_t *p = data;
    for (size_t i = 0; i < n; i++) {
        h->a = (h->a ^ p[i]) * 0x100000001B3ull;
        h->b = (h->b + p[i] + 1) * 0x9E3779B97F4A7C15ull;
        h->b ^= h->b >> 29;
    }
}

static void hash_text(Hash *h, const char *name, const char *text, size_t n)
{
    hash(h, name, strlen(name) + 1);
    hash(h, &n, sizeof n);
    hash(h, text, n);
}

static int by_name(const void *a, const void *b)
{
    return strcmp(*(char *const *) a, *(char *const *) b);
}

static int by_source(const void *a, const void *b)
{
    return strcmp(((const Source *) a)->name, ((const Source *) b)->name);
}

// Collect the files below a folder whose name ends in `end`.
static void walk(const char *top, const char *sub, const char *end, char ***list, int *n)
{
    char path[4300], name[4300];
    snprintf(path, sizeof path, "%s%s%s", top, sub[0] ? "/" : "", sub);
    DIR *d = opendir(path);
    for (struct dirent *e; d && (e = readdir(d));) {
        size_t len = strlen(e->d_name);
        if (e->d_name[0] == '.') {
            continue;
        }
        snprintf(name, sizeof name, "%s%s%s", sub, sub[0] ? "/" : "", e->d_name);
        if (e->d_type == DT_DIR) {
            walk(top, name, end, list, n);
        } else if (len > strlen(end) && !strcasecmp(e->d_name + len - strlen(end), end)) {
            *list = grow(*list, *n, sizeof **list);
            (*list)[(*n)++] = strdup(name);
        }
    }
    if (d) {
        closedir(d);
    }
}

static void add_headers(Hash *h, const char *folder, const char *as, int ours)
{
    char **list = NULL, path[8700];
    int n = 0;
    walk(folder, "", ".h", &list, &n);
    walk(folder, "", ".inl", &list, &n);
    if (n) {
        qsort(list, (size_t) n, sizeof *list, by_name);
    }
    for (int i = 0; i < n; i++) {
        size_t size;
        snprintf(path, sizeof path, "%s/%s", folder, list[i]);
        char *t = read_file(path, &size), *name = xalloc(strlen(as) + strlen(list[i]) + 2);
        if (!t || nheaders == 64) {
            die("can't use %s", path);
        }
        sprintf(name, "%s/%s", as, list[i]);
        headers[nheaders] = name;
        header_text[nheaders] = ours ? recode(name, t, &size) : t;
        header_size[nheaders] = size;
        hash_text(h, name, header_text[nheaders], size);
        nheaders++;
    }
}

static const char *const part[] = {"o", "sym.o", "s"};        // what is kept of each source

static const char *cache_dir(void)
{
    static const char *dir;
    if (!dir) {
        mkdir(hh_path("build"), 0755);
        dir = hh_path("build/match");
        mkdir(dir, 0755);
    }
    return dir;
}

// The compiler's options for a file: config/files.csv says which ones are optimised.
static const char *flags_of(const FileRow *row)
{
    const char *all = setting("cflags"), *at = strstr(all, "-O2");
    if (!row || row->optimised || !at) {
        return all;
    }
    char *out = copy(all, strlen(all));
    memcpy(out + (at - all), "-O0", 3);
    return out;
}

// Read the sources that are wanted (all when there is no list) and find out which have no object yet.
static void sources_open(char **unit, int nunit)
{
    size_t n;
    char path[8700], key[40];
    cc_script = read_file(hh_shared("tools/cc.sh"), &n);
    toolchain = read_file(hh_path("config/toolchain.json"), NULL);
    if (!cc_script || !toolchain) {
        die("can't read tools/cc.sh and config/toolchain.json in %s", hh_root());
    }
    const char *folder = getenv("HH_COMPILERS");
    Hash common = {0xCBF29CE484222325ull, 1};
    hash_text(&common, "cc.sh", cc_script, n);
    hash_text(&common, "toolchain", toolchain, strlen(toolchain));
    hash_text(&common, "compilers", folder ? folder : "", folder ? strlen(folder) : 0);
    add_headers(&common, getenv("HH_INCLUDE") ? getenv("HH_INCLUDE") : hh_path("include"), "include", 0);      // another folder: to try out a changed structure
    add_headers(&common, source_dir, "src", 1);
    if (!unit) {
        nunit = 0;
        walk(source_dir, "", GAME_SOURCE, &unit, &nunit);
        if (!nunit) {
            die("no %s files in %s", GAME_SOURCE, source_dir);
        }
    }
    sources = xalloc((size_t) (nunit + 1) * sizeof *sources);
    for (int i = 0; i < nunit; i++) {
        Source *s = &sources[nsources++];
        s->name = unit[i];
        snprintf(path, sizeof path, "%s/%s", source_dir, unit[i]);
        s->text = read_file(path, &s->size);
        if (!s->text) {
            die("there is no %s", path);
        }
        s->text = recode(s->name, s->text, &s->size);
        const FileRow *row = file_row(s->name);
        snprintf(path, sizeof path, "C:/Projects/%s", s->name);
        s->spelled = row ? row->spelled : strdup(path);
        s->flags = flags_of(row);
        Hash h = common;
        hash_text(&h, s->name, s->text, s->size);
        hash_text(&h, s->spelled, s->flags, strlen(s->flags));
        snprintf(key, sizeof key, "%016llx%016llx", (unsigned long long) h.a, (unsigned long long) h.b);
        snprintf(path, sizeof path, "%s/%s", cache_dir(), key);
        s->object = strdup(path);
        s->stale = access(path, R_OK) != 0;
        if (!s->stale) {
            utimensat(AT_FDCWD, s->object, NULL, 0);         // so that the clean-up keeps what is in use
        }
    }
    qsort(sources, (size_t) nsources, sizeof *sources, by_source);
}

// What this run made in its temporary folder, so that it can remove just that.
static char **made;
static int nmade;

static void note_made(const char *path)
{
    made = grow(made, nmade, sizeof *made);
    made[nmade++] = strdup(path);
}

static void remove_made(void)
{
    while (nmade) {                                          // the last one first, so a folder is empty when its turn comes
        const char *path = made[--nmade];
        struct stat st;
        if (!lstat(path, &st)) {
            if (S_ISDIR(st.st_mode) ? rmdir(path) : unlink(path)) {
                fprintf(stderr, "can't remove %s: %s\n", path, strerror(errno));
            }
        }
    }
}

static void make_dirs(char *path)
{
    for (char *p = path + 1; (p = strchr(p, '/')); p++) {
        *p = 0;
        if (!mkdir(path, 0755)) {
            note_made(path);
        }
        *p = '/';
    }
}

static void write_file(const char *path, const char *text, size_t n)
{
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(text, 1, n, f) != n || fclose(f)) {
        die("can't write %s: %s", path, strerror(errno));
    }
    note_made(path);
}

typedef struct {
    time_t at;
    char *path;
} Old;

static int by_age(const void *a, const void *b)
{
    const Old *x = a, *y = b;
    return x->at < y->at ? 1 : x->at > y->at ? -1 : 0;
}

// Keep the cache at a reasonable size: drop what was used longest ago, unless someone may still be reading it.
static void cache_trim(void)
{
    Old *old = NULL;
    int n = 0;
    char path[4600];
    DIR *d = opendir(cache_dir());
    for (struct dirent *e; d && (e = readdir(d));) {
        struct stat st;
        snprintf(path, sizeof path, "%s/%s", cache_dir(), e->d_name);
        if (strlen(e->d_name) == 32 && strspn(e->d_name, "0123456789abcdef") == 32 && !stat(path, &st)) {
            old = grow(old, n, sizeof *old);
            old[n++] = (Old) {st.st_mtime, strdup(path)};
        }
    }
    if (d) {
        closedir(d);
    }
    if (n > CACHE_MAX) {
        qsort(old, (size_t) n, sizeof *old, by_age);
        for (int i = CACHE_MAX / 2; i < n; i++) {
            if (time(NULL) - old[i].at > 600) {
                unlink(old[i].path);
            }
        }
    }
}

// tools/build.py keeps WSL running for a while after its last run. Using this program counts, too.
static void keep_warm(void)
{
    char path[64];
    snprintf(path, sizeof path, "/tmp/hh-warm-%u", (unsigned) getuid());
    utimensat(AT_FDCWD, path, NULL, 0);
}

// Keep the objects of one source: a line with the sizes, then the parts, each at a multiple of 16.
static void keep_objects(const Source *s, const char *stem)
{
    char path[8700], *text[3];
    size_t size[3], full[3];
    for (int k = 0; k < 3; k++) {
        snprintf(path, sizeof path, "%s.%s", stem, part[k]);
        if (!(text[k] = read_file(path, &size[k]))) {
            die("can't read %s", path);
        }
        full[k] = k < 2 ? (size[k] + 15) / 16 * 16 : size[k];
    }
    snprintf(path, sizeof path, "%s.%d", s->object, (int) getpid());
    FILE *f = fopen(path, "wb");
    static const char zeros[16];
    int ok = f && fprintf(f, "64 %-15zu %-15zu %-15zu", full[0], full[1], full[2]) == 50 && fwrite(zeros, 1, 14, f) == 14;
    for (int k = 0; k < 3 && ok; k++) {
        ok = fwrite(text[k], 1, size[k], f) == size[k] && fwrite(zeros, 1, full[k] - size[k], f) == full[k] - size[k];
        free(text[k]);
    }
    if (!f || fclose(f) || !ok || rename(path, s->object)) {
        die("can't write %s: %s", path, strerror(errno));
    }
}

// Compile every stale source. Prints the compiler's messages; a source that fails is marked.
static void build(int jobs)
{
    int n = 0, status = 0;
    char tmp[4300], path[8700], stem[8000];
    for (int i = 0; i < nsources; i++) {
        n += sources[i].stale;
    }
    if (!n) {
        return;
    }
    strcpy(tmp, "/dev/shm/hh.XXXXXX");                       // as build.py: on a Windows disk each compile takes several times as long
    if (!mkdtemp(tmp)) {
        die("can't make a folder in /dev/shm");
    }
    note_made(tmp);
    for (int i = 0; i < nheaders; i++) {
        snprintf(path, sizeof path, "%s/%s", tmp, headers[i]);
        make_dirs(path);
        write_file(path, header_text[i], header_size[i]);
    }
    char *list = NULL;
    size_t listed = 0;
    FILE *units = open_memstream(&list, &listed);
    for (int i = 0; units && i < nsources; i++) {
        if (sources[i].stale) {
            fprintf(units, "%s%c%s%c%s%c", sources[i].name, 0, sources[i].spelled, 0, sources[i].flags, 0);
            snprintf(path, sizeof path, "%s/src/%s", tmp, sources[i].name);
            make_dirs(path);
            write_file(path, sources[i].text, sources[i].size);
        }
    }
    if (!units || fclose(units)) {
        die("out of memory");
    }
    snprintf(path, sizeof path, "%s/units", tmp);
    write_file(path, list, listed);

    char *script = NULL;
    size_t length = 0;
    FILE *run = open_memstream(&script, &length);
    const char *folder = getenv("HH_COMPILERS");
    static const char *const settings[] = {"cc", "as", "cpp", "cflags", "asflags"};       // as in build.py
    fprintf(run, "%s\ncompilers=%s\n", cc_script, folder ? folder : setting("compilers"));
    for (size_t i = 0; i < sizeof settings / sizeof *settings; i++) {
        fprintf(run, "%s='%s'\n", settings[i], setting(settings[i]));
    }
    fprintf(run, "hh_setup || exit 2\ncd '%s/src' && hh_links || exit 2\nxargs -0 -P %d -n 3 bash -c 'hh_compile \"$1\" \"$2\" \"$3\"' _ < ../units\nexit 0\n", tmp, jobs);
    fclose(run);
    snprintf(path, sizeof path, "%s/run.sh", tmp);
    write_file(path, script, length);
    static const char *const links[] = {"C:", "C:/Projects", "Headers", "ps2", "Ps2", "paradox", "tools", "PS2/Renderer/TEXTURE"};       // what hh_links makes
    for (size_t i = 0; i < sizeof links / sizeof *links; i++) {
        snprintf(stem, sizeof stem, "%s/src/%s", tmp, links[i]);
        note_made(stem);
    }
    static const char *const twice[] = {"PS2/renderer", "PS2/renderer/character", "PS2/Renderer/character"}, character[] = "src/PS2/Renderer/Character/";
    for (size_t i = 0; i < sizeof twice / sizeof *twice; i++) {
        snprintf(stem, sizeof stem, "%s/src/%s", tmp, twice[i]);
        note_made(stem);
        for (int k = 0; i && k < nheaders; k++) {
            if (!strncmp(headers[k], character, sizeof character - 1)) {
                snprintf(stem, sizeof stem, "%s/src/%s/%s", tmp, twice[i], headers[k] + sizeof character - 1);
                note_made(stem);
            }
        }
    }
    pid_t pid = fork();
    if (!pid) {
        execlp("bash", "bash", path, (char *) NULL);
        _exit(127);
    }
    waitpid(pid, &status, 0);
    for (int i = 0; i < nsources; i++) {
        Source *s = &sources[i];
        if (!s->stale) {
            continue;
        }
        static const char *const ends[] = {"o", "sym.o", "s", "log", "ok", "full.s", "full.s.i", "full.s.i.raw", "sym.s"};
        snprintf(stem, sizeof stem, "%s/src/%.*s", tmp, (int) (strlen(s->name) - EXTENSION), s->name);
        for (size_t k = 0; k < sizeof ends / sizeof *ends; k++) {
            snprintf(path, sizeof path, "%s.%s", stem, ends[k]);
            if (!access(path, F_OK)) {
                note_made(path);
            }
        }
        if (status) {
            continue;
        }
        snprintf(path, sizeof path, "%s.log", stem);
        char *log = read_file(path, NULL);
        if (log && log[0]) {
            fputs(log, stdout);
        }
        snprintf(path, sizeof path, "%s.ok", stem);
        if (access(path, F_OK)) {
            s->failed = 1;
            printf("%s does not compile\n", s->name);
        } else {
            keep_objects(s, stem);
        }
    }
    remove_made();
    if (status) {
        exit(2);
    }
    cache_trim();
}

// ---------------------------------------------------------------- the view

enum { SAME, MISSING, EXTRA, OPCODE, REGISTER, STACK, MEMBER, NUMBER, ADDRESS, BRANCH, KINDS };

static const char *const kind_name[KINDS] = {
    "same", "missing from yours", "only in yours", "other instruction", "other register", "other stack slot",
    "other member offset", "other number", "other address or constant", "branch goes elsewhere"
};

typedef struct {
    int want, ours;                                          // instruction numbers, -1 for none
    int kind;
    char left[96], right[96], note[400];
} Step;

typedef struct {
    int size;                                                // of the stack frame
    const Local *local[256];
    int nlocal;
} Frame;

typedef struct {
    const Pair *p;
    Frame fw, fo;
    uint32_t *addr;                                          // the address each original instruction refers to, or 0
    int (*half)[2];
    int *of_want, *of_ours;                                  // the aligned instruction on the other side, or -1
    uint32_t *kw, *ko;                                       // the instructions without what moves when other code changes
    Step *steps;
    int nsteps;
    int count[KINDS];
} View;

static Frame read_frame(const Debug *d, const char *func, const uint32_t *code, int n)
{
    Frame f = {0};
    for (int i = 0; i < n && i < 4 && !f.size; i++) {
        f.size = code[i] >> 16 == 0x27BD ? -sext16(code[i]) : 0;
    }
    for (int i = 0; i < d->nlocals; i++) {
        if (!strcmp(d->locals[i].func, func) && f.nlocal < 256) {
            f.local[f.nlocal++] = &d->locals[i];
        }
    }
    return f;
}

// The text of an instruction with its operand filled in.
static void show(uint32_t w, int i, const Frame *f, const char *address, char *out, size_t room)
{
    char raw[96], operand[80];
    dis(w, raw, sizeof raw);
    char *at = strchr(raw, '@');
    if (!at) {
        snprintf(out, room, "%s", raw);
        return;
    }
    snprintf(operand, sizeof operand, "%d", sext16(w));
    if (address && address[0]) {
        snprintf(operand, sizeof operand, "%.28s%s", address, strlen(address) > 28 ? "~" : "");
    } else if (is_branch(w)) {
        snprintf(operand, sizeof operand, "%x", 4 * (i + 1 + sext16(w)));
    } else if ((is_memory(w) || OP(w) == OP_ADDIU) && (RS(w) == REG_FP || RS(w) == REG_SP) && RT(w) != RS(w)) {
        for (int k = 0; k < f->nlocal; k++) {
            if (f->local[k]->offset + f->size == sext16(w)) {
                snprintf(operand, sizeof operand, "%s", f->local[k]->name);
            }
        }
    } else if (OP(w) == OP_LUI) {
        float v;
        uint32_t bits = w << 16;
        memcpy(&v, &bits, 4);
        snprintf(operand, sizeof operand, RT(w) == 1 ? "0x%x (%g)" : "0x%x", w & 0xFFFF, v);
    } else if (OP(w) >= 12 && OP(w) <= 14) {
        snprintf(operand, sizeof operand, "0x%x", w & 0xFFFF);
    }
    snprintf(out, room, "%.*s%s%s", (int) (at - raw), raw, operand, at + 1);
}

// The retail address each original instruction refers to, or 0. A lui is an address when what uses its register says so.
static uint32_t *read_addresses(const uint32_t *code, int n, uint32_t base)
{
    uint32_t *a = xalloc((size_t) n * sizeof *a + 4), high[32] = {0};
    int from[32];
    memset(from, -1, sizeof from);
    for (int i = 0; i < n; i++) {
        uint32_t w = code[i], rs = RS(w);
        int uses = is_memory(w) || OP(w) == OP_ADDIU;
        if (OP(w) == OP_JAL || OP(w) == OP_J) {
            a[i] = ((base + 4 * (uint32_t) i) & 0xF0000000) | (w & 0x3FFFFFF) << 2;
        } else if (OP(w) == OP_LUI) {
            high[RT(w)] = w << 16;
            from[RT(w)] = i;
            continue;
        } else if (uses && rs == REG_GP) {
            a[i] = game.elf.gp + (uint32_t) sext16(w);
        } else if (uses && rs && from[rs] >= 0) {
            uint32_t to = high[rs] + (uint32_t) sext16(w);
            if (elf_section_at(&game.elf, to)) {
                a[i] = a[from[rs]] = to;
            }
        }
        // whatever else this writes no longer holds the upper half
        int store = OP(w) >= 40 || OP(w) == 31 || OP(w) == 17 || is_branch(w);
        uint32_t rd = OP(w) == 0 ? RD(w) : store || OP(w) == 49 ? 0 : RT(w);
        if (OP(w) == 55) {
            rd = RT(w);                                      // ld is above the stores
        }
        from[rd] = -1;
    }
    return a;
}

static uint32_t bare(uint32_t w, int address)
{
    if (is_branch(w)) {
        return w & 0xFFFF0000;
    }
    return !address ? w : OP(w) == OP_JAL || OP(w) == OP_J ? w & 0xFC000000 : w & 0xFFFF0000;
}

typedef struct {
    uint32_t bare, name;                                     // name: a number for the instruction's name, 0 for a nop
    int memory;
} Shape;

static Shape *shapes(const uint32_t *bares, int n)
{
    Shape *s = xalloc((size_t) (n + 1) * sizeof *s);
    for (int i = 0; i < n; i++) {
        const char *name = bares[i] ? dis_name(bares[i]) : "";
        s[i] = (Shape) {bares[i], 0, bares[i] ? is_memory(bares[i]) : 0};
        for (; name && *name; name++) {
            s[i].name = s[i].name * 31 + (uint8_t) *name;
        }
    }
    return s;
}

static inline int closeness(const Shape *a, const Shape *b)
{
    if (a->bare == b->bare) {
        return 6;
    }
    if (!a->name || a->name != b->name) {
        return OP(a->bare) == OP(b->bare) && a->memory ? 1 : -4;
    }
    return a->memory && RS(a->bare) != RS(b->bare) ? 1 : 3;
}

// Line the two bodies up: the pairing with the highest total closeness, where leaving one out costs 1.
static void align(View *v)
{
    int n = v->p->nwant, m = v->p->nours, head = 0, tail = 0;
    memset(v->of_want, -1, (size_t) n * sizeof(int));
    memset(v->of_ours, -1, (size_t) m * sizeof(int));
    while (head < n && head < m && v->kw[head] == v->ko[head]) {
        v->of_want[head] = v->of_ours[head] = head;
        head++;
    }
    while (tail < n - head && tail < m - head && v->kw[n - 1 - tail] == v->ko[m - 1 - tail]) {
        tail++;
        v->of_want[n - tail] = m - tail;
        v->of_ours[m - tail] = n - tail;
    }
    int a = n - head - tail, b = m - head - tail;
    size_t wide = (size_t) b + 1;
    if (!a || !b) {
        return;
    }
    Shape *sw = shapes(v->kw + head, a), *so = shapes(v->ko + head, b);
    int32_t *row = xalloc(wide * sizeof *row);
    uint8_t *way = xalloc(((size_t) a + 1) * wide);          // 0: pair them, 1: skip one of the original's, 2: one of ours
    for (int j = 1; j <= b; j++) {
        row[j] = -j;
        way[j] = 2;
    }
    for (int i = 1; i <= a; i++) {
        int32_t corner = row[0];
        row[0] = -i;
        way[(size_t) i * wide] = 1;
        for (int j = 1; j <= b; j++) {
            int32_t best = corner + closeness(&sw[i - 1], &so[j - 1]), up = row[j] - 1, left = row[j - 1] - 1;
            uint8_t w = 0;
            corner = row[j];
            if (up > best) {
                best = up;
                w = 1;
            }
            if (left > best) {
                best = left;
                w = 2;
            }
            row[j] = best;
            way[(size_t) i * wide + (size_t) j] = w;
        }
    }
    for (int i = a, j = b; i || j;) {
        uint8_t w = way[(size_t) i * wide + (size_t) j];
        if (!w) {
            v->of_want[head + i - 1] = head + j - 1;
            v->of_ours[head + j - 1] = head + i - 1;
        }
        i -= w != 2;
        j -= w != 1;
    }
    free(row);
    free(way);
    free(sw);
    free(so);
}

static int classify(uint32_t w, uint32_t o)
{
    if (w == o) {
        return SAME;
    }
    const char *x = dis_name(w), *y = dis_name(o);
    if (!x || !y || strcmp(x, y)) {
        return OPCODE;
    }
    if (OP(w) == 0 || OP(w) == 17 || (w ^ o) & 0xFFFF0000) {
        return OP(w) == 0 && !((w ^ o) & ~(31u << 6)) ? NUMBER : REGISTER;
    }
    if ((is_memory(w) || OP(w) == OP_ADDIU) && (RS(w) == REG_FP || RS(w) == REG_SP)) {
        return STACK;
    }
    return is_memory(w) ? MEMBER : NUMBER;
}

// Fill in one step: how the two instructions compare, and their text.
static void fill_step(View *v, Step *s)
{
    const Pair *p = v->p;
    int i = s->want, j = s->ours, t = (int) (p->unit->text - p->unit->named.sections);
    const Reloc *r = j >= 0 ? reloc_at(p->unit, t, p->start + 4 * (uint32_t) j) : NULL;
    char mine[400] = "";
    if (i < 0 || j < 0) {
        s->kind = i < 0 ? EXTRA : MISSING;
        if (r) {
            snprintf(mine, sizeof mine, "%s", r->sym->type == ELF_SECTION || r->sym->name[0] == '$' ? "constant" : r->sym->name);
        }
    } else {
        uint32_t w = p->want[i], o = p->ours[j];
        s->kind = !r && w == o && !is_branch(w) ? SAME : classify(v->kw[i], v->ko[j]);
        if (r) {
            uint32_t have = 0, wh[2], oh[2];
            int h = v->half[j][0], l = v->half[j][1], a = h >= 0 ? v->of_ours[h] : -1, b = l >= 0 ? v->of_ours[l] : -1;
            int whole = a >= 0 && b >= 0;
            if (whole) {
                wh[0] = p->want[a], wh[1] = p->want[b];
                oh[0] = p->ours[h], oh[1] = p->ours[l];
            }
            int same = same_address(p->unit, r, p->retail->addr, i, w, o, whole ? wh : NULL, whole ? oh : NULL, p->name, &have, mine, sizeof mine);
            if (same) {
                s->kind = SAME;                              // also where the original's half came through a copied register
            } else if (s->kind == SAME) {
                s->kind = ADDRESS;
                snprintf(s->note, sizeof s->note, "yours is %s", mine);
            }
            char *cut = strstr(mine, ", original ");
            if (cut) {
                *cut = 0;
            }
            if (!strncmp(mine, "switch entry", 12) || !strncmp(mine, "entry", 5) || !strncmp(mine, "byte", 4)) {
                snprintf(mine, sizeof mine, "a table");
            }
        } else if (is_branch(w) && is_branch(o) && s->kind == SAME) {
            int to = i + 1 + sext16(w), ot = j + 1 + sext16(o);
            // going to a place that has a counterpart, or to the same distance past the last one that has
            while (to > 0 && to < p->nwant && ot > 0 && v->of_want[to] < 0) {
                to--;
                ot--;
            }
            s->kind = to >= 0 && to < p->nwant && v->of_want[to] == ot ? SAME : BRANCH;
        } else if (s->kind == SAME && w != o) {
            s->kind = ADDRESS;
            snprintf(s->note, sizeof s->note, "yours is a plain number, original has %s", game_name(v->addr[i]));
        }
    }
    if (i >= 0) {
        show(p->want[i], i, &v->fw, s->kind == SAME && mine[0] ? mine : v->addr[i] ? game_name(v->addr[i]) : NULL, s->left, sizeof s->left);
    }
    if (j >= 0) {
        show(p->ours[j], j, &v->fo, r ? mine : NULL, s->right, sizeof s->right);
    }
}

static View *view(const Pair *p)
{
    View *v = xalloc(sizeof *v);
    size_t n = (size_t) p->nwant + 1, m = (size_t) p->nours + 1;
    int t = (int) (p->unit->text - p->unit->named.sections);
    v->p = p;
    v->fw = read_frame(&game.debug, p->name, p->want, p->nwant);
    v->fo = read_frame(&p->unit->debug, p->name, p->ours, p->nours);
    v->addr = read_addresses(p->want, p->nwant, p->retail->addr);
    v->half = xalloc(m * sizeof *v->half);
    pair_halves(p->unit, p->start, p->nours, v->half);
    v->kw = xalloc(n * 4);
    v->ko = xalloc(m * 4);
    v->of_want = xalloc(n * sizeof(int));
    v->of_ours = xalloc(m * sizeof(int));
    for (int i = 0; i < p->nwant; i++) {
        v->kw[i] = bare(p->want[i], v->addr[i] != 0);
    }
    for (int i = 0; i < p->nours; i++) {
        v->ko[i] = bare(p->ours[i], reloc_at(p->unit, t, p->start + 4 * (uint32_t) i) != NULL);
    }
    align(v);
    v->steps = xalloc((n + m) * sizeof *v->steps);
    for (int i = 0, j = 0; i < p->nwant || j < p->nours;) {
        Step *s = &v->steps[v->nsteps++];
        int pair = i < p->nwant && j < p->nours && v->of_want[i] == j;
        int left = pair || (i < p->nwant && v->of_want[i] < 0);
        s->want = left ? i++ : -1;
        s->ours = pair || !left ? j++ : -1;
        fill_step(v, s);
        v->count[s->kind]++;
    }
    return v;
}

// Line n of a text, 1-based, without its indentation.
static const char *text_line(const char *text, int n, int *len)
{
    for (; text && n > 1; n--) {
        text = strchr(text, '\n');
        text = text ? text + 1 : NULL;
    }
    if (!text || n < 1) {
        *len = 0;
        return "";
    }
    text += strspn(text, " \t");
    *len = (int) strcspn(text, "\r\n");
    return text;
}

static void show_locals(const View *v)
{
    int same = v->fw.size == v->fo.size && v->fw.nlocal == v->fo.nlocal;
    for (int i = 0; same && i < v->fw.nlocal; i++) {
        same = !strcmp(v->fw.local[i]->name, v->fo.local[i]->name) && v->fw.local[i]->offset == v->fo.local[i]->offset;
    }
    if (same) {
        return;
    }
    printf("  stack frame: original %d bytes, yours %d. Parameters and locals, with their place in it:\n", v->fw.size, v->fo.size);
    for (int side = 0; side < 2; side++) {
        const Frame *f = side ? &v->fo : &v->fw;
        printf("    %s", side ? "yours:   " : "original:");
        for (int i = 0; i < f->nlocal; i++) {
            printf(" %s@%d", f->local[i]->name, f->local[i]->offset + f->size);
        }
        putchar('\n');
    }
}

static int near_a_difference(const View *v, int k, int from, int to)
{
    for (int q = k - 3; q <= k + 3; q++) {
        if (q >= from && q < to && v->steps[q].kind != SAME) {
            return 1;
        }
    }
    return 0;
}

static void show_difference(const View *v, int all)
{
    const Pair *p = v->p;
    char path[8700];
    int shown = 0, hidden = 0;
    snprintf(path, sizeof path, "%s/%s", source_dir, p->unit->unit);
    const char *text = read_file(path, NULL);
    printf("  %d instructions, original %d", p->nours, p->nwant);
    for (int k = 1, any = 0; k < KINDS; k++) {
        if (v->count[k]) {
            printf("%s%d %s", any++ ? ", " : ": ", v->count[k], kind_name[k]);
        }
    }
    printf("\n%s", p->statics);
    show_locals(v);
    for (int i = 0, end; i < v->nsteps; i = end) {
        // one statement: the instructions that one of our source lines gave
        int line = -1, wrong = 0, theirs = 0;
        const char *header = NULL, *in = NULL;               // header: the inline function's file, when the line is one of its
        for (end = i; end < v->nsteps; end++) {
            const Step *s = &v->steps[end];
            int l = s->ours >= 0 ? debug_line_in(&p->unit->debug, p->start + 4 * (uint32_t) s->ours, p->start, &in) : line;
            if (line >= 0 && (l != line || (in != header && (!in || !header || strcmp(in, header))))) {
                break;
            }
            line = l;
            header = in;
            wrong += s->kind != SAME;
            if (!theirs && s->want >= 0) {
                theirs = debug_line(&game.debug, p->retail->addr + 4 * (uint32_t) s->want, p->retail->addr);
            }
        }
        if (!all && (!wrong || shown >= 60)) {
            hidden += wrong;
            continue;
        }
        int len, skipped = 0;
        const char *base = header ? strrchr(header, '/') : NULL, *where = text, *unit = strrchr(p->unit->unit, '/');
        base = base ? base + 1 : header;
        for (int k = 0; header && k < nheaders; k++) {
            const char *name = strrchr(headers[k], '/') ? strrchr(headers[k], '/') + 1 : headers[k];
            where = !strcasecmp(name, base) ? header_text[k] : where == text ? "" : where;
        }
        const char *source = text_line(where, line, &len);
        printf("\n  %s%s:%d  %.*s    ", header ? "in " : "", header ? base : unit ? unit + 1 : p->unit->unit, line, len, source);
        printf(theirs ? "(original line %d)\n" : "(only in yours)\n", theirs);
        for (int k = i; k < end; k++) {
            const Step *s = &v->steps[k];
            char l[16] = "", r[16] = "";
            if (!all && end - i > 14 && !near_a_difference(v, k, i, end)) {
                if (!skipped++) {
                    printf("        ...\n");
                }
                continue;
            }
            skipped = 0;
            if (s->want >= 0) {
                snprintf(l, sizeof l, "%x", 4 * s->want);
            }
            if (s->ours >= 0) {
                snprintf(r, sizeof r, "%x", 4 * s->ours);
            }
            printf("%c %5s  %-40.40s %c %5s  %-40.40s %s\n", s->kind == SAME ? ' ' : '*', l, s->left,
                   s->kind == MISSING ? '<' : s->kind == EXTRA ? '>' : '|', r, s->right, s->kind > EXTRA ? kind_name[s->kind] : "");
            if (s->note[0] && (k + 1 == end || strcmp(s->note, s[1].note))) {        // once for a lui and its partner
                printf("%9s%s\n", "", s->note);
            }
            shown++;
        }
    }
    if (hidden) {
        printf("\n  ... and %d more differences further on (-a shows everything)\n", hidden);
    }
}

static const char *const note_name[] = {"structure", "prototype", "layout"};

// How the original was written, as far as its line records tell. Counts the notes of each kind. NULL: its source wasn't found.
static const Lines *read_notes(const Pair *p, const Source *file, int count[3])
{
    const char *text[65] = {file->text};
    for (int i = 0; i < nheaders; i++) {                     // where an inline function may be
        text[i + 1] = header_text[i];
    }
    if (facts.unit != p->unit) {                             // what the file's other functions tell about its calls
        facts.unit = p->unit;
        facts.nwith = facts.nwithout = 0;
        int marks = 0;
        for (int i = 0; i < p->unit->real.nsymbols; i++) {
            const ElfSymbol *f = &p->unit->real.symbols[i];
            const HhRow *r = f->type == ELF_FUNC && f->section ? game_function(p->unit->unit, f->name) : NULL;
            marks |= r && has_marks(r->addr);
        }
        for (int turn = 0; turn < 2 && marks; turn++) {
            for (int i = 0; i < p->unit->real.nsymbols; i++) {
                const ElfSymbol *f = &p->unit->real.symbols[i];
                const HhRow *r = f->type == ELF_FUNC && f->section ? game_function(p->unit->unit, f->name) : NULL;
                const Pair *q = r && (!turn || has_marks(r->addr)) ? compare(p->unit, f) : NULL;
                if (q && q->same) {
                    check_lines(q, text, nheaders + 1);
                }
            }
        }
    }
    const Lines *l = check_lines(p, text, nheaders + 1);
    count[0] = l ? l->nfound[STRUCTURE] : 0;
    count[1] = l ? l->nfound[PROTOTYPE] : 0;
    count[2] = l ? l->layout : 0;
    return l;
}

// kinds: how many of them to show, in the order of note_name
static void show_notes(const Lines *l, int kinds)
{
    if (!l) {
        printf("  its source wasn't found, so its lines weren't compared\n");
        return;
    }
    for (int i = 0; i < l->nfound[STRUCTURE] + (kinds > 1 ? l->nfound[PROTOTYPE] : 0); i++) {
        printf("    %s: line %d (original %d): %s\n", note_name[l->found[i].kind], l->found[i].line, l->found[i].theirs, l->found[i].text);
    }
    if (kinds > 2 && l->layout) {
        printf("    layout: %d statement%s share%s a line with the one before in the original, on its line", l->layout, l->layout > 1 ? "s" : "", l->layout > 1 ? "" : "s");
        for (int k = 0; k < l->nlayout && k < 4; k++) {
            printf("%s %d", k ? "," : "", l->layout_line[k]);
        }
        printf(l->nlayout > 4 ? "...\n" : "\n");
    }
}

// ---------------------------------------------------------------- declarations

static int declare(const Unit *u, const char *name, const char *text)
{
    printf("  DECLARE %-20s %s: %s\n", u->unit, name, text);
    return 1;
}

// Report what is wrong with what a file declares outside its functions.
static int check_declarations(const Unit *u)
{
    int wrong = 0;
    char note[700];
    const ElfSection *text = elf_section(&u->real, ".text");
    for (int i = 0; i < u->real.nsymbols; i++) {
        const ElfSymbol *s = &u->real.symbols[i];
        if (!s->name[0] || strchr("$.", s->name[0]) || s->type == ELF_SECTION || !s->section || unit_datum(u, s->name)->func || !strcmp(s->name, "gcc2_compiled.")
            || !strcmp(s->name, "__gnu_compiled_c") || !strcmp(s->name, "__gnu_compiled_cplusplus")) {
            continue;
        }
        uint32_t a = 0;
        if (label_address(u, &u->real, s, 0, &a)) {             // this program has no names for the labels of its assembly
            continue;
        }
        int known = retail_address(u, s->name, NULL, &a), placed = s->section < SHN_COMMON, code = placed && &u->real.sections[s->section] == text;
        const Global *g = find_global(s->name);
        if (known && placed && !strcmp(u->real.sections[s->section].name, ".rodata")) {        // a const table. No function of its own file has to refer to it
            found_constant(u, a, s->addr);
        }
        if (known && (g && g->addr == a) != (s->bind != 0)) {
            wrong += declare(u, s->name, s->bind ? "is static in the original" : "is not static in the original");
        }
        if (!known || (s->type != ELF_FUNC && !code)) {
            if (wrong_static(u, s->name, note, sizeof note)) {
                wrong += declare(u, s->name, note);
            }
            int home = 0, listed = 0;
            for (int t = 0; t < 2; t++) {
                const HhRow *row = t ? game.funcs : game.vars;
                for (int k = 0, count = t ? game.nfuncs : game.nvars; k < count && !home; k++) {
                    int named = !strcmp(row[k].name, s->name);
                    listed |= named;
                    home = named && !strcmp(row[k].file, u->unit);
                }
            }
            if (known && listed && !home && s->bind != 2) {
                wrong += declare(u, s->name, "is defined in another file in the original");
            }
        }
    }
    return wrong;
}

// ---------------------------------------------------------------- main

static const char *thousands(uint32_t n)
{
    static char text[2][24];
    static int turn;
    char *out = text[turn++ & 1];
    if (n >= 1000000) {
        snprintf(out, 24, "%u,%03u,%03u", n / 1000000, n / 1000 % 1000, n % 1000);
    } else {
        snprintf(out, 24, n >= 1000 ? "%u,%03u" : "%.0u%u", n / 1000, n % 1000);
    }
    return out;
}

// Add the files that hold a function called `name`, and put its mangled name in *name. 0 when there is none, more than one, or none written yet.
static int find_files(const char **name, char **units, int *nunits)
{
    static int row[4096];
    char path[8700];
    int n = find_functions(game.funcs, game.nfuncs, *name, row, 4096), found = 0;
    if (n > 1 && !same_name(game.funcs, row, n)) {
        list_choices(stdout, game.funcs, row, n, *name);
        return 0;
    }
    for (int k = 0; k < n; k++) {
        const HhRow *f = &game.funcs[row[k]];
        *name = f->name;
        snprintf(path, sizeof path, "%s/%s", source_dir, f->file);
        if (access(path, R_OK)) {
            continue;
        }
        found = 1;
        int have = 0;
        for (int q = 0; q < *nunits; q++) {
            have |= !strcmp(units[q], f->file);
        }
        if (!have) {
            units[(*nunits)++] = (char *) f->file;
        }
    }
    if (!found) {
        printf("%s: %s\n", *name, n ? "its file isn't written yet" : "not one of the game's functions");
    }
    return found;
}

// The file that an argument names: its name under src/, or the last part of it when only one file ends that way.
static char *find_unit(char *arg)
{
    char path[8700];
    int found = -1, n = 0;
    for (char *p = arg; *p; p++) {
        *p = *p == '\\' ? '/' : *p;
    }
    arg += strncmp(arg, "src/", 4) ? 0 : 4;
    snprintf(path, sizeof path, "%s/%s", source_dir, arg);
    for (int i = 0; access(path, F_OK) && i < game.nfiles; i++) {
        size_t a = strlen(game.files[i].file), b = strlen(arg);
        if (a > b && game.files[i].file[a - b - 1] == '/' && !strcmp(game.files[i].file + a - b, arg)) {
            found = i;
            n++;
        }
    }
    if (n > 1) {
        die("%s is the name of %d files: give the folder, too", arg, n);
    }
    return found < 0 ? arg : (char *) game.files[found].file;
}

// Does the function match with a form that isn't decided yet (config/proposed.csv)? An entry for a file or a variable has its functions behind "Needed by:"
static int is_proposed(const char *unit, const char *name)
{
    static struct { const char *function, *form, *evidence; } *list;
    static int n = -1;
    if (n < 0) {
        char *text = read_file(hh_path("config/proposed.csv"), NULL), *field[4];
        n = 0;
        if (text && csv_next(&text, field, 4) > 0) {
            while (csv_next(&text, field, 4) == 4) {
                list = grow(list, n, sizeof *list);
                list[n].function = field[0];
                list[n].form = field[1];
                list[n++].evidence = field[3];
            }
        }
    }
    const char *plain = NULL;
    for (int i = 0; i < game.nfuncs && !plain; i++) {
        plain = !strcmp(game.funcs[i].name, name) ? plain_name(&game.funcs[i]) : NULL;
    }
    for (int i = 0; i < n; i++) {
        int header = !strcmp(list[i].form, "header");
        if (!header && strcmp(list[i].form, "volatile")) {
            if (!strcmp(list[i].function, name) || (plain && !strcmp(list[i].function, plain))) {
                return 1;
            }
            continue;
        }
        const char *p = header && strcmp(list[i].function, unit) ? NULL : strstr(list[i].evidence, "Needed by: ");
        for (p = p ? p + 11 : NULL; p && *p;) {
            size_t len = strcspn(p, ",");
            size_t cut = len && p[len - 1] == '.' && !p[len] ? len - 1 : len;
            if ((strlen(name) == cut && !strncmp(p, name, cut)) || (plain && strlen(plain) == cut && !strncmp(p, plain, cut))) {
                return 1;
            }
            p += len + strspn(p + len, ", ");
        }
    }
    return 0;
}

// func_00106E98__Fi for a function that config/functions.csv has as func_00106E98, because nobody has entered its parameters yet: the same one
static const char *table_name(const char *name)
{
    int bare = 0;
    if (strncmp(name, "func_", 5) || strlen(name) < 15 || strncmp(name + 13, "__", 2)) {
        return name;
    }
    for (int i = 0; i < game.nfuncs; i++) {
        if (!strcmp(game.funcs[i].name, name)) {
            return name;
        }
        bare |= strlen(game.funcs[i].name) == 13 && !strncmp(game.funcs[i].name, name, 13);
    }
    return bare ? strndup(name, 13) : name;
}

// Is the function assembly from the first to the last instruction (config/original_asm.csv)? Such a one is counted apart
static int is_assembly(const char *name)
{
    static const char **list;
    static int n = -1;
    if (n < 0) {
        char *text = read_file(hh_path("config/original_asm.csv"), NULL), *field[4];
        int column = -1, count = 0;
        n = 0;
        while (text && (count = csv_next(&text, field, 4)) > 0) {
            for (int i = 0; column < 0 && i < count; i++) {
                column = !strcmp(field[i], "name") ? i : column;
            }
            if (column >= 0 && column < count) {
                list = grow(list, n, sizeof *list);
                list[n++] = field[column];
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (!strcmp(list[i], name)) {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char **argv)
{
    int all = 0, list = 0, jobs = getenv("HH_JOBS") ? atoi(getenv("HH_JOBS")) : 6, nnames = 0, nunits = 0, missing = 0;
    const char **names = xalloc((size_t) argc * sizeof *names);
    char **units = xalloc((size_t) (256 * argc + 64) * sizeof *units);
    const char *dir = getenv("HH_SRC");
    for (int i = 1; i < argc; i++) {
        size_t n = strlen(argv[i]);
        if (!strcmp(argv[i], "-a")) {
            all = 1;
        } else if (!strcmp(argv[i], "-l") || !strcmp(argv[i], "-ll")) {
            list = (int) strlen(argv[i]) - 1;
        } else if (!strcmp(argv[i], "-s") && i + 1 < argc) {
            dir = argv[++i];
        } else if (!strcmp(argv[i], "-j") && i + 1 < argc) {
            jobs = atoi(argv[++i]);
        } else if (argv[i][0] == '-') {
            printf("match [-a] [-l | -ll] [-s DIR] [-j N] [NAME | FILE%s]...\n", GAME_SOURCE);
            return 2;
        } else if (n > EXTENSION && !strcasecmp(argv[i] + n - EXTENSION, GAME_SOURCE)) {
            units[nunits++] = argv[i];
        } else {
            names[nnames++] = argv[i];
        }
    }
    source_dir = (char *) hh_path(dir && dir[0] ? dir : "src");
    keep_warm();
    game_open();
    elf_rename = table_name;
    int whole = !nnames && !nunits;
    for (int i = 0; i < nunits; i++) {
        units[i] = find_unit(units[i]);
    }
    for (int i = 0; i < nnames; i++) {
        missing += !find_files(&names[i], units, &nunits);
    }
    if (!whole && !nunits) {
        return 1;
    }
    sources_open(whole ? NULL : units, nunits);
    build(jobs < 1 ? 1 : jobs > 24 ? 24 : jobs);

    int assembly_ones = 0, undecided_ones = 0, waiting_ones = 0, matched = 0, differ = 0, declarations = 0, failed = 0, values = 0, places = 0, constants = 0, ncomplete = 0, notes[3] = {0}, functions[3] = {0};
    Constants *part_of = xalloc((size_t) nsources * sizeof *part_of);       // the constants of each complete file
    int nparts = 0;
    uint32_t size_ok = 0, total = 0;
    char *seen = xalloc((size_t) nnames + 1);
    for (int i = 0; i < nsources; i++) {
        const Source *s = &sources[i];
        if (s->failed) {
            failed++;
            continue;
        }
        Unit *u = unit_open(s->name, s->object);
        const char **different = xalloc((size_t) (u->real.nsymbols + 1) * sizeof *different);
        int ndifferent = 0;
        for (int k = 0; k < u->real.nsymbols; k++) {
            const ElfSymbol *f = &u->real.symbols[k];
            int asked = nnames == 0;
            for (int q = 0; q < nnames; q++) {
                if (!strcmp(names[q], f->name)) {
                    asked = seen[q] = 1;
                }
            }
            if (f->type != ELF_FUNC || !f->section || !asked) {
                continue;
            }
            const Pair *p = compare(u, f);
            if (p->is_copy) {
                continue;
            }
            if (!p->retail) {
                printf("  UNKNOWN %-20s %s  (no such function in the original file)\n", u->unit, f->name);
                different[ndifferent++] = f->name;
                differ++;
                continue;
            }
            const char *shown = p->retail->name;             // the function that constructs a file's objects is named after the first thing in the file, which can be missing in ours
            int assembly = p->same && !p->waits && is_assembly(f->name);
            int undecided = p->same && !p->waits && !assembly && is_proposed(u->unit, shown);
            assembly_ones += assembly;
            undecided_ones += undecided;
            matched += p->same && !p->waits && !undecided && !assembly;
            waiting_ones += p->same && p->waits;
            differ += !p->same;
            if (p->same && p->waits) {
                printf("  OPEN    %-20s %s  (identical, but nothing says yet where these stand: %s)\n", u->unit, shown, p->waits);
            } else if (assembly) {
                printf("  ASM     %-20s %s  (identical; assembly in the original, counted apart)\n", u->unit, shown);
            } else if (undecided) {
                printf("  WAITS   %-20s %s  (identical, with a form that isn't decided yet: config/proposed.csv)\n", u->unit, shown);
            } else if (p->same) {
                int count[3];
                const Lines *l = read_notes(p, s, count);
                if (!list || !l || count[0] || (list > 1 && count[1])) {
                    printf("  MATCH   %-20s %s\n", u->unit, shown);
                    if (game.debug.nlines && (list || !whole) && strcmp(p->retail->kind, "made by the compiler")) {
                        show_notes(l, list ? list : 3);
                    }
                }
                size_ok += f->size;
                for (int q = 0; q < 3; q++) {
                    notes[q] += count[q];
                    functions[q] += count[q] != 0;
                }
            } else {
                different[ndifferent++] = f->name;
                const View *v = view(p);                     // counted after lining the two up, so one insertion is one
                int count = v->nsteps - v->count[SAME] + (p->statics[0] != 0);
                printf("  DIFFERS %-20s %s  (%d of %d instructions)\n", u->unit, shown, count, p->nwant > p->nours ? p->nwant : p->nours);
            }
            if (u->trouble) {
                printf("  %s\n", u->trouble);
            }
            if (nnames && (all || !p->same)) {
                show_difference(view(p), all);
            }
        }
        if (!nnames) {
            differ += check_absent(u, s->text);
            declarations += check_declarations(u);
            check_values(u, s->text, &values, &places);
            if (unit_complete(u)) {
                char note[1000];
                ncomplete++;
                nparts += check_constants(u, different, ndifferent, &part_of[nparts], note, sizeof note);
                if (note[0]) {
                    printf("  CONSTANTS %-18s %s\n", u->unit, note);
                    constants++;
                }
            }
        }
    }
    for (int q = 0; q < nnames; q++) {
        if (!seen[q] && !failed && !missing) {
            printf("%s: not in the source yet\n", names[q]);
            missing++;
        }
    }
    if (whole) {
        int with_functions = 0;
        for (int i = 0; i < game.nfiles; i++) {
            with_functions += game.files[i].functions > 0;
        }
        if (ncomplete >= with_functions && !failed) {        // all files are complete
            constants += check_gaps(part_of, nparts);
        }
        for (int i = 0; i < game.nfuncs; i++) {
            total += game.funcs[i].size;
        }
        printf("%d of %d functions match (%s of %s bytes, %.2f%%)", matched, game.nfuncs, thousands(size_ok), thousands(total), 100.0 * size_ok / total);
        if (assembly_ones) {
            printf("; %d more are assembly in the original, and identical", assembly_ones);
        }
        if (undecided_ones) {
            printf("; %d more are identical, but wait for a decision", undecided_ones);
        }
        if (waiting_ones) {
            printf("; %d more are identical, but wait for addresses", waiting_ones);
        }
        if (differ) {
            printf("; %d do not", differ);
        }
        if (declarations) {
            printf("; %d wrong declaration%s", declarations, declarations > 1 ? "s" : "");
        }
        if (constants) {
            printf("; the constants of %d file%s differ", constants, constants > 1 ? "s" : "");
        }
        printf(failed ? "; %d files do not compile\n" : "\n", failed);
    }
    if (matched && game.debug.nlines && (whole || !nnames)) {
        printf("structure: %d note%s in %d of the matching functions%s", notes[0], notes[0] == 1 ? "" : "s", functions[0], !list && whole && notes[0] ? " (match -l lists them)" : "");
        printf("; nothing to do about prototype: %d in %d, layout: %d in %d\n", notes[1], functions[1], notes[2], functions[2]);
    }
    if (values || places) {
        printf("variables: %d with an initial value in only one of the two, %d in another place. No verdict depends on it\n", values, places);
    }
    return missing || differ || failed || constants;
}
