// near_stabs.h -- the debug info (stabs inside .mdebug) as near.c and rules.c need it: every function's
// parameters, locals, static locals and source lines, the variables, and types with their members, bases and methods.
//
// The records are those that GCC 2.95 writes for C++; tools/stabs.py reads the same. They don't have `const`, `volatile` or the parameters of function
// pointers. A function has its mangled name (names.h gives the readable one), and a method has `this` as its first parameter.

#ifndef HH_NEAR_STABS_H
#define HH_NEAR_STABS_H

#include "elf.h"
#include <ctype.h>

typedef struct Type Type;

typedef struct {
    const char *name;
    Type *type;
    int bit, bits;                                           // position and width
} Member;

typedef struct {
    const char *name, *args;                                 // args: as mangled, or the whole mangled name
    Type *type;                                              // K_FUNCTION
    int is_static, is_const, is_virtual;
    char access;                                             // '0' private, '1' protected, '2' public
} Method;

enum { K_UNKNOWN, K_ALIAS, K_VOID, K_BASE, K_POINTER, K_FUNCTION, K_ARRAY, K_STRUCT, K_UNION, K_ENUM, K_XREF };    // K_POINTER: a reference, too

struct Type {
    int kind;
    const char *name;                                        // typedef name, or the tag when is_tag
    int is_tag;                                              // a class, struct, union or enum: in C++ its name is enough
    int is_reference;                                        // K_POINTER: `T &`
    int size;                                                // bytes: K_BASE, K_STRUCT, K_UNION
    int count;                                               // K_ARRAY
    char xref;                                               // K_XREF: s, u or e
    const char *xref_name;
    Type *to;                                                // K_ALIAS, K_POINTER, K_FUNCTION (its result), K_ARRAY
    Member *member;                                          // without the static ones and those of the bases. K_ENUM: the constants; `bit` is the value
    int nmember;
    Member *base, *fixed;                                    // the base classes, with their places; the static members, whose names are the plain ones
    int nbase, nfixed;
    Method *method;                                          // as recorded, with those that the compiler made itself
    int nmethod;
    int vptr;                                                // the place in bits of this class's own pointer to a virtual table, or -1
    const char *file;                                        // the source file whose tag or typedef this is
};

typedef struct {
    const char *name;
    Type *type;
    int offset;                                              // from the top of the frame: $fp + frame size + offset
    int in_register;
    int nested;                                              // in a nested block, which in optimised code is most often an inlined function
    int reg;                                                 // in_register: which one
} Local;

typedef struct {
    uint32_t addr;
    int line;
    int elsewhere;                                           // a line of another file, from an inline function
} Line;

typedef struct {
    const char *name, *file;                                 // name: mangled; file: as in functions.csv, "PS2/Main.cpp"
    const char *home;                                        // the file its lines are in: a header for some inline functions
    uint32_t addr;
    int is_static;
    Type *result;
    Local *param, *local;
    int nparam, nlocal;
    const char **static_name;                                // static variables declared inside the function
    int nstatic;
    int blocks;                                              // nested blocks that declare variables
    Line *line;
    int nline;
} DebugFunc;

typedef struct {
    const char *name, *file, *in_function;                   // in_function: NULL at file scope
    uint32_t addr;                                           // 0 for a global: look it up by name
    int is_static;
    Type *type;
} DebugVar;

typedef struct {
    DebugFunc *func;
    int nfunc;
    DebugVar *var;
    int nvar;
    Type **tag;                                              // every struct, union and enum that has a tag and a body
    int ntag;
    Type **typedefs;                                         // every typedef, once for each file that has it
    int ntypedef;
} Debug;

// Make room for one more item. The room doubles, so only 0 and powers of two from 16 up reallocate.
#define GROW(list, count) ((list) = grow_list((list), sizeof *(list), (size_t) (count)))

static void *grow_list(void *list, size_t item, size_t count)
{
    if (count == 0 || (count >= 16 && !(count & (count - 1)))) {
        list = realloc(list, item * (count ? 2 * count : 16));
        if (!list) {
            die("out of memory");
        }
    }
    return list;
}

