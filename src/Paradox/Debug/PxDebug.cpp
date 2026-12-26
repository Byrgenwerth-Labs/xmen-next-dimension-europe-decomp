// PxDebug.cpp -- the game's own printf, and the result of the last check that px_assert made

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "header_inline.h"
#include "../PxDebug.h"

bool bPxAssertion = true;

/*
================
printf

Prints nothing: it stands in front of the library's, so that the messages of the debug build are gone
================
*/
int printf(const char *format, ...)
{
}
