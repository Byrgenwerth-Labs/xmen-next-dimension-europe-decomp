// arcade.cpp -- examples for tools/rules.c: a test with nothing under it in an unoptimised file. The function doesn't match with it. Each marked line must
// be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"

ARCADE_MATCH_LIST g_AC_Match;

/*
================
Is_New_Arcade_Map
================
*/
bool Is_New_Arcade_Map()
{
    if (g_AC_Match.bNew_Map_f) {    //! R17 match
        // nothing under this test in the release
    }
    return g_AC_Match.bNew_Map_f;
}
