// match_constants.h -- a file's constants as a whole, its .rodata: every byte, in its order, and nothing missing between two files
//
// Code that can't be reached leaves no instructions, so its texts have no reader; only this shows whether they are there. The rules are compare.py's.
// config/lost_texts.csv lists texts whose code is lost, so that src/ can't have them: they have to stand in the original where the list says.

#ifndef MATCH_CONSTANTS_H
#define MATCH_CONSTANTS_H

#include "match_game.h"

typedef struct {
    uint32_t start, end, align;                              // in the original
    const char *unit;
    const uint8_t *unread;                                   // constants that nothing refers to: their place isn't known, and start is 0, end their length
} Constants;

static int has_function(const Unit *u, const char *name)
{
    for (int i = 0; i < u->real.nsymbols; i++) {
        const ElfSymbol *s = &u->real.symbols[i];
        if (s->type == ELF_FUNC && s->section && !strcmp(s->name, name)) {
            return 1;
        }
    }
    return 0;
}

// Are all functions of the file written?
static int unit_complete(const Unit *u)
{
    for (int i = 0; i < game.nfuncs; i++) {
        if (!strcmp(game.funcs[i].file, u->unit) && !has_function(u, game.funcs[i].name)) {
            return 0;
        }
    }
    return 1;
}

// What stands at the start of some bytes, when nothing says what it is: a text if it reads like one.
static void show_constant(const uint8_t *b, uint32_t size, char *out, size_t room)
{
    uint32_t n = 0;
    while (n < size && (b[n] >= 32 || strchr("\n\t\r", b[n])) && b[n] && b[n] != 127) {
        n++;
    }
    int text = n > 1 && (n == size || !b[n]);
    show_bytes(b, text ? n : size < 4 ? size : 4, text ? KIND_TEXT : KIND_NONE, out, room);
}

// The constant with byte i, and what the original has in its place.
static void other_constant(const Unit *u, int section, uint32_t i, const uint8_t *ours, const uint8_t *theirs, uint32_t size, char *note, size_t room)
{
    char a[400], b[400];
    for (int k = 0; k < u->named.nsymbols; k++) {
        const ElfSymbol *s = &u->named.symbols[k];
        const Datum *d = s->name[0] && s->section == section ? unit_datum(u, s->name) : NULL;
        if (d && s->addr <= i && i < s->addr + d->size) {
            if (d->is_text && (!s->addr || !theirs[s->addr - 1])) {
                show_bytes(ours + s->addr, d->size, KIND_TEXT, a, sizeof a);
                show_constant(theirs + s->addr, size - s->addr, b, sizeof b);
                snprintf(note, room, "%.300s at +0x%x, original has %.300s", a, s->addr, b);
                return;
            }
            break;
        }
    }
    i -= i % 4;
    uint32_t n = size - i < 4 ? size - i : 4;
    show_bytes(ours + i, n, KIND_NONE, a, sizeof a);
    show_bytes(theirs + i, n, KIND_NONE, b, sizeof b);
    snprintf(note, room, "%.300s at +0x%x, original has %.300s", a, i, b);
}

// Call it behind compare() for every function and check_declarations(): the references they followed say where .rodata starts in the original.
// differ: the functions that don't match; the arms of their switches may well stand elsewhere, so they are left out. 1 when *where was filled in,
// and the first thing that is wrong goes to note. Constants that nothing in the file refers to, such as the texts of a header's inline functions,
// only have to be in the game.
typedef struct {
    uint32_t addr, size;                                     // size: with the zeros behind it, up to a multiple of 8
    const char *file, *text;
} LostText;

static LostText *lost_texts;
static int nlost_texts;

static void read_lost_texts(void)
{
    static int done;
    char *text = done ? NULL : read_file(hh_path("config/lost_texts.csv"), NULL), *f[4];
    if (!text) {
        return;
    }
    done = 1;
    csv_next(&text, f, 4);                                   // file,address,text,evidence
    for (int got; (got = csv_next(&text, f, 4)) > 0;) {
        if (got == 4) {
            char *to = f[2];
            for (char *from = f[2]; *from; from++) {
                *to++ = from[0] == '\\' && from[1] == 'n' ? (from++, '\n') : *from;
            }
            *to = 0;
            lost_texts = grow(lost_texts, nlost_texts, sizeof *lost_texts);
            lost_texts[nlost_texts++] = (LostText) {(uint32_t) strtoul(f[1], NULL, 16), (uint32_t) (strlen(f[2]) + 8) / 8 * 8, f[0], f[2]};
        }
    }
}

// The bytes of this file's lost texts in front of an address: the first constant that the code reads has moved by them
static uint32_t lost_in_front(const Unit *u, uint32_t addr)
{
    uint32_t n = 0;
    read_lost_texts();
    for (int i = 0; i < nlost_texts; i++) {
        n += !strcmp(lost_texts[i].file, u->unit) && lost_texts[i].addr < addr ? lost_texts[i].size : 0;
    }
    return n;
}

