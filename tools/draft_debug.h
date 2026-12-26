// draft_debug.h -- types, functions, variables, source lines and scopes from the debug records

#ifndef DRAFT_DEBUG_H
#define DRAFT_DEBUG_H

#include "draft_base.h"

enum { T_VOID, T_INT, T_FLOAT, T_PTR, T_ARRAY, T_STRUCT, T_UNION, T_ENUM, T_FUNC, T_CONST, T_VOLATILE, T_ALIAS, T_XREF };

typedef struct Type Type;

typedef struct {
    const char *name;             // of a base class: ""
    Type *type;
    int off, bits;                // both in bits
} Member;

typedef struct {
    const char *name;
    int index;                    // in the table of virtual functions, or -1
    bool is_static;
    Type *type;                   // of the function
} Method;

typedef struct {
    const char *name, *mangled;
    Type *type;
} Shared;                         // a static member

typedef struct {
    const char *name;
    int value;
} Enumerator;

struct Type {
    u8 kind;
    bool uns, is_tag, known;
    bool ref;                     // of T_PTR: a reference
    int size;                     // of T_INT and T_FLOAT, and of a struct or union
    int count;                    // of an array
    Type *sub;
    Member *m;
    int nm, cm;
    Enumerator *e;
    int ne, ce;
    Method *method;
    int nmethod, cmethod;
    Shared *shared;
    int nshared, cshared;
    int bases;                    // the first members are those of so many base classes
    int vptr;                     // where the pointer to the table of virtual functions is, in bytes, or -1: not in this very class
    const char *name;             // typedef name, tag or basic type
    const char *args;             // of T_FUNC: "int, char *", or NULL when nothing says so
    char xkind;                   // of T_XREF
};

typedef struct {
    const char *name;
    Type *type;
    int slot;                     // from the debug record; counts from the top of the frame
    int reg;                      // register number, or -1
    u32 lo, hi;                   // the addresses where it is in scope
    int block;                    // index of the lexical block, 0 for the function's own
    bool used;
    int order;                    // among the function's locals and statics
    int arg;                      // of a parameter: the register it arrives in, 32 more for a floating-point one
    int home;                     // the stack slot of a parameter that lives in a register, or -1
    bool late;                    // declared behind an inner block, whose variables got their places first
    bool declared;
    bool hidden;                  // the pointer through which a structure parameter arrives has a record of its own
    const char *init;             // an array or structure filled from a constant where it is declared
    bool touched;                 // an instruction reads or writes it
} Local;

typedef struct Var {
    const char *name;
    Type *type;
    u32 addr, size;
    bool is_static;
    struct Func *in;              // a static declared inside this function
    int file;
    bool used;
    int block, order;             // of a static inside a function
    bool early;                   // named by an initialiser before its own definition
    int after;                    // how many functions its record follows
    int place;                    // its number among the file's variables, in the order of the records
    bool valued;                  // its record says that it has an initial value
    bool first;                   // its type has no name, so it is defined before everything that names it
    bool open;                    // a table of the file declared as x[]: its record has no size (ar1;0;-1)
    const char *cls;              // of a static member: its class; name is the member's then
    bool made;                    // by the compiler: a table of virtual functions, type information
} Var;

typedef struct {
    u32 addr;
    int line, order;              // order: among the records; the last of several at one address counts
} Line;

typedef struct {
    u32 lo, hi;
    int parent;
    bool open;                    // printed already
    bool lost;                    // no code uses its variables
} Scope;

typedef struct Func {
    const char *name;             // mangled
    const char *plain;            // Class::method, or the name of a plain function
    const char *method;           // the part behind the class
    const char *cls;              // the class, or NULL
    const char *proto;            // the prototype of config/functions.csv
    const char *types;            // of its parameters
    const char *made;             // what config/functions.csv says of a function that the compiler wrote; otherwise NULL
    int kind;                     // F_...
    u32 addr, size;
    bool reordered;               // its variables are declared in another order than the recorded one
    bool is_static, unknown_args, varargs, is_library, no_proto;
    Type *ret;
    Local *p, *l;
    int np, cp, nl, cl;
    Var **s;                      // statics declared inside it
    int ns, cs;
    Scope *b;
    int nb, cb;
    Scope *mark;                  // the blocks that the compiler marked
    int nmark, cmark;
    int *marked_l, *marked_s;     // the mark that follows each variable in the records, or 0
    int marked_nl, marked_ns;
    int file;
    int split;                    // variables recorded before the first inner block: its own, or the function's?
    int n_order;
    bool is_inline;
    const char *header;           // the header that defines it, under src/, or NULL
    int header_line;
} Func;

enum { F_PLAIN, F_METHOD, F_STATIC_METHOD, F_CONSTRUCTOR, F_DESTRUCTOR };

typedef struct {
    const char *name, *spelled;   // under src/, and in the records of the file that included it
} Include;

typedef struct {
    const char *name;
    u32 addr;
    bool optimised;               // nothing to draft
    int end;                      // how many functions stand in front of the globals without a value
    const char *full;             // C:/Projects/...: what __FILE__ was
    Type **types;                 // by stab type number
    int nt, ct;
    Type **named;                 // every named type in the order defined
    int nn, cn;
    Func **f;
    int nf, cf;
    Var **v;
    int nv, cv;
    Line *line;
    int nl, cl;
    Include *inc;                 // the headers with inline functions, in the order of the records
    int ni, ci;
    int inlines;                  // does it have inline functions?  0: not looked yet, 1: no, 2: yes
} File;

static File *files;
static int n_files, c_files;
static Func **funcs;
static int n_funcs, c_funcs;
static Var **vars;
static int n_vars, c_vars;

static Type type_void = { .kind = T_VOID, .name = "void", .known = true };
static Type type_bool = { .kind = T_INT, .size = 4, .name = "bool", .known = true };
static Type type_schar = { .kind = T_INT, .size = 1, .name = "signed char", .known = true };
static Type type_int = { .kind = T_INT, .size = 4, .name = "int", .known = true };
static Type type_uint = { .kind = T_INT, .size = 4, .uns = true, .name = "unsigned int", .known = true };
static Type type_long = { .kind = T_INT, .size = 8, .name = "long", .known = true };
static Type type_ulong = { .kind = T_INT, .size = 8, .uns = true, .name = "unsigned long", .known = true };
static Type type_char = { .kind = T_INT, .size = 1, .name = "char", .known = true };
static Type type_uchar = { .kind = T_INT, .size = 1, .uns = true, .name = "unsigned char", .known = true };
static Type type_short = { .kind = T_INT, .size = 2, .name = "short", .known = true };
static Type type_ushort = { .kind = T_INT, .size = 2, .uns = true, .name = "unsigned short", .known = true };
static Type type_quad = { .kind = T_INT, .size = 16, .uns = true, .name = "u_long128", .known = true };
static Type type_float = { .kind = T_FLOAT, .size = 4, .name = "float", .known = true };
static Type type_double = { .kind = T_FLOAT, .size = 8, .name = "double", .known = true };