// ---------------------------------------------------------------- reading one type

typedef struct {
    Type **number;                                           // the file's type numbers
    int nnumber;
    int bad;
} TypeTable;

static Type *new_type(int kind)
{
    Type *t = xalloc(sizeof *t);
    t->kind = kind;
    t->vptr = -1;
    return t;
}

static Type *numbered(TypeTable *tt, int n)
{
    if (n < 0 || n > 200000) {
        tt->bad = 1;
        n = 0;
    }
    if (n >= tt->nnumber) {
        int want = n * 2 + 64;
        tt->number = realloc(tt->number, (size_t) want * sizeof *tt->number);
        if (!tt->number) {
            die("out of memory");
        }
        memset(tt->number + tt->nnumber, 0, (size_t) (want - tt->nnumber) * sizeof *tt->number);
        tt->nnumber = want;
    }
    if (!tt->number[n]) {
        tt->number[n] = new_type(K_UNKNOWN);
    }
    return tt->number[n];
}

static const char *cut(const char *s, const char *end)
{
    char *d = xalloc((size_t) (end - s) + 1);
    memcpy(d, s, (size_t) (end - s));
    return d;
}

static const char *upto(TypeTable *tt, const char *p, char c)
{
    const char *q = strchr(p, c);
    if (!q) {
        tt->bad = 1;
        return p + strlen(p);
    }
    return q;
}

static long long bound(const char *p)
{
    return *p == '0' && isdigit((unsigned char) p[1]) ? (long long) strtoull(p, NULL, 8) : strtoll(p, NULL, 10);
}

// The size of a basic type by its name. In this release of the compiler `long long` has 128 bits, more than bound() can hold.
static int basic_size(const char *name)
{
    static const struct { const char *name; int size; } BASIC[] = {
        {"char", 1}, {"signed char", 1}, {"unsigned char", 1}, {"short int", 2}, {"short unsigned int", 2}, {"int", 4}, {"unsigned int", 4}, {"bool", 4}, {"float", 4},
        {"long int", 8}, {"long unsigned int", 8}, {"long long int", 16}, {"long long unsigned int", 16}, {"double", 8}, {"long double", 8}, {"__wchar_t", 4},
        {"__int128_t", 16}, {"__uint128_t", 16}, {"__vtbl_ptr_type", 8},
    };
    for (size_t i = 0; i < sizeof BASIC / sizeof *BASIC; i++) {
        if (!strcmp(BASIC[i].name, name)) {
            return BASIC[i].size;
        }
    }
    return 0;
}

// The colon behind a name; "DustSystem::DustBox" has others in it. NULL when there is none.
static const char *name_end(const char *s)
{
    for (; *s; s++) {
        if (*s == ':') {
            if (s[1] != ':') {
                return s;
            }
            s++;
        }
    }
    return NULL;
}

static Type *read_type(TypeTable *tt, const char **at, Type *into);

// The methods of one name: TYPE:ARGUMENTS;ACCESS CV KIND ... up to a `;`. KIND: `.` ordinary, `?` static, `*` virtual, with its number and the class that has the slot.
static const char *read_methods(TypeTable *tt, const char *p, const char *name, Type *t)
{
    while (*p && *p != ';' && !tt->bad) {
        Method m = {.name = name, .type = read_type(tt, &p, NULL)};
        const char *q = upto(tt, p + (*p != 0), ';');
        if (tt->bad || !q[1] || !q[2] || !q[3]) {
            tt->bad = 1;
            break;
        }
        m.args = cut(p + 1, q);
        m.access = q[1];
        m.is_const = strchr("BD", q[2]) != NULL;
        m.is_static = q[3] == '?';
        m.is_virtual = q[3] == '*';
        p = q + 4;
        if (m.is_virtual) {
            p = upto(tt, p, ';');
            p += *p != 0;
            read_type(tt, &p, NULL);
            p += *p == ';';
        }
        GROW(t->method, t->nmethod);
        t->method[t->nmethod++] = m;
    }
    return p + (*p != 0);
}

