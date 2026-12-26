// path3.h -- what is left of a check whether path 3, the direct way to the GS, is busy.
// 44 of the game's files have this text right behind those of PxDebug.h, but nothing uses it, so each of them includes a header with such a function.
// The names are ours, after the text
#ifndef PATH3_H
#define PATH3_H

/*
================
path3_error

guess: said that path 3 was in use when something else was to be sent to the GS. Nothing in the release calls it
================
*/
inline void path3_error()
{
    printf("*** ERROR: PATH3 is being used...\n");    //! CONSTANTS "PX_ASSERT( %s )\n\tfailed in %s(), line %d, file %s\n" at +0x0, original has 0x00000000
}

#endif
