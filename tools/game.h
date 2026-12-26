// game.h -- what is particular to this game, for the C tools. tools/stabs.py has the same for the Python scripts: change both.
// Its name and its executable stand in config/game.json.

#ifndef HH_GAME_H
#define HH_GAME_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define GAME_OLDER "the older build"    // what the comments at the places of config/older-tests.csv would call it. There is none

// The number of $f0 in the debug records. SN's compiler has six more special registers than Sony's in front of it.
#define GAME_FIRST_FLOAT 38

// The function behind the game's assert macro. Its last parameter is the line, which is part of the code
#define GAME_ASSERT "assert_m"

#define GAME_SOURCE ".cpp"              // how the names of source files end; DRAW.CPP counts, too

// The alignment of a type that has one of its own, or 0. No record says so: tools/stabs.py (Types.aligned) has the evidence.
static __attribute__((unused)) int game_alignment(const char *type)
{
    static const char *const aligned[] = {"pxVec4f", "pxVec4i", "pxMatrix44", "sceVu0IVECTOR", "sceVu0FVECTOR", "sceVu0FMATRIX"};
    for (size_t i = 0; i < sizeof aligned / sizeof *aligned; i++) {
        if (!strcmp(type, aligned[i])) {
            return 16;
        }
    }
    return 0;
}

// Array types whose number in the records means the typedef wherever it occurs (own_number of tools/stabs.py)
static __attribute__((unused)) int game_own_number(const char *type)
{
    return !strcmp(type, "pxVec4f") || !strcmp(type, "pxVec4i") || !strcmp(type, "pxMatrix44");
}

// The type that a `void *` of the game points to in this function, or NULL
static __attribute__((unused)) const char *game_pointee(const char *file, const char *function, const char *expression)
{
    size_t n = strlen(expression);

    (void) file;
    (void) function;
    if (n > 9 && !strcmp(expression + n - 9, "->pParent")) {
        return "MEChunkDummyData";                         // of a chunk in a file: it goes to GetFileChunkIDFromFileChunkPtr
    }
    return NULL;
}

// A variable that one file defines as raw memory and others use as a structure: the type those others give it, or NULL
static __attribute__((unused)) const char *game_view(const char *file, const char *variable)
{
    (void) file;
    (void) variable;
    return NULL;
}

// Files of the game's projects that are public source: LZO 1.07's minilzo
static __attribute__((unused)) int game_public(const char *source)
{
    return !strcmp(source, "Tools/compress/minilzo.cpp");
}

// Where a source file of the debug records stands under src/, or NULL when it isn't one of the game's. src/ is the original's C:/Projects.
// The records spell one folder in several ways (C:/Projects/PS2, C:/projects/Ps2, /Projects/Paradox). Windows doesn't tell them apart.
static __attribute__((unused)) const char *game_source(const char *folder, const char *src)
{
    static const char *const spelled[] = {"PS2", "Maths", "Paradox", "Tools", "XMen3"};
    int whole = src[0] == '/' || src[0] == '\\' || (src[0] && src[1] == ':');
    char *p = malloc(strlen(folder) + strlen(src) + 2), *part[64], *out, *rest = NULL;
    int n = 0, first = 0;
    if (!p) {
        return NULL;
    }
    sprintf(p, "%s%s", whole ? "" : folder, src);
    for (char *q = p; *q; q++) {
        *q = *q == '\\' ? '/' : *q;
    }
    int rooted = p[0] == '/' || (p[0] && p[1] == ':');
    for (char *q = strtok_r(p, "/", &rest); q && n < 64; q = strtok_r(NULL, "/", &rest)) {
        if (!strcmp(q, "..") && n) {
            n--;
        } else if (strcmp(q, ".")) {
            part[n++] = q;
        }
    }
    first = n && (part[0][0] == 'C' || part[0][0] == 'c') && !strcmp(part[0] + 1, ":");
    if (!rooted || n < first + 2 || (strcmp(part[first], "Projects") && strcmp(part[first], "projects")) || !(out = calloc(1, strlen(folder) + strlen(src) + 2))) {
        free(p);
        return NULL;
    }
    for (int i = first + 1; i < n; i++) {
        const char *name = part[i];
        for (size_t k = 0; k < sizeof spelled / sizeof *spelled; k++) {
            name = strcasecmp(name, spelled[k]) ? name : spelled[k];
        }
        strcat(strcat(out, i > first + 1 ? "/" : ""), name);
    }
    free(p);
    return out;
}

// The same, but a file that isn't part of the project keeps the name it has in the records
static __attribute__((unused)) const char *file_name(const char *folder, const char *src)
{
    const char *own = game_source(folder, src);
    return own ? own : src;
}

#endif
