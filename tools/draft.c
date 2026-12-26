// draft.c -- writes a first draft in C++ of the game's functions, from the original's code and its debug records
//
//   draft NAME...            the drafts of these functions, on standard output: VarLink::Update, or the mangled name
//   draft arcade.cpp         a whole source file
//   draft all -o DIR         every source file that was compiled without optimisation, under DIR
//     -skip FILE             leave out the functions listed in FILE by their mangled names, one per line
//     -exe FILE              the original executable (default: the one that config/game.json names)
//     -library FILE          prototypes of the library functions (default include/library.h)
//     -done DIR              leave out what the source files in DIR have already, and files with nothing left
//     -built DIR             objects of an earlier run: marks where the stack shows a test that left no code
//   draft -report DIR        the score by size, from DIR/compare.txt and the summary of the last measurement
//
// What it could not express is marked "??" in the output and counted in the summary.
// It reads code that was compiled without optimisation. Of an optimised file it writes the includes and the variables, and of an
// optimised function (by NAME) the head and the locals.

#include <unistd.h>
#include "draft_data.h"
#include "draft_lines.h"

#include <sys/stat.h>

static FILE *dest;
static int out_line;              // lines written to the current file
static int last_line;             // original source line of the last thing printed

enum { WIDTH = 120 };

// Where to break a line so that at most `room` characters stay on it: outside as many parentheses as possible, there
// before && or || first, then after a comma, then before ? or :, then before + - * /.  -> 0 when there is no place
static int break_at(const char *s, int room, int *depth)
{
    int best = 0, best_depth = 99, best_kind = 9, d = *depth, at_best = d;

    for (int i = 0; s[i] && i <= room; i++) {
        int kind = 9;
        if (s[i] == '"' || s[i] == '\'') {
            char q = s[i];
            for (i++; s[i] && s[i] != q; i++) {
                i += s[i] == '\\' && s[i + 1];
            }
            continue;
        }
        if (s[i] == '/' && s[i + 1] == '*') {
            while (s[i] && !(s[i] == '*' && s[i + 1] == '/')) {
                i++;
            }
            continue;
        }
        if (s[i] == '(' || s[i] == '[' || s[i] == '{') {
            d++;
        } else if (s[i] == ')' || s[i] == ']' || s[i] == '}') {
            d--;
        }
        if (s[i] != ' ' || i < 8) {
            continue;
        }
        const char *n = s + i + 1;
        if (!strncmp(n, "&& ", 3) || !strncmp(n, "|| ", 3)) {
            kind = 1;
        } else if (s[i - 1] == ';') {
            kind = 0;
        } else if (s[i - 1] == ',') {
            kind = 2;
        } else if (!strncmp(n, "? ", 2) || !strncmp(n, ": ", 2)) {
            kind = 3;
        } else if (strchr("+-*/|&", n[0]) && n[1] == ' ') {
            kind = 4;
        } else if (s[i - 1] == '=' && s[i - 2] == ' ') {
            kind = 5;
        }
        if (kind == 9) {
            continue;
        }
        int cost = d + (kind != 5 && i < room / 4 ? 3 : 0), was = best_depth;
        if (cost < was || (cost == was && kind <= best_kind)) {
            best = i;
            best_depth = cost;
            best_kind = kind;
            at_best = d;
        }
    }
    *depth = at_best;
    return best;
}

// { a, b, c }, in a table that is too wide: the braces get lines of their own
static const char *wrapped_row(const char *line, int n)
{
    int pad = 0, level = 0;
    bool comma = n && line[n - 1] == ',';

    while (pad < n && line[pad] == ' ') {
        pad++;
    }
    int end = n - comma;
    if (n <= WIDTH || line[pad] == '"' || (line[pad] == '{' && line[end - 1] != '}') || strstr(fmt("%.*s", n, line), "// ")) {
        return fmt("%.*s", n, line);
    }
    bool braces = line[pad] == '{';
    char *in = braces ? fmt("%.*s", end - pad - 4, line + pad + 2) : fmt("%.*s", n - pad, line + pad), *r = "";
    int left = pad + (braces ? 4 : 0);
    while ((int) strlen(in) > WIDTH - left) {
        int at = break_at(in, WIDTH - left, &level);
        if (!at) {
            break;
        }
        r = fmt("%s%*s%.*s\n", r, left, "", at, in);
        in += at + 1;
    }
    r = fmt("%s%*s%s", r, left, "", in);
    return braces ? fmt("%*s{\n%s\n%*s}%s", pad, "", r, pad, "", comma ? "," : "") : r;
}

static const char *wrapped(const char *text, int depth)
{
    size_t n = strlen(text);
    int room = WIDTH - depth * 4, level = 0;
    char *r = "";
    const char *note = strstr(text, ": the debug info lists it and the stack frame has room for it");

    if (strchr(text, '\n') && !depth && strstr(text, " = {\n")) {
        for (const char *p = text, *e; *p; p = *e ? e + 1 : e) {
            e = p + strcspn(p, "\n");
            r = fmt("%s%s%s", r, wrapped_row(p, e - p), *e ? "\n" : "");
        }
        return r;
    }
    if ((int) n <= room || strchr(text, '\n') || text[0] == '#') {
        return text;
    }
    if (note) {
        return fmt("%.*s: the debug info and the stack frame have it", (int) (note - text), text);
    }
    if (strstr(text, "// ")) {
        return text;
    }
    while ((int) strlen(text) > room) {
        int at = break_at(text, room, &level);
        if (!at) {
            break;
        }
        r = fmt("%s%.*s\n%*s", r, at, text, depth * 4 + 8, "");
        text += at + 1;
        room = WIDTH - depth * 4 - 8;
    }
    return fmt("%s%s", r, text);
}

static void put_line(int depth, const char *text)
{
    text = wrapped(text, depth);
    fprintf(dest, "%*s%s\n", text[0] ? depth * 4 : 0, "", text);
    for (; *text; text++) {
        out_line += *text == '\n';
    }
    out_line++;
}

// A line of code. Every brace gets a line of its own: "} else {" becomes three
static void put(int depth, const char *text)
{
    size_t n = strlen(text);
    if (text[0] == '}' && text[1] == ' ') {
        put_line(depth, "}");
        text += 2;
        n -= 2;
    }
    if (n > 2 && !strcmp(text + n - 2, " {")) {
        put_line(depth, fmt("%.*s", (int) n - 2, text));
        put_line(depth, "{");
    } else {
        put_line(depth, text);
    }
}

static const char *label_name(u32 addr)
{
    for (int i = 0; i < n_labels; i++) {
        if (labels[i] == addr) {
            return fmt("label%d", i + 1);
        }
    }
    return "label";
}

static void print_chain(St *s, int depth, bool first, int scope);
static int switch_scope(const St *s, int scope);
static int statement_scope(const St *s, int scope);
static void print_variables(int scope, int depth);
static int scope_now;             // the lexical block being printed
static bool after_label;          // a declaration can't follow a case label

static Local *for_variable;       // the one that the next for (int i = 0; ...) declares

// Is this whole block a loop whose head sets its only variable?
static Local *declared_in_head(const St *s, int block)
{
    Local *l = NULL;
    int n = 0;

    for (int i = 0; i < fn->nl; i++) {
        if (fn->l[i].block == block && !fn->l[i].hidden) {
            l = &fn->l[i];
            n++;
        }
    }
    for (int i = 0; i < fn->ns; i++) {
        n += fn->s[i]->block == block;
    }
    return n == 1 && s->kind == S_FOR && s->init && !s->init->next && s->init->kind == S_STORE && s->init->to->op == N_FRAME
               && s->init->to->k == l->slot + fn_frame && l->reg < 0 && s->init->size == size_of(l->type) ? l : NULL;
}

static const char *simple_text(St *s)
{
    switch (s->kind) {
    case S_STORE:
        plain_step = old_compiler && !s->stepped && !(s->to && s->to->again) && holds_load(s->to);
        through_cast = old_compiler && s->base && !s->off && s->base->op == N_ADD && is_const(s->base->b) && s->base->a->op == N_LOAD;
        const char *t = assign_text(s->to, s->size, s->flt, s->e, false).s;
        plain_step = false;
        through_cast = false;
        return t;
    case S_COPY: return copy_text(s).s;
    case S_CALL: return call_text(s->e).s;
    }
    return NULL;
}

static bool leaves(const St *s)                            // does this list of statements end in a jump?
{
    if (!s) {
        return false;
    }
    while (s->next) {
        s = s->next;
    }
    return s->kind == S_BREAK || s->kind == S_CONTINUE || s->kind == S_RETURN || s->kind == S_GOTO;
}

// "} else if (x) {" is one line, noted at the jump over it.  A test with a line of its own stood in braces: "} else {", "if (x) {"
static bool own_line(const St *s)
{
    return (!s->text || s->body) && !s->chained && note_at(fn->file, s->addr) >= 0;
}

static const char nothing_under[] = "// nothing under this test in the release";      // the words that the rule checker looks for

static void print_if(St *s, int depth, const char *lead)
{
    Node *c = s->e;
    St *yes = s->body, *no = s->other;

    if (!yes && !no && old_compiler && !(s->text && eq(s->text, "test"))) {
        // 2.9 leaves the branches: one for if (x) { }, a jump around a jump when it ends in an || or has an empty else too
        const Node *last = c;
        while (last->op == N_LAND) {
            last = last->b;
        }
        put(depth, fmt("%sif (%s) {", lead, condition(c).s));
        put(depth + 1, nothing_under);
        if (s->text && last->op != N_LOR) {
            put(depth, "} else {");
            put(depth + 1, nothing_under);
        }
        problem("a test with nothing under it");
        put(depth, "}");
        last_line = s->line;
        return;
    }
    if (!yes && s->text && (no || eq(s->text, "test"))) {  // the code jumps around a jump: this branch was there
        put(depth, fmt("%sif (%s) {", lead, condition(c).s));
        put(depth + 1, nothing_under);
        problem("an empty branch");
        if (!no) {
            last_line = s->line;
            put(depth, "}");
            return;
        }
        last_line += 2;
    } else if (!yes && no) {
        c = negate(c);
        yes = no;
        no = NULL;
    }
    if (yes || !s->text) {
        put(depth, fmt("%sif (%s) {", lead, condition(c).s));
        if (!yes && !no) {                                 // the test alone would have left no branch
            put(depth + 1, "// ?? nothing is left of this branch, nor of the \"else if\" that must have followed");
            problem("a test with nothing under it");
        }
        print_chain(yes, depth + 1, true, scope_now);
        last_line++;
    }
    if (no) {
        if (no->kind == S_LOADED && !no->next && !(no->e->op >= N_FEQ && no->e->op <= N_FGE) && no->e->op != N_LNOT) {
            put(depth, fmt("} else if (%s) {", condition(no->e).s));
            put(depth + 1, nothing_under);
            put(depth, "} else {");
            put(depth + 1, nothing_under);
            put(depth, "}");
            problem("a test with nothing under it");
            return;
        }
        if (no->kind == S_IF && !no->next && !statement_scope(no, scope_now) && !own_line(no)) {
            print_if(no, depth, "} else ");
            return;
        }
        put(depth, "} else {");
        print_chain(no, depth + 1, true, scope_now);
        last_line++;
    } else if (yes && s->empty_else) {
        put(depth, "} else {");
        put(depth + 1, nothing_under);
    }
    put(depth, "}");
}