static Type *new_type(int kind, Type *sub)
{
    Type *t = NEW(Type);

    t->kind = kind;
    t->sub = sub;
    t->known = true;
    t->vptr = -1;
    return t;
}

static Type *pointer_to(Type *t)
{
    return new_type(T_PTR, t);
}

// ---------------------------------------------------------------- tags and typedefs of all files

typedef struct {
    const char *name;
    Type *type;
    bool tag;
} Named;

static Named *names;
static int n_names, c_names;

static Type *find_named(const char *name, bool tag)
{
    for (int i = 0; i < n_names; i++) {
        if (names[i].tag == tag && eq(names[i].name, name)) {
            return names[i].type;
        }
    }
    return NULL;
}

// The type itself, behind typedef names, const and volatile
static Type *strip(Type *t)
{
    while (t) {
        if (t->kind == T_ALIAS || t->kind == T_CONST || t->kind == T_VOLATILE) {
            t = t->sub;
        } else if (t->kind == T_XREF) {
            Type *r = find_named(t->name, true);
            if (!r || r == t) {
                return t;
            }
            t = r;
        } else {
            return t;
        }
    }
    return &type_void;
}

static int own_align(Type *t)                              // of an element: game_alignment, through arrays and typedefs
{
    for (; t; t = t->sub) {
        if (t->name && game_alignment(t->name)) {
            return game_alignment(t->name);
        }
        if (t->kind != T_ALIAS && t->kind != T_ARRAY) {
            break;
        }
    }
    return 1;
}

static int size_of(Type *t)
{
    t = strip(t);
    switch (t->kind) {
    case T_INT: case T_FLOAT: case T_STRUCT: case T_UNION:
        return t->size;
    case T_PTR: case T_ENUM:
        return 4;
    case T_ARRAY:
        return old_compiler ? t->count * size_of(t->sub) : (t->count * size_of(t->sub) + own_align(t->sub) - 1) / own_align(t->sub) * own_align(t->sub);
    }
    return 0;
}

static bool is_ptr(Type *t) { return t && strip(t)->kind == T_PTR; }
static bool is_array(Type *t) { return t && strip(t)->kind == T_ARRAY; }
static bool is_struct(Type *t) { return t && (strip(t)->kind == T_STRUCT || strip(t)->kind == T_UNION); }
static bool is_float(Type *t) { return t && strip(t)->kind == T_FLOAT; }
static bool is_enum(Type *t) { return t && strip(t)->kind == T_ENUM; }
static bool is_ref(Type *t) { return t && strip(t)->kind == T_PTR && strip(t)->ref; }
static bool is_bool(Type *t) { return t && strip(t)->kind == T_INT && strip(t)->name && !strcmp(strip(t)->name, "bool"); }
static bool is_void(Type *t) { return !t || strip(t)->kind == T_VOID; }
static Type *target(Type *t) { return strip(t)->sub; }

// In C++ an enum becomes an int in a sum or a comparison
static bool enum_is_unsigned(Type *t)
{
    (void) t;
    return false;
}

static const char *parameters_of(Type *t)                  // of a function's type: "int, char *", or "" when nothing says so
{
    t = strip(t);
    return t->kind == T_FUNC && t->args && !eq(t->args, "void") ? t->args : "";
}

static bool is_base(Type *base, Type *of)                  // is one class the other or below it?
{
    of = strip(of);
    for (int i = 0; i < of->bases; i++) {
        if (eq(strip(of->m[i].type)->name, strip(base)->name) || is_base(base, of->m[i].type)) {
            return true;
        }
    }
    return false;
}

static bool same_type(Type *a, Type *b)
{
    for (;;) {
        a = strip(a);
        b = strip(b);
        if (a == b) {
            return true;
        }
        if (a->kind != b->kind) {
            return false;
        }
        switch (a->kind) {
        case T_INT: case T_FLOAT:
            return a->size == b->size && a->uns == b->uns && (a->size != 1 || !eq(a->name, "signed char") == !eq(b->name, "signed char"));
        case T_VOID:
            return true;
        case T_FUNC:
            if (!eq(parameters_of(a), parameters_of(b))) {
                return false;
            }                                              // fall through
        case T_PTR: case T_ARRAY:
            a = a->sub;
            b = b->sub;
            continue;
        case T_ENUM:
            return a->ne == b->ne && (!a->ne || eq(a->e[0].name, b->e[0].name));
        case T_STRUCT: case T_UNION:
            if (a->name && b->name && !eq(a->name, b->name) && isalpha((u8) a->name[0]) && isalpha((u8) b->name[0])) {
                return false;                              // C++ goes by the names
            }
            return a->size == b->size && a->nm == b->nm && (!a->nm || (eq(a->m[0].name, b->m[0].name) && eq(a->m[a->nm - 1].name, b->m[b->nm - 1].name)));
        case T_XREF:
            return eq(a->name, b->name);
        }
        return false;
    }
}

// ---------------------------------------------------------------- C spelling of a declaration

static int outer_kind(Type *t)
{
    while (t->kind == T_ALIAS && !t->name) {
        t = t->sub;
    }
    return t->name && t->kind != T_XREF ? -1 : t->kind;
}

static int natural_align(Type *t)
{
    int most = own_align(t);

    if (most > 1) {
        return most;
    }
    t = strip(t);
    if (t->kind == T_ARRAY) {
        return natural_align(t->sub);
    }
    if (t->kind != T_STRUCT && t->kind != T_UNION) {
        return size_of(t) ? size_of(t) : 1;
    }
    for (int i = 0; i < t->nm; i++) {
        int a = natural_align(t->m[i].type);
        most = a > most ? a : most;
    }
    return most;
}