// The original's constants from `base` on without the texts of this file whose code is lost. -> how many bytes were left out, or -1, and then the note says what is wrong
static int without_lost_texts(const Unit *u, uint32_t base, uint32_t size, const uint8_t **theirs, char *note, size_t room)
{
    uint32_t out = 0;
    read_lost_texts();
    for (int i = 0; i < nlost_texts; i++) {
        out += strcmp(lost_texts[i].file, u->unit) ? 0 : lost_texts[i].size;
    }
    if (!out || !game_bytes(base, size + out)) {
        return 0;
    }
    uint8_t *b = xalloc(size + out);
    uint32_t n = size + out;
    memcpy(b, game_bytes(base, n), n);
    for (int i = nlost_texts - 1; i >= 0; i--) {             // from the last one on: the list has them in their order
        const LostText *t = &lost_texts[i];
        if (strcmp(t->file, u->unit)) {
            continue;
        }
        uint32_t at = t->addr - base, length = (uint32_t) strlen(t->text), good = t->addr >= base && at % 8 == 0 && at + t->size <= n && !memcmp(b + at, t->text, length);
        for (uint32_t k = length; good && k < t->size; k++) {
            good = !b[at + k];
        }
        if (!good) {
            snprintf(note, room, "config/lost_texts.csv has \"%.200s\" at 0x%X, and the original hasn't", t->text, t->addr);
            return -1;
        }
        memmove(b + at, b + at + t->size, n - at - t->size);
        n -= t->size;
    }
    *theirs = b;
    return (int) out;
}

static int check_constants(const Unit *u, const char *const *differ, int ndiffer, Constants *where, char *note, size_t room)
{
    const ElfSection *real = elf_section(&u->real, ".rodata"), *named = elf_section(&u->named, ".rodata");
    note[0] = 0;
    if (!real || !named || !real->size) {
        return 0;
    }
    if (!u->nplace) {
        int relocated = 0;
        for (uint32_t i = 0; i < real->size; i += 4) {
            relocated |= reloc_at(u, (int) (named - u->named.sections), i) != NULL;
        }
        if (ndiffer || relocated) {
            snprintf(note, room, "nothing that matches refers to them, so their place in the original isn't known");
            return 0;
        }
        const ElfSection *all = elf_section(&game.elf, ".rodata");
        const uint8_t *text = u->real.data + real->offset;
        int there = 0;
        for (uint32_t i = 0; all && i + real->size <= all->size && !there; i++) {
            there = !memcmp(game.elf.data + all->offset + i, text, real->size);
        }
        if (!there) {
            snprintf(note, room, "nothing in the file refers to them, and the game has no such constants");
            return 0;
        }
        *where = (Constants) {0, real->size, 1, u->unit, text};
        return 1;
    }
    const struct Place *best = u->place;                     // where they disagree, something is missing or too much between them
    for (int i = 1; i < u->nplace; i++) {
        best = u->place[i].offset < best->offset ? &u->place[i] : best;
    }
    int section = (int) (named - u->named.sections);
    uint32_t base = best->base - lost_in_front(u, best->base + (uint32_t) best->offset), size = real->size;
    const uint8_t *ours = u->real.data + real->offset, *theirs = game_bytes(base, size);
    *where = (Constants) {base, base + size, real->align ? real->align : 1, u->unit, NULL};
    if (!theirs) {
        snprintf(note, room, "0x%X is not in the game", base);
        return 1;
    }
    int lost = without_lost_texts(u, base, size, &theirs, note, room);
    if (lost < 0) {
        return 1;
    }
    where->end += (uint32_t) lost;
    for (uint32_t i = 0; i < size; i++) {
        const Reloc *r = reloc_at(u, section, i);
        if (!r) {
            if (ours[i] != theirs[i]) {
                other_constant(u, section, i, ours, theirs, size, note, room);
                return 1;
            }
            continue;
        }
        uint32_t word = get32(theirs + i);
        int32_t addend;
        char inside[400] = "";
        int ok;
        if (!real_offset(u, section, r, (int32_t) get32(ours + i), &addend)) {
            snprintf(note, room, "the address at +0x%x can't be checked", i);
            return 1;
        }
        if (r->sym->type == ELF_SECTION && &u->named.sections[r->sym->section] == u->text) {     // an entry of a switch table
            uint32_t at = r->sym->addr + (uint32_t) addend;
            const ElfSymbol *f = NULL;
            for (int k = 0; k < u->real.nsymbols; k++) {
                const ElfSymbol *s = &u->real.symbols[k];
                if (s->type == ELF_FUNC && s->section && s->addr <= at && (!f || s->addr > f->addr)) {
                    f = s;
                }
            }
            const HhRow *row = f ? game_function(u->unit, f->name) : NULL;
            ok = row && row->addr + at - f->addr == word;
            for (int k = 0; f && k < ndiffer; k++) {
                ok |= !strcmp(differ[k], f->name);
            }
            snprintf(inside, sizeof inside, "%.300s+0x%x", f ? f->name : "", at - (f ? f->addr : 0));
        } else {
            ok = points_at(u, r->sym, addend, word, NULL, inside, sizeof inside);
        }
        if (!ok) {
            char known[400];
            const ElfSymbol *s = elf_symbol_at(&game.elf, word);
            if (s && s->addr == word) {
                snprintf(known, sizeof known, "%.300s", s->name);
            } else if (elf_at(&game.elf, word, 4)) {
                snprintf(known, sizeof known, "0x%X", word);
            } else {
                show_constant(theirs + i, size - i, known, sizeof known);
            }
            snprintf(note, room, strstr(inside, ", original has ") ? "the address at +0x%x is %s" : "the address at +0x%x is %s, original has %s", i, inside, known);
            return 1;
        }
        i += 3;
    }
    return 1;
}