// Does this case have braces of its own? A block without variables is recorded only where one inside it has some, and the
// stack space of those is free again behind the brace
static bool in_scope(const St *s, int i);
static bool any_in_scope(const St *s, int i);
static bool only_leaves(const St *s);

static bool case_has_braces(const St *s, const St *c)
{
    const St *last = c->body;

    if (!old_compiler || !c->body) {
        return false;
    }
    while (last->next && !only_leaves(last->next)) {
        last = last->next;
    }
    for (int i = 1; i < fn->nb; i++) {
        bool any = false, inside = false;
        for (int k = 0; k < fn->nl; k++) {
            any |= fn->l[k].block == i;
        }
        for (int k = 1; k < fn->nb; k++) {
            inside |= fn->b[k].parent == i;
        }
        if (inside && !any && !fn->b[i].lost && in_scope(c->body, i) && in_scope(last, i)) {
            for (const St *k = s->body; k && inside; k = k->next) {
                inside = k == c || !any_in_scope(k->body, i);
            }
            if (inside && !in_scope(s, i)) {
                return true;
            }
        }
    }
    return false;
}

static void print_switch(St *s, int depth)
{
    CE e = rv(s->e, NULL);
    int outer = scope_now;

    if (is_ptr(e.t) && s->body && !s->body->next && s->body->nlabels == 1 && !s->body->labels[0].value) {
        put(depth, fmt("if (%s) {", e.s));                 // no pointer is switched on: the first branch must be empty
        put(depth + 1, nothing_under);
        problem("a test with nothing under it");
        put(depth, "} else {");
        print_chain(s->body->body, depth + 1, true, scope_now);
        put(depth, "}");
        last_line++;
        return;
    }
    put(depth, fmt("switch (%s) {", e.s));
    for (int inner; (inner = switch_scope(s, scope_now)) != 0;) {          // variables that several cases share
        fn->b[inner].open = true;
        print_variables(inner, depth + 1);
        put(0, "");
        scope_now = inner;
    }
    bool text = false;                                     // a switch over characters
    for (St *c = s->body; c; c = c->next) {
        for (int i = 0; i < c->nlabels; i++) {
            text |= number(c->labels[i].value, e.t).s[0] == '\'';
        }
    }
    for (St *c = s->body; c; c = c->next) {
        bool braces = case_has_braces(s, c);
        if (c->is_default && !c->nlabels) {
            put(depth, braces ? "default: {" : "default:");
        } else {
            for (int i = 0; i < c->nlabels; i++) {
                put(depth, fmt("case %s:%s", text && !c->labels[i].value ? "'\\0'" : number(c->labels[i].value, e.t).s, braces && !c->is_default && i == c->nlabels - 1 ? " {" : ""));
            }
            if (c->is_default) {
                put(depth, braces ? "default: {" : "default:");
            }
        }
        last_line = c->body && c->body->line ? c->body->line : last_line;
        after_label = !braces;
        print_chain(c->body, depth + 1, true, scope_now);
        after_label = false;
        if (!leaves(c->body)) {
            if (c->next || !c->body || !old_compiler) {    // 2.9 has a jump for the last break; too
                put(depth + 1, c->next ? "// fall through" : "break;");
            }
        }
        if (braces) {
            put(depth, "}");
            last_line++;
        }
        last_line++;
    }
    put(depth, "}");
    last_line++;
    scope_now = outer;
}

static void print_statement(St *s, int depth)
{
    const char *t;

    switch (s->kind) {
    case S_STORE: case S_COPY: case S_CALL:
        put(depth, fmt("%s;", simple_text(s)));
        break;
    case S_LOADED: {                                       // a value nobody uses
        CE v;
        Node *n = s->e;
        if (!is_compare(n)) {
            put(depth, fmt("if (%s) {", condition(n).s));
            put(depth + 1, nothing_under);
            put(depth, "} else {");
            put(depth + 1, nothing_under);
            put(depth, "}");
            problem("a test with nothing under it");
        } else {
            v = condition(n);
            char *c = fmt("%s", v.s);
            for (char *p = c; *p; p++) {                   // comments don't nest
                if ((p[0] == '/' && p[1] == '*') || (p[0] == '*' && p[1] == '/')) {
                    p[0] = p[1] = ' ';
                }
            }
            put(depth, fmt("// ?? computed and not used: %s", c));
            problem("a value nobody uses");
        }
        break;
    }
    case S_EXPR:
        put(depth, s->text[0] == '/' ? s->text : fmt("%s;", s->text));
        break;
    case S_IF:
        print_if(s, depth, "");
        break;
    case S_WHILE:
        put(depth, fmt("while (%s) {", s->e ? condition(s->e).s : "1"));
        print_chain(s->body, depth + 1, true, scope_now);
        put(depth, "}");
        last_line++;
        break;
    case S_FOR: {
        char *step = "", *init = "";
        for (St *q = s->step; q; q = q->next) {
            t = simple_text(q);
            if (!t) {
                problem("a statement in the step of a for loop");
                t = "0 /* ?? */";
            }
            step = fmt("%s%s%s", step, step[0] ? ", " : "", t);
        }
        for (St *q = s->init; q; q = q->next) {
            const char *one = simple_text(q);
            init = fmt("%s%s%s", init, init[0] ? ", " : "", q == s->init && for_variable ? declare(for_variable->type, one) : one);
        }
        for_variable = NULL;
        in_loop_test = true;
        const char *test = s->e ? condition(s->e).s : "";
        in_loop_test = false;
        if (!step[0] && !init[0] && test[0] && !s->bare) {
            put(depth, fmt("while (%s) {", test));
            print_chain(s->body, depth + 1, true, scope_now);
            put(depth, "}");
            last_line++;
            break;
        }
        put(depth, fmt("for (%s;%s%s;%s%s) {", init, s->e ? " " : "", test, step[0] ? " " : "", step));
        print_chain(s->body, depth + 1, true, scope_now);
        put(depth, "}");
        last_line++;
        break;
    }
    case S_DO:
        put(depth, "do {");
        print_chain(s->body, depth + 1, true, scope_now);
        put(depth, fmt("} while (%s);", s->e ? condition(s->e).s : s->text ? s->text : "0"));
        last_line++;
        break;
    case S_SWITCH:
        print_switch(s, depth);
        break;
    case S_BREAK:
        put(depth, "break;");
        break;
    case S_CONTINUE:
        put(depth, "continue;");
        break;
    case S_RETURN:
        if (s->e && is_struct(fn->ret) && size_of(fn->ret) > 8) {
            put(depth, fmt("return %s;", struct_value(s->e, s->size, fn->ret).s));
            break;
        }
        if (s->e && s->e->op == N_LOAD && !s->e->flt && s->e->size == 4 && !is_float(fn->ret)) {
            CE v = rv(s->e, fn->ret);
            if (v.t && is_float(v.t)) {                    // the bits of a float, for a script's parameter
                put(depth, fmt("return *(%s) &%s;", declare(pointer_to(fn->ret), ""), v.s));
                break;
            }
        }
        if (!s->e && !is_void(fn->ret)) {                  // a jump to the end that brings nothing along
            put(depth, "// ?? a jump to the end without a value");
            problem("a return without a value");
            break;
        }
        put(depth, s->e ? fmt("return %s;", convert(rv(s->e, fn->ret), fn->ret).s) : "return;");
        break;
    case S_GOTO:
        problem("a goto");
        put(depth, fmt("goto %s;    // ??", label_name(s->label)));
        break;
    case S_LABEL:
        put(depth > 0 ? depth - 1 : 0, fmt("%s:", label_name(s->label)));
        break;
    }
}

static bool in_scope(const St *s, int i)
{
    return s->addr >= fn->b[i].lo && s->addr < fn->b[i].hi;
}

static bool any_in_scope(const St *s, int i)               // of a list, or below it
{
    for (; s; s = s->next) {
        if ((in_scope(s, i) && s->kind != S_CASE) || any_in_scope(s->init, i) || any_in_scope(s->body, i) || any_in_scope(s->other, i) || any_in_scope(s->step, i)) {
            return true;
        }
    }
    return false;
}

static int cases_in_scope(const St *s, int i)
{
    int n = 0;

    for (const St *c = s->body; c; c = c->next) {
        n += any_in_scope(c->body, i);
    }
    return n;
}

static bool is_child(int i, int scope)                     // a block with variables just inside this one, not printed yet
{
    bool any = false;
    int up = fn->b[i].parent;

    for (int k = 0; k < fn->nl && !any; k++) {
        any = fn->l[k].block == i && !fn->l[k].hidden;
    }
    for (int k = 0; k < fn->ns && !any; k++) {
        any = fn->s[k]->block == i;
    }
    while (up && up != scope) {
        up = fn->b[up].parent;
    }
    return any && up == scope && !fn->b[i].open && !fn->b[i].lost;
}

// The block that has to be opened before this statement, because the statement or two parts of it are inside; or 0
static int statement_scope(const St *s, int scope)
{
    for (int i = 1; i < fn->nb; i++) {
        if (!is_child(i, scope)) {
            continue;
        }
        if (in_scope(s, i) && !(old_compiler && s->until && fn->b[i].hi < s->until)) {        // the body's block begins where the loop does
            return i;
        }
        if (s->kind == S_SWITCH ? false : any_in_scope(s->body, i) + any_in_scope(s->other, i) + (any_in_scope(s->init, i) || any_in_scope(s->step, i)) > 1) {
            return i;
        }
    }
    return 0;
}

