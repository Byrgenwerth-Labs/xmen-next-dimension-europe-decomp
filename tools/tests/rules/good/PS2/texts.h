// texts.h -- example for tools/rules.c: a function that nobody calls, but its text stands in the constants of every file with this header

#ifndef TEXTS_H
#define TEXTS_H

/*
================
px_break

our name; the message calls it PX_BREAK
================
*/
inline void px_break(char *message, char *file, char *function, int line)
{
    printf("PX_BREAK( %s )\n\t in %s(), line %d, file %s\n", message, function, line, file);
}

#endif