// A member further on than its type asks for: the type had an alignment of its own
static const char *alignment(Type *s, int i)
{
    int end = i ? (s->m[i - 1].off + s->m[i - 1].bits + 7) / 8 : 0, off = s->m[i].off / 8, a = natural_align(s->m[i].type);

    if (s->kind != T_STRUCT || s->m[i].off % 8 || (end + a - 1) / a * a >= off) {
        return "";
    }
    while (a < 128 && (end + a - 1) / a * a < off) {
        a *= 2;
    }
    return (end + a - 1) / a * a == off ? fmt(" __attribute__((aligned(%d)))", a) : "";
}

// A class that stands inside another is recorded by its own name; types.h has it in its place. {the inner one, the outer one}
static const struct { const char *name, *outer; } inside_class[] = { { "DustBox", "DustSystem" }, { "BoxList", "DustSystem" }, { "SMGifTag", "CStateManager" } };

static const char *qualified(const char *name)
{
    for (size_t i = 0; i < sizeof(inside_class) / sizeof(*inside_class); i++) {
        if (eq(name, inside_class[i].name)) {
            return fmt("%s::%s", inside_class[i].outer, name);
        }
    }
    return name;
}

static char *declare(Type *t, const char *name)
{
    const char *gap = name[0] && name[0] != '[' ? " " : "";

    if (!t) {
        return fmt("void%s%s", gap, name);
    }
    if (t->name && t->kind != T_XREF) {
        if (eq(t->name, "__builtin_va_list") || eq(t->name, "__gnuc_va_list")) {
            return fmt("void *%s", name);
        }
        return fmt("%s%s%s", qualified(t->name), gap, name);
    }
    switch (t->kind) {
    case T_ALIAS:
        return declare(t->sub, name);
    case T_CONST: case T_VOLATILE: {
        const char *w = t->kind == T_CONST ? "const" : "volatile";
        if (name[0] == '*' || outer_kind(t->sub) == T_PTR) {
            return declare(t->sub, fmt("%s%s%s", w, gap, name));
        }
        return fmt("%s %s", w, declare(t->sub, name));
    }
    case T_XREF:
        return fmt("%s%s%s", qualified(t->name), gap, name);
    case T_PTR: {
        int k = outer_kind(t->sub);
        char star = t->ref ? '&' : '*';
        return declare(t->sub, k == T_FUNC || k == T_ARRAY ? fmt("(%c%s)", star, name) : fmt("%c%s", star, name));
    }
    case T_FUNC:
        return declare(t->sub, fmt("%s(%s)", name, parameters_of(t)));
    case T_ARRAY:
        return declare(t->sub, t->count ? fmt("%s[%d]", name, t->count) : fmt("%s[]", name));
    case T_STRUCT: case T_UNION: {
        char *s = fmt("%s { ", t->kind == T_STRUCT ? "struct" : "union");
        if (t->nm > 3) {
            s = fmt("%s {\n", t->kind == T_STRUCT ? "struct" : "union");
            for (int i = 0; i < t->nm; i++) {
                s = fmt("%s%-52s// 0x%X\n", s, fmt("    %s%s;", declare(t->m[i].type, t->m[i].name), alignment(t, i)), t->m[i].off / 8);
            }
            return fmt("%s}%s%s", s, gap, name);
        }
        for (int i = 0; i < t->nm; i++) {
            s = fmt("%s%s%s; ", s, declare(t->m[i].type, t->m[i].name), alignment(t, i));
        }
        return fmt("%s}%s%s", s, gap, name);
    }
    case T_INT:                                            // a bare range is the 128-bit integer
        return fmt("u_long128%s%s", gap, name);
    case T_ENUM: {
        char *s = "enum { ";
        for (int i = 0; i < t->ne; i++) {
            s = fmt("%s%s = %d%s", s, t->e[i].name, t->e[i].value, i + 1 < t->ne ? ", " : " ");
        }
        return fmt("%s}%s%s", s, gap, name);
    }
    }
    return fmt("void%s%s", gap, name);
}

// ---------------------------------------------------------------- stab types

static File *cur_file;
static bool stab_bad;

static Type *type_number(int n)
{
    File *f = cur_file;

    while (n >= f->ct) {
        int c = f->ct ? f->ct * 2 : 2048;
        Type **p = mem(sizeof(*p) * c);
        if (f->nt) {
            memcpy(p, f->types, sizeof(*p) * f->nt);
        }
        f->types = p;
        f->ct = c;
    }
    if (n >= f->nt) {
        f->nt = n + 1;
    }
    if (!f->types[n]) {
        f->types[n] = NEW(Type);
        f->types[n]->kind = T_ALIAS;
        f->types[n]->sub = NULL;
    }
    return f->types[n];
}

static i64 stab_number(const char **s)
{
    char *end;
    const char *p = *s;
    int base = (p[0] == '0' && isdigit((u8) p[1])) ? 8 : 10;
    i64 v = p[0] == '-' ? strtoll(p, &end, 10) : (i64) strtoull(p, &end, base);

    *s = end;
    return v;
}