static int switch_scope(const St *s, int scope)
{
    for (int i = 1; i < fn->nb; i++) {
        if (is_child(i, scope) && cases_in_scope(s, i) > 1) {
            return i;
        }
    }
    return 0;
}

// int a[] = { 1, 2 }; -- 2.9 works out the address twice when the value gives the array its size
static bool sized_by_value(const Local *l)
{
    int off = l->slot + fn_frame, seen = 0;

    for (u32 a = fn->addr; old_compiler && l->init && is_array(l->type) && a < fn->addr + fn->size; a += 4) {
        u32 w = insn(a);
        bool address = off ? OP(w) == 9 && RS(w) == 30 && IMM(w) == off : OP(w) == 0 && FN(w) == 45 && RS(w) == 30 && RT(w) == 0 && RD(w) != 29;
        seen = address ? seen + 1 : 0;
        if (seen == 2) {
            return true;
        }
    }
    return false;
}

static void print_variables(int scope, int depth)
{
    int unused = 0;

    for (int order = 0; order < fn->n_order; order++) {
        for (int i = 0; i < fn->ns; i++) {
            if (fn->s[i]->block == scope && fn->s[i]->order == order) {
                put(depth, variable_text(fn->s[i], depth));
            }
        }
        for (int i = 0; i < fn->nl; i++) {
            Local *l = &fn->l[i];
            if (l->block != scope || l->order != order || l->hidden || l->late) {
                continue;
            }
            const char *name = declare(l->type, l->name), *size = sized_by_value(l) ? strstr(name, fmt("%s[", l->name)) : NULL;
            if (size) {
                size += strlen(l->name) + 1;
                name = fmt("%.*s%s", (int) (size - name), name, strchr(size, ']'));
            }
            char *d = fmt("%s%s%s%s;", l->reg >= 0 && !files[fn->file].optimised ? "register " : "", name, l->init ? " = " : "", l->init ? l->init : "");
            if (!l->used && !l->touched && !files[fn->file].optimised) {
                d = fmt("%s    // %s", d, l->reg >= 0 ? "unused in the original as well: the debug info lists it" : unused++ ? "unused as well" : "unused in the original as well: the debug info lists it and the stack frame has room for it");
            }
            put(depth, d);
        }
    }
}

static bool only_leaves(const St *s)
{
    return s->kind == S_BREAK || s->kind == S_CONTINUE || s->kind == S_GOTO || s->kind == S_LABEL || (s->kind == S_RETURN && !s->e);
}

static bool speaks_of(const Node *n, const Local *l)
{
    if (!n) {
        return false;
    }
    if (n->op == N_FRAME) {
        return slot_owner(n->k, n->pc) == l;
    }
    for (int i = 0; i < n->nargs; i++) {
        if (speaks_of(n->arg[i], l)) {
            return true;
        }
    }
    return speaks_of(n->a, l) || speaks_of(n->b, l) || speaks_of(n->c, l);
}

static bool needs(const St *s, const Local *l)
{
    for (const St *q = s->body; q; q = q->next) {
        if (needs(q, l)) {
            return true;
        }
    }
    for (const St *q = s->other; q; q = q->next) {
        if (needs(q, l)) {
            return true;
        }
    }
    return speaks_of(s->to, l) || speaks_of(s->e, l) || (s->init && needs(s->init, l)) || (s->step && needs(s->step, l));
}

// Do the variables of the blocks inside this statement have their places behind this one? Then it was declared before them
static bool makes_room(const St *s, const Local *l)
{
    bool any = false;

    for (int i = 0; i < fn->nl; i++) {
        const Local *k = &fn->l[i];
        if (k == l || k->hidden || k->reg >= 0 || k->block == l->block || fn->b[k->block].open) {
            continue;
        }
        const St one = { .kind = s->kind, .addr = s->addr, .body = s->body, .other = s->other, .init = s->init, .step = s->step };
        if (any_in_scope(&one, k->block)) {
            if (k->slot <= l->slot) {
                return false;
            }
            any = true;
        }
    }
    return any;
}

// Declares the late variables of this block that a statement needs. -> true when the statement was the value of the last one
static bool declare_late(const St *s, int depth, int scope)
{
    int last = -1;

    for (int i = 0; i < fn->nl; i++) {
        Local *l = &fn->l[i];
        if (l->late && !l->declared && l->block == scope && (!s || needs(s, l) || makes_room(s, l))) {
            last = l->order > last ? l->order : last;
        }
    }
    for (int order = 0; order <= last; order++) {
        for (int i = 0; i < fn->nl; i++) {
            Local *l = &fn->l[i];
            if (!l->late || l->declared || l->block != scope || l->order != order) {
                continue;
            }
            l->declared = true;
            if (s && order == last && s->kind == S_STORE && s->to->op == N_FRAME && s->to->k == l->slot + fn_frame && s->size == size_of(l->type) && !speaks_of(s->e, l) && !is_struct(l->type)
                    && !is_array(l->type)) {
                put(depth, fmt("%s = %s;", declare(l->type, l->name), convert(rv(s->e, l->type), l->type).s));
                return true;
            }
            put(depth, fmt("%s;%s", declare(l->type, l->name), l->touched ? "" : "    // unused in the original as well"));
        }
    }
    return false;
}

static void print_chain(St *s, int depth, bool first, int scope)
{
    int outer = scope_now;
    bool labelled = after_label;

    scope_now = scope;
    for (; s; s = s->next) {
        int inner = statement_scope(s, scope);
        after_label = labelled;
        labelled = false;
again:
        if (inner) {
            bool all = first && !after_label;
            St *q = s, *end = s;
            for (; q; q = q->next) {                       // up to the last statement with a part inside
                St *rest = q->next;
                q->next = NULL;
                if (any_in_scope(q, inner)) {
                    end = q;
                }
                q->next = rest;
            }
            q = end->next;
            for (St *k = q; k; k = k->next) {
                all &= only_leaves(k);
            }
            fn->b[inner].open = true;
            after_label = false;
            Local *head = end == s ? declared_in_head(s, inner) : NULL;
            if (head) {
                for_variable = head;
            } else if (all) {                                     // the whole body is the block
                print_variables(inner, depth);
                put(0, "");
                scope = scope_now = inner;
                if ((inner = statement_scope(s, scope)) != 0) {
                    goto again;
                }
            } else {
                end->next = NULL;
                put(depth, "{");
                print_variables(inner, depth + 1);
                put(0, "");
                print_chain(s, depth + 1, true, inner);
                put(depth, "}");
                last_line++;
                end->next = q;
                s = end;
                first = false;
                continue;
            }
        }
        if (s->kind == S_LABEL && !s->next) {
            put(depth - 1, fmt("%s:", label_name(s->label)));
            put(depth, ";");
            continue;
        }
        if (!first && s->line > last_line + 1 && last_line) {
            put(0, "");                                    // the original had a blank line or a comment here
        }
        if (s->line) {
            last_line = s->line;
        }
        after_label = false;
        if (!declare_late(s, depth, scope)) {
            print_statement(s, depth);
        }
        first = false;
    }
    scope_now = outer;
}

// ---------------------------------------------------------------- one function

static const char *prototype(Func *f)
{
    const char *text = f->proto;

    if (f->varargs && !strstr(text, "...")) {
        text = fmt("%.*s, ...)", (int) strlen(text) - 1, text);
    }
    return fmt("%s%s%s", f->is_static && !f->cls ? "static " : "", f->is_inline && (!f->is_static || old_compiler) ? "inline " : "", text);
}

typedef struct {
    int any;                                               // instructions that use its variables
    u32 lo, hi;
} Group;


typedef struct {
    u32 pc;
    int off;
    bool store, first;                                     // a statement starts between the one before and this one
} Access;

// f(char *s, ...) saves all the argument registers after its own parameters
static void find_varargs(void)
{
    for (int i = 0; i < n_funcs; i++) {
        Func *f = funcs[i];
        u32 saved = 0, all = 0;
        for (u32 a = f->addr; a < f->addr + 120 && a < f->addr + f->size; a += 4) {
            u32 w = insn(a);
            saved |= OP(w) == 63 && RS(w) == 30 ? 1u << RT(w) : 0;
        }
        for (int r = 4 + f->np; r < 12; r++) {
            all |= 1u << r;
        }
        f->varargs = f->np && all && (saved & all) == all;
    }
}

// SN's compiler marks every nested block that has variables, and records them in front of the mark: nothing has to be guessed. The function's own
// block is marked, too, if it has variables. It starts behind the prologue and ends at the epilogue
static void exact_blocks(Func *f)
{
    int top = 0;

    for (int i = 0; i < f->nmark; i++) {
        top += f->mark[i].parent < 0;
    }
    File *in = &files[f->file];
    u32 start = f->addr;
    for (int i = 0; i < in->nl; i++) {                     // the second line of the function: the first is its opening
        if (in->line[i].addr > f->addr && in->line[i].addr < f->addr + f->size) {
            start = in->line[i].addr;
            break;
        }
    }
    bool own = top == 1 && f->mark[0].lo <= start && f->mark[0].hi + 16 >= fn_end;
    f->nb = 1;
    f->b[0].open = false;
    for (int i = own; i < f->nmark; i++) {
        GROW(f->b, f->nb, f->cb);
        f->b[f->nb++] = (Scope) { f->mark[i].lo, f->mark[i].hi, f->mark[i].parent + 1 - own, false, f->mark[i].lo >= f->mark[i].hi };
    }
    for (int i = 0; i < f->nl + f->ns; i++) {
        bool stat = i >= f->nl;
        int k = stat ? i - f->nl : i, mark = stat ? k < f->marked_ns ? f->marked_s[k] : 0 : k < f->marked_nl ? f->marked_l[k] : 0;
        mark = mark ? mark - own : 0;
        if (stat) {
            f->s[k]->block = mark;
        } else {
            f->l[k].block = mark;
            f->l[k].used = false;
            f->l[k].lo = f->b[mark].lo;
            f->l[k].hi = f->b[mark].hi;
        }
    }
    f->split = 0;
}

