// Local.cpp -- examples for tools/rules.c: a header of ours that accepted.csv lists, and without which the function doesn't match. Each marked line must be
// reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../PS2/steer.h"    //! R17

/*
================
Local_Set_Flags

Set_Flags calls this as long as the front end is off, and the last line switches it on: so the game begins in the front end all the same
================
*/
void Local_Set_Flags()
{
    G_Flags2.panel = 1;
    G_Flags2.eric = 0;
    G_Flags2.pad_info = 0;

    g_Danger_Transition_f = 1;

    no_intro_f = 0;
    no_kill_f = 0;
    fast_to_kills_f = 0;

    G_Message_Level = -1;
    frontend_f = 1;
}