static Type *stab_type(const char **s)
{
    char c = **s;
    Type *t;

    if (isdigit((u8) c)) {
        int n = strtol(*s, (char **) s, 10);
        t = type_number(n);
        if (**s == '=') {
            ++*s;
            Type *def = stab_type(s);
            if (!def) {
                return NULL;
            }
            if (def == t) {
                t->kind = T_VOID;
            } else if (def->name || def->kind == T_ALIAS) {
                t->kind = T_ALIAS;
                t->sub = def;
            } else {
                const char *name = t->name;
                bool tag = t->is_tag;
                def->known = true;
                *t = *def;
                t->name = name ? name : def->name;
                t->is_tag = name ? tag : def->is_tag;
            }
            t->known = true;
        }
        return t;
    }
    switch (c) {
    case '@':
        if (isdigit((u8) (*s)[1])) {                       // a pointer to a member: class, type
            ++*s;
            stab_type(s);
            ++*s;
            stab_type(s);
            return new_type(T_PTR, &type_void);
        }
        *s = strchr(*s, ';') + 1;
        return stab_type(s);
    case '-':                                              // a built-in type: bool
        *s = strchr(*s, ';') + 1;
        t = new_type(T_INT, NULL);
        t->size = 4;
        return t;
    case '#':
        if ((*s)[1] == '#') {
            *s += 2;
            t = stab_type(s);
            ++*s;
            return new_type(T_FUNC, t);
        }
        ++*s;
        stab_type(s);
        ++*s;
        t = stab_type(s);
        while (**s == ',') {
            ++*s;
            stab_type(s);
        }
        ++*s;
        return new_type(T_FUNC, t);
    case 'r':
        for (int i = 0; i < 3; i++) {
            *s = strchr(*s, ';');
            if (!*s) {
                stab_bad = true;
                *s = "";
                return NULL;
            }
            ++*s;
        }
        t = new_type(T_INT, NULL);
        t->size = 16;
        t->uns = true;
        return t;
    case '*': case '&': case 'f': case 'k': case 'B':
        ++*s;
        t = stab_type(s);
        if (!t) {
            return NULL;
        }
        t = new_type(c == 'f' ? T_FUNC : c == 'k' ? T_CONST : c == 'B' ? T_VOLATILE : T_PTR, t);
        t->ref = c == '&';
        return t;
    case 'x': {
        const char *e = strchr(*s, ':');
        t = new_type(T_XREF, NULL);
        t->xkind = (*s)[1];
        t->name = dupn(*s + 2, e - *s - 2);
        *s = e + 1;
        return t;
    }
    case 'a': {
        i64 lo, hi;
        *s += 2;
        stab_type(s);
        ++*s;
        lo = stab_number(s);
        ++*s;
        hi = stab_number(s);
        ++*s;
        t = new_type(T_ARRAY, stab_type(s));
        t->count = hi == 0xFFFFFFFFLL ? 0 : hi - lo + 1;
        return t;
    }
    case 'e':
        t = new_type(T_ENUM, NULL);
        ++*s;
        while (**s && **s != ';') {
            const char *e = strchr(*s, ':');
            GROW(t->e, t->ne, t->ce);
            t->e[t->ne].name = dupn(*s, e - *s);
            *s = e + 1;
            t->e[t->ne++].value = strtol(*s, (char **) s, 10);
            ++*s;
        }
        ++*s;
        return t;
    case 's': case 'u':
        t = new_type(c == 's' ? T_STRUCT : T_UNION, NULL);
        ++*s;
        t->size = strtol(*s, (char **) s, 10);
        if (**s == '!') {                                  // !1,020,1300; the base classes: virtual, access, offset, type
            ++*s;
            int n = strtol(*s, (char **) s, 10);
            ++*s;
            for (int i = 0; i < n; i++) {
                Member m = { .name = "" };
                *s += 2;
                m.off = strtol(*s, (char **) s, 10);
                ++*s;
                m.type = stab_type(s);
                ++*s;
                m.bits = size_of(m.type) * 8;
                GROW(t->m, t->nm, t->cm);
                t->m[t->nm++] = m;
                t->bases++;
            }
        }
        while (**s && **s != ';') {
            const char *e = strchr(*s, ':');
            Member m;
            m.name = dupn(*s, e - *s);
            if (e[1] == ':') {                             // the methods of one name
                *s = e + 2;
                while (**s && **s != ';') {
                    Method w = { m.name, -1, false, stab_type(s) };
                    const char *end = strchr(*s, ';');     // :mangled;
                    if (!w.type || !end) {
                        stab_bad = true;
                        return NULL;
                    }
                    char how = end[3];                     // access, const, and '.', '*' or '?'
                    w.is_static = how == '?';
                    *s = end + 4;
                    if (how == '*') {
                        w.index = strtol(*s, (char **) s, 10);
                        ++*s;
                        stab_type(s);
                        ++*s;
                    }
                    GROW(t->method, t->nmethod, t->cmethod);
                    t->method[t->nmethod++] = w;
                }
                ++*s;
                continue;
            }
            *s = e + 1;
            if (**s == '/') {                              // access
                *s += 2;
            }
            m.type = stab_type(s);
            if (m.type && **s == ':') {                    // a static member
                e = strchr(*s, ';');
                GROW(t->shared, t->nshared, t->cshared);
                t->shared[t->nshared++] = (Shared) { m.name, dupn(*s + 1, e - *s - 1), m.type };
                *s = e + 1;
                continue;
            }
            if (!m.type || **s != ',') {
                stab_bad = true;
                return NULL;
            }
            ++*s;
            m.off = strtol(*s, (char **) s, 10);
            m.bits = 0;
            if (**s == ',') {                              // the pointer to the virtual functions has none
                ++*s;
                m.bits = strtol(*s, (char **) s, 10);
            }
            ++*s;
            if (!strncmp(m.name, "$vf", 3) || !strncmp(m.name, "_vptr", 5)) {
                t->vptr = m.off / 8;
                continue;
            }
            GROW(t->m, t->nm, t->cm);
            t->m[t->nm++] = m;
        }
        ++*s;
        if (**s == '~') {                                  // which class the pointer to the virtual table came from
            *s = strchr(*s, ';') + 1;
        }
        return t;
    }
    stab_bad = true;
    return NULL;
}

static const struct { const char *name, *shown; int size; bool uns, flt; } basic[] = {
    { "int", "int", 4, false, false }, { "char", "char", 1, false, false }, { "long int", "long", 8, false, false },
    { "unsigned int", "unsigned int", 4, true, false }, { "long unsigned int", "unsigned long", 8, true, false },
    { "long long int", "long long", 16, false, false }, { "long long unsigned int", "unsigned long long", 16, true, false },
    { "short int", "short", 2, false, false }, { "short unsigned int", "unsigned short", 2, true, false },
    { "signed char", "signed char", 1, false, false }, { "unsigned char", "unsigned char", 1, true, false },
    { "bool", "bool", 4, false, false }, { "__wchar_t", "wchar_t", 4, false, false },
    { "float", "float", 4, false, true }, { "double", "double", 8, false, true }, { "long double", "long double", 8, false, true },
};

// The end of a record's name: a type can have :: in it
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