// Where the source's code ends. In front of the epilogue the compiler writes two jumps to it that nothing asked for; behind a constructor in the same
// file it doesn't. A constructor ends by returning the object
static u32 body_end(Func *f)
{
    u32 end = fn_ret;
    int jumps = 0;

    while (end - 8 > f->addr && insn(end - 4) == 0 && insn(end - 8) >> 16 == 0x1000 && end - 4 + IMM(insn(end - 8)) * 4 == fn_ret) {
        end -= 8;
        jumps++;
    }
    if (f->kind == F_CONSTRUCTOR) {
        return jumps ? end - 4 : fn_ret;                   // move v0, s0
    }
    return jumps >= 2 ? fn_ret - 16 : fn_ret;
}

static void prepare(Func *f)
{
    fn = f;
    fn_frame = 0;
    fn_ret = f->addr + f->size - 4;
    problems = 0;
    problem_text = NULL;
    n_labels = c_labels = 0;
    labels = NULL;
    n_all = c_all = 0;
    all_nodes = NULL;
    narrow = 0;
    for (int i = 0; i < f->np; i++) {
        f->p[i].used = false;
    }
    for (u32 a = f->addr; a < f->addr + f->size; a += 4) {
        u32 w = insn(a);
        if ((w & 0xFFFF0000) == 0x27BD0000 && IMM(w) < 0 && !fn_frame) {
            fn_frame = -IMM(w);
        }
        if (w == 0x03C0E82D) {                             // move sp, fp
            fn_ret = a;
        }
    }
    fn_end = body_end(f);
    if (is_struct(f->ret) && size_of(f->ret) > 8 && (insn(fn_ret - 4) & 0xFFFF0000) == 0x8FC20000) {
        fn_ret -= 4;                                       // returns the address of the result
        fn_end = fn_end > fn_ret ? fn_ret : fn_end;
    }
    // the registers parameters arrive in
    int nr = 4 + (is_struct(f->ret) && size_of(f->ret) > 8), nf = 44;
    int self = f->np && eq(f->p[0].name, "this");
    f->is_inline = f->np > self;
    for (int i = 0; i < f->np; i++) {
        bool flt = is_float(f->p[i].type) && size_of(f->p[i].type) == 4;
        f->p[i].arg = flt ? nf++ : nr++;
        f->is_inline &= f->p[i].reg >= 0 || i < self;      // only an inline function keeps them all in registers
    }
    for (int i = 0; i < f->nl; i++) {                      // T p by value: the caller passes an address, kept in "T *p"
        f->l[i].hidden = false;
        for (int k = 0; k < f->np; k++) {
            f->l[i].hidden |= eq(f->l[i].name, f->p[k].name) && is_struct(f->p[k].type) && is_ptr(f->l[i].type);
            // a short that arrives on the stack has a second record for the function's own copy
            if (eq(f->l[i].name, f->p[k].name) && f->p[k].reg < 0 && (f->p[k].slot >= 0 || f->p[k].slot == f->l[i].slot) && f->l[i].slot < 0 && f->l[i].reg < 0 && strip(f->l[i].type)->kind == T_INT) {
                f->p[k].slot = f->l[i].slot;
                f->p[k].type = f->l[i].type;
                f->l[i].hidden = true;
            }
        }
    }
    f->is_inline = f->header || (f->is_inline && !files[f->file].optimised);              // the optimiser keeps them in registers anyway
    if (f->kind == F_CONSTRUCTOR) {
        f->ret = &type_void;
    }
    exact_blocks(f);
    // Places in the frame are given out in the order of the declarations: a variable behind those of an inner block was declared after it
    for (int i = 0; i < f->nl; i++) {
        Local *l = &f->l[i];
        l->late = l->declared = false;
        for (int k = 0; k < f->nl && l->reg < 0 && !l->hidden; k++) {
            int up = f->l[k].block;
            while (up > 0 && up != l->block) {
                up = f->b[up].parent;
            }
            l->late |= k != i && f->l[k].block != l->block && up == l->block && f->l[k].reg < 0 && !f->l[k].hidden && f->l[k].slot <= l->slot;
        }
    }
    for (int i = 0; i < f->nl; i++) {
        f->l[i].touched = false;
        if (old_compiler && f->l[i].reg >= 16 && f->l[i].reg < 24 && !files[f->file].optimised) {
            f->l[i].slot = REGISTER_PLACE + 16 * f->l[i].reg - fn_frame;
            for (u32 a = f->l[i].lo; a < f->l[i].hi; a += 4) {
                Regs sets;
                reads_of(insn(a), &sets);
                f->l[i].touched |= sets >> f->l[i].reg & 1;
            }
        }
    }
    for (u32 a = f->addr; a < f->addr + f->size; a += 4) {
        u32 w = insn(a);
        Local *l = RS(w) == 30 && OP(w) >= 8 && OP(w) != 15 ? slot_owner(IMM(w), a) : NULL;
        if (l) {
            l->touched = true;
        }
    }
}

// The parts of a braced initialiser that is computed
static const char *braced(Type *t, const Node *n, int off)
{
    Type *s = strip(t);
    const char *r = "";
    int last = -1;

    if (!is_array(t) && !is_struct(t)) {
        const char *r = NULL;
        for (int i = 0; i < n->nargs; i++) {
            Node *v = n->arg[i];
            int in = off - n->at[i];
            if (v->op == N_LOAD && v->a->op == N_ADDR && !var_at(v->a->k, fn->file) && at(v->a->k) && in >= 0 && in < v->size) {
                r = value_text(t, at(v->a->k + in), 1);    // copied from a constant without a name
            } else if (in == 0 && v->op != N_INIT) {
                r = convert(rv(v, t), t).s;
            }
        }
        return r;
    }
    if (is_array(t)) {
        int one = size_of(s->sub), count = one ? size_of(t) / one : 0;
        const char **v = mem(sizeof(*v) * (count + 1));
        for (int i = 0; i < count; i++) {
            v[i] = braced(s->sub, n, off + i * one);
            last = v[i] ? i : last;
        }
        for (int i = 0; i <= last; i++) {
            r = fmt("%s%s%s", r, i ? ", " : "", v[i] ? v[i] : is_array(s->sub) || is_struct(s->sub) ? "{ 0 }" : "0");
        }
    } else {
        const char **v = mem(sizeof(*v) * (s->nm + 1));
        for (int i = 0; i < s->nm; i++) {
            v[i] = braced(s->m[i].type, n, off + s->m[i].off / 8);
            last = v[i] ? i : last;
        }
        for (int i = 0; i <= last; i++) {
            r = fmt("%s%s%s", r, i ? ", " : "", v[i] ? v[i] : is_array(s->m[i].type) || is_struct(s->m[i].type) ? "{ 0 }" : "0");
        }
    }
    if (last < 0 && off) {                                 // cleared on its own: it was written out as { 0 }
        for (int i = 0; i < n->nargs; i++) {
            if (n->at[i] == off && n->arg[i]->op == N_INIT) {
                return "{ 0 }";
            }
        }
        return NULL;
    }
    return last < 0 ? "{ 0 }" : fmt("{ %s }", r);
}

// Does the value use a local that is declared further down?
static bool reads_later(const Node *n, const Local *l)
{
    if (!n) {
        return false;
    }
    if (n->op == N_FRAME) {
        Local *x = slot_owner(n->k, n->pc ? n->pc : l->lo);
        return x && x != l && x >= fn->l && x < fn->l + fn->nl && x->order > l->order;
    }
    for (int i = 0; i < n->nargs; i++) {
        if (reads_later(n->arg[i], l)) {
            return true;
        }
    }
    return reads_later(n->a, l) || reads_later(n->b, l) || reads_later(n->c, l);
}

// Is this statement the initialiser of a variable's declaration?  2: it can't be anything else, 1: it could be
static int is_initialiser(const St *s, Local **which)
{
    Local *l;

    if ((s->kind != S_COPY && s->kind != S_STORE) || s->to->op != N_FRAME || (s->kind == S_COPY && s->text)) {                 // an array can be assigned, but not be a value
        return 0;
    }
    l = slot_owner(s->to->k, s->addr);
    if (!l || l < fn->l || l >= fn->l + fn->nl) {
        return 0;
    }
    *which = l;
    if (s->to->k != l->slot + fn_frame) {                  // the rest of char s[8] = "abc" is cleared
        return s->e->op == N_INIT && s->to->k + s->size == l->slot + fn_frame + size_of(l->type) ? 2 : 0;
    }
    if (s->e->op == N_INIT) {
        return 2;
    }
    if (s->kind == S_COPY && s->e->op == N_ADDR && !var_at(s->e->k, fn->file) && at(s->e->k)) {
        return 2;                                          // a constant without a name
    }
    if (s->kind == S_STORE && s->size < size_of(l->type)) {// the start of a short string
        return s->next && s->next->kind == S_COPY && s->next->e->op == N_INIT && s->next->to->op == N_FRAME && slot_owner(s->next->to->k, s->next->addr) == l ? 2 : 0;
    }
    if (s->kind == S_STORE && s->e->op == N_ASSIGN) {      // int x = y = 0; with y declared later
        Local *also = s->e->a->op == N_FRAME ? slot_owner(s->e->a->k, s->addr) : NULL;
        if (also && also >= fn->l && also < fn->l + fn->nl && also->order > l->order) {
            return 0;
        }
    }
    if (s->kind == S_STORE && ((is_struct(l->type) && s->e->op != N_CALL) || reads_later(s->e, l))) {
        return 0;
    }
    return s->size == size_of(l->type) && !l->init;
}

static St *without_else(St *s)
{
    for (St *q = s; q && !old_compiler; q = q->next) {
        q->body = without_else(q->body);
        q->other = without_else(q->other);
        q->init = without_else(q->init);
        if (q->kind == S_IF && q->body && q->other && leaves(q->body) && !(q->other->kind == S_IF && !q->other->next)) {
            St *end = q->other;
            while (end->next) {
                end = end->next;
            }
            end->next = q->next;
            q->next = q->other;
            q->other = NULL;
        }
    }
    return s;
}

static int outermost(void)                                 // the block of the function's own variables
{
    for (int i = 0; i < fn->nl; i++) {
        if (!fn->l[i].block && !fn->l[i].hidden) {
            return 0;
        }
    }
    return 1;
}

