// Local.cpp with an inline function that nothing calls. Its text stands in the constants all the same, and the game has another one
//! CONSTANTS nothing in the file refers to them, and the game has no such constants

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

inline void px_break(char *message, char *file, char *function, int line)
{
    printf("PX_BREAK: %s\n\t in %s(), line %d, file %s\n", message, function, line, file);
}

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

/*
================
Local_Select_Arena_and_Characters

Phoenix against Cyclops at the X-Mansion. The characters are the objects 1 and 2; four objects are reset, and object 0 is shown
================
*/
void Local_Select_Arena_and_Characters()
{
    int i = 1;

    G_Objects[i].character_type = 5;        // Phoenix
    i++;

    G_Objects[i].character_type = 0;        // Cyclops
    i++;

    // i is 3 here, so nothing is done
    while (i < 2) {
        G_Objects[i].character_type = -1;
        i++;
    }

    i = 1;
    G_Objects[i].hide_chain_f = 0;
    G_Objects[i].character_sub_type = 0;
    i++;
    G_Objects[i].hide_chain_f = 0;
    G_Objects[i].character_sub_type = 0;
    i++;
    G_Objects[i].hide_chain_f = 0;
    G_Objects[i].character_sub_type = 0;
    i++;
    G_Objects[i].hide_chain_f = 0;
    G_Objects[i].character_sub_type = 0;
    i++;

    G_Objects[1].difficulty = 0;
    G_Objects[2].difficulty = 0;
    G_Objects[3].difficulty = 0;
    G_Objects[4].difficulty = 0;

    Background_Number = 6;      // the X-Mansion

    Background_Sub_Number = 0;

    Visibility_Sub_Number = Background_Sub_Number;

    G_Objects[0].hidden_f = 0;

    i = 1;
    G_Objects[i].hidden_f = G_Objects[i].dead_f = 0;
    i++;
    G_Objects[i].hidden_f = G_Objects[i].dead_f = 0;
    i++;
    G_Objects[i].hidden_f = G_Objects[i].dead_f = 0;
    i++;
    G_Objects[i].hidden_f = G_Objects[i].dead_f = 0;
    i++;
}