static void define_type(const char *stab)
{
    const char *colon = name_end(stab);
    const char *s = colon + 1;
    bool tag = false, type = false;
    char *name = dupn(stab, colon - stab);
    Type *t;

    for (; *s == 't' || *s == 'T'; s++) {
        tag |= *s == 'T';
        type |= *s == 't';
    }
    const char *second = strchr(s, '=');                   // "34=35=ar1;0;3;14": of these arrays 35 means the typedef, too
    t = stab_type(&s);
    if (!t || !name[0] || name[0] == ' ') {
        return;
    }
    if (tag && !isalpha((u8) name[0]) && name[0] != '_') {  // $_12: a structure without a name
        return;
    }
    if (game_own_number(name) && second && isdigit((u8) second[1])) {
        Type *same = type_number(strtol(second + 1, NULL, 10));
        same->name = same->name ? same->name : name;
    }
    for (size_t i = 0; i < sizeof(basic) / sizeof(basic[0]); i++) {
        if (eq(basic[i].name, name)) {
            t->kind = basic[i].flt ? T_FLOAT : T_INT;
            t->size = basic[i].size;
            t->uns = basic[i].uns;
            t->name = basic[i].shown;
            return;
        }
    }
    if (eq(name, "long128") || eq(name, "u_long128") || eq(name, "__int128_t") || eq(name, "__uint128_t")) {
        t->kind = T_INT;
        t->size = 16;
        t->uns = name[0] == 'u' || name[2] == 'u';
        t->name = t->uns ? "u_long128" : "long128";
        return;
    }
    if (tag) {
        t->name = name;
        t->is_tag = true;
    } else if (type && !t->name) {
        t->name = name;
    } else {
        return;
    }
    if (type && tag) {
        t->is_tag = true;
    }
    GROW(cur_file->named, cur_file->nn, cur_file->cn);
    cur_file->named[cur_file->nn++] = t;
}

// ---------------------------------------------------------------- the records of one file

enum { N_GSYM = 0x20, N_FUN = 0x24, N_STSYM = 0x26, N_LCSYM = 0x28, N_RSYM = 0x40, N_SO = 0x64, N_SOL = 0x84, N_LSYM = 0x80, N_PSYM = 0xA0,
       N_LBRAC = 0xC0, N_RBRAC = 0xE0 };

static int by_line_addr(const void *a, const void *b)
{
    const Line *x = a, *y = b;

    return x->addr != y->addr ? (x->addr < y->addr ? -1 : 1) : x->order - y->order;
}

// _13CStateManager$m_giftag is CStateManager::m_giftag; _vt$7VarLink and __ti7VarLink are the compiler's
static void name_member(Var *v)
{
    const char *n = v->name, *end;

    v->made = !strncmp(n, "_vt$", 4) || !strncmp(n, "__ti", 4);
    if (!v->made && n[0] == '_' && isdigit((u8) n[1])) {
        long len = strtol(n + 1, (char **) &end, 10);
        if (len > 0 && (size_t) len < strlen(end) && (end[len] == '$' || end[len] == '.')) {
            v->cls = dupn(end, len);
            v->name = dupn(end + len + 1, strlen(end + len + 1));
        }
    }
}

static void add_var(Var *v)
{
    GROW(vars, n_vars, c_vars);
    vars[n_vars++] = v;
}

// The number that the draft uses for a register of the records: $f0 is 32
static int reg_number(u32 value)
{
    return value >= GAME_FIRST_FLOAT ? (int) value - GAME_FIRST_FLOAT + 32 : (int) value;
}