static St *initialisers(St *s)
{
    St *last = NULL, *first, **tail = &first;
    Local *l = NULL;
    int order = -1, n = 0, bad = 0, line = 0;
    static int depth;
    bool inside = depth, head = true;                      // still among the declarations

    depth++;
    for (St *q = s; q; q = q->next) {
        q->body = initialisers(q->body);
        q->other = initialisers(q->other);
        int kind = is_initialiser(q, &l);
        if (kind && inside && l->block <= outermost()) {   // the function's own variable, set in a loop or a branch
            kind = 0;
        }
        if (kind == 2) {
            last = q;
            line = q->line;
        } else if (head && kind && (inside ? declared_with_value_inside(q, l, &line) : declared_with_value(q, l, &line))) {
            last = q;
        } else {
            head = false;
        }
    }
    depth--;
    for (St *q = s; q && last; q = q->next) {              // whatever comes before one must be one as well
        n++;
        if (!is_initialiser(q, &l)) {
            bad++;
        } else {
            bad += l->order < order;
            order = l->order;
        }
        if (q == last) {
            break;
        }
    }
    first = s;
    for (; s && last; s = s->next) {
        int kind = is_initialiser(s, &l);
        if (kind == 2 || (kind && !bad)) {
            int have = s->to->k - (l->slot + fn_frame);
            if (kind == 2 && bad) {
                problem("an initialiser after a statement");
            }
            if (have) {                                    // the zeros after a short string
                if (!l->init) {
                    problem("an initialiser in pieces");
                }
            } else if (s->e->op == N_INIT) {
                l->init = braced(l->type, s->e, 0);
            } else if (kind == 2 && (s->kind == S_COPY || s->size < size_of(l->type))) {
                u32 from = s->kind == S_COPY ? s->e->k : s->e->op == N_LOAD && s->e->a->op == N_ADDR ? s->e->a->k : 0;
                u8 *copy = mem(size_of(l->type) + 1);
                if (!from || !at(from)) {
                    problem("an initialiser in pieces");
                } else {
                    memcpy(copy, at(from), s->size);
                    l->init = value_text(l->type, copy, 1);
                }
            } else if (s->kind == S_STORE && is_k(s->e, 0) && (is_array(l->type) || is_struct(l->type))) {
                l->init = zeros(l->type);
            } else if (s->kind == S_COPY) {
                l->init = struct_value(s->e, s->size, l->type).s;
            } else {
                l->init = convert(rv(s->e, l->type), l->type).s;
            }
            l->used = true;
        } else {
            *tail = s;
            tail = &s->next;
        }
        if (s == last) {
            *tail = s->next;
            break;
        }
    }
    return first;
}

// ---------------------------------------------------------------- what an earlier build of the drafts shows

static const char *built;         // the folder with its objects

typedef struct {
    int file;
    u8 *data;
    size_t size;
} Object;

static Object *objects;
static int n_objects, c_objects;

// The instructions of a function in the object of its file, or NULL
static const u8 *built_code(Func *f, u32 *size)
{
    Object *o = NULL;
    const char *name = files[f->file].name;

    for (int i = 0; i < n_objects; i++) {
        o = objects[i].file == f->file ? &objects[i] : o;
    }
    if (!o) {
        Object q = { f->file, NULL, 0 };
        q.data = read_file(fmt("%s/%.*s.o", built, (int) strlen(name) - 4, name), &q.size);
        GROW(objects, n_objects, c_objects);
        objects[n_objects] = q;
        o = &objects[n_objects++];
    }
    if (!o->data || o->size < 52) {
        return NULL;
    }
    const u8 *d = o->data, *sh = d + rd32(d + 32);
    int n = d[48] | d[49] << 8;
    for (int i = 0; i < n; i++) {
        const u8 *s = sh + 40 * i;
        if (rd32(s + 4) != 2) {
            continue;
        }
        const u8 *str = d + rd32(sh + 40 * rd32(s + 24) + 16);
        for (u32 k = 0; k < rd32(s + 20) / 16; k++) {
            const u8 *y = d + rd32(s + 16) + 16 * k;
            int in = y[14] | y[15] << 8;
            if ((y[12] & 15) == 2 && in && in < n && eq((const char *) str + rd32(y), f->name)) {
                *size = rd32(y + 8);
                return d + rd32(sh + 40 * in + 16) + rd32(y + 4);
            }
        }
    }
    return NULL;
}

// The compiler gives every value that lives across a branch a place on the stack, in the order of the source, even when
// the code that used it is deleted later.  So a draft whose code is right but whose places are further down lacks a test
// that left nothing else behind.
static void unseen_slots(Func *f)
{
    u32 size = 0, from = f->addr;
    const u8 *p = built ? built_code(f, &size) : NULL;
    int delta = 0, frame = 0, seen = 0;
    int *to = mem(sizeof(int) * (fn_frame + 1));
    u32 *first = mem(sizeof(u32) * (fn_frame + 1));

    if (!p || size < f->size) {
        return;
    }
    for (u32 a = f->addr; a < f->addr + f->size; a += 4) {
        u32 w = insn(a), x = rd32(p + a - f->addr);
        if (w >> 16 != x >> 16 && !(OP(w) == 2 || OP(w) == 3)) {
            return;                                        // different code
        }
        if ((RS(w) == 29 || RS(w) == 30) && OP(w) >= 8 && IMM(w) != IMM(x)) {
            if (RS(w) == 29) {
                frame = IMM(w) == -fn_frame ? IMM(x) - IMM(w) : frame;
            }
            seen = 1;
        }
        if (RS(w) == 30 && OP(w) >= 8 && IMM(w) >= 0 && IMM(w) < fn_frame && !first[IMM(w)]) {
            first[IMM(w)] = a;
            to[IMM(w)] = IMM(x);
        }
    }
    for (int off = 0, d = 0, was = 0; off < fn_frame && seen; off++) {
        if (first[off]) {
            d = off - to[off] - was;
            was += d;
        }
        if (d < 0) {
            put(1, fmt("// ?? the original gives out its stack in another order: see the statement at line %d", line_at(f->file, first[off])));
            problem("stack space in another order");
            return;
        }
    }
    for (int off = 0; off < fn_frame && seen; off++) {
        if (!first[off]) {
            continue;
        }
        int d = off - to[off] - delta;
        if (d) {
            put(1, fmt("// ?? the original gives out %d more bytes of its stack between lines %d and %d: a test whose body left no code,", d, line_at(f->file, from), line_at(f->file, first[off])));
            put(1, "// ?? such as if (x) { } around a debug print");
            problem("stack space for a test that left no code");
        }
        delta += d;
        from = first[off];
    }
    if (seen && frame > 0 && !delta) {
        put(1, fmt("// ?? the original's stack frame has %d more bytes, given out after line %d: a test whose body left no code,", frame, line_at(f->file, from)));
        put(1, "// ?? such as if (x) { } around a debug print");
        problem("stack space for a test that left no code");
    }
}

// What the compiler adds to a constructor and a destructor: the tables of virtual functions, the calls for the base classes and for members that are
// objects, and delete. The arguments for a base class are the source's: *bases gets ": Base(x)"
static St *made_by_compiler(Func *f, St *list, const char **bases)
{
    St **at_ = &list;
    Type *own = class_named(f->cls);
    int self = f->np ? f->p[0].arg : 0;

    if (f->kind != F_CONSTRUCTOR && f->kind != F_DESTRUCTOR) {
        return list;
    }
    while (*at_) {
        St *s = *at_;
        Node *to = s->kind == S_STORE ? s->to : s->kind == S_CALL && s->e->nargs ? s->e->arg[0] : NULL, *c = s->kind == S_IF ? s->e : NULL;
        i64 off = to && to->op == N_ADD && is_const(to->b) ? to->b->k : 0;
        to = to && to->op == N_ADD && is_const(to->b) ? to->a : to;
        bool mine = to && to->op == N_PARAM && to->k == self, gone = false;
        while (c && c->op == N_NE && is_k(c->b, 0)) {
            c = c->a;
        }
        if (s->kind == S_STORE && mine && s->e->op == N_ADDR && is_vptr(own, off)) {
            gone = true;
        } else if (s->kind == S_CALL && mine && s->e->f && f->kind == F_DESTRUCTOR && s->e->f->kind == F_DESTRUCTOR) {
            gone = true;
        } else if (s->kind == S_CALL && mine && s->e->f && f->kind == F_CONSTRUCTOR && s->e->f->kind == F_CONSTRUCTOR) {
            const char *name = NULL, *args = strchr(call_text(s->e).s, '(');
            for (int i = 0; own && i < strip(own)->nm; i++) {
                Member *b = &strip(own)->m[i];
                name = b->off / 8 == off && !name ? b->name[0] ? b->name : s->e->f->cls : name;
            }
            problems = 0;
            problem_text = NULL;
            if (name && args && !eq(args, "()")) {
                *bases = fmt("%s%s %s%s", *bases, *bases[0] ? "," : " :", name, args);
            }
            gone = true;
        } else if (s->kind == S_IF && f->kind == F_DESTRUCTOR && c && c->op == N_AND && is_k(c->b, 1) && s->body && s->body->kind == S_CALL && s->body->e->f &&
                   eq(s->body->e->f->name, "__builtin_delete")) {
            gone = true;                                   // if (__in_chrg & 1) { delete this; }
        }
        if (gone) {
            *at_ = s->next;
        } else {
            at_ = &s->next;
        }
    }
    return list;
}

// What a function leaves behind for the ends of the next ones. 1: a switch or a label in it brings the two jumps back, 2: "return x;" of a variable, in no
// inner statement, takes them away, 0: it changes nothing. (Found by trying: 22 forms of function behind both kinds)
static int left_behind;