// Read the type at *at. `into`: the numbered type this text defines, or NULL.
static Type *read_type(TypeTable *tt, const char **at, Type *into)
{
    const char *p = *at;
    int size = 0;
    while (*p == '@' && !isdigit((unsigned char) p[1])) {    // an attribute: @s16; gives the size in bits
        if (p[1] == 's') {
            size = atoi(p + 2) / 8;
        }
        p = upto(tt, p, ';');
        p += *p != 0;
    }
    if (tt->bad) {
        return new_type(K_UNKNOWN);
    }
    if (isdigit((unsigned char) *p)) {
        int n = (int) strtol(p, (char **) &p, 10);
        Type *t = numbered(tt, n);
        if (*p == '=') {
            p++;
            if (strtol(p, NULL, 10) == n && isdigit((unsigned char) *p)) {             // "20=20" is void
                strtol(p, (char **) &p, 10);
                t->kind = K_VOID;
            } else {
                read_type(tt, &p, t);
            }
        }
        *at = p;
        if (into && into != t) {
            into->kind = K_ALIAS;
            into->to = t;
            if (size) {
                into->size = size;
            }
            return into;
        }
        return t;
    }
    Type *t = into ? into : new_type(K_UNKNOWN);
    char c = *p;
    if (c) {
        p++;
    }
    switch (c) {
    case '*':
    case '&':
        t->kind = K_POINTER;
        t->is_reference = c == '&';
        t->to = read_type(tt, &p, NULL);
        break;
    case '-':                                                // one of the compiler's own, "-16;" for bool
        p = upto(tt, p, ';');
        p += *p != 0;
        t->kind = K_BASE;
        t->size = 4;
        break;
    case '@':                                                // a pointer to a member: class, type
        read_type(tt, &p, NULL);
        p += *p == ',';
        read_type(tt, &p, NULL);
        t->kind = K_BASE;
        t->size = 4;
        break;
    case '#':                                                // the type of a method: ## RESULT; or # CLASS, RESULT, PARAMETERS;
        t->kind = K_FUNCTION;
        if (*p == '#') {
            p++;
        } else {
            read_type(tt, &p, NULL);
            p += *p == ',';
        }
        t->to = read_type(tt, &p, NULL);
        while (*p == ',') {
            p++;
            read_type(tt, &p, NULL);
        }
        p += *p == ';';
        break;
    case 'f':
        t->kind = K_FUNCTION;
        t->to = read_type(tt, &p, NULL);
        break;
    case 'k':
    case 'B':
        t->kind = K_ALIAS;
        t->to = read_type(tt, &p, NULL);
        break;
    case 'r': {
        read_type(tt, &p, NULL);
        long long lo, hi;
        p += *p == ';';
        lo = bound(p);
        p = upto(tt, p, ';');
        p += *p != 0;
        hi = bound(p);
        p = upto(tt, p, ';');
        p += *p != 0;
        t->kind = K_BASE;
        t->size = size ? size : hi == 0 && lo > 0 ? (int) lo : hi > 0 && hi <= 255 ? 1 : hi > 0 && hi <= 65535 ? 2 : 4;
        break;
    }
    case 'x':
        t->kind = K_XREF;
        t->xref = *p;
        if (*p) {
            const char *q = upto(tt, ++p, ':');
            t->xref_name = cut(p, q);
            p = q + (*q != 0);
        }
        break;
    case 'a': {
        p += *p == 'r';
        read_type(tt, &p, NULL);
        p += *p == ';';
        long long lo = bound(p);
        p = upto(tt, p, ';');
        p += *p != 0;
        long long hi = bound(p);
        p = upto(tt, p, ';');
        p += *p != 0;
        t->kind = K_ARRAY;
        t->count = hi == 0xFFFFFFFFLL ? 0 : (int) (hi - lo + 1);
        t->to = read_type(tt, &p, NULL);
        break;
    }
    case 'e':
        t->kind = K_ENUM;
        while (*p && *p != ';' && !tt->bad) {                // NAME:VALUE, for each constant
            const char *q = upto(tt, p, ':');
            Member m = {.name = cut(p, q), .bit = (int) strtol(q + (*q != 0), NULL, 10)};
            GROW(t->member, t->nmember);
            t->member[t->nmember++] = m;
            p = upto(tt, q, ',');
            p += *p != 0;
        }
        p += *p != 0;
        break;
    case 's':
    case 'u':
        t->size = (int) strtol(p, (char **) &p, 10);
        if (*p == '!') {                                     // the bases: ! COUNT, then VIRTUAL ACCESS PLACE, TYPE; for each
            int n = (int) strtol(p + 1, (char **) &p, 10);
            for (p += *p == ','; n > 0 && !tt->bad && *p && p[1]; n--) {
                Member m = {.name = ""};
                m.bit = (int) strtol(p + 2, (char **) &p, 10);
                p += *p == ',';
                m.type = read_type(tt, &p, NULL);
                p += *p == ';';
                GROW(t->base, t->nbase);
                t->base[t->nbase++] = m;
            }
        }
        while (*p && *p != ';' && !tt->bad) {
            Member m;
            const char *q = upto(tt, p, ':');
            m.name = cut(p, q);
            p = q + (*q != 0);
            if (*p == ':') {
                p = read_methods(tt, p + 1, m.name, t);
                continue;
            }
            if (*p == '/' && p[1]) {                         // its access
                p += 2;
            }
            m.type = read_type(tt, &p, NULL);
            if (*p == ':') {                                 // a static member: its mangled name
                p = upto(tt, p, ';');
                p += *p != 0;
                m.bit = m.bits = 0;
                GROW(t->fixed, t->nfixed);
                t->fixed[t->nfixed++] = m;
                continue;
            }
            if (*p != ',') {
                tt->bad = 1;
                break;
            }
            m.bit = (int) strtol(p + 1, (char **) &p, 10);
            if (!strncmp(m.name, "$vf", 3)) {
                t->vptr = m.bit;
                p += *p == ';';
                continue;
            }
            if (*p != ',') {
                tt->bad = 1;
                break;
            }
            m.bits = (int) strtol(p + 1, (char **) &p, 10);
            p += *p == ';';
            GROW(t->member, t->nmember);
            t->member[t->nmember++] = m;
        }
        p += *p != 0;
        if (*p == '~') {                                     // the class that the pointer to the virtual table came from
            p = upto(tt, p, ';');
            p += *p != 0;
        }
        t->kind = c == 's' ? K_STRUCT : K_UNION;
        break;
    default:
        tt->bad = 1;
    }
    if (size && t->kind == K_BASE) {
        t->size = size;
    }
    *at = p;
    return t;
}

