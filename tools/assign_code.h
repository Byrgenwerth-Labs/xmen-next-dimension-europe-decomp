// assign_code.h -- find the functions of a program, and compare one with another by what it does, not by where it stands
//
//   scan()        the functions of a region of code: their borders come from the code alone
//   code_exe()    a function of an executable, code_object() one of a compiled object: its instructions as tokens
//   likeness()    how much of two functions is the same, 0 to 1; 2 when nothing but addresses differs
//   aligned()     which instruction of one stands for which of the other

#ifndef HH_ASSIGN_CODE_H
#define HH_ASSIGN_CODE_H

#include "elf.h"

enum { REF_NONE, REF_CALL, REF_DATA };

typedef struct {
    int kind;                                                // REF_...
    uint32_t addr;                                           // where it leads to in its own program; 0: a place without a name
} Ref;

typedef struct {
    uint32_t addr;
    int n;                                                   // instructions
    const uint32_t *w;
    uint32_t *exact, *shape;                                 // without addresses; without any number
    uint32_t *token, *loose;                                 // without registers; loose: without the offsets of loads and stores as well
    Ref *ref;
    const char **text;                                       // the texts it uses
    int ntext, unoptimised, nword;
    uint32_t *key[2];                                        // token and loose, sorted, each once
    uint64_t *bit[2];                                        // where each of them stands
    int nkey[2];
    uint32_t *mask;                                          // of an object: which bits the linker leaves alone. NULL for a function of an executable
} Code;

typedef struct {
    uint32_t addr;
    int n;
} Found;

// The distance of a branch in instructions, or 0
static int branch_to(uint32_t x)
{
    uint32_t op = x >> 26, rt = x >> 16 & 31;
    int is = (op >= 4 && op <= 7) || (op >= 20 && op <= 23) || (op == 1 && (rt < 4 || (rt >= 16 && rt < 20))) || ((op == 17 || op == 18) && (x >> 21 & 31) == 8);
    return is ? (int16_t) x + 1 : 0;
}

static int is_coprocessor0(uint32_t x)                       // bc0f and its three relatives, which wait for a DMA channel
{
    return x >> 26 == 16 && (x >> 21 & 31) == 8;
}

// Does this `jr` belong to a switch? Then the number of cases is tested shortly before
static int is_switch(const uint32_t *w, int start, int at)
{
    for (int i = at; i > start && at - i < 40; i--) {
        if (w[i - 1] >> 26 == 11 || (w[i - 1] >> 26 == 0 && (w[i - 1] & 63) == 43)) {
            return 1;
        }
    }
    return 0;
}

static int keeps_going(uint32_t x)                           // no jump behind which a function can end
{
    return x != 0x03E00008 && x >> 26 != 2 && x >> 16 != 0x1000;
}

// The functions of the program's .text. A function ends behind a jump that doesn't come back if no branch leads over it, and where a call elsewhere goes to.
// The rules were made for other PlayStation 2 programs; on the American build they give 3,439 of 3,458 functions their recorded size.
static Found *scan(const Elf *e, int *count)
{
    const ElfSection *t = elf_section(e, ".text");
    int n = (int) (t->size / 4), out = 0;
    const uint32_t *w = (const uint32_t *) (e->data + t->offset);
    char *called = xalloc((size_t) n + 2);
    Found *f = xalloc((size_t) n / 2 * sizeof *f);
    for (int i = 0; i < n; i++) {
        uint32_t to = (w[i] & 0x3FFFFFF) << 2;
        if (w[i] >> 26 == 3 && to >= t->addr && (to - t->addr) / 4 < (uint32_t) n) {
            called[(to - t->addr) / 4] = 1;
        }
    }
    for (int i = 0; i < n;) {
        int start = i, far = i, end = 0;
        if (!w[i]) {
            i++;
            continue;
        }
        for (; i < n && !end; i++) {
            uint32_t x = w[i];
            int d = branch_to(x);
            if (i > start && called[i] && far <= i) {
                end = i;
                break;
            }
            if (d > 0 && i + d > far) {
                far = i + d;
            }
            int leaves = x == 0x03E00008 || (d <= 0 && x >> 16 == 0x1000) || x >> 26 == 2 || (x >> 26 == 0 && (x & 63) == 8 && !is_switch(w, start, i));
            if (leaves && far <= i + 1) {
                end = i + 2 < n ? i + 2 : n;
            }
        }
        i = end = end ? end : n;
        while (end - start > 2 && !w[end - 1] && keeps_going(w[end - 2])) {
            end--;                                           // the filler between functions
        }
        int before = out ? (int) (f[out - 1].addr - t->addr) / 4 + f[out - 1].n : 0;
        for (int k = start; k < end; k++) {                  // a loop that begins with the function and waits with nops: they aren't filler (wait_dma_to_spr)
            int to = k + (branch_to(w[k]) ? branch_to(w[k]) : is_coprocessor0(w[k]) ? (int16_t) w[k] + 1 : 1);
            if (to < start && to >= before) {
                start = to;
            }
        }
        f[out++] = (Found) {t->addr + 4 * (uint32_t) start, end - start};
    }
    free(called);
    *count = out;
    return f;
}