static void read_debug(void)
{
    Section *sec = section_named(".mdebug");
    const u8 *d = exe + sec->off, *h = d + 4;
    u32 base = sec->off;
    u32 sym = rd32(h + 32) - base, strs = rd32(h + 56) - base, nfd = rd32(h + 68), fds = rd32(h + 72) - base;

    for (u32 i = 0; i < nfd; i++) {
        const u8 *fd = d + fds + 72 * i;
        u32 adr = rd32(fd), rss = rd32(fd + 4), issb = rd32(fd + 8), isymb = rd32(fd + 16), csym = rd32(fd + 20);
        const char *text = (const char *) d + strs + issb;
        const char *folder = "", *src = text + rss;
        const char *joined = "";
        File *f;
        Func *cur = NULL;
        int open = -1, seen_l = 0, seen_s = 0;
        const char *header = NULL;

        for (u32 j = 0; j < csym; j++) {                   // only the studio's own files
            const u8 *r = d + sym + 12 * (isymb + j);
            u32 idx = rd32(r + 8) >> 12;
            if ((idx & 0xFFF00) == 0x8F300 && (idx & 0xFF) == N_SO && rd32(r) != 0xFFFFFFFF) {
                const char *s = text + rd32(r);
                if (s[0] && s[strlen(s) - 1] == '/') {
                    folder = s;
                } else if (s[0]) {
                    src = s;
                }
            }
        }
        src = game_source(folder, src);
        if (!src || game_public(src)) {
            continue;
        }
        GROW(files, n_files, c_files);
        f = &files[n_files++];
        memset(f, 0, sizeof(*f));
        f->name = src;
        f->addr = adr;
        cur_file = f;
        for (u32 j = 0; j < csym; j++) {
            const u8 *r = d + sym + 12 * (isymb + j);
            u32 iss = rd32(r), value = rd32(r + 4), idx = rd32(r + 8) >> 12;
            const char *s = iss == 0xFFFFFFFF ? "" : text + iss, *colon, *p;
            int code = (idx & 0xFFF00) == 0x8F300 ? (int) (idx & 0xFF) : -1;
            char kind;

            if (code < 0) {
                if (s[0] == '$' && s[1] == 'L' && s[2] == 'M' && idx != 0xFFFFF) { // SN's linker adds a second record without a line
                    GROW(f->line, f->nl, f->cl);
                    f->line[f->nl++] = (Line) { value, idx, f->nl };
                }
                continue;
            }
            if (s[0] && s[strlen(s) - 1] == '\\') {
                joined = fmt("%s%.*s", joined, (int) strlen(s) - 1, s);
                continue;
            }
            if (joined[0]) {
                s = fmt("%s%s", joined, s);
                joined = "";
            }
            if (code == N_SOL && s[0]) {                   // the file that the next function stands in
                const char *name = game_source(folder, s);
                header = name && !eq(name, f->name) ? name : NULL;
                bool known = !header;
                for (int k = 0; k < f->ni; k++) {
                    known |= header && eq(f->inc[k].name, header);
                }
                if (!known) {
                    GROW(f->inc, f->ni, f->ci);
                    f->inc[f->ni++] = (Include) { header, s };
                }
                continue;
            }
            if (code == N_LBRAC && cur) {
                GROW(cur->mark, cur->nmark, cur->cmark);
                cur->mark[cur->nmark] = (Scope) { value + adr, 0, open, false, false };
                cur->marked_l = realloc(cur->marked_l, sizeof(int) * (cur->nl + 1));
                cur->marked_s = realloc(cur->marked_s, sizeof(int) * (cur->ns + 1));
                for (int k = seen_l; k < cur->nl; k++) {
                    cur->marked_l[k] = cur->nmark + 1;
                }
                for (int k = seen_s; k < cur->ns; k++) {
                    cur->marked_s[k] = cur->nmark + 1;
                }
                cur->marked_nl = seen_l = cur->nl;
                cur->marked_ns = seen_s = cur->ns;
                open = cur->nmark++;
                continue;
            }
            if (code == N_RBRAC && cur) {
                if (open >= 0) {
                    cur->mark[open].hi = value + adr;
                    open = cur->mark[open].parent;
                }
                continue;
            }
            colon = name_end(s);
            if (!colon) {
                continue;
            }
            kind = colon[1];
            p = colon + 2;
            if (code == N_LSYM && (kind == 't' || kind == 'T')) {
                define_type(s);
            } else if (code == N_FUN && (kind == 'F' || kind == 'f')) {
                cur = NEW(Func);
                cur->name = cur->plain = cur->method = dupn(s, colon - s);
                cur->addr = value;
                cur->is_static = kind == 'f';
                cur->header = header;
                cur->ret = stab_type(&p);
                cur->file = n_files - 1;
                GROW(cur->b, cur->nb, cur->cb);
                cur->b[cur->nb++] = (Scope) { value, 0xFFFFFFFF, 0, false, false };
                open = -1;
                seen_l = seen_s = 0;
                GROW(f->f, f->nf, f->cf);
                f->f[f->nf++] = cur;
                GROW(funcs, n_funcs, c_funcs);
                funcs[n_funcs++] = cur;
            } else if (code == N_PSYM && cur && kind == 'p') {
                GROW(cur->p, cur->np, cur->cp);
                cur->p[cur->np++] = (Local) { dupn(s, colon - s), stab_type(&p), (int) value, -1, 0, 0xFFFFFFFF, 0, false, 0, 0, -1, false, false, false, NULL, false };
            } else if (code == N_LSYM && cur && isdigit((u8) kind)) {
                p = colon + 1;
                GROW(cur->l, cur->nl, cur->cl);
                cur->l[cur->nl++] = (Local) { dupn(s, colon - s), stab_type(&p), (int) value, -1, 0, 0xFFFFFFFF, 0, false, cur->n_order++, 0, -1, false, false, false, NULL, false };
            } else if (code == N_RSYM && (kind == 'P' || kind == 'a') && cur) {       // a: 2.9, a structure of which the register has the address
                Type *t = stab_type(&p);
                char *n = dupn(s, colon - s);
                for (int k = 0; k < cur->np; k++) {
                    if (eq(cur->p[k].name, n)) {
                        t = NULL;
                    }
                }
                if (t) {
                    GROW(cur->p, cur->np, cur->cp);
                    cur->p[cur->np++] = (Local) { n, t, 0, reg_number(value), 0, 0xFFFFFFFF, 0, false, 0, 0, -1, false, false, false, NULL, false };
                }
            } else if (code == N_RSYM && kind == 'r' && cur) {
                GROW(cur->l, cur->nl, cur->cl);
                cur->l[cur->nl++] = (Local) { dupn(s, colon - s), stab_type(&p), 0, reg_number(value), 0, 0xFFFFFFFF, 0, false, cur->n_order++, 0, -1, false, false, false, NULL, false };
            } else if ((code == N_GSYM && kind == 'G') || ((code == N_STSYM || code == N_LCSYM) && (kind == 'S' || kind == 'V'))) {
                Var *v = NEW(Var);
                Symbol *y;
                v->name = dupn(s, colon - s);
                v->type = stab_type(&p);
                v->is_static = kind != 'G';
                v->file = n_files - 1;
                if (kind == 'G') {
                    y = symbol_named(v->name);
                    v->addr = y ? y->addr : value;         // the linker's record has the address, too
                    name_member(v);
                } else {
                    v->addr = value;
                }
                if (kind == 'V' && cur) {
                    v->in = cur;
                    v->order = cur->n_order++;
                    GROW(cur->s, cur->ns, cur->cs);
                    cur->s[cur->ns++] = v;
                } else {
                    v->after = f->nf;
                    v->place = f->nv;
                    v->valued = code == N_STSYM;
                    GROW(f->v, f->nv, f->cv);
                    f->v[f->nv++] = v;
                }
                add_var(v);
            }
        }
        f->end = f->nf;                                    // the records of the globals without a value stand here: behind the last function
        while (f->end && !strncmp(f->f[f->end - 1]->name, "_GLOBAL_$", 9)) {                 // but in front of these, which C++ makes for static objects
            f->end--;
        }
        for (int k = 0; k < f->nv; k++) {
            f->v[k]->valued |= !f->v[k]->is_static && (!f->v[k]->after || f->v[k]->after < f->end);
        }
        qsort(f->line, f->nl, sizeof(Line), by_line_addr);
        for (int k = 0; k < f->nn; k++) {
            Type *t = f->named[k];
            Type *s = t;
            while (s->kind == T_ALIAS && s->sub && !s->sub->name) {
                s = s->sub;
            }
            if (s->kind != T_XREF && !find_named(t->name, t->is_tag)) {
                GROW(names, n_names, c_names);
                names[n_names++] = (Named) { t->name, t, t->is_tag };
            }
        }
    }
    for (int i = 0; i < n_funcs; i++) {
        Symbol *y = symbol_at(funcs[i]->addr);
        for (; y && y < symbols + n_symbols && y->addr == funcs[i]->addr; y++) {
            if (y->func && y->size > funcs[i]->size) {
                funcs[i]->size = y->size;
            }
        }
    }
    for (int i = 0; i < n_vars; i++) {
        Symbol *y = symbol_at(vars[i]->addr);
        vars[i]->size = size_of(vars[i]->type);
        for (; y && y < symbols + n_symbols && y->addr == vars[i]->addr; y++) {
            if (!y->func && y->size > vars[i]->size) {
                vars[i]->size = y->size;
            }
        }
        if (is_array(vars[i]->type) && !strip(vars[i]->type)->count) {       // declared as name[]
            Type *a = new_type(T_ARRAY, target(vars[i]->type));
            int one = size_of(a->sub);
            a->count = one ? vars[i]->size / one : 0;
            vars[i]->open = !vars[i]->in;
            vars[i]->type = a;
        }
    }
}