// ---------------------------------------------------------------- questions about types

// Look through typedefs; a reference to a struct defined in another file gives that struct.
static Type *real_type(const Debug *d, Type *t)
{
    for (int i = 0; t && i < 40; i++) {
        if (t->kind == K_ALIAS) {
            t = t->to;
        } else if (t->kind == K_XREF) {
            Type *found = NULL;
            for (int k = 0; d && k < d->ntag; k++) {
                if (!strcmp(d->tag[k]->name, t->xref_name)) {
                    found = d->tag[k];
                    break;
                }
            }
            if (!found) {
                return t;
            }
            t->kind = K_ALIAS;                               // remember it
            t->to = found;
            t = found;
        } else {
            return t;
        }
    }
    return t;
}

static const Debug *own_debug;                               // the game's own records: game_alignment doesn't hold for a sibling

static int element_align(const Debug *d, const Type *t)
{
    for (int i = 0; d && d == own_debug && t && i < 40; i++, t = t->to) {
        if (t->name && game_alignment(t->name)) {
            return game_alignment(t->name);
        }
        if (t->kind != K_ALIAS && t->kind != K_ARRAY) {
            break;
        }
    }
    return 1;
}

static int type_size(const Debug *d, Type *t)
{
    t = real_type(d, t);
    if (!t) {
        return 0;
    }
    switch (t->kind) {
    case K_BASE:
    case K_STRUCT:
    case K_UNION:
        return t->size;
    case K_POINTER:
    case K_ENUM:
        return 4;
    case K_ARRAY:
        return game_rounds() ? (t->count * type_size(d, t->to) + element_align(d, t->to) - 1) / element_align(d, t->to) * element_align(d, t->to) : t->count * type_size(d, t->to);
    default:
        return 0;
    }
}