// The last case of a switch, `jr ra` with a value, can look like a function of its own. Nothing calls it, but the switch's table leads to it: the word beside its address there
// leads into the function in front of it. Such a piece belongs to that one. Returns how many are left.
static int join_cases(const Elf *e, Found *f, int n)
{
    const ElfSection *s = elf_section(e, ".rodata");
    int left = 0;
    for (int i = 0; i < n; i++) {
        int inside = 0;
        for (uint32_t k = 4; left && s && k + 4 <= s->size && !inside; k += 4) {
            const uint8_t *b = e->data + s->offset + k;
            uint32_t a = get32(b), before = get32(b - 4), from = f[left - 1].addr;
            inside = a == f[i].addr && before > from && before <= a && from + 4 * (uint32_t) f[left - 1].n <= a;
            for (uint32_t q = k; inside && before == a && q >= 8; q -= 4) {                   // several cases end there
                before = get32(e->data + s->offset + q - 8);
                inside = before > from && before <= a;
            }
        }
        if (inside) {
            f[left - 1].n = (int) (f[i].addr - f[left - 1].addr) / 4 + f[i].n;
        } else {
            f[left++] = f[i];
        }
    }
    return left;
}

static int by_u32(const void *a, const void *b)
{
    uint32_t x = *(const uint32_t *) a, y = *(const uint32_t *) b;
    return x < y ? -1 : x > y;
}

#define ADDRESS 0x10000                                      // in a token: an address stands here

static void index_tokens(Code *c)
{
    for (int k = 0; k < 2; k++) {
        const uint32_t *t = k ? c->loose : c->token;
        uint32_t *s = xalloc((size_t) c->n * 4);
        memcpy(s, t, (size_t) c->n * 4);
        qsort(s, (size_t) c->n, 4, by_u32);
        int m = 0;
        for (int i = 0; i < c->n; i++) {
            if (!m || s[m - 1] != s[i]) {
                s[m++] = s[i];
            }
        }
        c->key[k] = s;
        c->nkey[k] = m;
        c->bit[k] = xalloc((size_t) m * (size_t) c->nword * 8);
        for (int i = 0; i < c->n; i++) {
            uint32_t *at = bsearch(&t[i], s, (size_t) m, 4, by_u32);
            c->bit[k][(size_t) (at - s) * (size_t) c->nword + (size_t) i / 64] |= 1ull << (i & 63);
        }
    }
}

static const uint64_t *bits_of(const Code *c, int k, uint32_t token)
{
    const uint32_t *at = bsearch(&token, c->key[k], (size_t) c->nkey[k], 4, by_u32);
    return at ? c->bit[k] + (size_t) (at - c->key[k]) * (size_t) c->nword : NULL;
}