static int state_after(const St *s, bool top, int state)
{
    for (; s; s = s->next) {
        if (s->kind == S_SWITCH || s->kind == S_LABEL || s->kind == S_GOTO) {
            state = 1;
        }
        state = state_after(s->body, false, state);
        state = state_after(s->other, false, state);
        if (s->kind == S_RETURN && top && s->e && !is_ref(fn->ret)) {
            int before = problems, was = folded;
            const char *text = problem_text;
            CE e = rv(s->e, fn->ret);
            problems = before;
            problem_text = text;
            folded = was;
            bool variable = e.prec == P_PRIMARY && (isalpha((u8) e.s[0]) || e.s[0] == '_') && strspn(e.s, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_0123456789") == strlen(e.s)
                            && !eq(e.s, "NULL") && !eq(e.s, "true") && !eq(e.s, "false") && s->e->op == N_LOAD;
            if (variable && size_of(e.t) >= 4 && same_type(e.t, fn->ret)) {
                state = 2;
            }
        }
    }
    return state;
}

// if (a + (x ? y : z) < b + (x ? y : z)): both ways through the last ?: have a jump of their own to what the test leads to.
// Where that is the end of the function there is no return, which would be a place of its own
static St *without_return(St *body)
{
    for (St *s = body; s; s = s->next) {
        if (old_compiler && s->kind == S_IF && s->next && !s->other && s->body && s->body->kind == S_RETURN && !s->body->e && !s->body->next && s->e
                && ((s->e->op >= N_LT && s->e->op <= N_GEU)) && s->e->a->op != N_COND && s->e->b->op != N_COND && branches_in(s->e->a) && branches_in(s->e->b)) {
            s->e = negate(s->e);
            s->body = s->next;
            s->next = NULL;
        }
    }
    return body;
}

static void write_function(Func *f)
{
    St *flow, *body;
    char *text = NULL;
    size_t size = 0;
    FILE *real = dest;
    int line0 = out_line;

    prepare(f);
    digit_of = NULL;
    const char *banner = fmt("/*\n================\n%s\n================\n*/", f->plain);
    if (!f->size) {
        put(0, banner);
        problem("no code");
        return;
    }
    if (files[f->file].optimised) {                        // only what the debug info tells
        put(0, banner);
        put(0, prototype(f));
        put(0, "{");
        for (int i = 0; i < f->nb; i++) {
            print_variables(i, 1);
        }
        put(1, "// ?? optimised code: only the parameters and the locals of all blocks. Write it from show.py's listing");
        put(0, "}");
        problem("optimised code");
        return;
    }
    flow = build_flow(f->addr);
    body = run_function(flow);
    recount(body);
    body = shape(body, NULL);
    const char *bases = "";
    body = made_by_compiler(f, body, &bases);
    body = without_return(hops(loops(body), false));
    for (int i = 0; i < f->nl; i++) {
        f->l[i].init = NULL;
    }
    body = by_room(without_else(idle_compares(body)), &(Ends) { is_void(f->ret) ? S_RETURN : 0, line_at(f->file, f->addr + f->size - 4), 0, true });
    body = initialisers(body);
    if (eq(f->name, "main") && last_of(body) && last_of(body)->kind == S_RETURN && last_of(body)->e && is_k(last_of(body)->e, 0)) {
        for (St **q = &body; *q; q = &(*q)->next) {        // the compiler adds it to main
            if (!(*q)->next) {
                *q = NULL;
                break;
            }
        }
    }
    left_behind = f->kind == F_CONSTRUCTOR ? 2 : state_after(body, true, 0);
    // the body first: it says which locals are used
    dest = open_memstream(&text, &size);
    line0 = out_line;
    last_line = 0;
    scope_now = 0;
    print_chain(body, 1, true, 0);
    fclose(dest);
    dest = real;
    out_line = line0;
    put(0, banner);
    put(0, fmt("%s%s", prototype(f), bases));
    put(0, "{");
    for (int i = 1; i < f->nb; i++) {                      // a block that no statement showed: declare its variables here
        if (!f->b[i].open && !f->b[i].lost) {
            for (int k = 0; k < f->nl; k++) {
                f->l[k].block = f->l[k].block == i ? 0 : f->l[k].block;
            }
            for (int k = 0; k < f->ns; k++) {
                f->s[k]->block = f->s[k]->block == i ? 0 : f->s[k]->block;
            }
        }
    }
    line0 = out_line;
    print_variables(0, 1);
    if (f->reordered) {
        put(1, "// the debug info lists these variables in another order; this is the order of their stack space");
    }
    unseen_slots(f);
    for (int i = 1; i < f->nb; i++) {
        bool any = false;
        for (int k = 0; k < f->nl; k++) {
            any |= f->l[k].block == i && !f->l[k].hidden;
        }
        for (int k = 0; k < f->ns; k++) {
            any |= f->s[k]->block == i;
        }
        if (f->b[i].lost && any) {                         // a block whose code is gone: its variables share stack space with others
            f->b[i].open = true;
            put(1, "{");
            print_variables(i, 2);
            put(1, "}");
        }
    }
    if (out_line > line0 && text && text[0]) {
        put(0, "");
    }
    for (char *p = text; p && *p; p++) {
        out_line += *p == '\n';
    }
    fputs(text ? text : "", dest);
    free(text);
    put(0, "}");
}

// ---------------------------------------------------------------- whole files

static const char **skipped;
static int n_skipped, c_skipped;

static bool is_skipped(const char *name)
{
    for (int i = 0; i < n_skipped; i++) {
        if (eq(skipped[i], name)) {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------- what the shared headers don't have

static char *headers;             // functions.h

// Only the functions that every file can see are in functions.h
static bool in_header(const Func *f)
{
    return headers && f->proto && strstr(headers, fmt("\n%s;", f->proto));
}

// Structures of which types.h says that every file that uses them defines its own
static Type **own_types(File *f, int *n)
{
    static char *text;
    Type **own = NULL;
    int cap = 0;

    text = text ? text : (char *) read_file("include/types.h", NULL);
    *n = 0;
    for (int k = 0; text && k < f->nn; k++) {
        const char *line = strstr(text, fmt("\n// %s: differs", f->named[k]->name));
        if (line && is_struct(f->named[k])) {
            GROW(own, *n, cap);
            own[(*n)++] = f->named[k];
        }
    }
    return own;
}

static char *struct_text(Type *t)
{
    Type *s = strip(t);
    char *r = fmt("%s %s {\n", s->kind == T_UNION ? "union" : "struct", t->name);

    for (int i = 0; i < s->nm; i++) {
        Member *b = &s->m[i];
        bool field = b->bits != size_of(b->type) * 8 && !is_array(b->type) && !is_struct(b->type);
        char *d = fmt("    %s%s;", declare(b->type, b->name), field ? fmt(" : %d", b->bits) : alignment(s, i));
        r = fmt("%s%-52s// 0x%X\n", r, d, b->off / 8);
    }
    return fmt("%s};    // 0x%X bytes", r, s->size);
}

static int total, clean, total_problems;
static FILE *map, *notes_out;

static bool type_has_name(Type *t)
{
    while (t && !t->name && (t->kind == T_ALIAS || t->kind == T_ARRAY || t->kind == T_PTR || t->kind == T_CONST)) {
        t = t->sub;
    }
    return !t || t->name || (t->kind != T_STRUCT && t->kind != T_UNION && t->kind != T_ENUM);
}

// How a file names a header in its #include: from its own folder
static const char *include_text(const char *from, const char *header)
{
    const char *up = "";
    size_t same = 0;

    for (size_t i = 0; from[i] && from[i] == header[i]; i++) {
        same = from[i] == '/' ? i + 1 : same;
    }
    for (const char *p = from + same; (p = strchr(p, '/')); p++) {
        up = fmt("%s../", up);
    }
    return fmt("%s%s", up, header + same);
}

// The debug info lists a variable that the compiler left out: another file's data starts at its address
static bool has_no_data(const Var *v)
{
    for (int i = 0; i < n_vars; i++) {
        if (var_table[i]->addr == v->addr && v->addr && var_table[i]->file > v->file && var_table[i]->is_static && v->is_static) {
            return true;
        }
    }
    return false;
}

// Does anything above a function in its file call it or take its address?  Only then it needs a prototype there
static bool used_before(const File *f, int number)
{
    u32 to = f->f[number]->addr;

    for (int i = 0; i < f->nv; i++) {
        const u8 *p = at(f->v[i]->addr);
        for (int k = 0; p && k + 4 <= (int) f->v[i]->size; k += 4) {
            if (rd32(p + k) == to) {
                return true;
            }
        }
    }
    for (int i = 0; i < number; i++) {
        u32 high[32] = { 0 };
        for (u32 a = f->f[i]->addr; a < f->f[i]->addr + f->f[i]->size; a += 4) {
            u32 w = insn(a);
            if (OP(w) == 3 && (w << 2 & 0xFFFFFFC) == (to & 0xFFFFFFC)) {
                return true;
            }
            if (OP(w) == 15) {
                high[RT(w)] = w << 16;
            } else if (OP(w) == 9 && high[RS(w)] && high[RS(w)] + IMM(w) == to) {
                return true;
            }
        }
    }
    return false;
}

// The record of a variable with an initial value stands before the first function that follows its definition; that of one
// without stands behind the last function.
static bool between(const File *f, const Var *v)
{
    return v->valued && v->after > 0 && v->after < f->end && !v->first;
}

static bool uses(const Func *f, const Var *v)              // does the function's code have the address?
{
    u32 high[32] = { 0 };

    for (u32 a = f->addr; a < f->addr + f->size; a += 4) {
        u32 w = insn(a), to;
        int op = OP(w);
        if (op == 15) {
            high[RT(w)] = w << 16;
        } else if (op >= 8) {
            to = RS(w) == 28 ? gp_value + IMM(w) : high[RS(w)] ? high[RS(w)] + IMM(w) : 0;
            if (to && to >= v->addr && to < v->addr + (v->size ? v->size : 4)) {
                return true;
            }
        }
    }
    return false;
}

static bool has_function(const Func *f);
static const char *done;          // the folder with the finished source
static const char *finished;      // the finished part of the file being written, or NULL

static bool is_left_out(const Func *f)                     // the compiler writes it by itself
{
    return f->made != NULL;
}

// Reads the finished source of a file.  -> false when nothing is left of it to draft
static bool read_finished(const File *f)
{
    char *path = fmt("%s/%s", done ? done : "", f->name);
    struct stat st;

    finished = NULL;
    if (!done || stat(path, &st)) {
        return true;
    }
    finished = (const char *) read_file(path, NULL);
    for (int i = 0; i < f->nf; i++) {
        if (!f->f[i]->header && !is_left_out(f->f[i]) && !has_function(f->f[i])) {
            return true;
        }
    }
    return false;
}

static bool has_function(const Func *f)                    // its heading stands at the left edge
{
    return finished && f->proto && (strstr(finished, fmt("\n%s\n{", f->proto)) || strstr(finished, fmt("\nstatic %s\n{", f->proto)));
}

static bool has_variable(const char *name)                 // a line at the left edge that declares it
{
    size_t n = strlen(name);

    for (const char *p = finished; p && (p = strstr(p, name)) != NULL; p += n) {
        const char *line = p;
        while (line > finished && line[-1] != '\n') {
            line--;
        }
        if (line != p && isalpha((u8) line[0]) && (p[-1] == ' ' || p[-1] == '*') && strchr("[;= ", p[n]) && !memchr(line, '=', p - line) && !memchr(line, '(', p - line)) {
            return true;
        }
    }
    return false;
}

static const char *const wad[] = { "WAD_DIR_SIZE", "WAD_HEADER_SIZE", "FILE_HEADER", "FILE_TAIL" };                // wad.h has them

static bool is_known(const File *f, const Var *v)          // a variable that needs no definition here
{
    bool known = v->made || has_variable(v->name), any = false;

    for (int i = 0; i < f->nv; i++) {
        any |= eq(f->v[i]->name, wad[0]);
    }
    for (int i = 0; i < 4 && any; i++) {
        known |= eq(v->name, wad[i]);
    }
    return known;
}

// Without optimisation the compiler writes two jumps in front of a function's epilogue, but not from a "return x;" up to the next switch or label, across
// the borders of the functions. So a file that starts without them had a header with an inline function that returns something. When the records have such a function
// (ReadPC0 of ps2Timer.h), its header is included anyway, and no other is needed
static bool ends_in_return(Func *g)
{
    FILE *real = dest;
    char *text = NULL;
    size_t size = 0;
    int line = out_line;
    dest = open_memstream(&text, &size);
    write_function(g);
    fclose(dest);
    free(text);
    dest = real;
    out_line = line;
    return fn_end == fn_ret && !left_behind;
}

static bool starts_after_return(const File *f)
{
    for (int i = 0; i < f->nf; i++) {
        if (f->f[i]->header && !is_left_out(f->f[i]) && f->f[i]->kind != F_CONSTRUCTOR && f->f[i]->kind != F_DESTRUCTOR && ends_in_return(f->f[i])) {
            return false;
        }
    }
    for (int i = 0; i < f->nf; i++) {
        Func *g = f->f[i];
        if (!g->header && !is_left_out(g)) {
            return g->kind != F_CONSTRUCTOR && g->kind != F_DESTRUCTOR && ends_in_return(g);
        }
    }
    return false;
}

// The compiler writes an inline function behind all the others. Its lines tell where it stood
static void order_by_line(File *f)
{
    for (int i = 1; i < f->nf; i++) {
        Func *g = f->f[i];
        int to = i;
        prepare(g);
        if (g->header || !g->is_inline || !g->size) {
            continue;
        }
        for (int k = 0; k < i && to == i; k++) {
            if (!f->f[k]->header && f->f[k]->size && line_at(f - files, f->f[k]->addr) > line_at(f - files, g->addr)) {
                to = k;
            }
        }
        if (to == i) {
            continue;
        }
        memmove(f->f + to + 1, f->f + to, sizeof(*f->f) * (i - to));
        f->f[to] = g;
        for (int k = 0; k < f->nv; k++) {
            f->v[k]->after += f->v[k]->after > to && f->v[k]->after <= i;
        }
    }
}

static void write_file(File *f)
{
    Var **v = mem(sizeof(*v) * (f->nv + 1));
    bool any = false;
    static Func nowhere;
    static Type nothing = { .kind = T_VOID };
    Type **own;
    int n_own;

    if (old_compiler) {
        order_by_line(f);
    }
    out_line = 0;
    put(0, fmt("// %s -- draft%s", strrchr(f->name, '/') ? strrchr(f->name, '/') + 1 : f->name, finished ? " of what isn't in the finished file yet" : ""));
    put(0, "");
    own = own_types(f, &n_own);
    put(0, "#include \"types.h\"\n#include \"functions.h\"\n#include \"globals.h\"\n#include \"library.h\"");
    for (int i = 0; i < f->nv; i++) {
        if (eq(f->v[i]->name, wad[0])) {
            put(0, "#include \"wad.h\"");
        }
    }
    if (!f->optimised && starts_after_return(f)) {
        put(0, "#include \"header_inline.h\"");
    }
    for (int i = 0; i < f->ni; i++) {
        put(0, fmt("#include \"%s\"", include_text(f->name, f->inc[i].name)));
    }
    put(0, "");
    for (int i = 0; i < n_own; i++) {
        put(0, struct_text(own[i]));
        put(0, "");
    }
    for (int i = 0; i < f->nf; i++) {
        prepare(f->f[i]);
        if (!f->f[i]->header && !is_left_out(f->f[i]) && !f->f[i]->cls && !has_function(f->f[i]) && (f->f[i]->is_static || !in_header(f->f[i])) && used_before(f, i)) {
            put(0, fmt("%s;", prototype(f->f[i])));
            any = true;
        }
    }
    if (any) {
        put(0, "");
    }
    any = false;
    const char *globals = (const char *) read_file("include/globals.h", NULL);
    for (int i = 0; i < n_vars; i++) {                     // globals.h can't declare a variable of another file whose type has no name, unless config/by_hand.csv gives it one
        Var *x = var_table[i];
        bool used = false;
        if (globals && strstr(globals, fmt(" %s;", x->name))) {
            continue;
        }
        for (int k = 0; k < f->nf && x->file >= 0 && x->file != f - files && !x->is_static && !x->made && !type_has_name(x->type) && !used; k++) {
            used = uses(f->f[k], x);
        }
        if (used) {
            put(0, fmt("extern %s;", declare(x->type, x->name)));
            any = true;
        }
    }
    if (any) {
        put(0, "");
    }
    nowhere = (Func) { .name = "", .plain = "", .method = "", .ret = &nothing, .file = f - files };
    fn = &nowhere;
    memcpy(v, f->v, sizeof(*v) * f->nv);
    for (int i = 0; i < f->nv; i++) {
        v[i]->early = v[i]->first = false;
        for (int k = 0; k < v[i]->after && (between(f, v[i]) || !type_has_name(v[i]->type)) && (v[i]->is_static || !type_has_name(v[i]->type)) && !v[i]->early; k++) {
            v[i]->early = uses(f->f[k], v[i]);
        }
    }
    problems = 0;
    problem_text = NULL;
    char **text = mem(sizeof(*text) * (f->nv + 1));
    for (int i = 0; i < f->nv; i++) {
        if (v[i]->made) {
            continue;
        }
        defining = v[i];
        text[i] = has_no_data(v[i]) ? fmt("// ?? %s%s;    not used, and the original has no data for it", v[i]->is_static ? "static " : "", declare(v[i]->type, v[i]->name)) : variable_text(v[i], 0);
        if (has_no_data(v[i])) {
            problem("a variable without data");
        }
    }
    defining = NULL;
    for (int i = 0; i < f->nv; i++) {                      // a type without a name can't be declared twice: define it first
        if (v[i]->early && !v[i]->made && !type_has_name(v[i]->type)) {
            Var *w = v[i];
            char *t = text[i];
            for (int k = i; k > 0; k--) {
                v[k] = v[k - 1];
                text[k] = text[k - 1];
            }
            v[0] = w;
            text[0] = t;
            w->early = false;
            w->first = true;
        }
    }
    for (int i = 0; i < f->nv; i++) {
        if (v[i]->early && !v[i]->made) {                  // an initialiser above its definition names it
            put(0, fmt("%s;", fmt("%s%s", v[i]->is_static ? "static " : "extern ", declare(v[i]->type, v[i]->name))));
        }
    }
    for (int i = 0; i < f->nv; i++) {
        if (!between(f, v[i]) && !is_known(f, v[i])) {
            put(0, text[i]);
        }
    }
    if (problems && notes_out) {
        fprintf(notes_out, "%s\t(variables)\t%d\t%s\n", f->name, problems, problem_text);
    }
    total_problems += problems;
    for (int i = 0; i < f->nf; i++) {
        int from;
        for (int k = 0; k < f->nv; k++) {                  // the globals whose record stands here
            if (between(f, v[k]) && v[k]->after == i && !is_known(f, v[k])) {
                put(0, "");
                put(0, text[k]);
            }
        }
        if (is_skipped(f->f[i]->name) || f->f[i]->header || is_left_out(f->f[i]) || has_function(f->f[i]) || f->optimised) {
            continue;
        }
        put(0, "");
        from = out_line + 1;
        write_function(f->f[i]);
        total++;
        clean += !problems;
        total_problems += problems;
        if (map) {
            fprintf(map, "%s\t%d\t%d\t%s\n", f->name, from, out_line, f->f[i]->name);
        }
        if (notes_out && problems) {
            fprintf(notes_out, "%s\t%s\t%d\t%s\n", f->name, f->f[i]->name, problems, problem_text);
        }
    }
}

// The headers with inline functions. Every file that uses one has a copy of its own; the header is written from the first.
static int by_header_line(const void *a, const void *b)
{
    const Func *x = *(Func *const *) a, *y = *(Func *const *) b;

    return x->header_line != y->header_line ? x->header_line - y->header_line : x->addr < y->addr ? -1 : 1;
}

static void write_header(const char *name)
{
    Func **g = mem(sizeof(*g) * (n_funcs + 1));
    int n = 0;
    char *guard = fmt("%s", strrchr(name, '/') + 1);

    for (int i = 0; i < n_funcs; i++) {
        bool known = !funcs[i]->header || !eq(funcs[i]->header, name) || files[funcs[i]->file].optimised || is_left_out(funcs[i]);
        for (int k = 0; k < n; k++) {
            known |= eq(g[k]->name, funcs[i]->name);
        }
        if (!known) {
            funcs[i]->header_line = line_at(funcs[i]->file, funcs[i]->addr);
            g[n++] = funcs[i];
        }
    }
    qsort(g, n, sizeof(*g), by_header_line);
    for (char *p = guard; *p; p++) {
        *p = isalnum((u8) *p) ? toupper((u8) *p) : '_';
    }
    out_line = 0;
    put(0, fmt("// %s -- draft%s", strrchr(name, '/') + 1, finished ? " of what isn't in the finished file yet" : ""));
    put(0, "");
    put(0, fmt("#ifndef %s\n#define %s", guard, guard));
    put(0, "");
    put(0, "#include \"types.h\"\n#include \"functions.h\"\n#include \"globals.h\"\n#include \"library.h\"");
    for (int i = 0; i < n; i++) {                          // an earlier one may call a later one
        bool before = false;
        for (int k = 0; k < i; k++) {
            for (u32 a = g[k]->addr; a < g[k]->addr + g[k]->size; a += 4) {
                Func *to = OP(insn(a)) == 3 ? func_at(insn(a) << 2 & 0xFFFFFFC) : NULL;
                before |= to && eq(to->name, g[i]->name);
            }
        }
        if (before && !g[i]->cls && !has_function(g[i])) {
            prepare(g[i]);
            put(0, fmt("%s;", prototype(g[i])));
        }
    }
    for (int i = 0; i < n; i++) {
        if (is_skipped(g[i]->name) || has_function(g[i])) {
            continue;
        }
        put(0, "");
        int from = out_line + 1;
        write_function(g[i]);
        total++;
        clean += !problems;
        total_problems += problems;
        if (map) {
            fprintf(map, "%s\t%d\t%d\t%s\n", name, from, out_line, g[i]->name);
        }
        if (notes_out && problems) {
            fprintf(notes_out, "%s\t%s\t%d\t%s\n", name, g[i]->name, problems, problem_text);
        }
    }
    put(0, "");
    put(0, "#endif");
}

// ---------------------------------------------------------------- the score

static void report(const char *dir)
{
    static const int band[] = { 64, 128, 256, 512, 1024, 2048, 4096, 1 << 30 };
    int count_[8] = { 0 }, good[8] = { 0 }, same_size[8] = { 0 }, bytes = 0, all_bytes = 0, n = 0, m_ = 0, declare_lines = 0;
    char *t = (char *) read_file(fmt("%s/compare.txt", dir), NULL);
    char *skip = (char *) read_file(fmt("%s/skip.txt", dir), NULL);
    int n_skip = 0;

    if (!t) {
        die("no %s/compare.txt", dir);
    }
    for (char *p = skip; p && *p; p++) {
        n_skip += *p == '\n';
    }
    for (char *line = strtok(t, "\r\n"); line; line = strtok(NULL, "\r\n")) {
        char state[16], file[256], name[256];
        int bad = 0, of = 0;
        if (strncmp(line, "  DECLARE", 9) == 0) {
            declare_lines++;
        }
        if (sscanf(line, " %15s %255s %255s (%d of %d", state, file, name, &bad, &of) < 3 || (!eq(state, "MATCH") && !eq(state, "DIFFERS"))) {
            continue;
        }
        for (int i = 0; i < n_funcs; i++) {
            if (eq(funcs[i]->name, name) && eq(files[funcs[i]->file].name, file)) {
                int b = 0;
                while ((int) funcs[i]->size >= band[b]) {
                    b++;
                }
                if (eq(state, "MATCH")) {
                    good[b]++;
                    bytes += funcs[i]->size;
                } else if (of == (int) funcs[i]->size / 4) {
                    same_size[b]++;
                }
            }
        }
    }
    for (int i = 0; i < n_funcs; i++) {
        int b = 0;
        if (files[funcs[i]->file].optimised) {
            continue;
        }
        while ((int) funcs[i]->size >= band[b]) {
            b++;
        }
        count_[b]++;
        all_bytes += funcs[i]->size;
    }
    printf("size          functions  match          same length only\n");
    for (int b = 0; b < 8; b++) {
        printf("%5d-%-6s %9d %6d  %3d%% %10d\n", b ? band[b - 1] : 0, b < 7 ? fmt("%d", band[b] - 1) : "", count_[b], good[b], count_[b] ? 100 * good[b] / count_[b] : 0, same_size[b]);
        n += count_[b];
        m_ += good[b];
    }
    printf("%d of %d functions match untouched (%d of %d bytes, %.1f%%); %d left out because they don't compile; %d DECLARE lines\n", m_, n, bytes, all_bytes, 100.0 * bytes / all_bytes, n_skip, declare_lines);
}

static void make_folders(char *path)
{
    for (char *p = path + 1; *p; p++) {
        if (*p == '/') {
            *p = 0;
            mkdir(path, 0777);
            *p = '/';
        }
    }
}

static bool is_file(const char *name, const char *want)    // the whole name, or the last part
{
    const char *last = strrchr(name, '/');

    return eq(name, want) || (last && eq(last + 1, want));
}

static void open_out(const char *dir, const char *name)
{
    dest = stdout;
    if (dir) {
        char *p = fmt("%s/%s", dir, name);
        make_folders(p);
        dest = fopen(p, "w");
        if (!dest) {
            die("cannot write %s", p);
        }
    }
}

static void close_out(void)
{
    if (dest != stdout) {
        fclose(dest);
    }
}

int main(int argc, char **argv)
{
    const char *path = NULL, *dir = NULL, *library = "include/library.h";
    const char *want[256];
    int n = 0;

    {
        char *t = (char *) read_file("config/game.json", NULL), *p = t ? strstr(t, "\"exe\"") : NULL, *end = NULL;
        if (p && (p = strchr(p + 5, '"')) && (end = strchr(p + 1, '"'))) {
            *end = 0;
            path = fmt("orig/%s", p + 1);
        }
    }
    {
        char *t = (char *) read_file("config/toolchain.json", NULL), *cc = t ? strstr(t, "\"cc\"") : NULL, *old = cc ? strstr(cc, "gcc2.9") : NULL;
        old_compiler = old && old[6] != '6' && old < cc + strcspn(cc, "\n");     // 2.9 and SN's 2.95, not 2.96. "cc" alone: the assembler is of gcc2.9
        cut_floats = t && strstr(t, "2.96") && !strstr(t, "\"nearest\"");
    }
    for (int i = 1; i < argc; i++) {
        if (eq(argv[i], "-o") && i + 1 < argc) {
            dir = argv[++i];
        } else if (eq(argv[i], "-exe") && i + 1 < argc) {
            path = argv[++i];
        } else if (eq(argv[i], "-library") && i + 1 < argc) {
            library = argv[++i];
        } else if (eq(argv[i], "-report") && i + 1 < argc) {
            load_exe(path);
            read_debug();
            read_names();
            report(argv[++i]);
            return 0;
        } else if (eq(argv[i], "-skip") && i + 1 < argc) {
            char *t = (char *) read_file(argv[++i], NULL);
            for (char *w = t ? strtok(t, "\r\n") : NULL; w; w = strtok(NULL, "\r\n")) {
                GROW(skipped, n_skipped, c_skipped);
                skipped[n_skipped++] = w;
            }
        } else if (eq(argv[i], "-done") && i + 1 < argc) {
            done = argv[++i];
        } else if (eq(argv[i], "-built") && i + 1 < argc) {
            built = argv[++i];
        } else if (n < 256) {
            want[n++] = argv[i];
        }
    }
    if (!path) {
        die("config/game.json names no executable");
    }
    if (!n) {
        die("usage: draft NAME... | FILE.cpp... | all -o DIR [-skip FILE] [-exe FILE] [-built DIR]");
    }
    load_exe(path);
    read_debug();
    read_names();
    index_debug();
    find_varargs();
    read_library(library);
    index_debug();
    {
        char *a = (char *) read_file("include/functions.h", NULL);
        headers = a;
    }
    if (dir) {
        char *p = fmt("%s/", dir);
        make_folders(p);
        map = fopen(fmt("%s/../map.txt", dir), "w");
        notes_out = fopen(fmt("%s/../problems.txt", dir), "w");
        tight_out = fopen(fmt("%s/../tight.txt", dir), "w");
    }
    for (int i = 0; i < n; i++) {
        bool found = false, all = eq(want[i], "all");
        for (int k = 0; k < n_files; k++) {                // the headers: with "all", or by name
            for (int q = 0; q < files[k].ni && !(all && files[k].optimised); q++) {
                const char *name = files[k].inc[q].name;
                bool earlier = false;
                for (int u = 0; u < k; u++) {
                    for (int v = 0; v < files[u].ni && !(all && files[u].optimised); v++) {
                        earlier |= eq(files[u].inc[v].name, name);
                    }
                }
                if (earlier || (!all && !is_file(name, want[i]))) {
                    continue;
                }
                found = true;
                File header = { .name = name };
                read_finished(&header);
                open_out(dir, name);
                write_header(name);
                close_out();
            }
        }
        for (int k = 0; k < n_files; k++) {
            if (all ? files[k].optimised : !is_file(files[k].name, want[i])) {
                continue;
            }
            found = true;
            if (read_finished(&files[k])) {
                open_out(dir, files[k].name);
                write_file(&files[k]);
                close_out();
            }
        }
        int n_found = 0, most = 0;                         // the mangled name, the whole readable one, or the method's alone
        for (int k = 0; k < n_funcs && !found; k++) {
            int fits = is_left_out(funcs[k]) ? 0 : eq(funcs[k]->name, want[i]) ? 3 : eq(funcs[k]->plain, want[i]) ? 2 : eq(funcs[k]->method, want[i]) ? 1 : 0;
            n_found = fits > most ? 1 : n_found + (fits && fits == most);
            most = fits > most ? fits : most;
        }
        for (int k = 0; k < n_funcs && !found; k++) {
            Func *g = funcs[k];
            if (!most || is_left_out(g) || !eq(most == 3 ? g->name : most == 2 ? g->plain : g->method, want[i])) {
                continue;
            }
            if (n_found > 1) {
                fprintf(stderr, "%s%s  %s  %s\n", eq(want[i], "") ? "" : "one of: ", g->name, g->proto, files[g->file].name);
                continue;
            }
            dest = stdout;
            write_function(g);
            total++;
            clean += !problems;
            total_problems += problems;
            if (problems) {
                fprintf(stderr, "%s: %d not expressed: %s\n", g->plain, problems, problem_text);
            }
        }
        found |= n_found > 0;
        if (!found) {
            fprintf(stderr, "%s: not one of the game's functions or files\n", want[i]);
        }
    }
    fprintf(stderr, "%d functions, %d with nothing left out, %d things not expressed", total, clean, total_problems);
    fprintf(stderr, "; %d constants that the compiler folded from others\n", folded);
    return 0;
}