static __attribute__((unused)) const char *type_name(Type *t)
{
    for (int i = 0; t && i < 40; i++) {
        if (t->name) {
            return t->name;
        }
        if (t->kind == K_XREF) {
            return t->xref_name;
        }
        if (t->kind != K_ALIAS) {
            break;
        }
        t = t->to;
    }
    return NULL;
}

// The C++ spelling of a declaration of `name`, as in the generated headers. A class needs no `struct` in front of its name.
static __attribute__((unused)) void declare(char *out, size_t n, Type *t, const char *name)
{
    static const struct { const char *stab, *c; } SHORT_NAME[] = {
        {"long int", "long"}, {"long unsigned int", "unsigned long"}, {"long long int", "long long"},
        {"long long unsigned int", "unsigned long long"}, {"short int", "short"}, {"short unsigned int", "unsigned short"},
        {"__wchar_t", "wchar_t"}, {"__int128_t", "long128"}, {"__uint128_t", "u_long128"},
    };
    char inner[600];
    const char *gap = name[0] && name[0] != '[' ? " " : "";
    if (!t) {
        snprintf(out, n, "?%s%s", gap, name);
        return;
    }
    if (t->name && !strcmp(t->name, "__builtin_va_list")) {                            // GCC's first name for void *
        snprintf(out, n, "void *%s", name);
        return;
    }
    if (t->name) {
        const char *base = t->name;
        for (size_t i = 0; i < sizeof SHORT_NAME / sizeof *SHORT_NAME; i++) {
            if (!strcmp(base, SHORT_NAME[i].stab)) {
                base = SHORT_NAME[i].c;
            }
        }
        snprintf(out, n, "%s%s%s", base, gap, name);
        return;
    }
    switch (t->kind) {
    case K_ALIAS:
        declare(out, n, t->to, name);
        break;
    case K_VOID:
        snprintf(out, n, "void%s%s", gap, name);
        break;
    case K_XREF:
        snprintf(out, n, "%s%s%s", t->xref_name, gap, name);
        break;
    case K_POINTER: {
        Type *to = t->to;
        while (to && !to->name && to->kind == K_ALIAS) {
            to = to->to;
        }
        int wrap = to && !to->name && (to->kind == K_FUNCTION || to->kind == K_ARRAY);
        snprintf(inner, sizeof inner, wrap ? "(%c%s)" : "%c%s", t->is_reference ? '&' : '*', name);
        declare(out, n, to, inner);
        break;
    }
    case K_FUNCTION:
        snprintf(inner, sizeof inner, "%s()", name);
        declare(out, n, t->to, inner);
        break;
    case K_ARRAY:
        snprintf(inner, sizeof inner, "%s[%d]", name, t->count);
        declare(out, n, t->to, inner);
        break;
    case K_STRUCT:
    case K_UNION:
    case K_ENUM:
        snprintf(out, n, "%s { ... }%s%s", t->kind == K_STRUCT ? "struct" : t->kind == K_UNION ? "union" : "enum", gap, name);
        break;
    default:
        snprintf(out, n, "?%s%s", gap, name);
    }
}

