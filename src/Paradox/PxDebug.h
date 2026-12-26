// PxDebug.h -- the checks of a condition, and the messages, that print where in the source they stand.
// 165 of the game's files have the texts of all five functions at the start of their constants, used or not, so each of them includes this header.
// The names are ours, after the texts
#ifndef PXDEBUG_H
#define PXDEBUG_H

#include "types.h"
#include "globals.h"
#include "library.h"

/*
================
px_assert

our name; the message calls it PX_ASSERT

Prints where and why a condition doesn't hold, and goes on. text: the condition as it stands in the source
================
*/
inline void px_assert(bool holds, char *text, char *file, int line, char *function)
{
    bPxAssertion = holds;
    if (!holds)
    {
        printf("PX_ASSERT( %s )\n\tfailed in %s(), line %d, file %s\n", text, function, line, file);
    }
}

/*
================
px_assert

our name

The same with a message that explains the condition
================
*/
inline void px_assert(bool holds, char *text, char *message, char *file, int line, char *function)
{
    bPxAssertion = holds;
    if (!holds)
    {
        printf("PX_ASSERT( %s )\n\tfailed in %s(), line %d, file %s\n\t(Message: %s)\n", text, function, line, file, message);
    }
}

/*
================
px_break

our name; the message calls it PX_BREAK

guess: called where the program can't go on. Nothing in the release calls this one and the next two
================
*/
inline void px_break(char *message, char *file, char *function, int line)
{
    printf("PX_BREAK( %s )\n\t in %s(), line %d, file %s\n", message, function, line, file);
}

/*
================
px_error

our name; the message calls it PX_ERROR
================
*/
inline void px_error(char *message, char *file, char *function, int line)
{
    printf("PX_ERROR:( %s )\n\t in %s(), line %d, file %s\n", message, function, line, file);
}

/*
================
px_warn

our name; the message calls it PX_WARN
================
*/
inline void px_warn(char *message, char *file, char *function, int line)
{
    printf("PX_WARN:( %s )\n\t in %s(), line %d, file %s\n", message, function, line, file);
}

#endif