static uint32_t token_of(uint32_t x, int address)
{
    uint32_t op = x >> 26, fn = x & 63;
    switch (op) {
    case 0:
        return fn | (fn < 4 || fn >= 56 ? x & 0x7C0 : 0);
    case 1:
        return 1u << 26 | (x >> 16 & 31);
    case 2: case 3: case 4: case 5: case 6: case 7: case 20: case 21: case 22: case 23:
        return op << 26;
    case 16: case 17: case 18:
        return op << 26 | (x >> 21 & 31) << 16 | ((x >> 21 & 31) >= 16 ? fn : 0);
    case 28:
        return op << 26 | (x & 0x7FF);
    default:
        return op << 26 | (address ? ADDRESS : x & 0xFFFF);
    }
}

static int is_text(const char *s, size_t room)
{
    size_t n = strnlen(s, room);
    if (n < 2 || n == room) {
        return 0;
    }
    for (size_t i = 0; i < n; i++) {
        unsigned char ch = (unsigned char) s[i];
        if ((ch < 32 || ch > 126) && ch != '\n' && ch != '\t' && ch != '\r') {
            return 0;
        }
    }
    return 1;
}

static void add_text(Code *c, const char *s, size_t room)
{
    if (is_text(s, room)) {
        c->text = realloc(c->text, (size_t) (c->ntext + 1) * sizeof *c->text);
        c->text[c->ntext++] = s;
    }
}

static Code *new_code(uint32_t addr, int n, const uint32_t *w)
{
    Code *c = xalloc(sizeof *c);
    c->addr = addr;
    c->n = n;
    c->w = w;
    c->nword = (n + 63) / 64;
    c->exact = xalloc((size_t) n * 4);
    c->shape = xalloc((size_t) n * 4);
    c->token = xalloc((size_t) n * 4);
    c->loose = xalloc((size_t) n * 4);
    c->ref = xalloc((size_t) n * sizeof *c->ref);
    for (int i = 0; i < n; i++) {
        c->unoptimised |= w[i] == 0x03A0F02D || w[i] == 0x03A0F021;
    }
    return c;
}

// What of an instruction is no number
static uint32_t shape_of(uint32_t x)
{
    uint32_t op = x >> 26;
    return op == 2 || op == 3 ? op << 26 : (op >= 8 && op <= 15) || (op >= 24 && op != 28) ? x & 0xFFFF0000 : x;
}

static void finish_tokens(Code *c)
{
    for (int i = 0; i < c->n; i++) {
        uint32_t op = c->token[i] >> 26;
        c->loose[i] = op >= 30 && !(c->token[i] & ADDRESS) ? op << 26 : c->token[i];
        c->shape[i] = shape_of(c->w[i]);
    }
    index_tokens(c);
}

// A function of an executable. Addresses are found by following the registers: `lui` with 0x10 to 0x9F, where this game is, begins one
static Code *code_exe(const Elf *e, uint32_t addr, int n)
{
    const ElfSection *ro = elf_section(e, ".rodata");
    Code *c = new_code(addr, n, (const uint32_t *) elf_at(e, addr, 4 * (uint32_t) n));
    uint32_t high[32] = {0};                                 // the high half that a register holds, or 0
    for (int i = 0; i < n; i++) {
        uint32_t x = c->w[i], op = x >> 26, rs = x >> 21 & 31, rt = x >> 16 & 31, rd = x >> 11 & 31, fn = x & 63, set = 0;
        int address = 0;
        c->exact[i] = x;
        if (op == 2 || op == 3) {
            c->ref[i] = (Ref) {REF_CALL, (x & 0x3FFFFFF) << 2};
            c->exact[i] = op << 26;
        } else if (op == 0) {
            if ((fn == 0x21 || fn == 0x2D) && rs && rt && (high[rs] || high[rt])) {
                high[rd] = high[rs] ? high[rs] : high[rt];   // an index added
            } else {
                set = rd;
            }
        } else if (op == 15) {
            uint32_t k = x & 0xFFFF;
            address = k >= 0x10 && k < 0xA0;
            high[rt] = address ? k << 16 : 0;
        } else if (op == 28) {
            set = rd;
        } else if (op >= 8 && !(op >= 16 && op <= 23)) {
            address = high[rs] != 0;
            if (address) {
                uint32_t to = high[rs] + (uint32_t) (int16_t) x;
                c->ref[i] = (Ref) {REF_DATA, to};
                if (to >= ro->addr && to < ro->addr + ro->size) {
                    add_text(c, (const char *) e->data + ro->offset + (to - ro->addr), ro->addr + ro->size - to);
                }
            }
            set = (op < 40 || op == 55) && op != 31 ? rt : 0;
        }
        if (address) {
            c->exact[i] = x & 0xFFFF0000;
        }
        if (set) {
            high[set] = 0;
        }
        c->token[i] = token_of(x, address);
    }
    finish_tokens(c);
    return c;
}