// The member of this name, of the class itself or of a base; *bit is its place in the whole. A static one has no place, and *bit is -1. NULL when there is none.
static __attribute__((unused)) const Member *find_member(const Debug *d, Type *t, const char *name, int *bit)
{
    t = real_type(d, t);
    if (!t || (t->kind != K_STRUCT && t->kind != K_UNION)) {
        return NULL;
    }
    for (int i = 0; i < t->nmember; i++) {
        if (!strcmp(t->member[i].name, name)) {
            *bit = t->member[i].bit;
            return &t->member[i];
        }
    }
    for (int i = 0; i < t->nfixed; i++) {
        if (!strcmp(t->fixed[i].name, name)) {
            *bit = -1;
            return &t->fixed[i];
        }
    }
    for (int i = 0; i < t->nbase; i++) {
        const Member *m = find_member(d, t->base[i].type, name, bit);
        if (m) {
            *bit += *bit >= 0 ? t->base[i].bit : 0;
            return m;
        }
    }
    return NULL;
}

// Is `base` the class `t` or one of its bases?
static __attribute__((unused)) int is_base_of(const Debug *d, Type *base, Type *t)
{
    base = real_type(d, base);
    t = real_type(d, t);
    if (!base || !t || base == t || (base->name && t->name && base->is_tag && t->is_tag && !strcmp(base->name, t->name))) {
        return base && t;
    }
    for (int i = 0; i < t->nbase; i++) {
        if (is_base_of(d, base, t->base[i].type)) {
            return 1;
        }
    }
    return 0;
}

#define ADD(...) (len += len < n ? (size_t) snprintf(out + len, n - len, __VA_ARGS__) : 0)

// Follow an offset into a type and write the member it reaches. Returns the type found there, or NULL. For an address
// that is taken, not read, it stops at the first thing that starts there: `tbl`, not `tbl[0].x`.
static __attribute__((unused)) Type *member_path(const Debug *d, char *out, size_t n, const char *base, Type *t, int off, int indexed, int address)
{
    size_t len = 0;
    int size = type_size(d, t);
    Type *r = real_type(d, t);
    ADD("%s", base);
    if (size > 0 && (off < 0 || off >= size)) {              // a step to another element
        int step = off >= 0 ? off / size : -((-off + size - 1) / size);
        ADD("[%d]", step);
        off -= step * size;
    } else if (indexed && r && r->kind != K_ARRAY) {
        ADD("[]");
        indexed = 0;
    }
    for (int depth = 0; depth < 20; depth++) {
        r = real_type(d, t);
        if (!r || (address && !off && !indexed)) {
            break;
        }
        if (r->kind == K_ARRAY) {
            int one = type_size(d, r->to);
            if (one <= 0) {
                break;
            }
            if (indexed && off / one == 0) {
                ADD("[]");
            } else {
                ADD(indexed ? "[+%d]" : "[%d]", off / one);
            }
            indexed = 0;
            off %= one;
            t = r->to;
        } else if (r->kind == K_STRUCT || r->kind == K_UNION) {
            Member *m = NULL;
            for (int i = 0; i < r->nmember && !m; i++) {
                if (r->member[i].bit / 8 <= off && off < (r->member[i].bit + r->member[i].bits + 7) / 8) {
                    m = &r->member[i];
                }
            }
            if (!m) {                                        // a member of a base has no other name in front; the bases stand before the own members
                Member *b = NULL;
                for (int i = 0; i < r->nbase; i++) {
                    if (r->base[i].bit / 8 <= off && off < r->base[i].bit / 8 + type_size(d, r->base[i].type)) {
                        b = &r->base[i];
                    }
                }
                if (b) {
                    off -= b->bit / 8;
                    t = b->type;
                    continue;
                }
                if (r->vptr >= 0 && r->vptr / 8 == off) {
                    ADD("._vptr");
                    return NULL;
                }
                break;
            }
            ADD(".%s", m->name);
            off -= m->bit / 8;
            t = m->type;
        } else {
            if (off) {
                ADD("+%d", off);
            }
            return off ? NULL : t;
        }
    }
    if (off) {
        ADD("+0x%X", off);
    }
    return NULL;
}