// ---------------------------------------------------------------- the readable names, from config/functions.csv

// One row of a table; the fields are cut out in place. -> how many there were, 0 at the end
static int csv_row(char **at_, char **field, int max)
{
    char *p = *at_;
    int n = 0;

    if (!*p) {
        return 0;
    }
    for (;;) {
        char *out = p, *start = p, stop;
        if (*p == '"') {
            start = out = ++p;
            while (*p && !(*p == '"' && p[1] != '"')) {
                p += *p == '"';                            // a doubled quote stands for one
                *out++ = *p++;
            }
            p += *p == '"';
        } else {
            while (*p && *p != ',' && *p != '\n' && *p != '\r') {
                p++;
            }
            out = p;
        }
        stop = *p;
        p += stop != 0;
        *out = 0;
        if (n < max) {
            field[n] = start;
        }
        n++;
        if (stop != ',') {
            p += stop == '\r' && *p == '\n';
            *at_ = p;
            return n;
        }
    }
}

// The parts of a list of parameters. -> how many
static int split_list(const char *s, const char **part, int max)
{
    int n = 0, depth = 0;
    const char *from = s;

    for (;; s++) {
        depth += (*s == '(' || *s == '[' || *s == '<') - (*s == ')' || *s == ']' || *s == '>');
        if (!*s || (*s == ',' && !depth)) {
            while (*from == ' ') {
                from++;
            }
            if (n < max && s > from) {
                part[n++] = dupn(from, s - from);
            }
            from = s + 1;
        }
        if (!*s) {
            return n;
        }
    }
}

// "G_Object_Type *object_p" -> "G_Object_Type *"
static const char *without_name(const char *s)
{
    size_t n = strlen(s), i = n;

    while (i && (isalnum((u8) s[i - 1]) || s[i - 1] == '_')) {
        i--;
    }
    if (!i || i == n || strchr(s, '(')) {
        return s;
    }
    while (i > 1 && s[i - 1] == ' ') {
        i--;
    }
    return dupn(s, i);
}

// What the record of a function doesn't have: the parameters of a pointer to a function, const, and a short that arrives on the stack
static void read_parameters(Func *g)
{
    static const struct { const char *text; Type *type; } small[] = {
        { "short", &type_short }, { "unsigned short", &type_ushort }, { "char", &type_char }, { "unsigned char", &type_uchar }, { "signed char", &type_schar }
    };
    const char *part[32], *open = NULL;
    int n, depth = 0;
    char *types = "";

    if (!g->proto) {
        return;
    }
    for (const char *p = g->proto + strlen(g->proto); p > g->proto && !open; p--) {        // the last list in brackets at the end
        depth += (p[-1] == ')') - (p[-1] == '(');
        if (!depth && p[-1] == '(') {
            open = p;
        }
    }
    if (!open) {
        return;
    }
    n = split_list(dupn(open, strlen(open) - (open[strlen(open) - 1] == ')')), part, 32);
    for (int i = 0, k = 0; i < n; i++) {
        types = fmt("%s%s%s", types, i ? ", " : "", without_name(part[i]));
        while (k < g->np && (eq(g->p[k].name, "this") || eq(g->p[k].name, "__in_chrg"))) {
            k++;
        }
        if (k >= g->np) {
            break;
        }
        Local *l = &g->p[k++];
        const char *text = without_name(part[i]), *star = strstr(part[i], ")(");
        for (size_t q = 0; q < sizeof(small) / sizeof(*small); q++) {
            if (eq(text, small[q].text) && strip(l->type)->kind == T_INT && size_of(l->type) == 4) {
                l->type = small[q].type;
            }
        }
        if (star && is_ptr(l->type) && strip(target(l->type))->kind == T_FUNC) {
            Type *fun = new_type(T_FUNC, target(target(l->type)));
            fun->args = dupn(star + 2, strlen(star) - 3);
            l->type = pointer_to(fun);
        }
        if (!strncmp(part[i], "const ", 6) && is_ptr(l->type) && strip(l->type)->sub->kind != T_CONST) {
            l->type = pointer_to(new_type(T_CONST, strip(l->type)->sub));
        }
    }
    g->types = types;
}

// The same for the members that are pointers to functions: types.h has the parameters that tools/extract.py found
static void read_members(void)
{
    char *t = (char *) read_file("include/types.h", NULL), *in = "", *next;

    for (char *line = t; line && *line; line = next) {
        next = strchr(line, '\n');
        next = next ? (*next = 0, next + 1) : line + strlen(line);
        if (!strncmp(line, "    u_long *", 12)) {          // four bytes in the PlayStation's headers, eight in Sony's for the PS2: the record knows only the one it saw
            const char *name = dupn(line + 12, strcspn(line + 12, "[;"));
            for (int i = 0; i < n_files; i++) {
                for (int k = 0; k < files[i].nn; k++) {
                    Type *s = strip(files[i].named[k]);
                    for (int q = 0; is_struct(s) && eq(files[i].named[k]->name, in) && q < s->nm; q++) {
                        Type *p = s->m[q].type;
                        if (eq(s->m[q].name, name) && is_ptr(p) && size_of(target(p)) == 4) {
                            Type *u = new_type(T_INT, NULL);
                            *u = type_long;
                            u->name = "u_long";
                            s->m[q].type = pointer_to(u);
                        }
                    }
                }
            }
            continue;
        }
        char *star = strstr(line, "(*"), *end = star ? strstr(star, ")(") : NULL, *close = end ? strchr(end + 2, ')') : NULL;
        if (!strncmp(line, "class ", 6) || !strncmp(line, "struct ", 7) || !strncmp(line, "union ", 6)) {
            char *w = strchr(line, ' ') + 1;
            in = dupn(w, strcspn(w, " :{;"));
        }
        if (line[0] != ' ' || !close || close == end + 2) {
            continue;
        }
        const char *name = dupn(star + 2, strcspn(star + 2, "[)"));
        for (int i = 0; i < n_files; i++) {
            for (int k = 0; k < files[i].nn; k++) {
                Type *s = strip(files[i].named[k]);
                for (int q = 0; is_struct(s) && eq(files[i].named[k]->name, in) && q < s->nm; q++) {
                    Type *p = s->m[q].type;
                    while (is_array(p)) {
                        p = target(p);
                    }
                    if (eq(s->m[q].name, name) && is_ptr(p) && strip(target(p))->kind == T_FUNC) {
                        Type *fun = new_type(T_FUNC, target(target(p))), *all = pointer_to(fun);       // the record is shared with other members
                        fun->args = dupn(end + 2, close - end - 2);
                        for (Type *a = s->m[q].type; is_array(a); a = target(a)) {
                            Type *row = new_type(T_ARRAY, all);
                            row->count = strip(a)->count;
                            all = row;
                        }
                        s->m[q].type = all;
                    }
                }
            }
        }
    }
}