static int by_start(const void *a, const void *b)
{
    const Constants *x = a, *y = b;
    return x->start < y->start ? -1 : x->start > y->start;
}

// Did the linker put a library between these two files? Then functions that aren't the studio's stand between theirs, and its constants too.
static int library_between(const char *unit, const char *after)
{
    uint32_t end = 0, start = 0xFFFFFFFF;
    for (int i = 0; i < game.nfuncs; i++) {
        const HhRow *f = &game.funcs[i];
        if (!strcmp(f->file, unit) && f->addr + f->size > end) {
            end = f->addr + f->size;
        }
        if (!strcmp(f->file, after) && f->addr < start) {
            start = f->addr;
        }
    }
    for (int i = 0; end && start != 0xFFFFFFFF && i < game.elf.nsorted; i++) {
        const ElfSymbol *s = &game.elf.symbols[game.elf.by_addr[i]];
        int own = s->type != ELF_FUNC || s->addr < end || s->addr >= start;
        for (int k = 0; !own && k < game.nfuncs; k++) {
            own = game.funcs[k].addr == s->addr;
        }
        if (!own) {
            return 1;
        }
    }
    return 0;
}

// Behind the last file, when all of them are complete: each must start where the one before ends. Returns how many are wrong.
static int check_gaps(Constants *c, int n)
{
    int wrong = 0;
    char text[400];
    qsort(c, (size_t) n, sizeof *c, by_start);
    int unread = 0;                                          // those without a place stand first
    while (unread < n && c[unread].unread) {
        unread++;
    }
    for (int i = unread; i + 1 < n; i++) {
        uint32_t end = c[i].end, start = c[i + 1].start, align = c[i + 1].align, left = 0;
        for (int k = 0; k < unread && end < start; k++) {    // does one of them have its place here?
            uint32_t at = (end + 7) / 8 * 8, size = c[k].end;
            const uint8_t *b = c[k].unread && at + size <= start ? game_bytes(at, size) : NULL;
            if (b && !memcmp(b, c[k].unread, size)) {
                end = at + size;
                c[k].unread = NULL;
                k = -1;
            }
        }
        const uint8_t *b = end < start ? game_bytes(end, start - end) : NULL;
        for (uint32_t k = 0; b && k < start - end; k++) {
            left |= b[k];
        }
        if (end < start && library_between(c[i].unit, c[i + 1].unit)) {
            continue;
        }
        if (end > start) {
            printf("  CONSTANTS %-18s they run into those of %s, by %u bytes\n", c[i].unit, c[i + 1].unit, end - start);
        } else if (left || (end + align - 1) / align * align != start) {
            printf("  CONSTANTS %-18s %u bytes are missing at the end, before %s", c[i].unit, start - end, c[i + 1].unit);
            for (; left && !*b; b++, end++) {
            }
            if (left) {
                show_constant(b, start - end, text, sizeof text);
                printf("; the original has %s there", text);
            }
            printf("\n");
        } else {
            continue;
        }
        wrong++;
    }
    return wrong;
}

// The game's functions that the source defines and the object doesn't have: the compiler drops a static one that nothing calls. Prints and counts them.
static int check_absent(const Unit *u, const char *text)
{
    int n = 0;
    for (const char *line = text; line && *line; line = strchr(line, '\n') ? strchr(line, '\n') + 1 : NULL) {
        size_t words = strncmp(line, "static ", 7) ? 0 : 7 + strspn(line + 7, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_ *");
        if (!words || line[words] != '(') {
            continue;
        }
        const char *body = line + words + strcspn(line + words, ";{}");
        if (*body != '{' || strncmp(body - 2, ")\n", 2)) {
            continue;
        }
        size_t from = words;
        while (from > 7 && (isalnum((unsigned char) line[from - 1]) || line[from - 1] == '_')) {
            from--;
        }
        char *name = copy(line + from, words - from);
        for (int i = 0; i < game.nfuncs; i++) {
            const HhRow *f = &game.funcs[i];
            if (f->is_static && !strcmp(f->file, u->unit) && !strcmp(plain_name(f), name) && !has_function(u, f->name)) {
                printf("  ABSENT  %-20s %s: it is in src/, but nothing in the file calls it, so the compiler left it out and nothing was compared\n", u->unit, name);
                n++;
            }
        }
        free(name);
    }
    return n;
}

#endif
