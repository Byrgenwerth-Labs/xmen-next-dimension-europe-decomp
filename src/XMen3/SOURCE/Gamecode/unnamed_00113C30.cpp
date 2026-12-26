// unnamed_00113C30.cpp -- what the front end shows when nobody touches a controller for a while: the intro film and a fight between two computer
// players, in turn. The original's file name isn't known

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "wad.h"
#include "two.h"
#include "sixty.h"

const int MOVIE_INTRO = 3;                          // our name; the place of the intro in movie_list

// What last_demo says
#define LAST_DEMO_FILM 1                            // our name
#define LAST_DEMO_FIGHT 2                           // our name

int last_demo = 0;                                  // our name
unsigned int idle_start_time = 0;                   // our name; when the last button was pressed, in milliseconds
unsigned int idle_limit = 0;                        // our name; how long to wait, in milliseconds
int idle_timer_f = 0;                               // our name; does the time run?

/*
================
func_00114638

Seconds to milliseconds
================
*/
inline unsigned int func_00114638(unsigned int seconds)
{
    return (unsigned int) (seconds * 1000.0f);
}

/*
================
func_00113C30

Reads the controllers again. Returns true when none is connected
================
*/
int func_00113C30()
{
    int no_controllers;     // our name

    UpdatePadInfo();
    ProcessJoypad();
    no_controllers = IsNoControllers();
    return no_controllers;
}

/*
================
func_00113C88

The buttons that were pressed in this frame on any controller
================
*/
int func_00113C88()
{
    int pressed;            // our name

    ProcessJoypad();
    pressed = func_00138EA0(-1);
    return pressed;

    return pressed != 0;    // never reached
}

/*
================
func_00113CF0

Always returns 0. No call
================
*/
int func_00113CF0()
{
    int ret = 0;            // our name

    return ret;
}

/*
================
func_00113D28

As func_00113D88, a function that a film calls in every frame: ends it with 3 when a controller is connected. No call
================
*/
int func_00113D28(int frame)
{
    int ret = 0;            // our name
    int no_controllers;     // our name

    no_controllers = func_00113C30();
    if (!no_controllers)
    {
        ret = 3;
    }
    return ret;
}

/*
================
func_00113D88

A film calls it in every frame. What it returns ends the film: 4 for the start button, 3 for any other, and 0 lets it go on
================
*/
int func_00113D88(int frame)
{
    int ret = 0;            // our name
    int pressed;            // our name

    pressed = func_00113C88();
    if (pressed)
    {
        ret = 3;
        if (pressed & SCE_PADstart)
        {
            ret = 4;
        }
        ProcessJoypad();
    }
    return ret;
}

/*
================
func_00113E08

Shows a film of movie_list, or of pal_movie_list. callback is called in every frame and can end it. The volume that is handed in isn't used, it
comes from the player's setting for music
================
*/
int func_00113E08(int movie, unsigned int volume, int (*callback)(int))
{
    int ret;                // our name
    char file_name[256];    // our name
    StrInfo *fmv_ptr;       // our name

    if (G_Pal_Flag)
    {
        fmv_ptr = pal_movie_list[movie];
    }
    else
    {
        fmv_ptr = movie_list[movie];
    }

    CreateFileName(file_name, fmv_ptr->strName, 3);

    volume = params2.music_vol * 16383 / 100;
    volume = fmv_ptr->VolumeAdjust * volume / 100;

    ret = func_0018CBE0(file_name, volume, fmv_ptr->width, fmv_ptr->height, callback);

    last_demo = LAST_DEMO_FILM;
    return ret;
}