static void read_names(void)
{
    char *t = (char *) read_file("config/functions.csv", NULL), *f[8];

    if (!t) {
        die("config/functions.csv is missing: run tools/extract.py");
    }
    csv_row(&t, f, 8);                                     // address,size,file,static,kind,name,prototype,header
    for (int got; (got = csv_row(&t, f, 8)) > 0;) {
        u32 addr = strtoul(f[0], NULL, 16);
        for (int i = 0; got >= 7 && i < n_funcs; i++) {
            Func *g = funcs[i];
            if (g->addr != addr || !eq(g->name, f[5])) {
                continue;
            }
            const char *open = NULL, *colons = NULL, *start;
            g->proto = f[6];
            for (const char *p = f[6]; *p && !(open && p > open); p++) {       // the name stands in front of the parameters
                if (p[0] == ':' && p[1] == ':') {
                    colons = p++;
                    open = strchr(p, '(');
                    const char *more = strstr(p + 1, "::");
                    if (more && more < open) {
                        open = NULL;
                    }
                }
            }
            if (eq(f[4], "made by the compiler")) {
                g->made = f[4];
            } else if (eq(f[4], "function")) {
                const char *end = strstr(g->name, "__F");
                g->plain = g->method = end ? dupn(g->name, end - g->name) : g->name;
            } else if (colons && open && !eq(f[4], "C")) {
                start = colons;
                while (start > f[6] && (isalnum((u8) start[-1]) || start[-1] == '_' || start[-1] == ':')) {
                    start--;
                }
                g->cls = dupn(start, colons - start);
                g->method = dupn(colons + 2, open - colons - 2);
                g->plain = dupn(start, open - start);
                g->kind = eq(f[4], "constructor") ? F_CONSTRUCTOR : eq(f[4], "destructor") ? F_DESTRUCTOR : g->np && eq(g->p[0].name, "this") ? F_METHOD : F_STATIC_METHOD;
            }
        }
    }
    for (int i = 0; i < n_funcs; i++) {
        read_parameters(funcs[i]);
    }
    read_members();
    t = (char *) read_file("config/files.csv", NULL);
    int column = -1, path = -1, spelled = -1, got = t ? csv_row(&t, f, 8) : 0;
    for (int i = 0; i < got && i < 8; i++) {
        column = eq(f[i], "optimised") ? i : column;
        path = eq(f[i], "file") ? i : path;
        spelled = eq(f[i], "spelled") ? i : spelled;
    }
    if (column < 0 || path < 0 || spelled < 0) {
        die("config/files.csv lacks a column: run tools/extract.py");
    }
    while ((got = csv_row(&t, f, 8)) > spelled) {
        for (int i = 0; i < n_files; i++) {
            if (eq(files[i].name, f[path])) {
                files[i].optimised = eq(f[column], "yes");
                files[i].full = f[spelled];
            }
        }
    }
}

// ---------------------------------------------------------------- looking things up by address

static Func **func_table;         // by address
static Var **var_table;

static int func_order(const void *a, const void *b)
{
    const Func *x = *(Func *const *) a, *y = *(Func *const *) b;

    return x->addr < y->addr ? -1 : x->addr > y->addr;
}

static int var_order(const void *a, const void *b)
{
    const Var *x = *(Var *const *) a, *y = *(Var *const *) b;

    return x->addr < y->addr ? -1 : x->addr > y->addr;
}

static void index_debug(void)
{
    func_table = mem(sizeof(*func_table) * n_funcs);
    memcpy(func_table, funcs, sizeof(*func_table) * n_funcs);
    qsort(func_table, n_funcs, sizeof(*func_table), func_order);
    var_table = mem(sizeof(*var_table) * n_vars);
    memcpy(var_table, vars, sizeof(*var_table) * n_vars);
    qsort(var_table, n_vars, sizeof(*var_table), var_order);
}

static Func *func_at(u32 addr)
{
    int lo = 0, hi = n_funcs;

    while (lo < hi) {
        int m = (lo + hi) / 2;
        if (func_table[m]->addr < addr) {
            lo = m + 1;
        } else {
            hi = m;
        }
    }
    return lo < n_funcs && func_table[lo]->addr == addr ? func_table[lo] : NULL;
}

// The variable that contains an address, as seen from a file
static Var *var_at(u32 addr, int file)
{
    int lo = 0, hi = n_vars;
    Var *best = NULL;

    while (lo < hi) {
        int m = (lo + hi) / 2;
        if (var_table[m]->addr <= addr) {
            lo = m + 1;
        } else {
            hi = m;
        }
    }
    for (int i = lo - 1; i >= 0 && i > lo - 12; i--) {
        Var *v = var_table[i];
        if (v->addr && addr < v->addr + v->size && (!best || (best->file != file && v->file == file))) {
            best = v;
        }
    }
    return best;
}

// The source line in effect at an address
static int line_at(int file, u32 addr)
{
    File *f = &files[file];
    int lo = 0, hi = f->nl;

    while (lo < hi) {
        int m = (lo + hi) / 2;
        if (f->line[m].addr <= addr) {
            lo = m + 1;
        } else {
            hi = m;
        }
    }
    return lo ? f->line[lo - 1].line : 0;
}

// Index of the first line record at an address, or -1
static int note_at(int file, u32 addr)
{
    File *f = &files[file];
    int lo = 0, hi = f->nl;

    while (lo < hi) {
        int m = (lo + hi) / 2;
        if (f->line[m].addr < addr) {
            lo = m + 1;
        } else {
            hi = m;
        }
    }
    return lo < f->nl && f->line[lo].addr == addr ? lo : -1;
}

#endif
