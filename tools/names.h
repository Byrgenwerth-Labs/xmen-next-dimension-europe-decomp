// names.h -- the names of the game's functions as a person writes them
//
//   plain_name(row)                 "VarLink::DistributeVarLists", "VarLink::~VarLink", "Randomize_List"
//   find_functions(rows, n, text)   which rows a name on the command line means

#ifndef HH_NAMES_H
#define HH_NAMES_H

#include "elf.h"

// The readable name of a function, from its prototype: `bool GamePhysic::Clear(int i)`. The result can be kept.
ELF_API const char *plain_name(const HhRow *f)
{
    const char *open = NULL, *text = f->text, *end = strstr(f->name, "__F");
    if (!strcmp(f->kind, "function") && end && end > f->name) {
        for (const char *next; (next = strstr(end + 1, "__F")) && !strstr(text, "::");) {       // a name with "__F" in it: the prototype decides
            char *want = xalloc((size_t) (end - f->name) + 2);
            sprintf(want, "%.*s(", (int) (end - f->name), f->name);
            int here = strstr(text, want) != NULL;
            free(want);
            if (here) {
                break;
            }
            end = next;
        }
        char *out = xalloc((size_t) (end - f->name) + 1);
        memcpy(out, f->name, (size_t) (end - f->name));
        return out;
    }
    if (strcmp(f->kind, "method") && strcmp(f->kind, "constructor") && strcmp(f->kind, "destructor") && strcmp(f->kind, "operator")) {
        return f->name;
    }
    const char *colons = NULL;
    for (const char *p = text; *p; p++) {                    // the last :: in front of the parameters
        if (p[0] == ':' && p[1] == ':') {
            colons = p;
            open = strchr(p, '(');
            const char *more = strstr(p + 2, "::");
            if (!more || (open && more > open)) {
                break;
            }
            p++;
        }
    }
    if (!colons || !open) {
        return f->name;
    }
    if (!strncmp(colons, "::operator()", 12)) {
        open += 2;
    }
    const char *from = colons;
    while (from > text && (isalnum((unsigned char) from[-1]) || strchr("_:$", from[-1]))) {
        from--;
    }
    char *out = xalloc((size_t) (open - from) + 1);
    memcpy(out, from, (size_t) (open - from));
    return out;
}

// The name behind the last ::
ELF_API const char *last_name(const char *plain)
{
    for (const char *p; (p = strstr(plain, "::"));) {
        plain = p + 2;
    }
    return plain;
}

// The rows that `text` stands for: the mangled name, else the readable one, else a method's name without its class. Returns how many; their numbers in `out`.
ELF_API int find_functions(const HhRow *rows, int n, const char *text, int *out, int max)
{
    int found = 0;
    for (int turn = 0; turn < 3 && !found; turn++) {
        for (int i = 0; i < n; i++) {
            const char *name = !turn ? rows[i].name : plain_name(&rows[i]);
            if (!strcmp(turn < 2 ? name : last_name(name), text) && found < max) {
                out[found++] = i;
            }
        }
    }
    return found;
}

// 1 when all of them have one name: the copies of a header's function, or one name in two files
ELF_API int same_name(const HhRow *rows, const int *found, int n)
{
    for (int i = 1; i < n; i++) {
        if (strcmp(rows[found[i]].name, rows[found[0]].name)) {
            return 0;
        }
    }
    return 1;
}

ELF_API void list_choices(FILE *to, const HhRow *rows, const int *found, int n, const char *text)
{
    fprintf(to, "%s is the name of %d functions:\n", text, n);
    for (int i = 0; i < n; i++) {
        fprintf(to, "  %-60s %s  %s\n", rows[found[i]].name, rows[found[i]].file, rows[found[i]].text);
    }
}

#endif
