// assign.c -- which function of this release is which of the sister release, and which variable
//
//   build/bin/assign           write config/assigned.csv, config/gone.csv and config/assigned_data.csv, and say what is in them
//   build/bin/assign -n        only say it
//   build/bin/assign -t        a test: without texts, names in asserts and what is assigned by hand, how many functions that name themselves come out right
//   build/bin/assign NAME...   why a function is what it is: an address of this release, or a name of the sister's
//
// This release has neither symbols nor debug info; its sister (config/game.json, "sister") has both. The functions of both stand in the order of their files
// and, in a file, in the order of its source. So the assignment is an alignment of two lists. What two functions have in common is measured on their
// instructions without registers and addresses, against three versions of the sister's function: its executable, and its source compiled
// both ways, -O2 and -O0 (build/sister/own and other, made by `python tools/build.py --sister`), because some files changed that setting.
//
// Then the functions vote: where two of them line up, the calls that stand at the same place lead to the same function, and the addresses to the same
// variable. The votes go into the next round, until nothing changes. A function that left its place is found by its code and its callers.
//
// By hand: config/assigned_by_hand.csv (address, name, file, evidence) goes before everything else, and config/library_names.csv has the libraries' names.

#include "assign_code.h"
#include "names.h"
#include <dirent.h>
#include <math.h>
#include <sys/stat.h>

#define SISTER "../../%s/config/%s"
#define LONG_ENOUGH 12                                       // instructions: an equal function of that length is found at another place as well
#define ANCHOR 40                                            // instructions: one of that length holds the others in place
#define FEW 3                                                // a text that so many functions of the sister have says who one is

typedef struct {
    uint32_t addr;                                           // of the sister's function or variable
    double weight;
} Vote;

typedef struct {
    Vote *v;
    int n;
    double sum;
} Votes;

typedef struct {
    double like, texts;                                      // likeness(); how many rare texts both use
    signed char itself;                                      // names_itself()
    signed char version;                                     // which version of the sister's function that was; -1: not measured yet
    signed char source;                                      // which compiled version has the same instructions, or 0
} Likeness;

typedef struct {
    int other;                                               // the sister's function, or -1
    int moved;                                               // not where its neighbours are
    int perhaps;                                             // a guess that isn't one of the names: its number + 1
    const char *state, *sure, *by_hand, *file;               // by_hand: the evidence that config/assigned_by_hand.csv has for the name or the file
    int named;                                               // for the name
    char *why;
} Result;

enum { EXE, OWN, OTHER, NVERSION };                          // the versions of a sister's function

static Elf here, there;
static Code **mine, **theirs[NVERSION];
static int nmine, ntheirs, nscan;
static HhRow *row, *variable;                                // the sister's functions and variables
static int nrow, nvariable;
static Found *found;
static Likeness *likes;
static Result *result;
static int *partner;                                         // of a sister's function: ours, or -1
static Votes *votes;                                         // for each of our functions
static char *starts;                                         // it stands in the list of functions that build static objects (_GLOBAL_$I$...) or destroy them
static double *bonus;
static uint32_t first_code, last_code;
static int blind;                                            // -t: don't look at texts and names

// ------------------------------------------------------------ reading

static uint32_t setting_number(const char *key)
{
    return (uint32_t) strtoul(game_setting(key), NULL, 16);
}

static HhRow *sister_table(const char *table, int *n)
{
    char rel[64];
    snprintf(rel, sizeof rel, SISTER, game_setting("sister"), table);
    return hh_table(rel, n);
}

static int row_at(uint32_t addr)
{
    int lo = 0, hi = nrow;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (row[mid].addr < addr) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo < nrow && row[lo].addr == addr ? lo : -1;
}

typedef struct {
    uint32_t ours, theirs;
} Library;

static Library *library;                                     // functions of the libraries that both have, by name
static int nlibrary;

static void read_libraries(void)
{
    char *text = read_file(hh_path("config/library_names.csv"), NULL), *f[5];
    library = xalloc((text ? strlen(text) / 16 : 0) * sizeof *library + 16);
    for (int got; text && (got = csv_next(&text, f, 5)) > 0;) {
        const ElfSymbol *s = got > 2 && f[0][0] == '0' ? elf_symbol(&there, f[2]) : NULL;
        if (s) {
            library[nlibrary++] = (Library) {(uint32_t) strtoul(f[0], NULL, 16), s->addr};
        }
    }
}

static uint32_t library_there(uint32_t ours)                 // where the sister has our library function, or 0
{
    int lo = 0, hi = nlibrary;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (library[mid].ours < ours) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo < nlibrary && library[lo].ours == ours ? library[lo].theirs : 0;
}

static int mine_at(uint32_t addr)
{
    int lo = 0, hi = nmine;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (mine[mid]->addr < addr) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo < nmine && mine[lo]->addr == addr ? lo : -1;
}

// Which address of the sister's executable the symbol of an object of its source stands for, or 0
static uint32_t sister_address(const char *file, const ElfSymbol *s)
{
    size_t n = strcspn(s->name, ".");
    int inner = s->name[n] == '.' && strspn(s->name + n + 1, "0123456789") == strlen(s->name + n + 1);
    if (!s->name[0] || s->name[0] == '$') {
        return 0;
    }
    if (s->section) {
        for (int i = 0; i < nrow; i++) {
            if (!strcmp(row[i].name, s->name) && !strcmp(row[i].file, file)) {
                return row[i].addr;
            }
        }
        uint32_t only = 0;
        for (int i = 0; i < nvariable; i++) {
            if (!strcmp(variable[i].file, file) && !strncmp(variable[i].name, s->name, n) && !variable[i].name[n]) {
                if (inner && only) {
                    return 0;                                // two functions have one of this name
                }
                only = variable[i].addr;
            }
        }
        if (only || inner) {
            return only;
        }
    }
    const ElfSymbol *g = elf_symbol(&there, s->name);
    return g ? g->addr : 0;
}