// ---------------------------------------------------------------- reading a file's records

static int cmp_line(const void *a, const void *b)
{
    const Line *x = a, *y = b;
    return x->addr != y->addr ? (x->addr < y->addr ? -1 : 1) : x->line - y->line;
}

// 1 when the executable has debug info this can read.
static int debug_load(Debug *d, const Elf *e)
{
    memset(d, 0, sizeof *d);
    const ElfSection *sec = elf_section(e, ".mdebug");
    if (!sec || sec->size < 96 || get16(e->data + sec->offset) != 0x7009) {
        return 0;
    }
    const uint8_t *h = e->data + sec->offset + 4;            // the header's 23 words after its magic number
    uint32_t syms = get32(h + 32), strs = get32(h + 56), nfile = get32(h + 68), files = get32(h + 72);
    char *joined = NULL;
    size_t njoined = 0, cap = 0;
    if ((uint64_t) files + 72ull * nfile > e->size) {
        return 0;
    }
    for (uint32_t i = 0; i < nfile; i++) {
        const uint8_t *fd = e->data + files + 72 * i;
        uint32_t rss = get32(fd + 4), base = get32(fd + 8), first = get32(fd + 16), count = get32(fd + 20);
        const char *text = (const char *) e->data + strs + base, *file = text + rss, *home = file, *folder = "";
        TypeTable tt = {0};
        int cur = -1, func0 = d->nfunc;
        Line *lines = NULL;
        int nlines = 0;
        njoined = 0;
        for (uint32_t j = 0; j < count; j++) {
            const uint8_t *r = e->data + syms + 12 * (first + j);
            uint32_t iss = get32(r), value = get32(r + 4), bits = get32(r + 8), index = bits >> 12;
            const char *s = iss == 0xFFFFFFFFu ? "" : text + iss;
            if ((index & 0xFFF00) != 0x8F300) {
                if ((bits & 63) == 5 && *s && !strncmp(s, "$LM", 3) && index != 0xFFFFF) {                       // a statement's address and line
                    GROW(lines, nlines);
                    lines[nlines++] = (Line) {value, (int) index, strcmp(home, file) != 0};
                }
                continue;
            }
            int code = (int) (index & 0xFF);
            size_t len = strlen(s);
            int more = len && s[len - 1] == '\\';            // a long record continues in the next one
            if (more || njoined) {
                size_t take = len - (size_t) more;
                if (njoined + take + 1 > cap) {
                    cap = 2 * (njoined + take + 1);
                    joined = realloc(joined, cap);
                    if (!joined) {
                        die("out of memory");
                    }
                }
                memcpy(joined + njoined, s, take);
                njoined += take;
                joined[njoined] = 0;
                if (more) {
                    continue;
                }
                s = joined;
                njoined = 0;
            }
            if (code == 0x64 && *s && s[strlen(s) - 1] == '/') {
                folder = s == joined ? strdup(s) : s;
            } else if (code == 0x64 && *s) {
                file = home = file_name(folder, s == joined ? strdup(s) : s);
            }
            if (code == 0x84 && *s) {
                home = file_name(folder, s == joined ? strdup(s) : s);
            }
            if (code == 0xC0 && cur >= 0) {
                d->func[cur].blocks++;
            }
            const char *colon = name_end(s);
            if (!colon) {
                continue;
            }
            const char *name = cut(s, colon), *p = colon + 1;
            char c = *p;
            tt.bad = 0;
            if (code == 0x80 && (c == 't' || c == 'T')) {
                int tag = 0, alias = 0;
                for (; *p == 't' || *p == 'T'; p++) {
                    tag |= *p == 'T';
                    alias |= *p == 't';
                }
                Type *t = read_type(&tt, &p, NULL);
                int blank = name[strspn(name, " ")] == 0;
                if (!blank && basic_size(name)) {
                    real_type(NULL, t)->kind = K_BASE;
                    real_type(NULL, t)->size = basic_size(name);
                }
                if (!blank && alias && game_own_number(name) && t->to && t->to->kind == K_ARRAY && !t->to->name) {
                    t->to->name = name;                      // the array itself stands for the typedef: see own_number in tools/stabs.py
                }
                if (!blank && tag) {
                    t->name = name;
                    t->is_tag = 1;
                    if (t->kind == K_STRUCT || t->kind == K_UNION || t->kind == K_ENUM) {
                        t->file = file;
                        GROW(d->tag, d->ntag);
                        d->tag[d->ntag++] = t;
                    }
                } else if (!blank && alias && !t->name) {
                    t->name = name;
                    t->file = file;
                    GROW(d->typedefs, d->ntypedef);
                    d->typedefs[d->ntypedef++] = t;
                }
            } else if (code == 0x24 && (c == 'F' || c == 'f')) {
                p++;
                DebugFunc f = {.name = name, .file = file, .home = home, .addr = value, .is_static = c == 'f', .result = read_type(&tt, &p, NULL)};
                GROW(d->func, d->nfunc);
                cur = d->nfunc;
                d->func[d->nfunc++] = f;
            } else if (code == 0xA0 && (c == 'p' || c == 'v') && cur >= 0) {
                p++;
                DebugFunc *f = &d->func[cur];
                GROW(f->param, f->nparam);
                f->param[f->nparam++] = (Local) {name, read_type(&tt, &p, NULL), (int32_t) value, 0, 0, 0};
            } else if (code == 0x40 && (c == 'P' || c == 'a')) {                       // a parameter's register, which is all that some have
                p++;
                Type *t = read_type(&tt, &p, NULL);
                int known = cur < 0;
                for (int k = 0; !known && k < d->func[cur].nparam; k++) {
                    known = !strcmp(d->func[cur].param[k].name, name);
                }
                if (!known) {
                    DebugFunc *f = &d->func[cur];
                    GROW(f->param, f->nparam);
                    f->param[f->nparam++] = (Local) {name, t, 0, 1, 0, (int) value};
                }
            } else if (cur >= 0 && ((code == 0x80 && c && (isdigit((unsigned char) c) || strchr("#*@", c))) || (code == 0x40 && c == 'r'))) {
                p += code == 0x40;
                DebugFunc *f = &d->func[cur];
                GROW(f->local, f->nlocal);
                f->local[f->nlocal++] = (Local) {name, read_type(&tt, &p, NULL), code == 0x40 ? 0 : (int32_t) value, code == 0x40, d->func[cur].blocks > 0, code == 0x40 ? (int) value : 0};
            } else if ((code == 0x20 || code == 0x26 || code == 0x28) && (c == 'G' || c == 'S' || c == 'V')) {
                p++;
                DebugVar v = {name, file, NULL, c == 'G' ? 0 : value, c != 'G', read_type(&tt, &p, NULL)};
                if (c == 'V' && cur >= 0) {
                    DebugFunc *f = &d->func[cur];
                    GROW(f->static_name, f->nstatic);
                    f->static_name[f->nstatic++] = name;
                    v.in_function = f->name;
                }
                GROW(d->var, d->nvar);
                d->var[d->nvar++] = v;
            }
        }
        // give each function its lines
        if (nlines) {
            qsort(lines, (size_t) nlines, sizeof *lines, cmp_line);
        }
        for (int k = func0; k < d->nfunc; k++) {
            uint32_t end = 0xFFFFFFFFu;
            for (int m = func0; m < d->nfunc; m++) {
                if (d->func[m].addr > d->func[k].addr && d->func[m].addr < end) {
                    end = d->func[m].addr;
                }
            }
            for (int m = 0; m < nlines; m++) {
                if (lines[m].addr >= d->func[k].addr && lines[m].addr < end) {
                    if (!d->func[k].nline) {
                        d->func[k].line = &lines[m];
                    }
                    d->func[k].nline++;
                }
            }
        }
        free(tt.number);
    }
    free(joined);
    return d->nfunc > 0;
}

#endif