/*
================
func_00113F58

Starts a fight between two computer players: two different fighters by chance, and an arena
================
*/
void func_00113F58()
{
    int i;                  // our name
    int choice;             // our name

    params2.game_mode = GAME_MODE_DEMO;

    for (i = 0; i < 2; i++)
    {
        choice = rand_pete() % NUM_CHARACTERS;

        // 24 is the random choice
        // BUG: g_bCharLockInfo goes by the places of versusCharLst, and choice is the number of a fighter
        while (choice == 24
                || (i == 0 && params2.param_player_info[1].character_type == choice)
                || (i == 1 && params2.param_player_info[0].character_type == choice)
                || g_bCharLockInfo[choice])
        {
            choice = rand_pete() % NUM_CHARACTERS;
        }

        params2.param_player_info[i].character_type = choice;
        params2.param_player_info[i].subtype = charOutfit[i];
    }

    choice = rand_pete() % 19;
    while (IsArenaLocked(choice))
    {
        choice = rand_pete() % 19;
    }
    params2.arena_type = g_eArenaType[choice];
    params2.arena_sub_type = g_SubArena[choice];

    params2.param_player_info[0].computer_f = 1;
    params2.param_player_info[1].computer_f = 1;
    in_frontend_f = 0;
    last_demo = LAST_DEMO_FIGHT;
    return;
}

/*
================
func_001141E0

Is a button of any controller down?
================
*/
int func_001141E0()
{
    int pressed = 0;        // our name

    if (joypad_data.general.raw)
    {
        pressed = 1;
    }
    return pressed;
}

/*
================
func_00114230

Shows the intro film or starts a fight, what was not there the last time. what is 1 to 3, and the same for all of them
================
*/
void func_00114230(int what)
{
    int ret;                // our name; never read

    switch (what)
    {
    case 1:
    case 2:
    case 3:
        if (last_demo != LAST_DEMO_FIGHT)
        {
            func_00113F58();
        }
        else
        {
            ret = func_00113E08(MOVIE_INTRO, 100, func_00113D88);
        }
        break;

    default:
        break;
    }
    return;
}

/*
================
func_001142E8

Is there time left before something is shown? False as well when the time doesn't run
================
*/
int func_001142E8()
{
    int time_left = 0;      // our name
    unsigned int elapsed;   // our name

    if (!idle_timer_f)
    {
        time_left = 0;
    }
    else
    {
        elapsed = func_0018D2A0(idle_start_time);
        if (elapsed >= idle_limit)
        {
            time_left = 0;
        }
        else
        {
            time_left = 1;
        }
    }
    return time_left;
}

/*
================
func_00114380

Shows something when the time has run out, and returns true then. For 3 a button that is down lets the time begin anew
================
*/
int func_00114380(int what)
{
    int ret = 0;            // our name

    switch (what)
    {
    case 1:
    case 2:
        if (!idle_timer_f)
        {
            ret = 0;
        }
        else
        {
            int time_left;      // our name

            time_left = func_001142E8();
            if (!time_left)
            {
                ret = 1;
                func_00114528();
            }
        }
        break;

    case 3:
        if (!idle_timer_f)
        {
            ret = 0;
        }
        else
        {
            int buttons;        // our name

            buttons = func_00138F70(-1);
            if (buttons)
            {
                func_001144D8();
            }
            else
            {
                int time_left;  // our name

                time_left = func_001142E8();
                if (!time_left)
                {
                    ret = 1;
                    func_00114528();
                }
            }
        }
        break;

    default:
        break;
    }

    if (ret)
    {
        func_00114230(what);
    }
    return ret;
}

/*
================
func_001144D8

Lets the time without a button begin anew, when it runs
================
*/
void func_001144D8()
{
    if (!idle_timer_f)
    {
        return;
    }
    idle_start_time = func_0018D268();
}

/*
================
func_00114528

Stops the time
================
*/
void func_00114528()
{
    idle_timer_f = 0;
    idle_start_time = 0;
    idle_limit = 0;
}

/*
================
func_00114560

Starts the time. After this many seconds something is shown
================
*/
void func_00114560(long seconds)
{
    idle_timer_f = 1;
    idle_start_time = func_0018D268();
    idle_limit = func_00114638(seconds);
}

/*
================
func_001145C0

A menu calls it in every frame. Starts the time when it doesn't run; otherwise shows the film or starts a fight when it is over, and returns true then
================
*/
int func_001145C0(int what, long seconds)
{
    int ret = 0;            // our name

    if (!idle_timer_f)
    {
        func_00114560(seconds);
    }
    else
    {
        ret = func_00114380(what);
    }
    return ret;
}