static void read_object(const char *file, const char *path, int version)
{
    size_t size = 0, real = 0;
    char *d = read_file(path, &size), *end = NULL;
    for (size_t i = size; d && i-- > 5 && !end;) {
        end = !memcmp(d + i, "\n#HH ", 5) ? d + i : NULL;
    }
    const char *object = end ? strstr(end, "\"object\": ") : NULL;
    if (!object) {
        die("%s isn't an object of tools/build.py", path);
    }
    real = strtoul(object + 10, NULL, 10);
    Elf *e = xalloc(sizeof *e);
    if (!elf_read(e, path, (uint8_t *) d + real, (size_t) (end - d) - real)) {
        die("%s", elf_error);
    }
    const ElfSection *text = elf_section(e, ".text"), *rel = elf_section(e, ".rel.text");
    if (!text) {
        return;
    }
    int nrel = rel ? (int) (rel->size / 8) : 0;
    uint32_t *known = xalloc((size_t) e->nsymbols * 4);
    char *asked = xalloc((size_t) e->nsymbols);
    for (int i = 0; i < e->nsymbols; i++) {
        const ElfSymbol *s = &e->symbols[i];
        if (s->type != ELF_FUNC || &e->sections[s->section] != text || !s->size) {
            continue;
        }
        int j = 0;
        while (j < nrow && (strcmp(row[j].name, s->name) || strcmp(row[j].file, file))) {
            j++;
        }
        if (j == nrow) {
            continue;
        }
        Code *c = new_code(row[j].addr, (int) s->size / 4, (const uint32_t *) (e->data + text->offset + s->addr));
        c->mask = xalloc((size_t) c->n * 4);
        memset(c->mask, 0xFF, (size_t) c->n * 4);
        char *address = xalloc((size_t) c->n);
        for (int k = 0; k < nrel; k++) {
            uint32_t off = get32(e->data + rel->offset + 8 * k), info = get32(e->data + rel->offset + 8 * k + 4), type = info & 255, n = info >> 8;
            if (off < s->addr || off >= s->addr + s->size || n >= (uint32_t) e->nsymbols) {
                continue;
            }
            int at = (int) (off - s->addr) / 4;
            const ElfSymbol *to = &e->symbols[n];
            c->mask[at] = type == 4 ? 0xFC000000 : type == 2 ? 0 : 0xFFFF0000;
            address[at] = 1;
            if (!asked[n]) {
                asked[n] = 1;
                known[n] = sister_address(file, to);
            }
            if (type == 4) {
                c->ref[at] = (Ref) {REF_CALL, known[n]};
            } else if (type == 6) {
                c->ref[at] = (Ref) {REF_DATA, known[n] ? known[n] + (uint32_t) (int16_t) c->w[at] : 0};
                const ElfSection *in = to->section && to->section < e->nsections ? &e->sections[to->section] : NULL;
                if (in && in->type != 8 && !strcmp(in->name, ".rodata") && to->addr < in->size) {
                    add_text(c, (const char *) e->data + in->offset + to->addr, in->size - to->addr);
                }
            }
        }
        for (int k = 0; k < c->n; k++) {
            c->exact[k] = c->w[k] & c->mask[k];
            c->token[k] = token_of(c->w[k], address[k]);
        }
        free(address);
        finish_tokens(c);
        theirs[version][j] = c;
    }
}

static void read_objects(const char *folder, const char *rel, int version)
{
    struct dirent **list;
    char path[4600], sub[2300];
    snprintf(path, sizeof path, "%s/%s", folder, rel);
    int n = scandir(path, &list, NULL, alphasort);
    for (int i = 0; i < n; i++) {
        const char *name = list[i]->d_name;
        struct stat st;
        snprintf(sub, sizeof sub, "%s%s%s", rel, *rel ? "/" : "", name);
        snprintf(path, sizeof path, "%s/%s", folder, sub);
        if (name[0] == '.' || stat(path, &st)) {
            continue;
        }
        size_t len = strlen(sub);
        if (S_ISDIR(st.st_mode)) {
            read_objects(folder, sub, version);
        } else if (len > 2 && !strcmp(sub + len - 2, ".o")) {
            char *file = xalloc(len + 4);
            snprintf(file, len + 4, "%.*s.cpp", (int) len - 2, sub);
            if (!strcmp(file, "XMen3/SOURCE/Gamecode/DRAW.cpp")) {
                strcpy(file + len - 2, ".CPP");
            }
            read_object(file, path, version);
        }
    }
}

// ------------------------------------------------------------ likeness

static int text_owners(const char *text)                     // how many functions of the sister have it
{
    static struct Seen {
        const char *text;
        int n;
    } *seen;
    static int count, cap;
    unsigned h = 5381;
    if (!seen) {
        for (int j = 0; j < ntheirs; j++) {
            count += theirs[EXE][j]->ntext;
        }
        cap = 2 * count + 64;
        seen = xalloc((size_t) cap * sizeof *seen);
        for (int j = 0; j < ntheirs; j++) {
            const Code *c = theirs[EXE][j];
            for (int k = 0; k < c->ntext; k++) {
                int before = 0;
                for (int q = 0; q < k; q++) {
                    before |= !strcmp(c->text[q], c->text[k]);
                }
                if (before) {
                    continue;
                }
                h = 5381;
                for (const char *p = c->text[k]; *p; p++) {
                    h = h * 33 + (unsigned char) *p;
                }
                int at = (int) (h % (unsigned) cap);
                while (seen[at].text && strcmp(seen[at].text, c->text[k])) {
                    at = (at + 1) % cap;
                }
                seen[at].text = c->text[k];
                seen[at].n++;
            }
        }
    }
    h = 5381;
    for (const char *p = text; *p; p++) {
        h = h * 33 + (unsigned char) *p;
    }
    int at = (int) (h % (unsigned) cap);
    while (seen[at].text && strcmp(seen[at].text, text)) {
        at = (at + 1) % cap;
    }
    return seen[at].n;
}

