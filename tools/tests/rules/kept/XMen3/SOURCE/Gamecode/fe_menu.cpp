// fe_menu.cpp -- how the menus move from entry to entry
// Example for tools/rules.c: in an unoptimised file the comparison shows every statement, and a place without effect may stand. It needs its entry in accepted.csv, and a comment

#include "types.h"
#include "functions.h"
#include "globals.h"

/*
================
menu_func

An else and a loop with nothing under them where one place is listed, and code behind a return where none is
================
*/
void menu_func(S_Menu *pmm)                             //! R7
{
    long i;

    if (quit_menu) {
        quit_menu = 0;
    } else {                                            //! R17 match
        // nothing under this test in the release
    }

    for (i = 0; i < 2; i++) {                           //! R17 match
    }

    if (quit_menu) {
        return;
        quit_menu = 0;                                  //! R17 match, R17 match
    }
}

/*
================
stor_func

Listed: the code behind the return
================
*/
void stor_func(S_Menu *pmm)                             //! R7
{
    int j = 0;

    InitStoryProgression();
    return;

    // The release never reaches this: it can't be reached
    j = 1;
    InitStoryProgression();
}

/*
================
navi_character_list

Listed: both places, but the first one has no comment
================
*/
void navi_character_list(S_Menu *pmm, int pad)          //! R7
{
    int count;

    count = pmm->char_count;

    switch (pad) {
    case 0:
        ClearJoypadBuf(count);
        return;
        break;                                          //! R17 match
    case 1:
        ClearJoypadBuf(pad);
        return;
        break;
    }
}