// The length of the longest common subsequence of two token lists. With `rows`, what aligned() needs is kept: nword numbers for each instruction of a
static int common(const Code *a, const Code *b, int k, uint64_t *rows)
{
    int words = b->nword, left = 0;
    uint64_t small[64], *v = words <= 64 ? small : xalloc((size_t) words * 8), last = b->n & 63 ? (1ull << (b->n & 63)) - 1 : ~0ull;
    const uint32_t *t = k ? a->loose : a->token;
    memset(v, 0xFF, (size_t) words * 8);
    v[words - 1] &= last;
    for (int i = 0; i < a->n; i++) {
        const uint64_t *p = bits_of(b, k, t[i]);
        uint64_t carry = 0;
        for (int j = 0; p && j < words; j++) {
            uint64_t u = v[j] & p[j], sum = v[j] + u, more = sum < u;
            sum += carry;
            more |= sum < carry;
            v[j] = sum | (v[j] - u);                         // v - u needs no borrow: u is a part of v
            carry = more;
        }
        v[words - 1] &= last;
        if (rows) {
            memcpy(rows + (size_t) i * (size_t) words, v, (size_t) words * 8);
        }
    }
    for (int j = 0; j < words; j++) {
        left += __builtin_popcountll(v[j]);
    }
    if (v != small) {
        free(v);
    }
    return b->n - left;
}

static int zero_bits(const uint64_t *v, int upto)            // how many zeros stand in bits 0 to upto
{
    int n = 0, w = upto / 64;
    for (int j = 0; j < w; j++) {
        n += 64 - __builtin_popcountll(v[j]);
    }
    uint64_t m = (upto & 63) == 63 ? ~0ull : (1ull << ((upto & 63) + 1)) - 1;
    return n + __builtin_popcountll(~v[w] & m);
}

// to[i]: the instruction of b that stands for instruction i of a, or -1
static int *aligned(const Code *a, const Code *b, int k)
{
    int *to = xalloc((size_t) a->n * sizeof *to), j = b->n - 1, words = b->nword;
    uint64_t *rows = xalloc((size_t) a->n * (size_t) words * 8);
    common(a, b, k, rows);
    for (int i = a->n - 1; i >= 0; i--) {
        const uint64_t *v = rows + (size_t) i * (size_t) words, *up = v - words;
        to[i] = -1;
        while (j >= 0 && (v[j / 64] >> (j & 63) & 1)) {
            j--;
        }
        if (j >= 0 && (!i || zero_bits(up, j) != zero_bits(v, j))) {
            to[i] = j--;
        }
    }
    free(rows);
    return to;
}

// Do two functions differ in nothing but what the linker fills in? a is one of an executable
static int same_code(const Code *a, const Code *b)
{
    if (a->n != b->n) {
        return 0;
    }
    for (int i = 0; i < a->n; i++) {
        if (b->mask ? (a->w[i] ^ b->w[i]) & b->mask[i] : a->exact[i] ^ b->exact[i]) {
            return 0;
        }
    }
    return 1;
}

static int same_shape(const Code *a, const Code *b)
{
    return a->n == b->n && !memcmp(a->shape, b->shape, (size_t) a->n * 4);
}

static double likeness(const Code *a, const Code *b)
{
    int small = a->n < b->n ? a->n : b->n;
    if (same_code(a, b)) {
        return 2;
    }
    if (8 * small < a->n + b->n) {                           // one is more than seven times as long
        return 0;
    }
    return (double) (common(a, b, 0, NULL) + common(a, b, 1, NULL)) / (a->n + b->n);
}

#endif
