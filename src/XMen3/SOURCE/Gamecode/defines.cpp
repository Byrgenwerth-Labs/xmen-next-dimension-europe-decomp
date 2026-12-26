// defines.cpp -- the start values of the game's switches

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

/*
================
Set_Flags

Sets the switches for tests and the rules of a fight to their start values. While the front end is off, Local_Set_Flags has the last word
================
*/
void Set_Flags()
{
    gNumOfRounds = 0;

    nosky_f = 0;

    milestone_f = 0;

    high_res = 1;
    milestone_kill_f = 0;

    // The same mode is tested twice
    if (params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_ACADEMY)
    {
        no_kill_f = 1;
    }
    else
    {
        no_kill_f = 0;
    }

    G_Flags2.auto_get_up = 1;

    G_Flags2.block_disable = 15;

    G_Flags.lock = 1;

    fast_to_kills_f = 0;
    test_attack_delay_f = 0;
    display_character_animations_f = 0;

    G_No_Canned_Camera_f = 0;
    no_hit_sprite = 0;

    iInfinite_Counters_f = 0;
    no_intro_f = 0;
    G_No_Anim_Names_f = 0;

    G_fast_to_matrix_f = 0;

    G_Flags2.show_debug = 0;
    G_Flags.show_profile = 0;
    show_padd_f = 0;
    gShowSuperNumbers_f = 0;
    gInfiniteSupers_f = 0;
    fast_to_final_kill_f = 0;
    Hide_Panel_f = 0;

    start_ai_on_f = 0;

    dta_header_mismatch_f = 0;

    G_Objects[1].difficulty = 0;
    G_Objects[2].difficulty = 0;

    if (frontend_f == 0)
    {
        Local_Set_Flags();
    }
}