// Asserts and Memory_AllocBlock get the file and the function (__FILE__, __FUNCTION__): a name behind the path of a .cpp file is the function's own, or that of
// a function that was put into it. The k-th such name of our function i, or NULL
static const char *own_name(int i, int k)
{
    const Code *c = mine[i];
    for (int q = 0; q + 1 < c->ntext; q++) {
        const char *path = c->text[q], *name = c->text[q + 1], *end = strrchr(path, '.');
        if (!strncasecmp(path, "C:/Projects/", 12) && end && !strcasecmp(end, ".cpp") && strspn(name, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz_0123456789") == strlen(name)
            && !k--) {
            return name;
        }
    }
    return NULL;
}

// 1: our function calls itself what the sister's is called; -1: it has another name; 0: it doesn't say
static int names_itself(int i, int j)
{
    const char *want = last_name(plain_name(&row[j])), *name;
    int any = 0;
    for (int k = 0; (name = own_name(i, k)); k++, any = -1) {
        if (!strcmp(name, want)) {
            return 1;
        }
    }
    return any;
}

// The linker's lists of constructors and destructors stand at the end of .data: how many, the addresses of the functions, and a zero
static void find_starts(void)
{
    const ElfSection *d = elf_section(&here, ".data");
    const uint32_t *w = (const uint32_t *) (here.data + d->offset);
    int n = (int) (d->size / 4);
    starts = xalloc((size_t) nmine);
    for (int i = n > 64 ? n - 64 : 0; i < n; i++) {
        int all = w[i] > 1 && (int) w[i] < n - i - 1 && !w[i + 1 + (int) w[i]];
        for (int k = 0; all && k < (int) w[i]; k++) {
            all = mine_at(w[i + 1 + k]) >= 0 || library_there(w[i + 1 + k]) || w[i + 1 + k] >= last_code;
        }
        for (int k = 0; all && k < (int) w[i]; k++) {
            if (mine_at(w[i + 1 + k]) >= 0) {
                starts[mine_at(w[i + 1 + k])] = 1;
            }
        }
    }
}

static const Likeness *like(int i, int j)
{
    Likeness *x = &likes[(size_t) i * (size_t) ntheirs + (size_t) j];
    if (x->version >= 0) {
        return x;
    }
    x->version = EXE;
    for (int v = 0; v < NVERSION; v++) {
        double s = theirs[v][j] ? likeness(mine[i], theirs[v][j]) : 0;
        if (s > x->like) {                                   // the executable first: it has an address for everything
            x->like = s;
            x->version = (signed char) v;
        }
        if (s > 1 && v != EXE && !x->source) {
            x->source = (signed char) v;
        }
    }
    const Code *a = mine[i], *b = theirs[EXE][j];
    char *used = xalloc((size_t) b->ntext + 1);
    for (int k = 0; k < a->ntext && !blind; k++) {
        for (int q = 0; q < b->ntext; q++) {
            if (!used[q] && !strcmp(a->text[k], b->text[q])) {
                used[q] = 1;
                x->texts += text_owners(a->text[k]) <= FEW ? 1 : 0.2;
                break;
            }
        }
    }
    free(used);
    x->itself = (signed char) (starts[i] != !strncmp(row[j].name, "_GLOBAL_$", 9) ? -1 : blind ? 0 : names_itself(i, j));
    return x;
}

// ------------------------------------------------------------ votes

typedef struct {
    uint32_t ours, theirs;
    double weight;
    int by;                                                  // the function that says so
} Said;

static Said *said;
static int nsaid, room_said;

static void add_vote(Votes *v, uint32_t addr, double w)
{
    int k = 0;
    while (k < v->n && v->v[k].addr != addr) {
        k++;
    }
    if (k == v->n) {
        v->v = realloc(v->v, (size_t) (k + 1) * sizeof *v->v);
        v->v[v->n++] = (Vote) {addr, 0};
    }
    v->v[k].weight += w;
    v->sum += w;
}

static double vote_for(const Votes *v, uint32_t addr)
{
    for (int k = 0; k < v->n; k++) {
        if (v->v[k].addr == addr) {
            return v->v[k].weight;
        }
    }
    return 0;
}

static const Vote *top_vote(const Votes *v)
{
    const Vote *best = NULL;
    for (int k = 0; k < v->n; k++) {
        if (!best || v->v[k].weight > best->weight) {
            best = &v->v[k];
        }
    }
    return best;
}

typedef struct {
    uint32_t ours, theirs;
    int by;                                                  // the only function that says so, or -1
} Known;

static Known *known_data;
static int nknown;

static int by_ours(const void *a, const void *b)
{
    const Said *x = a, *y = b;
    return x->ours != y->ours ? (x->ours < y->ours ? -1 : 1) : x->theirs != y->theirs ? (x->theirs < y->theirs ? -1 : 1) : x->by - y->by;
}

// For each address of ours that a pair uses: which of the sister's most of them take it for
static void learn_data(void)
{
    qsort(said, (size_t) nsaid, sizeof *said, by_ours);
    free(known_data);
    known_data = xalloc((size_t) (nsaid + 1) * sizeof *known_data);
    nknown = 0;
    for (int a = 0, b; a < nsaid; a = b) {
        double most = 0;
        Known k = {said[a].ours, 0, -1};
        for (b = a; b < nsaid && said[b].ours == said[a].ours;) {
            double w = 0;
            int c = b, one = said[b].by;
            for (; c < nsaid && said[c].ours == said[b].ours && said[c].theirs == said[b].theirs; c++) {
                w += said[c].weight;
                one = said[c].by == one ? one : -1;
            }
            if (w > most) {
                most = w;
                k.theirs = said[b].theirs;
                k.by = one;
            }
            b = c;
        }
        known_data[nknown++] = k;
    }
}

typedef struct {
    int *f, n;                                               // the functions whose addresses stand in .data, in its order
} Pointers;

static Pointers pointers(const Elf *e, int (*at)(uint32_t))
{
    const ElfSection *d = elf_section(e, ".data");
    Pointers p = {xalloc(d->size), 0};
    for (uint32_t i = 0; i + 4 <= d->size; i += 4) {
        uint32_t w = get32(e->data + d->offset + i);
        int f = w & 0xFFFF ? at(w) : -1;                     // 0x100000 is a number, not the first function
        if (f >= 0) {
            p.f[p.n++] = f;
        }
    }
    return p;
}

// The tables of functions in .data stand in the same order as well. What stands between two that are known, one for one, is the same function
static void vote_tables(const int *pair)
{
    static Pointers a, b;
    if (!a.f) {
        a = pointers(&here, mine_at);
        b = pointers(&there, row_at);
    }
    short *d = xalloc((size_t) (a.n + 1) * (size_t) (b.n + 1) * sizeof *d);
#define D(x, y) d[(size_t) (x) * (size_t) (b.n + 1) + (size_t) (y)]
    for (int x = a.n - 1; x >= 0; x--) {
        for (int y = b.n - 1; y >= 0; y--) {
            short right = D(x, y + 1), down = D(x + 1, y);
            D(x, y) = pair[a.f[x]] == b.f[y] ? (short) (D(x + 1, y + 1) + 1) : right > down ? right : down;
        }
    }
    for (int x = 0, y = 0, x0 = 0, y0 = 0; x <= a.n && y <= b.n;) {
        int end = x == a.n || y == b.n;
        if (end || pair[a.f[x]] == b.f[y]) {
            for (int k = 0; !end && x - x0 == y - y0 && k <= x - x0; k++) {
                add_vote(&votes[a.f[x0 + k]], row[b.f[y0 + k]].addr, 1);
            }
            x0 = ++x;
            y0 = ++y;
        } else if (D(x + 1, y) >= D(x, y + 1)) {
            x++;
        } else {
            y++;
        }
    }
#undef D
    free(d);
}

static const Known *known_at(uint32_t ours)
{
    int lo = 0, hi = nknown;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (known_data[mid].ours < ours) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo < nknown && known_data[lo].ours == ours ? &known_data[lo] : NULL;
}

// Collect what the pairs say about the functions they call and the variables they use
static void count_votes(const int *pair)
{
    for (int i = 0; i < nmine; i++) {
        free(votes[i].v);
        votes[i] = (Votes) {NULL, 0, 0};
    }
    nsaid = 0;
    for (int i = 0; i < nmine; i++) {
        const Likeness *x = pair[i] >= 0 ? like(i, pair[i]) : NULL;
        if (!x || x->like < 0.55) {
            continue;
        }
        const Code *a = mine[i], *b = theirs[(int) x->version][pair[i]];
        int *to = x->like > 1 ? NULL : aligned(a, b, 1);
        double w = x->like > 1 ? 1.01 : x->like;
        for (int k = 0; k < a->n; k++) {
            int q = to ? to[k] : k;
            if (q < 0 || !a->ref[k].kind || a->ref[k].kind != b->ref[q].kind || !b->ref[q].addr) {
                continue;
            }
            int f = mine_at(a->ref[k].addr);
            if (f >= 0 && (a->ref[k].kind == REF_CALL || row_at(b->ref[q].addr) >= 0)) {
                add_vote(&votes[f], b->ref[q].addr, w);      // a call, or the address of a function that is handed on
            } else if (a->ref[k].kind == REF_DATA) {
                if (nsaid == room_said) {
                    room_said = room_said ? 2 * room_said : 65536;
                    said = realloc(said, (size_t) room_said * sizeof *said);
                }
                said[nsaid++] = (Said) {a->ref[k].addr, b->ref[q].addr, w, i};
            }
        }
        free(to);
    }
    learn_data();
    vote_tables(pair);
    memset(bonus, 0, (size_t) nmine * (size_t) ntheirs * sizeof *bonus);
    for (int i = 0; i < nmine; i++) {
        for (int k = 0; k < votes[i].n; k++) {
            int j = row_at(votes[i].v[k].addr);
            double w = votes[i].v[k].weight, sum = votes[i].sum;
            if (j >= 0) {
                bonus[(size_t) i * (size_t) ntheirs + (size_t) j] = w > sum / 2 ? fmin(6, 3 * (2 * w - sum)) : -1;
            }
        }
    }
}

// ------------------------------------------------------------ alignment

static int *settled;                                         // the pairs of the round before, or NULL

// Do they call the same functions and use the same variables? `known`: how many of our function's calls and addresses the round before can name. What only
// this function says itself doesn't count. Returns how many of those the sister's function has, too
static int agreement(int i, int j, int *known)
{
    const Code *a = mine[i], *b = theirs[EXE][j];
    int same = 0;
    char *used = settled ? xalloc((size_t) b->n) : NULL;
    *known = 0;
    for (int k = 0; settled && k < a->n; k++) {
        uint32_t want = 0;
        if (a->ref[k].kind == REF_CALL) {
            int f = mine_at(a->ref[k].addr);
            want = f >= 0 && settled[f] >= 0 ? row[settled[f]].addr : f < 0 ? library_there(a->ref[k].addr) : 0;
        } else if (a->ref[k].kind == REF_DATA) {
            const Known *d = known_at(a->ref[k].addr);
            want = d && d->by != i ? d->theirs : 0;
        }
        if (!want) {
            continue;
        }
        int q = 0;
        while (q < b->n && (used[q] || b->ref[q].addr != want)) {
            q++;
        }
        if (q < b->n) {
            used[q] = 1;
            same++;
        }
        ++*known;
    }
    free(used);
    return same;
}

static double value(int i, int j)
{
    const Likeness *x = like(i, j);
    int small = mine[i]->n < theirs[EXE][j]->n ? mine[i]->n : theirs[EXE][j]->n;
    int known, same = agreement(i, j, &known);
    double s = x->like > 1 ? 1.01 : x->like, chance = mine[i]->unoptimised ? 0.6 : 0.5;          // what two functions share that have nothing to do with each other
    double use = fmax(-1, fmin(6, 1.5 * same - 0.3 * (known - same)));
    return (s > chance ? s - chance : 0) * 2 * pow(small, 0.7) + 4 * x->texts + 20 * x->itself + use + (settled && settled[i] == j ? 1 : 0)
           + bonus[(size_t) i * (size_t) ntheirs + (size_t) j];
}

// The best pairs in the order of both, for our functions from i0 to i1 and the sister's from j0 to j1
static void align_window(int i0, int i1, int j0, int j1, int *pair)
{
    int n = i1 - i0, m = j1 - j0;
    if (n <= 0 || m <= 0) {
        return;
    }
    double *g = xalloc((size_t) (n * m) * sizeof *g), *d = xalloc((size_t) ((n + 1) * (m + 1)) * sizeof *d);
#define D(a, b) d[(a) * (m + 1) + (b)]
    for (int a = 1; a <= n; a++) {
        for (int b = 1; b <= m; b++) {
            double v = g[(a - 1) * m + b - 1] = value(i0 + a - 1, j0 + b - 1);
            D(a, b) = fmax(fmax(D(a - 1, b), D(a, b - 1)), D(a - 1, b - 1) + v);
        }
    }
    for (int a = n, b = m; a && b;) {
        double v = g[(a - 1) * m + b - 1];
        if (v > 0 && D(a, b) == D(a - 1, b - 1) + v) {
            pair[i0 + --a] = j0 + --b;
        } else if (D(a, b) == D(a - 1, b)) {
            a--;
        } else {
            b--;
        }
    }
#undef D
    free(g);
    free(d);
}

// Anchors: equal functions that occur once on each side, the heaviest set of them in the order of both. In later rounds: what was
// nearly equal and stands between its neighbours
static int *anchors(const int *pair)
{
    int *fixed = xalloc((size_t) nmine * sizeof *fixed), n = 0;
    int (*a)[3] = xalloc((size_t) nmine * sizeof *a);
    for (int i = 0; i < nmine; i++) {
        fixed[i] = -1;
        if (pair) {
            if (i && i < nmine - 1 && pair[i] >= 0 && pair[i - 1] == pair[i] - 1 && pair[i + 1] == pair[i] + 1 && like(i, pair[i])->like >= 0.97) {
                fixed[i] = pair[i];
            }
            continue;
        }
        if (mine[i]->n < ANCHOR) {
            continue;
        }
        int j = -1, many = 0;
        for (int k = 0; k < ntheirs && many < 2; k++) {
            if (same_code(mine[i], theirs[EXE][k])) {
                j = k;
                many++;
            }
        }
        for (int k = 0; k < nmine && many == 1; k++) {
            many += k != i && mine[k]->n == mine[i]->n && !memcmp(mine[k]->exact, mine[i]->exact, (size_t) mine[i]->n * 4);
        }
        if (many == 1) {
            a[n][0] = i;
            a[n][1] = j;
            a[n++][2] = mine[i]->n;
        }
    }
    int *best = xalloc((size_t) (n + 1) * sizeof *best), *before = xalloc((size_t) (n + 1) * sizeof *before), top = -1;
    for (int k = 0; k < n; k++) {
        int most = 0;
        before[k] = -1;
        for (int q = 0; q < k; q++) {
            if (a[q][1] < a[k][1] && best[q] > most) {
                most = best[q];
                before[k] = q;
            }
        }
        best[k] = most + a[k][2];
        if (top < 0 || best[k] > best[top]) {
            top = k;
        }
    }
    for (; top >= 0; top = before[top]) {
        fixed[a[top][0]] = a[top][1];
    }
    free(a);
    free(best);
    free(before);
    return fixed;
}

static int *align_all(const int *fixed)
{
    int *pair = xalloc((size_t) nmine * sizeof *pair), i0 = 0, j0 = 0;
    for (int i = 0; i < nmine; i++) {
        pair[i] = -1;
    }
    for (int i = 0; i <= nmine; i++) {
        if (i < nmine && fixed[i] < 0) {
            continue;
        }
        align_window(i0, i, j0, i < nmine ? fixed[i] : ntheirs, pair);
        if (i < nmine) {
            pair[i] = fixed[i];
            i0 = i + 1;
            j0 = fixed[i] + 1;
        }
    }
    return pair;
}

// ------------------------------------------------------------ results

static int refers(int i)                                     // does it call or use anything at all?
{
    for (int k = 0; k < mine[i]->n; k++) {
        if (mine[i]->ref[k].kind) {
            return 1;
        }
    }
    return 0;
}

static void find_moved(void)
{
    for (int turn = 0; turn < 2; turn++) {
        for (int i = 0; i < nmine; i++) {
            double most = 0, next = 0;
            int at = -1;
            for (int j = 0; j < ntheirs && result[i].other < 0 && !result[i].named; j++) {
                if (partner[j] >= 0) {
                    continue;
                }
                const Likeness *x = like(i, j);
                if (x->itself < 0) {
                    continue;
                }
                int known, same = agreement(i, j, &known), uses = !refers(i) || (known && same * 2 >= known);
                double s = fmin(vote_for(&votes[i], row[j].addr), 3) + (!uses || mine[i]->n < LONG_ENOUGH ? 0 : x->like > 1 ? 4 : x->like >= 0.8 ? x->like : 0);
                if (s > most) {
                    next = most;
                    most = s;
                    at = j;
                } else if (s > next) {
                    next = s;
                }
            }
            if (at >= 0 && most >= 1.5 && most > next + 0.5) {
                result[i].other = at;
                result[i].moved = 1;
                partner[at] = i;
            }
        }
    }
}

// Does every call and every text of two equal functions stand for the same thing? What a variable is, compare.py shows later
static int same_meaning(int i, int j, const Code *b)
{
    const Code *a = mine[i];
    for (int k = 0; k < a->n; k++) {
        int f = a->ref[k].kind == REF_CALL ? mine_at(a->ref[k].addr) : -1, g = b->ref[k].kind == REF_CALL ? row_at(b->ref[k].addr) : -1;
        if (f >= 0 && g >= 0 && result[f].other != g) {
            return 0;
        }
        if (a->ref[k].kind == REF_CALL && ((f < 0) != (g < 0) || (f < 0 && library_there(a->ref[k].addr) && library_there(a->ref[k].addr) != b->ref[k].addr))) {
            return 0;
        }
    }
    const Code *c = theirs[EXE][j];
    if (a->ntext != c->ntext) {
        return 0;
    }
    for (int k = 0; k < a->ntext; k++) {
        if (strcmp(a->text[k], c->text[k])) {
            return 0;
        }
    }
    return 1;
}

static __attribute__((format(printf, 2, 3))) void note(char **text, const char *fmt, ...)
{
    char part[600];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(part, sizeof part, fmt, ap);
    va_end(ap);
    size_t have = *text ? strlen(*text) : 0;
    char *p = xalloc(have + strlen(part) + 3);
    sprintf(p, "%s%s%s", have ? *text : "", have ? "; " : "", part);
    free(*text);
    *text = p;
}

static void judge(int i)
{
    Result *r = &result[i];
    int j = r->other, n = mine[i]->n;
    const Vote *top = top_vote(&votes[i]);
    if (j < 0) {
        int g = top ? row_at(top->addr) : -1;
        r->state = "new";
        r->sure = own_name(i, 0) ? "sure" : "";
        if (own_name(i, 0)) {
            note(&r->why, "its asserts name it");
        }
        if (starts[i]) {
            note(&r->why, "a _GLOBAL_$ function: it stands in the list of static constructors or destructors");
        }
        if (r->by_hand) {
            note(&r->why, "by hand: %s", r->by_hand);
        }
        if (r->perhaps) {
            note(&r->why, "perhaps %s: %.0f%% alike", row[r->perhaps - 1].name, 100 * like(i, r->perhaps - 1)->like);
        }
        if (g >= 0 && top->weight >= 1.5) {
            note(&r->why, "called where the sister calls %s (%.0f)", row[g].name, ceil(top->weight));
        }
        for (int k = 0; k < ntheirs && n >= LONG_ENOUGH; k++) {
            if (like(i, k)->like > 1) {
                note(&r->why, "the same code as the sister's %s", row[k].name);
                break;
            }
        }
        return;
    }
    const Likeness *x = like(i, j);
    double yes = vote_for(&votes[i], row[j].addr), all = votes[i].sum;
    int left = i, right = i, itself = x->itself > 0, beside;
    const Code *b = theirs[(int) x->version][j];
    while (left > 0 && result[--left].other < 0) {
    }
    while (right < nmine - 1 && result[++right].other < 0) {
    }
    beside = !r->moved && i - left == 1 && right - i == 1 && result[left].other == j - 1 && result[right].other == j + 1;
    r->state = x->like > 1 ? same_meaning(i, j, b) ? "same" : "names" : "changed";
    for (int v = 0; v < NVERSION && x->like <= 1; v++) {
        if (theirs[v][j] && same_shape(mine[i], theirs[v][j])) {
            r->state = "numbers";
        }
    }
    int known, same = agreement(i, j, &known), called = yes >= 0.5 && yes >= 0.6 * all, uses = known >= 2 && same * 2 >= known;
    int strong = itself || r->named || (x->like > 1 && (n >= 8 || beside || called)) || (x->like >= 0.85 && n >= 16)
              || (x->like >= 0.7 && (uses || called || beside || x->texts >= 1)) || (x->like >= 0.5 && ((known >= 4 && same * 5 >= known * 3) || (uses && called)))
              || (yes >= 1.5 && yes >= 0.8 * all) || (called && beside) || (x->texts >= 2 && x->like >= 0.3);
    int fair = x->like >= 0.65 || uses || called || x->texts >= 1;
    r->sure = strong ? "sure" : fair ? "likely" : "guess";
    if (r->by_hand) {
        note(&r->why, "by hand: %s", r->by_hand);
    }
    note(&r->why, x->like > 1 ? "the same instructions" : "%.0f%% alike", 100 * x->like);
    if (x->version == OTHER) {
        r->why = strcat(strcpy(xalloc(strlen(r->why) + 40), r->why), row[j].header[0] ? "" : " with the other optimisation");
    }
    if (itself) {
        note(&r->why, "its asserts name it");
    } else if (x->texts >= 1) {
        note(&r->why, "%.0f texts", x->texts);
    }
    if (all > 0) {
        note(&r->why, "%.0f of %.0f callers", ceil(yes), ceil(all));
    }
    if (known) {
        note(&r->why, "%d of %d calls and variables", same, known);
    }
    note(&r->why, r->moved ? "at another place" : beside ? "between its neighbours" : "in order");
}

static int nrenamed;
static struct {
    const char *there, *here;
} renamed[16];                                               // files that have another name here

static const char *here_named(const char *file)
{
    for (int k = 0; k < nrenamed; k++) {
        if (!strcmp(renamed[k].there, file)) {
            return renamed[k].here;
        }
    }
    return file;
}

static const char *file_near(int i, int step, int *unoptimised)  // the file of the next function in this direction that has one
{
    for (; i >= 0 && i < nmine; i += step) {
        const Result *r = &result[i];
        if ((r->file && r->file[0]) || (r->other >= 0 && !r->moved)) {
            *unoptimised = mine[i]->unoptimised;
            return r->file && r->file[0] ? r->file : row[r->other].file;
        }
    }
    return "";
}

// The file our function belongs to, or "" when it stands between two files and nothing tells. A file is optimised as a whole or not at all
static const char *file_of(int i)
{
    int before = 0, behind = 0;
    const char *a = file_near(i, -1, &before), *b = file_near(i, 1, &behind);
    if (!strcmp(a, b) || (result[i].file && result[i].file[0]) || (result[i].other >= 0 && !result[i].moved)) {
        return a;
    }
    if (result[i].other >= 0 && (!strcmp(row[result[i].other].file, a) || !strcmp(row[result[i].other].file, b))) {
        return row[result[i].other].file;
    }
    return before != behind ? before == mine[i]->unoptimised ? a : b : "";
}

// ------------------------------------------------------------ variables

typedef struct {
    uint32_t addr;                                           // ours
    double yes, all;
    int by;                                                  // how many functions say so
    const char *how;
} Place;

static int by_said(const void *a, const void *b)
{
    const Said *x = a, *y = b;
    return x->theirs != y->theirs ? (x->theirs < y->theirs ? -1 : 1) : x->ours != y->ours ? (x->ours < y->ours ? -1 : 1) : x->by - y->by;
}

// Where the sister's variable v stands here: each use of it, or of a part of it, says where it begins
static Place place_of(int v)
{
    Place p = {0, 0, 0, 0, ""};
    uint32_t a = variable[v].addr, size = variable[v].size ? variable[v].size : 1;
    int lo = 0, hi = nsaid;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (said[mid].theirs < a) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    Votes at = {NULL, 0, 0};
    int end = lo;
    for (; end < nsaid && said[end].theirs < a + size; end++) {
        add_vote(&at, said[end].ours - (said[end].theirs - a), said[end].theirs == a ? said[end].weight : said[end].weight / 4);
    }
    const Vote *top = top_vote(&at);
    if (top) {
        int last = -1;
        p = (Place) {top->addr, top->weight, at.sum, 0, ""};
        for (int k = lo; k < end; k++) {
            if (said[k].ours - (said[k].theirs - a) == top->addr && said[k].by != last) {
                last = said[k].by;
                p.by++;
            }
        }
    }
    free(at.v);
    return p;
}

// ------------------------------------------------------------ output

static void put_text(FILE *f, const char *s)
{
    if (strpbrk(s, ",\"\n")) {
        fputc('"', f);
        for (; *s; s++) {
            if (*s == '"') {
                fputc('"', f);
            }
            fputc(*s, f);
        }
        fputc('"', f);
    } else {
        fputs(s, f);
    }
}

static FILE *output(const char *name, int write)
{
    FILE *f = fopen(write ? hh_path(name) : "/dev/null", "w");
    if (!f) {
        die("can't write %s", hh_path(name));
    }
    return f;
}

static void write_functions(int write)
{
    FILE *f = output("config/assigned.csv", write), *g = output("config/gone.csv", write);
    static const char *const states[] = {"same", "names", "numbers", "changed", "new"};
    int count[5] = {0}, bytes[5] = {0}, sure[2] = {0}, moved = 0, open = 0, by[NVERSION] = {0};
    fputs("address,size,name,file,optimised,state,sure,sister,why\n", f);
    for (int i = 0; i < nmine; i++) {
        const Result *r = &result[i];
        int j = r->other;
        fprintf(f, "0x%08X,%d,", mine[i]->addr, 4 * mine[i]->n);
        if (j >= 0) {
            put_text(f, row[j].name);
        } else if (own_name(i, 0)) {
            fputs(own_name(i, 0), f);                        // as the source has it, without the parameters
        } else {
            fprintf(f, "func_%08X", mine[i]->addr);
            open++;
        }
        fputc(',', f);
        put_text(f, here_named(file_of(i)));
        fprintf(f, ",%s,%s,%s,", mine[i]->unoptimised ? "no" : "", r->state, r->sure);
        if (j >= 0) {
            fprintf(f, "0x%08X", row[j].addr);
        }
        fputc(',', f);
        put_text(f, r->why ? r->why : "");
        fputc('\n', f);
        for (int k = 0; k < 5; k++) {
            if (!strcmp(states[k], r->state)) {
                count[k]++;
                bytes[k] += 4 * mine[i]->n;
            }
        }
        sure[0] += !strcmp(r->sure, "sure");
        sure[1] += !strcmp(r->sure, "likely");
        moved += r->moved;
        if (j >= 0 && like(i, j)->like > 1) {
            by[(int) like(i, j)->source]++;
        }
    }
    int gone = 0, gone_bytes = 0;
    fputs("sister,size,name,file\n", g);
    for (int j = 0; j < ntheirs; j++) {
        if (partner[j] < 0) {
            fprintf(g, "0x%08X,%u,", row[j].addr, row[j].size);
            put_text(g, row[j].name);
            fprintf(g, ",%s\n", here_named(row[j].file));
            gone++;
            gone_bytes += (int) row[j].size;
        }
    }
    printf("%d functions of the game here, %d in the sister\n", nmine, ntheirs);
    for (int k = 0; k < 5; k++) {
        printf("  %-8s %5d  %8d bytes\n", states[k], count[k], bytes[k]);
    }
    printf("equal instructions: %d of them by the sister's source with its own settings, %d with the other optimisation, %d by its executable alone\n", by[OWN], by[OTHER], by[EXE]);
    printf("  gone     %5d  %8d bytes\nsure %d, likely %d; %d without a name; %d at another place\n", gone, gone_bytes, sure[0], sure[1], open, moved);
    fclose(f);
    fclose(g);
}

static int in_data(uint32_t addr)
{
    const ElfSection *d = elf_section(&here, ".data");
    return addr >= d->addr && addr < d->addr + d->size;
}

static uint32_t align_up(uint32_t a, uint32_t size)
{
    uint32_t to = size >= 8 ? 8 : size >= 4 ? 4 : size >= 2 ? 2 : 1;
    return (a + to - 1) / to * to;
}

// Has our memory at addr what the sister has in variable v? Two addresses count as equal: what they lead to isn't checked here. 2: yes, and it isn't all zeros
static int same_contents(int v, uint32_t addr)
{
    uint32_t size = variable[v].size;
    const uint8_t *a = elf_at(&here, addr, size), *b = elf_at(&there, variable[v].addr, size);
    int any = 0;
    if (!a || !b || !size) {
        return 0;
    }
    for (uint32_t i = 0; i < size; i++) {
        any |= b[i];
        if (a[i] != b[i]) {
            uint32_t k = i / 4 * 4;
            if (k + 4 > size || get32(a + k) < 0x100000 || get32(a + k) >= 0xA00000 || get32(b + k) < 0x100000 || get32(b + k) >= 0xA00000) {
                return 0;
            }
            i = k + 3;
        }
    }
    return any ? 2 : 1;
}

// Variables with a value stand in .data, in the order of the sister's. (Those without one are common ones here: the linker put them into .sbss and .bss in
// an order of its own.) So what no function uses is looked for between its neighbours: the same contents, or the only room that is left.
static void fill_data(Place *p)
{
    int *best = xalloc((size_t) nvariable * sizeof *best), *before = xalloc((size_t) nvariable * sizeof *before), top = -1;
    char *keep = xalloc((size_t) nvariable);
    for (int v = 0; v < nvariable; v++) {                    // the heaviest set of places in .data that are in order
        before[v] = -1;
        if (!p[v].addr || !in_data(p[v].addr)) {
            continue;
        }
        for (int q = 0; q < v; q++) {
            if (best[q] && p[q].addr < p[v].addr && best[q] > (before[v] < 0 ? 0 : best[before[v]])) {
                before[v] = q;
            }
        }
        best[v] = (before[v] < 0 ? 0 : best[before[v]]) + 1 + p[v].by;
        top = top < 0 || best[v] > best[top] ? v : top;
    }
    for (int v = top; v >= 0; v = before[v]) {
        keep[v] = 1;
    }
    for (int v = 0; v < nvariable; v++) {
        if (p[v].addr && in_data(p[v].addr) && !keep[v]) {
            p[v] = (Place) {0, 0, 0, 0, ""};
        }
    }
    for (int v = 0, last = -1; v < nvariable; v++) {
        if (p[v].addr) {
            last = in_data(p[v].addr) ? v : last;
            continue;
        }
        int next = v;
        while (next < nvariable && (!p[next].addr || !in_data(p[next].addr))) {
            next++;
        }
        uint32_t from = last >= 0 ? p[last].addr + variable[last].size : elf_section(&here, ".data")->addr;
        uint32_t to = next < nvariable ? p[next].addr : elf_section(&here, ".data")->addr + elf_section(&here, ".data")->size, at = 0;
        int found_at = 0;
        for (uint32_t a = align_up(from, variable[v].size); a + variable[v].size <= to && found_at < 2; a = align_up(a + 1, variable[v].size)) {
            if (same_contents(v, a) == 2) {
                at = found_at ? at : a;
                found_at++;
            }
        }
        if (found_at == 1 || (found_at && at == align_up(from, variable[v].size))) {
            p[v] = (Place) {at, 0, 0, 0, found_at == 1 && variable[v].size >= 8 ? "the same contents, between its neighbours" : "contents and place"};
            last = v;
        }
    }
    free(best);
    free(before);
    free(keep);
}

static void write_variables(int write)
{
    FILE *f = output("config/assigned_data.csv", write);
    Place *p = xalloc((size_t) nvariable * sizeof *p);
    int n = 0, sure = 0, filled = 0, where[3] = {0};
    qsort(said, (size_t) nsaid, sizeof *said, by_said);
    for (int v = 0; v < nvariable; v++) {
        p[v] = place_of(v);
    }
    fill_data(p);
    fputs("address,sister,size,name,file,sure,why\n", f);
    for (int v = 0; v < nvariable; v++) {
        if (!p[v].addr) {
            continue;
        }
        const ElfSection *in = elf_section_at(&here, p[v].addr);
        int is_sure = p[v].how[0] ? p[v].how[0] == 't' : p[v].yes >= 0.75 * p[v].all && (p[v].by >= 2 || p[v].yes >= 2 || same_contents(v, p[v].addr) == 2);
        fprintf(f, "0x%08X,0x%08X,%u,", p[v].addr, variable[v].addr, variable[v].size);
        put_text(f, variable[v].name);
        fprintf(f, ",%s,%s,", here_named(variable[v].file), is_sure ? "sure" : "likely");
        if (p[v].how[0]) {
            put_text(f, p[v].how);
            fputc('\n', f);
            filled++;
        } else {
            fprintf(f, "%.0f of %.0f uses in %d function%s\n", ceil(p[v].yes), ceil(p[v].all), p[v].by, p[v].by > 1 ? "s" : "");
        }
        where[in && !strcmp(in->name, ".data") ? 0 : in && strstr(in->name, "bss") ? 1 : 2]++;
        n++;
        sure += is_sure;
    }
    printf("%d of the sister's %d variables found, %d of them sure, %d by their contents: %d in .data, %d in .sbss and .bss, %d elsewhere\n", n, nvariable, sure, filled,
           where[0], where[1], where[2]);
    fclose(f);
    free(p);
}

static void explain(const char *name)
{
    uint32_t addr = (uint32_t) strtoul(name, NULL, 16);
    int only[64], n = 0;
    if (mine_at(addr) >= 0) {
        only[n++] = mine_at(addr);
    } else {
        int rows[64], m = find_functions(row, nrow, name, rows, 64);
        for (int k = 0; k < m; k++) {
            if (partner[rows[k]] >= 0) {
                only[n++] = partner[rows[k]];
            } else {
                printf("%s (%s) isn't here\n", row[rows[k]].name, row[rows[k]].file);
            }
        }
    }
    for (int k = 0; k < n; k++) {
        int i = only[k];
        const Result *r = &result[i];
        printf("0x%08X %d bytes, %s: %s\n", mine[i]->addr, 4 * mine[i]->n, r->other >= 0 ? row[r->other].name : "no counterpart", r->state);
        printf("  %s: %s\n", r->sure, r->why ? r->why : "");
        for (int q = 0; q < votes[i].n; q++) {
            int g = row_at(votes[i].v[q].addr);
            printf("  the callers say %s: %.1f\n", g >= 0 ? row[g].name : elf_symbol_at(&there, votes[i].v[q].addr) ? elf_symbol_at(&there, votes[i].v[q].addr)->name : "?", votes[i].v[q].weight);
        }
        for (int q = i > 2 ? i - 2 : 0; q <= i + 2 && q < nmine; q++) {
            printf("  %c 0x%08X %6d  %s\n", q == i ? '*' : ' ', mine[q]->addr, 4 * mine[q]->n, result[q].other >= 0 ? row[result[q].other].name : "-");
        }
    }
}

static void read_by_hand(int *pair)
{
    char *text = read_file(hh_path("config/assigned_by_hand.csv"), NULL), *f[4];
    for (int n = 0, got; text && (got = csv_next(&text, f, 4)) > 0; n++) {
        if (!n || got < 4) {
            continue;                                        // the head
        }
        if (!f[0][0]) {
            if (nrenamed < 16) {
                renamed[nrenamed].there = f[1];
                renamed[nrenamed++].here = f[2];
            }
            continue;
        }
        int i = mine_at((uint32_t) strtoul(f[0], NULL, 16)), j = -1;
        if (i < 0) {
            die("config/assigned_by_hand.csv: no function begins at %s", f[0]);
        }
        for (int k = 0; k < nrow && f[1][0]; k++) {
            j = strcmp(row[k].name, f[1]) ? j : k;
        }
        if (f[1][0] && f[1][0] != '-' && j < 0) {
            die("config/assigned_by_hand.csv: the sister has no %s", f[1]);
        }
        result[i].file = f[2];
        result[i].by_hand = f[3];
        result[i].named = f[1][0] != 0;
        if (f[1][0]) {                                       // a dash: none of the sister's
            for (int k = 0; k < nmine; k++) {
                pair[k] = pair[k] == j ? -1 : pair[k];
            }
            pair[i] = j;
        }
    }
}

static int test(void)
{
    int right = 0, wrong = 0, open = 0;
    for (int i = 0; i < nmine; i++) {
        int want = -1, many = 0;
        for (int j = 0; j < nrow && own_name(i, 0); j++) {
            if (names_itself(i, j) > 0) {
                want = j;
                many++;
            }
        }
        if (many != 1) {
            continue;                                        // it doesn't say, it is new, or a header's function
        }
        right += result[i].other == want;
        open += result[i].other < 0;
        if (result[i].other >= 0 && result[i].other != want) {
            wrong++;
            printf("0x%08X is %s, not %s\n", mine[i]->addr, row[want].name, row[result[i].other].name);
        }
    }
    printf("of %d functions that name themselves %d are right, %d wrong, %d open\n", right + wrong + open, right, wrong, open);
    return wrong > 0;
}

int main(int argc, char **argv)
{
    char path[4600];
    int nall, dry = argc > 1 && !strcmp(argv[1], "-n");
    blind = argc > 1 && !strcmp(argv[1], "-t");
    first_code = setting_number("first");
    last_code = setting_number("last");
    row = sister_table("functions", &nrow);
    variable = sister_table("variables", &nvariable);
    ntheirs = nrow;
    if (!elf_open(&here, game_exe())) {
        die("%s", elf_error);
    }
    snprintf(path, sizeof path, "%s/../%s/orig/%s", hh_root(), game_setting("sister"), game_setting("sister_exe"));
    if (!elf_open(&there, path)) {
        die("%s", elf_error);
    }
    read_libraries();
    found = scan(&here, &nall);
    nall = join_cases(&here, found, nall);
    nscan = nall;
    mine = xalloc((size_t) nall * sizeof *mine);
    for (int i = 0; i < nall; i++) {
        if (found[i].addr >= first_code && found[i].addr < last_code) {
            mine[nmine++] = code_exe(&here, found[i].addr, found[i].n);
        }
    }
    for (int v = 0; v < NVERSION; v++) {
        theirs[v] = xalloc((size_t) nrow * sizeof **theirs);
    }
    for (int j = 0; j < nrow; j++) {
        theirs[EXE][j] = code_exe(&there, row[j].addr, (int) row[j].size / 4);
    }
    read_objects(hh_path("build/sister/own/obj"), "", OWN);
    read_objects(hh_path("build/sister/other/obj"), "", OTHER);
    find_starts();
    size_t cells = (size_t) nmine * (size_t) ntheirs;
    likes = xalloc(cells * sizeof *likes);
    for (size_t k = 0; k < cells; k++) {
        likes[k].version = -1;
    }
    bonus = xalloc(cells * sizeof *bonus);
    votes = xalloc((size_t) nmine * sizeof *votes);
    result = xalloc((size_t) nmine * sizeof *result);
    partner = xalloc((size_t) nrow * sizeof *partner);
    int *seen[20], *pair = NULL, turns = 0;                  // until nothing changes, or a state comes back
    for (int again = 1; again && turns < 20; turns++) {
        int *next = seen[turns] = align_all(anchors(pair));
        for (int k = 0; k < turns; k++) {
            again = again && memcmp(seen[k], next, (size_t) nmine * sizeof *next);
        }
        pair = settled = next;
        count_votes(pair);
    }
    if (!blind) {
        read_by_hand(pair);
        count_votes(pair);
    }
    for (int j = 0; j < nrow; j++) {
        partner[j] = -1;
    }
    for (int i = 0; i < nmine; i++) {
        result[i].other = pair[i];
        if (pair[i] >= 0) {
            partner[pair[i]] = i;
        }
    }
    find_moved();
    for (int i = 0; i < nmine; i++) {
        judge(i);
    }
    for (int i = 0; i < nmine; i++) {                        // a guess is no name: its function may be somewhere else
        if (result[i].other >= 0 && !strcmp(result[i].sure, "guess")) {
            result[i].perhaps = result[i].other + 1;
            partner[result[i].other] = -1;
            result[i].other = -1;
            result[i].moved = 0;
        }
    }
    find_moved();
    for (int i = 0; i < nmine; i++) {
        free(result[i].why);
        result[i].why = NULL;
        judge(i);
    }
    if (blind) {
        return test();
    }
    if (argc > 1 && !dry) {
        for (int k = 1; k < argc; k++) {
            explain(argv[k]);
        }
        return 0;
    }
    printf("%d rounds\n", turns);
    write_functions(!dry);
    write_variables(!dry);
    return 0;
}
