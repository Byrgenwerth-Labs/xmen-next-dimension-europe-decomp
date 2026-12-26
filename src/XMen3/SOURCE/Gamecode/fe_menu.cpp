// fe_menu.cpp -- the menus themselves: what stands in each, and what the players can do in it
// Each menu has a function that is called in every frame and looks at both pads. The sounds of PlayFrontEndSound: 0 chosen, 1 back, 2 moved, 3 not
// possible. Its second argument, a pitch, has no effect

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "sixty.h"
#include "two.h"
#include "../../../Paradox/PxDebug.h"

// Two zeros stand behind these headers' constants (0x2AF534), where the next file's could begin already. Nothing shows what they were for; fe_sound.cpp
// or unnamed_001E44C8.cpp could have them, too
const int UNKNOWN_FE_MENU_0 = 0;                    // our name
const int UNKNOWN_FE_MENU_1 = 0;                    // our name

int g_ActiveGeomIn = 0;             // nothing uses it
int g_bDimMenu = 0;                // our name; a message stands in front of the menus, which are drawn darker
int g_bNoPadMsgBack = 0;            // our name; a player has left the message of the versus menu with the triangle button
int g_bAssetMsg = 0;                // our name; assets_menu shows a message about the chosen line
int g_bStartStory = 0;              // our name; story mode was chosen in main_menu: frontend shows a film first and then begins with the story
int G_fade_out_f = 0;               // nothing sets it any more
int G_start[2] = { 0 };             // the player has chosen a fighter
int G_ready[2] = { 0 };             // nothing sets it any more
int g_bSelectOpp = 0;               // practice: the fighter is chosen, now it is the opponent's turn
int g_bPracticeArena = 0;           // our name; practice: both fighters are chosen, and arena_menu goes back to acad_menu
bool g_bLoadCharModel[2] = { false };   // nothing uses it
int g_bOutfitChosen[2] = { 0 };     // our name; the player has chosen the costume as well
// The eight costumes of a fighter are four and the same four in other colours. When two players have the same fighter in the same costume, the second one
// gets the other colours
int g_OtherOutfit[8] = { 4, 5, 6, 7, 0, 1, 2, 3 };      // our name
static pxRect fe_screen = { 0, 0, 640, 480 };
pxRect screen_backup = { 0, 0, 640, 480 };
sGameOption g_sGameOption = { 1, 1, 3, 2, 3, 2, 9, 3 };

// The options of the versus menu for each player. A number of its own, how many choices there are, the place of the first one in opt_disp_name,
// whether the line can be chosen, 1 for a choice by name or 2 for a number, the choice, and the default. Only the health is still chosen
S_Option vers_option_menu[2][7] = {
    {
        { 1, 5, 0, 1, 1, 3, 3 },        // health
        { 2, 2, 0, 0, 1, 0, 0 },        // the costume, always the first
        { 3, 5, 5, 1, 1, 0, 0 },        // key config
        { 4, 11, 10, 0, 1, 0, 0 },      // stage
        { 5, 99, 0, 1, 2, 99, 99 },     // roundtime
        { 6, 9, 0, 1, 2, 3, 3 }         // rounds
    },
    {
        { 1, 5, 0, 1, 1, 3, 3 },
        { 2, 2, 0, 0, 1, 0, 0 },
        { 3, 5, 5, 1, 1, 0, 0 },
        { 4, 11, 10, 0, 1, 0, 0 },
        { 5, 99, 0, 1, 2, 99, 99 },
        { 6, 9, 0, 1, 2, 3, 3 }
    }
};

// The choice of the costume for each player: how many there are, the choice, the one before it, and which of them are locked
S_OutfitMenu g_sOutfitMenu[2] = {    // our name
    { 8, 0, 0, { 0, 1, 1, 1, 0, 1, 1, 1 } },
    { 8, 0, 0, { 0, 1, 1, 1, 0, 1, 1, 1 } }
};
S_VersOptionInfo g_sVersOptionInfo = { { 0 } };     // iActiveOptionMenu_f: the player is choosing the costume, in the versus menu the health as well
S_Menu *prev_menu = NULL;           // our name; the menu that was seen before old_menu. Nothing reads it
S_Menu *old_menu = NULL;            // the menu that is seen. It differs from curr_menu while one goes out and the other comes in
S_Menu *curr_menu = NULL;

// The 19 places to fight in: two of manhattan and savage lands, three of x-mansion and danger room, two of asteroid m, the morlock tunnels and the
// citadel, and three of the tomb. The last entry stands for the random choice in arena_menu. For each its arena, whether it is locked, the texture of its
// large picture, its number within the arena, and its name
char g_eArenaType[20] = {
    4, 4, 5, 5, 6, 6, 6, 7, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 11, 3
};
bool g_ArenaLockInfo[20] = {
    false, false, false, false, false, false, false, false, false, false, false, false, false, false, true, true, false, false, false, true
};
int g_BigArenaTexId[20] = {
    201, 202, 205, 206, 207, 208, 209, 195, 196, 197, 188, 189, 203, 204, 210, 211, 198, 199, 200, 243
};
bool g_bSwitchCharHead = false;     // nothing uses it
bool g_bSwitchArena = false;        // nothing uses it
int g_SubArena[20] = {
    0, 1, 0, 3, 0, 2, 4, 0, 1, 2, 0, 2, 0, 1, 0, 1, 0, 1, 2, 2
};
int g_SubArenaName[20] = {
    465, 466, 468, 469, 470, 471, 472, 473, 474, 475, 476, 478, 479, 480, 481, 482, 483, 484, 485, 163
};
ArenaInfo g_stArenaInfo = { 4, 0, 0, { 2, 2, 3, 3, 2, 2, 2, 3, 2 }, 0 };

// The parts of each arena: its name, and its number within the arena
SubArenaInfo g_eSubArenaInfoTbl[9][6] = {
    {
        { 465, 0 },     // construction site
        { 466, 1 }      // streets
    },
    {
        { 468, 0 },     // cliffs
        { 469, 3 }      // lagoon
    },
    {
        { 470, 0 },     // Hallway Sitting Room
        { 472, 4 },     // hangar
        { 471, 2 }      // garden
    },
    {
        { 473, 0 },     // practice section
        { 474, 1 },     // coliseum
        { 475, 2 }      // war zone
    },
    {
        { 476, 0 },     // control room
        { 478, 2 },     // generator room
        { 0, 0 }        // no name, and iaMaxSubArena doesn't count it
    },
    {
        { 479, 0 },     // subway station
        { 480, 1 },     // sewers
        { 0, 0 }        // no name, and iaMaxSubArena doesn't count it
    },
    {
        { 481, 0 },     // throne room
        { 482, 1 }      // lava pits
    },
    {
        { 483, 2 },     // treasure room
        { 484, 1 },     // catacombs
        { 485, 0 }      // crypt
    },
    {
        { 486, 2 },     // alley
        { 487, 0 },     // bar
        { 488, 1 }      // restaurant
    }
};

// Nothing uses these names
char *g_cMenuName[20] = {
    "TITLE", "MAIN", "STORY", "ARCADE", "VERSUS", "SURV", "ACADEMY", "CEREBRO", "OPTION", "AUDIO", "SCREEN",
    "CONTROL", "RECORDS", "RESULT", "MEMORY", "GAMEOPT", "ACADEMY", "ARENA"
};

// The menus. Each line of a menu has what belongs together:
//   where its texts stand, and how wide they may be (0: as wide as they are)
//   the title: x, y and the number of its text
//   labels: their number, and x, y and text of each
//   the fighters to choose from: their number, where the two players' cursors stand at the start, and the list
//   the lines: x and y of the first one, and how far one is from the next, in x and y
//   the number of lines, the chosen one, their texts, and what each does: an action of action_map, or -1 for nothing
//   confirm, the action of the triangle button, the number of the menu (its place in menu_addr), and the help
//   the sprites of the menu and those behind it, and the functions that draw it, set it up and work it
S_Menu loading_menu = {
    { 0, 0, 0, 0 },
    20, 20, -1,
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    360, 400, 0, 24,
    1, 0, { 21 }, { 1 },                                        // "press start"
    0, 0, 0, 0,
    loading_spr_lst, NULL, draw_title_menu, NULL, title_func
};

// What was chosen in assets_menu: menu_init copies the choice, and func_001DE498 shows it
S_Menu show_asset_menu = {
    { 0, 0, 0, 0 },
    20, 20, -1,
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    360, 400, 0, 24,
    0, 0, { 21 }, { 1 },
    0, 0, 0, -1,
    loading_spr_lst, NULL, NULL, NULL, func_001DE498
};    // our name

S_Menu title_menu = {
    { 0, 0, 0, 0 },
    20, 20, -1,
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 400, 0, 24,
    1, 0, { 21 }, { 1 },                                        // "press start"
    0, 0, 0, 0,
    title_spr_lst, bg_spr_lst, draw_title_menu, NULL, title_func
};

S_Menu main_menu = {
    { 0, 0, 180, 0 },
    328, 50, -1,
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 106, 0, 42,
    // "story mode", "arcade mode", "versus mode", "survival mode", "practice mode", "options", "credits"
    7, 1, { 22, 23, 24, 25, 28, 30, 31 }, { 3, 4, 5, 6, 7, 10, 18 },
    0, 0, 1, 443,                                               // "{up}{down} move {cross} accept"
    main_spr_lst, bg_spr_lst, NULL, NULL, NULL
};

S_Menu acad_menu = {
    { 0, 0, 180, 0 },
    328, 50, 6,                                                 // "practice"
    0, { { 120, 50, 0 } },
    25, { 0, 1 }, versusCharLst,
    0, 0, 0, 0,
    0, 0, { 0 }, { 0 },
    0, 1, 6, 444,                                               // "{left}{right}{up}{down} select {cross} accept {triangle} back"
    vers_spr_lst, bg_spr_lst, draw_acad_menu, NULL, acad_func
};

S_Menu acad_mode_menu = {
    { 0, 0, 0, 0 },
    320, 40, 28,                                                // "practice mode"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    0, 60, 0, 12,
    0, 0, { 0, 0, 0 }, { 0, 0, 0 },
    0, 7, 15, 453,                                              // "{up}{down} select {cross} accept {triangle} back"
    main_spr_lst, NULL, NULL, NULL, sub_menu_func
};

S_Menu stor_menu = {
    { 0, 0, 160, 0 },
    320, 160, 22,                                               // "story mode"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 200, 0, 34,
    2, 0, { 53, 54 }, { -1, 1 },                                // "play game", "main menu"
    0, 1, 2, 443,                                               // "{up}{down} move {cross} accept"
    stor_spr_lst, NULL, func_001D7628, NULL, stor_func
};

S_Menu arcade_menu = {
    { 0, 0, 180, 0 },
    328, 50, 2,                                                 // "arcade"
    0, { { 120, 50, 0 } },
    25, { 1, 1 }, versusCharLst,
    0, 0, 0, 0,
    0, 0, { 51 }, { 24 },
    0, 1, 3, 444,                                               // "{left}{right}{up}{down} select {cross} accept {triangle} back"
    vers_spr_lst, bg_spr_lst, draw_stor_menu, NULL, arcade_func
};

S_Menu arcade_option_menu = {
    { 0, 0, 0, 0 },
    20, 10, 2,                                                  // "arcade"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 100, 0, 24,
    3, 0, { 142, 143, 144 }, { -1, -1, -1 },                    // "easy", "medium", "expert"
    0, 4, 18, 444,                                              // "{left}{right}{up}{down} select {cross} accept {triangle} back"
    NULL, NULL, NULL, NULL, arcade_option_func
};

S_Menu surv_menu = {
    { 0, 0, 180, 0 },
    328, 50, 4,                                                 // "survival"
    0, { { 120, 50, 0 } },
    25, { 0, 1 }, versusCharLst,
    0, 0, 0, 0,
    0, 0, { 0 }, { -1 },
    0, 1, 5, 444,                                               // "{left}{right}{up}{down} select {cross} accept {triangle} back"
    vers_spr_lst, bg_spr_lst, draw_surv_menu, NULL, surv_func
};

S_Menu surv_result_menu = {
    { 0, 0, 0, 0 },
    256, 22, 33,                                                // "survival data"
    1, { { 180, 181, 34 } },                                    // "total wins"
    10, { 0 }, NULL,
    0, 0, 0, 0,
    0, 0, { 0 }, { -1 },
    0, 6, 12, 452,                                              // "-  continue"
    main_spr_lst, NULL, NULL, NULL, surv_result_func
};

S_Menu vers_menu = {
    { 0, 0, 180, 0 },
    328, 50, 3,                                                 // "versus"
    0, { { 120, 50, 0 } },
    25, { 0, 1 }, versusCharLst,
    0, 0, 0, 16,
    1, 0, { 136, 137, 138, 139, 140 }, { 1, 3, 4, 5, 6 },       // "health"
    0, 1, 4, 444,                                               // "{left}{right}{up}{down} select {cross} accept {triangle} back"
    vers_spr_lst, bg_spr_lst, draw_vers_menu, NULL, vers_func
};

S_Menu arena_menu = {
    { 0, 0, 180, 0 },
    328, 50, 15,                                                // "section"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 140, 0, 20,
    // The places of g_eArenaType. These texts are the names of the arenas without the bar, from "sentinel invasion" to "random"
    20, 0, { 455, 456, 457, 458, 459, 460, 461, 462, 464 }, { -1, -1, -1, -1, -1, -1, -1, -1 },
    0, 5, 16, 454,                                              // "{left}{right}{up}{down} select {cross} accept {triangle} back"
    arena_spr_lst, bg_spr_lst, draw_arena_menu, NULL, arena_func
};

S_Menu sub_arena_menu = {
    { 0, 0, 180, 0 },
    328, 50, 16,                                                // "section map"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 140, 0, 20,
    1, 0, { 465 }, { 1 },                                       // "construction site"
    0, 20, 19, 454,                                             // "{left}{right}{up}{down} select {cross} accept {triangle} back"
    NULL, bg_spr_lst, NULL, NULL, SubArenaFunc
};

S_Menu opt_menu = {
    { 0, 0, 180, 0 },
    328, 50, 7,                                                 // "options"
    0, { { 320, 80, 30 } },
    0, { 0 }, NULL,
    320, 106, 0, 42,
    // "load and save", "controller", "game options", "audio adjust", "screen adjust", "assets"
    6, 0, { 40, 38, 37, 35, 36, 32 }, { 17, 13, 12, 11, 15, 14 },
    0, 1, 7, 445,                                               // "{up}{down} select {cross} accept {triangle} back"
    option_spr_lst, bg_spr_lst, NULL, NULL, opt_func
};

S_Menu audio_menu = {
    { 0, 0, 160, 0 },
    328, 50, 10,                                                // "audio adjust"
    4, { { 160, 140, 42 }, { 160, 180, 43 }, { 160, 220, 44 }, { 160, 260, 45 } },      // "effect", "music", "movie", "mode"
    0, { 0 }, NULL,
    100, 60, 0, 20,
    1, 0, { 0 }, { 10 },
    0, 10, 8, 446,                                              // "{up}{down} select {left}{right} change {cross} accept  {triangle} back"
    audio_spr_lst, bg_spr_lst, draw_audio_menu, NULL, audio_func
};

S_Menu scr_adj_menu = {
    { 0, 0, 160, 0 },
    328, 50, 11,                                                // "screen adjust"
    0, { { 105, 120, 0 } },
    0, { 0 }, NULL,
    120, 60, 0, 20,
    1, 0, { -1 }, { 10 },
    0, 10, 9, 448,                                              // "{left}{right}{up}{down} move {cross} accept {triangle} back"
    scr_adj_lst, bg_spr_lst, NULL, NULL, screen_func
};

S_Menu ccfg_menu = {
    { 0, 0, 160, 0 },
    328, 50, 13,                                                // "controller"
    0, { { 105, 120, 0 } },
    0, { 0 }, NULL,
    75, 280, 0, 16,
    3, 0, { 89, 90, 91 }, { -1, -1, -1 },                       // "current set", "edit", "vibration"
    0, 10, 10, 446,                                             // "{up}{down} select {left}{right} change {cross} accept  {triangle} back"
    ccfg_spr_lst, bg_spr_lst, draw_ccfg_menu, NULL, ccfg_func
};

S_Menu game_option_menu = {
    { 0, 0, 160, 0 },
    320, 50, 12,                                                // "game options"
    2, { { 170, 135, 164 }, { 170, 190, 165 } },                // "single player option", "two player options"
    0, { 0 }, NULL,
    170, 160, 0, 24,
    3, 0, { 51, 140, 139 }, { -1, -1, -1 },                     // "difficulty", "rounds", "roundtime"
    0, 10, 14, 449,                                             // "{left}{right}{up}{down} select {cross} accept {triangle} back"
    game_option_spr_lst, bg_spr_lst, draw_game_option_menu, NULL, game_option_func
};

S_Menu key_setting_menu = {
    { 0, 0, 0, 0 },
    256, 20, 0,                                                 // "main"
    0, { { 0 } },
    0, { 0 }, NULL,
    100, 100, 0, 12,
    // "punch1", "punch2", "kick1", "kick2", "throw", "counter", "meter trans", "8-way walk"
    8, 0, { 93, 94, 96, 97, 95, 98, 99, 100 }, { -1 },
    0, 10, 10, 0,
    main_spr_lst, NULL, NULL, NULL, NULL
};

S_Menu mc_menu = {
    { 0, 0, 160, 0 },
    328, 50, 8,                                                 // "load and save"
    0, { { 0 } },
    0, { 0 }, NULL,
    320, 122, 0, 42,
    2, 0, { 57, 58 }, { -1, -1 },                               // "load data", "save data"
    0, 10, 13, 445,                                             // "{up}{down} select {cross} accept {triangle} back"
    mem_spr_lst, bg_spr_lst, NULL, NULL, mc_func
};

// The lines are g_Assets
S_Menu assets_menu = {
    { 0, 0, 180, 0 },
    328, 50, 19,                                                // "assets"
    0, { { 0 } },
    0, { 0 }, NULL,
    320, 106, 0, 20,
    128, 0, { 0 }, { 0 },
    0, 10, 20, 445,                                             // "{up}{down} select {cross} accept {triangle} back"
    &option_spr_lst[18], bg_spr_lst, func_001D5F10, NULL, func_001DDFD0
};    // our name

S_Menu records_menu = {
    { 0, 0, 0, 0 },
    320, 80, 14,                                                // "records"
    0, { { 500, 40, 50 } },
    0, { 0 }, NULL,
    320, 140, 0, 20,
    0, 0, { 0, 0, 0 }, { -1, 0, 0 },
    0, 10, 11, 447,                                             // "{left}{right} next page {triangle} back"
    main_spr_lst, NULL, NULL, NULL, records_func
};

S_Menu Fmv_test_menu = {
    { 0, 0, 0, 0 },
    320, 80, 14,                                                // "records"
    0, { { 500, 40, 50 } },
    0, { 0 }, NULL,
    320, 140, 0, 20,
    0, 0, { 0, 0, 0 }, { -1, 0, 0 },
    0, 10, 11, 447,                                             // "{left}{right} next page {triangle} back"
    main_spr_lst, NULL, NULL, NULL, records_func
};

// The menu that each action opens. FEMenu_LookupAction takes the first entry with the number, so the second one with 15 isn't reached
static struct {
    int action_id;
    void *action;
} action_map[21] = {
    { 1, &main_menu },
    { 7, &acad_menu },
    { 3, &stor_menu },
    { 4, &arcade_menu },
    { 5, &vers_menu },
    { 6, &surv_menu },
    { 10, &opt_menu },
    { 23, &mc_menu },
    { 11, &audio_menu },
    { 15, &scr_adj_menu },
    { 12, &game_option_menu },
    { 13, &ccfg_menu },
    { 14, &assets_menu },
    { 15, &opt_menu },
    { 17, &mc_menu },
    { 22, &opt_menu },
    { 18, &main_menu },
    { 24, &arcade_option_menu },
    { 20, &arena_menu },
    { 21, &sub_arena_menu },
    { 0, NULL }
};

int selected[2];                    // for each pad: 2 when its player takes part, -1 when not

/*
================
menu_init

Gets a menu ready to be opened: its sprites (with 50 pictures a second they have tables of their own), the pictures of the chosen fighters, and what
single menus need (the bars of the volumes, the picture of the arena, copies of the settings that the triangle button gives back). show_asset_menu
shows nothing itself: it lets frontend play the film
================
*/
void menu_init(S_Menu *pmm)
{
    int i;

    if (pmm == &show_asset_menu)
    {
        G_str_play_f = 1;
        pmm->sel = assets_menu.sel;
        return;
    }

    ResetDialog();

    InitGS_Objects();

    if (pmm->pBgSprLst)
    {
        if (G_Pal_Flag)
        {
            if (pmm->pBgSprLst)
            {
                pmm->pBgSprLst = pal_bg_spr_lst;
            }
        }
        else
        {
            if (pmm->pBgSprLst)
            {
                pmm->pBgSprLst = bg_spr_lst;
            }
        }

        SetupGS_Objects(pmm->pBgSprLst);
    }

    if (pmm->pMenuSprLst)
    {
        if (G_Pal_Flag)
        {
            if (pmm == &title_menu)
            {
                pmm->pMenuSprLst = pal_title_spr_lst;
            }

            if (pmm == &main_menu)
            {
                pmm->pMenuSprLst = pal_main_spr_lst;
            }

            if (pmm == &stor_menu)
            {
                pmm->pMenuSprLst = pal_stor_spr_lst;
            }

            if (pmm == &vers_menu || pmm == &arcade_menu || pmm == &surv_menu || pmm == &acad_menu)
            {
                pmm->pMenuSprLst = pal_vers_spr_lst;
            }

            if (pmm == &arena_menu)
            {
                pmm->pMenuSprLst = pal_arena_spr_lst;
            }
        }
        else
        {
            if (pmm == &title_menu)
            {
                pmm->pMenuSprLst = title_spr_lst;
            }

            if (pmm == &main_menu)
            {
                pmm->pMenuSprLst = main_spr_lst;
            }

            if (pmm == &stor_menu)
            {
                pmm->pMenuSprLst = stor_spr_lst;
            }

            if (pmm == &vers_menu || pmm == &arcade_menu || pmm == &surv_menu || pmm == &acad_menu)
            {
                pmm->pMenuSprLst = vers_spr_lst;
            }

            if (pmm == &arena_menu)
            {
                pmm->pMenuSprLst = arena_spr_lst;
            }
        }

        SetupGS_Objects(pmm->pMenuSprLst);
    }

    InitCharInfo(pmm);

    if (pmm == &acad_menu)
    {
        g_bPracticeArena = 0;
    }

    if (pmm == &audio_menu)
    {
        int max_sel;
        int vol;

        max_sel = g_sAudioSettingInfo.iMaxSel;

        for (i = 0; i < max_sel - 1; i++)
        {
            vol = g_sAudioSettingInfo.iSoundVol[i];
            UpdateVolMeter(pmm, i, vol);

            g_sAudioSettingInfo.iBackupVol[i] = vol;
        }
    }

    if (pmm == &arena_menu)
    {
        MoveArenaSelectFrame(pmm, 0);
        setGameArena(pmm, pmm->sel);
        setBigArenaTex(pmm);
    }

    if (pmm == &ccfg_menu)
    {
        for (i = 0; i < 2; i++)
        {
            g_sCtrlConfig.bCfgEnble_f[i] = 1;

            g_sCtrlConfig.iCtrlCfgSel[i] = 0;
            g_sCtrlConfig.iBkpCfgSet[i] = g_sCtrlConfig.iCurrCfgSet[i];
            g_sCtrlConfig.iBkpVibration[i] = g_sCtrlConfig.iVibration[i];
        }
    }

    if (pmm == &stor_menu)
    {
        pmm->sel = 0;
    }

    if (pmm->init)
    {
        pmm->init(pmm);
    }

    for (i = 0; i < 2; i++)
    {
        G_start[i] = 0;
        G_ready[i] = 0;
        g_bSelectOpp = 0;
        g_sVersOptionInfo.iActiveOptionMenu_f[i] = 0;
    }

    if (pmm->char_count)
    {
        for (i = 0; i < 2; i++)
        {
            // Only the fighters of the players who take part are shown
            if (selected[i] == -1)
            {
                HideCharSelectFrame(pmm, i);
                func_001D1D18(pmm, i);
            }

            if (selected[i] == 2)
            {
                if (feIsCharLocked(pmm->char_sel[i]) == 2)
                {
                    func_001D1D18(pmm, i);
                }

                MoveCharSelectFrame(pmm, i);
            }
        }
    }

    if (curr_menu == &title_menu)
    {
        DisableAllTexChannels();
    }

    // The time without a button until the demo begins counts from here
    func_00114528();
}

/*
================
InitCharInfo

Shows the picture of the chosen fighter for each player who takes part in a menu with fighters, and forgets the costumes and the wins in survival. In
any other menu the two models are hidden
================
*/
void InitCharInfo(S_Menu *pmm)
{
    int i;
    GS_Object_Type *object_p;
    G_Object_Type *model_object_p;

    if (pmm->char_count)
    {
        for (i = 0; i < NUM_CHARACTERS; i++)
        {
            gsCharInfo[i].outfit = 0;
            survival_wins_now[i] = 0;
        }

        for (i = 0; i < 2; i++)
        {
            charOutfit[i] = 0;
        }

        for (i = 0; i < 2; i++)
        {
            if (!pmm->psCharInfo)
            {
                break;
            }

            if (selected[i] == 2)
            {
                ResetDefaultCharSels(pmm);
                feSetupCharInfo(pmm->psCharInfo, pmm->char_sel[i], i);
            }
            else
            {
                object_p = feSprites[pmm->pMenuSprLst[i].gs_object_id];

                if (!object_p)
                {
                    printf("NULL Gs_Object Pointer!\n");
                    PX_ASSERT(object_p != NULL, 2394);
                }

                HideGsObject(object_p);
            }

            if (pmm->pMenuSprLst)
            {
                object_p = feSprites[pmm->pMenuSprLst[i + 2].gs_object_id];     // the sign "P1" or "P2"

                object_p->hidden_f = 1;

                if (selected[i] == 2)
                {
                    object_p->hidden_f = 0;
                }

                SetCharInfo(pmm, i);
            }
        }
    }
    else
    {
        model_object_p = &G_Objects[1];

        for (int i = 0; i < 2; i++)
        {
            model_object_p->hidden_f = 1;
            model_object_p++;
        }
    }
}

/*
================
title_func

Waits for start, on either pad. Then it opens the main menu, and the pads aren't listened to for half a second. After 75 seconds without a player the
demo begins
================
*/
void title_func(S_Menu *pmm)
{
    int i;
    int act;
    void *pAction;
    const long demo_delay = 75;     // our name
    int demo_f;                     // our name; never read

    demo_f = func_001145C0(2, demo_delay);

    for (i = 0; i < 2; i++)
    {
        selected[i] = -1;

        if (IsJoypadDisconnected(i))
        {
            continue;
        }

        if (IsButtonSelectPressed(i))
        {
            ClearJoypadBuf(i);
        }

        if (IsButtonStartPressed(i))
        {
            ClearJoypadBuf(i);

            act = pmm->menu_act[pmm->sel];

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(0, 16, 0);

                g_iDelayTime = 30;
                break;
            }
            else
            {
                PlayFrontEndSound(3, 16, 0);
                return;
            }
        }
    }

    return;
}

/*
================
menu_func

Works the menu that is open. A menu with a function of its own is left to that; the rest is for the main menu: up and down move, cross or start
chooses. The player whose pad has chosen takes part, in versus both do, for which there have to be two pads. After 30 seconds without a button the
demo begins
================
*/
void menu_func(S_Menu *pmm)
{
    long i;
    long j = 0;
    long k;
    int act;
    void *pAction;
    int demo_f;                         // our name
    static int quit_menu = 0;
    static long demo_delay = 30;        // our name

    if (pmm == &main_menu)
    {
        demo_f = func_001145C0(3, demo_delay);

        if (demo_f)
        {
            return;
        }

        if (GetJoypadNum() < 2)
        {
            if (pmm->sel == 2)    // versus
            {
                G_lit_help_info_f = 1;
                G_err_msg_id = 490;     // "need two controllers"
            }

            pmm->menu_act[2] = -1;
        }
        else
        {
            pmm->menu_act[2] = 5;       // vers_menu
        }
    }

    // Nothing sets quit_menu any more. guess: the change of the menu waited here until the old one had faded out
    if (G_fade_out_f == 0 && quit_menu)
    {
        quit_menu = 0;
        act = pmm->menu_act[pmm->sel];

        if (act < 20)
        {
            for (j = 0; action_map[j].action_id; j++)
            {
                if (action_map[j].action_id == act)
                {
                    curr_menu = (S_Menu *) action_map[j].action;
                    break;
                }
            }
        }

        return;
    }

    if (pmm->pFunc)
    {
        pmm->pFunc(pmm);
        return;
    }

    for (i = 0;; i++)
    {
        if (i >= 2 || quit_menu)
        {
            break;
        }

        if (IsJoypadDisconnected(i))
        {
            continue;
        }

        selected[i] = -1;

        if (IsButtonUpPressed(i))
        {
            ClearAllJoypadBuf();
            PlayFrontEndSound(2, 16, 0);
            j = pmm->sel;
            j = j == 0 ? pmm->count - 1 : j - 1;

            pmm->sel = j;
        }

        if (IsButtonDownPressed(i))
        {
            ClearAllJoypadBuf();
            PlayFrontEndSound(2, 16, 0);
            j = pmm->sel;
            j = j != pmm->count - 1 ? j + 1 : 0;

            pmm->sel = j;
        }

        if (IsButtonCrossPressed(i) || IsButtonStartPressed(i))
        {
            ClearJoypadBuf(i);

            act = pmm->menu_act[pmm->sel];

            if (act == 18)    // the credits
            {
                PlayFrontEndSound(0, 16, 0);
                G_str_play_f = 1;
                return;
            }

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(0, 16, 0);
            }
            else
            {
                PlayFrontEndSound(3, 16, 0);
                return;
            }

            selected[i] = 2;

            if (curr_menu == &vers_menu)
            {
                for (k = 0; k < GetJoypadNum(); k++)
                {
                    selected[k] = 2;
                }
            }

            if (curr_menu == &stor_menu)
            {
                g_bStartStory = 1;
                selected[i] = 2;
            }

            break;
        }

        if (func_001387E8(i) && pmm->back)
        {
            act = pmm->back;

            ClearJoypadBuf(i);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 63, 0);
            }

            selected[i] = -1;
        }
    }
}

/*
================
sub_menu_func

Works a menu that opens beside a line of the main menu: left and right move in it, up and down in the main menu. Only acad_mode_menu had this, and
nothing opens it any more
================
*/
void sub_menu_func(S_Menu *pmm)
{
    int i;
    int j;
    int k;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearAllJoypadBuf();

            i = main_menu.sel;
            i = i == 0 ? main_menu.count - 1 : i - 1;
            main_menu.sel = i;

            pmm->sel = 0;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonDownPressed(j))
        {
            ClearAllJoypadBuf();

            i = main_menu.sel;
            i = i != main_menu.count - 1 ? i + 1 : 0;
            main_menu.sel = i;

            pmm->sel = 0;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonLeftPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;
            i = i == 0 ? pmm->count - 1 : i - 1;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonRightPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;
            i = i != pmm->count - 1 ? i + 1 : 0;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonCrossPressed(j) || IsButtonStartPressed(j))
        {
            int act;

            ClearJoypadBuf(j);

            act = pmm->menu_act[pmm->sel];

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(0, 16, 0);
            }
            else
            {
                return;
            }

            selected[j] = 2;

            if (curr_menu == &vers_menu)
            {
                for (k = 0; k < GetJoypadNum(); k++)
                {
                    selected[k] = 2;
                }
            }

            break;
        }
    }
}

/*
================
stor_func

Works the story menu: up and down choose between playing the story and returning to the main menu, cross accepts the chosen line, and triangle
goes back
================
*/
void stor_func(S_Menu *pmm)
{
    int i;
    int j = 0;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (selected[j] != 2)
        {
            continue;
        }
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearAllJoypadBuf();

            i = pmm->sel;
            i = i == 0 ? pmm->count - 1 : i - 1;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonDownPressed(j))
        {
            ClearAllJoypadBuf();

            i = pmm->sel;
            i = i != pmm->count - 1 ? i + 1 : 0;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (func_001387E8(j) && pmm->back)
        {
            int act;

            act = pmm->back;

            ClearJoypadBuf(j);
            PlayFrontEndSound(1, 16, 0);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
            }

            return;
        }

        if (IsButtonCrossPressed(j))
        {
            PlayFrontEndSound(0, 16, 0);
            ClearJoypadBuf(j);

            if (pmm->sel == 1)
            {
                int act;

                act = pmm->back;
                pAction = FEMenu_LookupAction(act);
                if (pAction)
                {
                    curr_menu = (S_Menu *) pAction;
                }

                return;
            }
            else
            {
                InitStoryProgression();

                g_StoryProgression.bAI_Off = false;

                setStoryCharParam();

                setGameMode(GAME_MODE_STORY);

                in_frontend_f = 0;
            }
        }
    }
}

/*
================
arcade_func

Lets the player choose a fighter and then the costume, and begins the match. A second player who presses start joins, and the versus menu opens.
Triangle goes back
================
*/
void arcade_func(S_Menu *pmm)
{
    int j = 0;
    int sel;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            if (selected[j] == 2)
            {
                func_001E44C8(j == 0 ? 1 : 2);
            }

            continue;
        }

        if (selected[j] != 2)
        {
            if (IsButtonStartPressed(j))
            {
                int act;

                act = 5;    // vers_menu

                ClearJoypadBuf(j);

                selected[j] = 2;

                pAction = FEMenu_LookupAction(act);
                if (pAction)
                {
                    curr_menu = (S_Menu *) pAction;
                    PlayFrontEndSound(1, 16, 0);
                    break;
                }
            }

            continue;
        }

        // The random choice, until it has stopped
        if (func_001E49D0(j))
        {
            func_001E4D58(pmm, j);

            if (func_001E4A48(j))
            {
                PlayFrontEndSound(0, 16, 0);
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                HideCharSelectFrame(pmm, j);
                func_001E2418(pmm, j);
                setGameCharParam(pmm, j);
            }

            continue;
        }

        if (g_sVersOptionInfo.iActiveOptionMenu_f[j])
        {
            func_001E2B48(pmm, j);

            if (g_bOutfitChosen[j])
            {
                in_frontend_f = 0;
            }

            continue;
        }

        navi_character_list(pmm, j);

        if (func_001387E8(j) && pmm->back)
        {
            int act;

            act = pmm->back;

            ClearJoypadBuf(j);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            return;
        }

        if (IsButtonCrossPressed(j))
        {
            int act;            // never read

            ClearJoypadBuf(j);

            sel = pmm->char_sel[j];

            if (sel == 24)
            {
                func_001E4B78(j);
            }
            else if (feIsCharLocked(sel))
            {
                PlayFrontEndSound(3, 16, 0);
                continue;
            }
            else
            {
                HideCharSelectFrame(pmm, j);
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                func_001E2418(pmm, j);
                PlayFrontEndSound(0, 16, 0);
            }

            setGameCharParam(pmm, j);

            setGameMode(GAME_MODE_ARCADE);

            act = pmm->menu_act[0];
        }
    }
}

/*
================
arcade_option_func

Lets the player choose the arcade difficulty and begins the match. Triangle goes back
================
*/
void arcade_option_func(S_Menu *pmm)
{
    int i;
    int j;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearJoypadBuf(j);

            i = g_sGameOption.iGameDifficult;
            i = i ? i - 1 : 2;
            g_sGameOption.iGameDifficult = i;

            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonDownPressed(j))
        {
            ClearJoypadBuf(j);

            i = g_sGameOption.iGameDifficult;
            i = i != 2 ? i + 1 : 0;
            g_sGameOption.iGameDifficult = i;

            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonCrossPressed(j) || IsButtonStartPressed(j))
        {
            ClearJoypadBuf(j);

            params2.game_difficult = g_sGameOption.iGameDifficult;

            in_frontend_f = 0;
            break;
        }

        if (func_001387E8(j) && pmm->back)
        {
            int act;

            act = pmm->back;

            ClearJoypadBuf(j);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            return;
        }
    }
}

/*
================
surv_func

The same for survival, which nobody can join
================
*/
void surv_func(S_Menu *pmm)
{
    int j = 0;
    int sel;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (selected[j] != 2)
        {
            continue;
        }

        if (IsJoypadDisconnected(j))
        {
            if (IsJoypadDisconnected(j) && selected[j] == 2)
            {
                func_001E44C8(j == 0 ? 1 : 2);
            }

            continue;
        }

        if (func_001E49D0(j))
        {
            func_001E4D58(pmm, j);

            if (func_001E4A48(j))
            {
                PlayFrontEndSound(0, 16, 0);
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                HideCharSelectFrame(pmm, j);
                func_001E2418(pmm, j);
                setGameCharParam(pmm, j);
            }

            continue;
        }

        if (g_sVersOptionInfo.iActiveOptionMenu_f[j])
        {
            func_001E2B48(pmm, j);

            if (g_bOutfitChosen[j])
            {
                in_frontend_f = 0;
            }

            continue;
        }

        navi_character_list(pmm, j);

        if (func_001387E8(j) && pmm->back)
        {
            int act;

            act = pmm->back;

            ClearJoypadBuf(j);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            return;
        }

        if (IsButtonCrossPressed(j))
        {
            ClearJoypadBuf(j);

            sel = pmm->char_sel[j];

            if (sel == 24)
            {
                func_001E4B78(j);
            }
            else if (feIsCharLocked(sel))
            {
                PlayFrontEndSound(3, 16, 0);
                continue;
            }
            else
            {
                HideCharSelectFrame(pmm, j);
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                func_001E2418(pmm, j);
                PlayFrontEndSound(0, 16, 0);
            }

            setGameCharParam(pmm, j);

            setGameArena(pmm, 2);   // the cliffs in the savage lands

            setGameMode(GAME_MODE_SURVIVAL);
        }
    }
}

/*
================
surv_result_func
================
*/
void surv_result_func(S_Menu *pmm)
{
}

/*
================
arena_func

Lets both players choose the arena, or leave it to chance, and begins the match when it isn't locked. Triangle goes back to the fighters, in practice
to those of acad_menu
================
*/
void arena_func(S_Menu *pmm)
{
    int j;
    int act;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            if (selected[j] == 2)
            {
                func_001E44C8(j == 0 ? 1 : 2);
            }

            continue;
        }

        if (func_001E4AB8(j))
        {
            func_001E4E58(pmm, j);

            if (func_001E4B18(j))
            {
                PlayFrontEndSound(0, 16, 0);
                in_frontend_f = 0;
                setGameArena(pmm, pmm->sel);
            }

            continue;
        }

        navi_arena_list(pmm, j);

        if (IsButtonCrossPressed(j))
        {
            ClearJoypadBuf(j);

            if (pmm->sel == 19)
            {
                func_001E4C88(j);
            }
            else if (IsArenaLocked(pmm->sel))
            {
                PlayFrontEndSound(3, 16, 0);
            }
            else
            {
                in_frontend_f = 0;

                PlayFrontEndSound(0, 16, 0);

                setGameArena(pmm, pmm->sel);
            }
        }

        if (func_001387E8(j) && pmm->back)
        {
            act = pmm->back;

            if (g_bPracticeArena)
            {
                act = 7;    // acad_menu
                g_bPracticeArena = 0;
            }

            ClearJoypadBuf(j);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            for (int i = 0; i < 2; i++)
            {
                G_ready[i] = 0;
                G_start[i] = 0;
            }

            PlayFrontEndSound(1, 16, 0);

            return;
        }
    }
}

/*
================
SubArenaFunc

Lets the players choose a part of the arena. Nothing opens this menu any more: arena_menu has all parts in one list
================
*/
void SubArenaFunc(S_Menu *pmm)
{
    int j;
    int act = pmm->menu_act[pmm->sel];
    void *pAction;

    if (act == -1)
    {
        G_lit_help_info_f = 1;
        G_err_msg_id = 496;     // "not available in demo"
    }
    else
    {
        G_lit_help_info_f = 0;
    }

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            selected[j] = -1;
            continue;
        }
        else
        {
            selected[j] = 2;
        }

        navi_arena_list(pmm, j);

        if (IsButtonCrossPressed(j) || IsButtonStartPressed(j))
        {
            ClearJoypadBuf(j);

            if (pmm->menu_act[pmm->sel] != -1)
            {
                setGameSubArena(pmm->sel);

                in_frontend_f = 0;
            }

            break;
        }

        if (func_001387E8(j) && pmm->back)
        {
            act = pmm->back;

            ClearJoypadBuf(j);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            for (int i = 0; i < 2; i++)
            {
                G_ready[i] = 0;
                G_start[i] = 0;
            }

            PlayFrontEndSound(1, 16, 0);

            return;
        }
    }
}

/*
================
vers_func

Lets each player choose a fighter and then the health and the costume, and opens the arena menu when both have. Triangle takes the choice back, or
goes back to the main menu
================
*/
void vers_func(S_Menu *pmm)
{
    long i;
    long j;
    int act = pmm->back;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            if (selected[j] == 2)
            {
                func_001E44C8(j == 0 ? 1 : 2);
            }

            // The player went back to the main menu instead of putting the controller in again
            if (g_bNoPadMsgBack)
            {
                for (i = 0; i < 2; i++)
                {
                    if (selected[i] == 2)
                    {
                        selected[i] = -1;
                        G_start[i] = 0;
                        G_ready[i] = 0;
                    }
                }

                pAction = FEMenu_LookupAction(pmm->back);
                if (pAction)
                {
                    curr_menu = (S_Menu *) pAction;
                }

                return;
            }

            continue;
        }
        else
        {
            selected[j] = 2;
        }

        if (func_001E49D0(j))
        {
            func_001E4D58(pmm, j);

            if (func_001E4A48(j))
            {
                PlayFrontEndSound(0, 16, 0);
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                func_001E2418(pmm, j);
                func_001E25F8(pmm, j);
                setGameCharParam(pmm, j);
            }

            continue;
        }

        if (g_sVersOptionInfo.iActiveOptionMenu_f[j])
        {
            HideCharSelectFrame(pmm, j);
            func_001E26A8(pmm, j);
            func_001E2B48(pmm, j);
            continue;
        }

        if (G_start[j] == 0)
        {
            navi_character_list(pmm, j);
        }

        if (G_start[0] == 1 && G_start[1] == 1)
        {
            curr_menu = &arena_menu;

            // Two of the same fighter don't wear the same clothes
            if (params2.param_player_info[0].character_type == params2.param_player_info[1].character_type)
            {
                if (params2.param_player_info[0].subtype == params2.param_player_info[1].subtype)
                {
                    params2.param_player_info[1].subtype = g_OtherOutfit[params2.param_player_info[0].subtype];
                }
            }

            break;
        }

        if (func_001387E8(j) && pmm->back)
        {
            ClearJoypadBuf(j);

            if (G_start[j] == 1)
            {
                PlayFrontEndSound(1, 16, 0);
                MoveCharSelectFrame(pmm, j);
                G_start[j] = 0;
                G_ready[j] = 0;
                continue;
            }

            for (i = 0; i < 2; i++)
            {
                if (selected[i] == 2)
                {
                    selected[i] = -1;
                }
            }

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }
        }

        if (IsButtonCrossPressed(j))
        {
            int sel;

            ClearJoypadBuf(j);

            if (G_start[j] == 1)
            {
                continue;
            }

            sel = pmm->char_sel[j];

            if (sel == 24)
            {
                func_001E4B78(j);
            }
            else if (feIsCharLocked(sel))
            {
                PlayFrontEndSound(3, 16, 0);
                continue;
            }
            else
            {
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                func_001E2418(pmm, j);
                func_001E25F8(pmm, j);
                PlayFrontEndSound(0, 16, 0);
                setGameCharParam(pmm, j);
            }

            setGameMode(GAME_MODE_VERSUS);
        }

        if (selected[j] != 2)
        {
            continue;
        }
    }
}

/*
================
acad_func

Lets the player choose a fighter and a costume for practice, and the opponent after that
================
*/
void acad_func(S_Menu *pmm)
{
    long i;
    long j;
    int act = pmm->back;
    void *pAction;
    int sel;

    if (g_bSelectOpp)
    {
        SelectOpp(pmm);
        return;
    }

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            if (selected[j] == 2)
            {
                func_001E44C8(j == 0 ? 1 : 2);
            }

            continue;
        }

        if (selected[j] != 2)
        {
            continue;
        }

        if (func_001E49D0(j))
        {
            func_001E4D58(pmm, j);

            if (func_001E4A48(j))
            {
                PlayFrontEndSound(0, 16, 0);
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                HideCharSelectFrame(pmm, j);
                func_001E2418(pmm, j);
                setGameCharParam(pmm, j);
            }

            continue;
        }

        if (g_sVersOptionInfo.iActiveOptionMenu_f[j])
        {
            func_001E2B48(pmm, j);

            if (g_bOutfitChosen[j])
            {
                for (i = 0; i < 2; i++)
                {
                    if (selected[i] != 2)
                    {
                        MoveCharSelectFrame(pmm, i);
                        UnHideBigChar(pmm, i);
                        G_start[i] = 1;
                    }
                }

                g_bSelectOpp = 1;
            }

            continue;
        }

        navi_character_list(pmm, j);

        if (IsButtonCrossPressed(j))
        {
            ClearJoypadBuf(j);

            sel = pmm->char_sel[j];

            if (sel == 24)
            {
                func_001E4B78(j);
            }
            else if (feIsCharLocked(sel))
            {
                PlayFrontEndSound(3, 16, 0);
                continue;
            }
            else
            {
                HideCharSelectFrame(pmm, j);
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                func_001E2418(pmm, j);
                PlayFrontEndSound(0, 16, 0);
            }

            setGameCharParam(pmm, j);

            setGameMode(GAME_MODE_PRACTICE);
        }

        if (func_001387E8(j) && pmm->back)
        {
            ClearJoypadBuf(j);

            for (i = 0; i < 2; i++)
            {
                if (selected[i] == 2)
                {
                    selected[i] = -1;
                }
            }

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }
        }
    }
}

/*
================
SelectOpp

Lets the player choose the opponent and its costume with the same pad: what it does counts for the other player's cursor. Then the arena menu opens.
Triangle goes back to the player's own fighter
================
*/
void SelectOpp(S_Menu *pmm)
{
    int iSrcBuf;
    int sel;

    // The pad that has chosen the fighter
    for (int j = 0; j < 2; j++)
    {
        if (selected[j] == 2)
        {
            iSrcBuf = j;
            break;
        }
    }

    for (int j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j) && selected[j] == 2)
        {
            if (selected[j] == 2)
            {
                func_001E44C8(j == 0 ? 1 : 2);
            }

            continue;
        }

        if (selected[j] == 2)
        {
            continue;
        }

        CopyJoypadBuf(iSrcBuf, j);

        if (func_001E49D0(j))
        {
            func_001E4D58(pmm, j);

            if (func_001E4A48(j))
            {
                PlayFrontEndSound(0, 16, 0);
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                HideCharSelectFrame(pmm, j);
                func_001E2418(pmm, j);
                setGameCharParam(pmm, j);
            }

            continue;
        }

        if (g_sVersOptionInfo.iActiveOptionMenu_f[j])
        {
            func_001E2B48(pmm, j);

            if (g_bOutfitChosen[j])
            {
                g_bPracticeArena = 1;

                if (params2.param_player_info[0].character_type == params2.param_player_info[1].character_type
                        && params2.param_player_info[0].subtype == params2.param_player_info[1].subtype)
                {
                    params2.param_player_info[1].subtype = g_OtherOutfit[params2.param_player_info[0].subtype];
                }

                curr_menu = &arena_menu;
            }

            continue;
        }

        navi_character_list(pmm, j);

        if (IsButtonCrossPressed(j))
        {
            ClearJoypadBuf(j);

            sel = pmm->char_sel[j];

            if (sel == 24)
            {
                func_001E4B78(j);
            }
            else if (feIsCharLocked(sel))
            {
                PlayFrontEndSound(3, 16, 0);
                continue;
            }
            else
            {
                HideCharSelectFrame(pmm, j);
                g_sVersOptionInfo.iActiveOptionMenu_f[j] = 1;
                func_001E2418(pmm, j);
                PlayFrontEndSound(0, 16, 0);
            }

            if (!feIsCharLocked(sel))
            {
                G_start[j] = 1;
            }

            setGameCharParam(pmm, j);
        }

        if (func_001387E8(j) && pmm->back)
        {
            ClearJoypadBuf(j);

            g_bSelectOpp = 0;

            HideCharSelectFrame(pmm, j);
            func_001D1D18(pmm, j);

            for (int i = 0; i < 2; i++)     // our name
            {
                G_start[i] = 0;

                if (i != j)
                {
                    MoveCharSelectFrame(pmm, i);
                }
            }

            PlayFrontEndSound(1, 16, 0);
        }
    }
}

/*
================
opt_func

Opens the menu of the chosen line. Triangle goes back
================
*/
void opt_func(S_Menu *pmm)
{
    long i;
    long j = 0;
    int act;
    void *pAction;

    for (i = 0; i < 2; i++)
    {
        selected[i] = -1;

        if (IsJoypadDisconnected(i))
        {
            continue;
        }

        if (IsButtonUpPressed(i))
        {
            ClearJoypadBuf(i);

            PlayFrontEndSound(2, 16, 0);
            j = pmm->sel;
            j = j == 0 ? pmm->count - 1 : j - 1;

            pmm->sel = j;
        }

        if (IsButtonDownPressed(i))
        {
            ClearJoypadBuf(i);

            PlayFrontEndSound(2, 16, 0);
            j = pmm->sel;
            j = j != pmm->count - 1 ? j + 1 : 0;

            pmm->sel = j;
        }

        if (IsButtonCrossPressed(i) || IsButtonStartPressed(i))
        {
            ClearJoypadBuf(i);

            act = pmm->menu_act[pmm->sel];

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(0, 16, 0);
            }
            else
            {
                PlayFrontEndSound(3, 16, 0);
                return;
            }
        }

        if (func_001387E8(i) && pmm->back)
        {
            act = pmm->back;

            ClearJoypadBuf(i);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            selected[i] = -1;
        }
    }
}

/*
================
func_001DDFD0

Works assets_menu, the long list of g_Assets: up and down move, cross plays a film that is unlocked, or shows a message: how the asset can be won, or,
if it isn't a film, that it is in the menus now. While the message is there, cross takes it away. Triangle goes back
================
*/
void func_001DDFD0(S_Menu *pmm)
{
    int i;                          // our name
    int sel;                        // our name
    int act;                        // our name
    void *pAction;                  // our name
    GS_Object_Type *object_p;       // our name

    for (i = 0; i < 2; i++)
    {
        selected[i] = -1;

        if (IsJoypadDisconnected(i))
        {
            continue;
        }

        if (g_bAssetMsg)
        {
            if (IsButtonCrossPressed(i))
            {
                ClearJoypadBuf(i);
                PlayFrontEndSound(0, 16, 0);
                g_bAssetMsg = 0;
            }

            continue;
        }

        if (IsButtonUpPressed(i))
        {
            ClearJoypadBuf(i);
            PlayFrontEndSound(2, 16, 0);

            sel = pmm->sel;
            sel = sel == 0 ? pmm->count - 1 : sel - 1;
            pmm->sel = sel;
        }

        if (IsButtonDownPressed(i))
        {
            ClearJoypadBuf(i);
            PlayFrontEndSound(2, 16, 0);

            sel = pmm->sel;
            sel = sel != pmm->count - 1 ? sel + 1 : 0;
            pmm->sel = sel;
        }

        if (IsButtonCrossPressed(i) || IsButtonStartPressed(i))
        {
            ClearJoypadBuf(i);

            if (!g_Assets[pmm->sel].bLocked)
            {
                PlayFrontEndSound(0, 16, 0);

                if (g_Assets[pmm->sel].type == 0)
                {
                    curr_menu = &show_asset_menu;
                    return;
                }
                else
                {
                    g_bAssetMsg = 1;
                }
            }
            else
            {
                g_bAssetMsg = 1;
                PlayFrontEndSound(3, 16, 0);
                return;
            }
        }

        if (func_001387E8(i) && pmm->back)
        {
            act = pmm->back;

            ClearJoypadBuf(i);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            selected[i] = -1;
        }
    }

    // Two sprites, one for what is unlocked and one for what isn't
    if (!g_Assets[pmm->sel].bLocked)
    {
        object_p = feSprites[pmm->pMenuSprLst[0].gs_object_id];
        object_p->hidden_f = 0;
        pmm->pMenuSprLst[0].hidden_f = 0;

        object_p = feSprites[pmm->pMenuSprLst[1].gs_object_id];
        object_p->hidden_f = 1;
        pmm->pMenuSprLst[1].hidden_f = 1;
    }
    else
    {
        object_p = feSprites[pmm->pMenuSprLst[0].gs_object_id];
        object_p->hidden_f = 1;
        pmm->pMenuSprLst[0].hidden_f = 1;

        object_p = feSprites[pmm->pMenuSprLst[1].gs_object_id];
        object_p->hidden_f = 0;
        pmm->pMenuSprLst[1].hidden_f = 0;
    }
}

/*
================
func_001DE498

Works show_asset_menu: goes back to assets_menu when frontend has played the film
================
*/
void func_001DE498(S_Menu *pmm)
{
    if (!G_str_play_f)
    {
        curr_menu = &assets_menu;
        gClearBackgroundEachFrame = 1;
    }
}

/*
================
ProcessAudioSetting

Changes the chosen line of the audio menu with left and right: a volume by 5, or the kind of sound to the next one. A volume is heard at once
================
*/
void ProcessAudioSetting(S_Menu *pmm, sAudioSetting *pAudioSettingInfo, int PadNum)
{
    int vol;
    int snd_type;
    int max_type;
    int curr_sel = pAudioSettingInfo->iCurrSetting;
    int max_vol = pAudioSettingInfo->iMaxVol;

    if (IsButtonLeftPressed(PadNum))
    {
        ClearJoypadBuf(PadNum);

        if (curr_sel < 3)    // effect, music or movie
        {
            vol = pAudioSettingInfo->iSoundVol[curr_sel];
            vol = vol ? vol - 5 : 0;

            pAudioSettingInfo->iSoundVol[curr_sel] = vol;

            UpdateVolMeter(pmm, curr_sel, vol);

            PlayFrontEndSound(2, 16, (short) curr_sel);
        }
        else
        {
            snd_type = pAudioSettingInfo->iSoundType;
            max_type = pAudioSettingInfo->iMaxSoundType;

            snd_type = snd_type == 0 ? max_type - 1 : --snd_type;

            pAudioSettingInfo->iSoundType = (SOUND_MODE) snd_type;

            PlayFrontEndSound(2, 16, 0);
        }
    }

    if (IsButtonRightPressed(PadNum))
    {
        ClearJoypadBuf(PadNum);

        if (curr_sel < 3)    // effect, music or movie
        {
            vol = pAudioSettingInfo->iSoundVol[curr_sel];
            vol = vol != max_vol ? vol + 5 : max_vol;

            pAudioSettingInfo->iSoundVol[curr_sel] = vol;

            UpdateVolMeter(pmm, curr_sel, vol);

            PlayFrontEndSound(2, 16, (short) curr_sel);
        }
        else
        {
            snd_type = pAudioSettingInfo->iSoundType;
            max_type = pAudioSettingInfo->iMaxSoundType;

            snd_type = snd_type != max_type - 1 ? ++snd_type : 0;

            pAudioSettingInfo->iSoundType = (SOUND_MODE) snd_type;

            PlayFrontEndSound(2, 16, 0);
        }
    }
}

/*
================
audio_func

Works the audio menu. Cross keeps the changes, triangle takes them back
================
*/
void audio_func(S_Menu *pmm)
{
    void *pAction;
    int j;
    int act;
    int curr_sel = g_sAudioSettingInfo.iCurrSetting;
    int max_sel = g_sAudioSettingInfo.iMaxSel;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearJoypadBuf(j);

            curr_sel = curr_sel == 0 ? max_sel - 1 : --curr_sel;
            g_sAudioSettingInfo.iCurrSetting = curr_sel;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonDownPressed(j))
        {
            ClearJoypadBuf(j);

            curr_sel = curr_sel != max_sel - 1 ? ++curr_sel : 0;
            g_sAudioSettingInfo.iCurrSetting = curr_sel;

            PlayFrontEndSound(2, 16, 0);
        }

        ProcessAudioSetting(pmm, &g_sAudioSettingInfo, j);

        if (IsButtonCrossPressed(j) || IsButtonStartPressed(j))
        {
            ClearJoypadBuf(j);

            act = pmm->menu_act[pmm->sel];

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                setGameAudioVol();
                params2.audio_mode = g_sAudioSettingInfo.iSoundType;
            }
            else
            {
                return;
            }

            PlayFrontEndSound(0, 16, 0);
        }

        if (func_001387E8(j) && pmm->back)
        {
            int scr;
            int max_sel;
            int vol;

            scr = pmm->back;

            ClearJoypadBuf(j);

            pAction = FEMenu_LookupAction(scr);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            selected[j] = -1;

            max_sel = g_sAudioSettingInfo.iMaxSel;

            for (int k = 0; k < max_sel; k++)
            {
                vol = g_sAudioSettingInfo.iBackupVol[k];
                g_sAudioSettingInfo.iSoundVol[k] = vol;
                g_sAudioSettingInfo.iSoundType = params2.audio_mode;
            }
        }
    }
}

/*
================
mc_func

Works the memory card menu. While something is being loaded or saved, mc_process does the rest
================
*/
void mc_func(S_Menu *pmm)
{
    int i;
    int j;
    static int pad = 0;
    char msg[60];
    static int enter_mc_process_f = 0;
    static int delay_time = 0;
    GS_Object_Type *object_p;       // our name

    DisableDrawMcMsg();

    // Loading
    if (mc_op_f && pmm->sel == 0)
    {
        if (delay_time)
        {
            delay_time--;
            setupWarningMsg(msg);
        }
        else
        {
            mc_process(pmm, pad);
        }

        return;
    }

    // Saving, once the player has confirmed it
    if (mc_op_f && pmm->sel == 1)
    {
        if (enter_mc_process_f == 0)
        {
            G_err_msg_id = 494;     // "{left}{right} select {cross} accept"
            G_lit_help_info_f = 1;

            enter_mc_process_f = save_confirm(pmm, pad);

            if (enter_mc_process_f)
            {
                G_lit_help_info_f = 0;
                setupWarningMsg(msg);
            }
        }
        else
        {
            mc_process(pmm, pad);
        }

        return;
    }

    func_001BB058(0, 0);

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;

            i = i == 0 ? pmm->count - 1 : i - 1;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonDownPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;

            i = i != pmm->count - 1 ? i + 1 : 0;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonCrossPressed(j))
        {
            ClearJoypadBuf(j);

            pad = j;

            enter_mc_process_f = 0;

            if (pmm->sel == 0)
            {
                MC_InitiateLoad(0, cbLoad, NULL);

                delay_time = 1;
                g_bNoUnlockDlg = 1;
            }

            if (pmm->sel == 1)
            {
                printf("enter flag = %d", enter_mc_process_f);
            }

            mc_op_f = 1;
            mc_op_count = 1;
            g_bNoSoftReset = 1;
            PlayFrontEndSound(0, 16, 0);
        }

        if (func_001387E8(j) && pmm->back)
        {
            int scr;

            scr = pmm->back;

            ClearJoypadBuf(j);

            for (i = 0; action_map[i].action_id; i++)
            {
                if (action_map[i].action_id == scr)
                {
                    PlayFrontEndSound(1, 16, 0);
                    curr_menu = (S_Menu *) action_map[i].action;
                }
            }
        }
    }

    // Two sprites at the same place, one for each line
    if (pmm->sel)
    {
        object_p = feSprites[pmm->pMenuSprLst[2].gs_object_id];
        object_p->hidden_f = 1;

        object_p = feSprites[pmm->pMenuSprLst[3].gs_object_id];
        object_p->hidden_f = 0;
    }
    else
    {
        object_p = feSprites[pmm->pMenuSprLst[2].gs_object_id];
        object_p->hidden_f = 0;

        object_p = feSprites[pmm->pMenuSprLst[3].gs_object_id];
        object_p->hidden_f = 1;
    }
}

/*
================
records_func

Turns the pages of the records with left and right. Triangle goes back
================
*/
void records_func(S_Menu *pmm)
{
    int i;
    int j;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (IsButtonLeftPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;

            i = i == 0 ? pmm->count - 1 : i - 1;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonRightPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;

            i = i != pmm->count - 1 ? i + 1 : 0;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (func_001387E8(j) && pmm->back)
        {
            int scr;

            scr = pmm->back;

            ClearJoypadBuf(j);

            for (i = 0; action_map[i].action_id; i++)
            {
                if (action_map[i].action_id == scr)
                {
                    PlayFrontEndSound(1, 16, 0);
                    curr_menu = (S_Menu *) action_map[i].action;
                }
            }
        }
    }
}

/*
================
screen_func

Moves the picture on the screen. Cross keeps the place, triangle takes the old one back
================
*/
void screen_func(S_Menu *pmm)
{
    int i;
    int j;
    int act;
    static int fe_adjust_f = 0;
    static int Min_y = -16;
    static int Max_y = 16;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearJoypadBuf(j);

            fe_screen.y -= 2;

            if (fe_screen.y < Min_y)
            {
                fe_screen.y = Min_y;
                PlayFrontEndSound(3, 16, 0);
            }
            else
            {
                fe_adjust_f = 1;
                PlayFrontEndSound(2, 16, 0);
            }
        }

        if (IsButtonDownPressed(j))
        {
            ClearJoypadBuf(j);

            fe_screen.y += 2;

            if (fe_screen.y > Max_y)
            {
                fe_screen.y = Max_y;
                PlayFrontEndSound(3, 16, 0);
            }
            else
            {
                fe_adjust_f = 1;
                PlayFrontEndSound(2, 16, 0);
            }
        }

        if (IsButtonLeftPressed(j))
        {
            ClearJoypadBuf(j);

            fe_screen.x--;

            if (fe_screen.x < Min_y)
            {
                fe_screen.x = Min_y;
                PlayFrontEndSound(3, 16, 0);
            }
            else
            {
                fe_adjust_f = 1;
                PlayFrontEndSound(2, 16, 0);
            }
        }

        if (IsButtonRightPressed(j))
        {
            ClearJoypadBuf(j);

            fe_screen.x++;

            if (fe_screen.x > 16)
            {
                fe_screen.x = 16;
                PlayFrontEndSound(3, 16, 0);
            }
            else
            {
                fe_adjust_f = 1;
                PlayFrontEndSound(2, 16, 0);
            }
        }

        if (IsButtonCrossPressed(j) || IsButtonStartPressed(j))
        {
            ClearJoypadBuf(j);

            act = pmm->menu_act[pmm->sel];

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
            }
            else
            {
                return;
            }

            PlayFrontEndSound(0, 16, 0);
        }

        if (func_001387E8(j) && pmm->back)
        {
            int scr;

            scr = pmm->back;

            ClearJoypadBuf(j);

            tgtSetScreenPos(screen_backup.x, screen_backup.y);

            fe_screen.x = screen_backup.x;
            fe_screen.y = screen_backup.y;

            params2.screen_x = screen_backup.x;
            params2.screen_y = screen_backup.y;

            fe_adjust_f = 1;

            for (i = 0; action_map[i].action_id; i++)
            {
                if (action_map[i].action_id == scr)
                {
                    PlayFrontEndSound(1, 16, 0);
                    curr_menu = (S_Menu *) action_map[i].action;
                    break;
                }
            }
        }
    }

    if (fe_adjust_f)
    {
        fe_adjust_f = 0;

        tgtSetScreenPos(fe_screen.x, fe_screen.y);

        params2.screen_x = fe_screen.x;
        params2.screen_y = fe_screen.y;
    }
}

/*
================
ccfg_func

Works the controller menu, for both players at the same time. The three lines are the setting of the buttons, "edit", which leaves the pad to
key_setting_func, and the vibration. Cross keeps the changes, triangle takes them back
================
*/
void ccfg_func(S_Menu *pmm)
{
    int i;
    int j;
    int k;
    int act;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (g_sCtrlConfig.bCfgEnble_f[j] == 0)
        {
            continue;
        }

        // The player is setting the buttons
        if (g_sCtrlConfig.bKeySetting[j] == 1)
        {
            key_setting_func(&key_setting_menu, j);
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearJoypadBuf(j);

            i = g_sCtrlConfig.iCtrlCfgSel[j];
            i = i == 0 ? pmm->count - 1 : i - 1;
            g_sCtrlConfig.iCtrlCfgSel[j] = i;

            // A pad that can't vibrate has no third line
            if (g_sCtrlConfig.bVibEnable_f[j] == 0 && g_sCtrlConfig.iCtrlCfgSel[j] == 2)
            {
                g_sCtrlConfig.iCtrlCfgSel[j] = 1;
            }

            if (g_sCtrlConfig.iCtrlCfgSel[j] != 1)
            {
                g_sCtrlConfig.bKeySetting[j] = 0;
            }

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonDownPressed(j))
        {
            ClearJoypadBuf(j);

            i = g_sCtrlConfig.iCtrlCfgSel[j];
            i = i != pmm->count - 1 ? i + 1 : 0;
            g_sCtrlConfig.iCtrlCfgSel[j] = i;

            if (g_sCtrlConfig.bVibEnable_f[j] == 0 && g_sCtrlConfig.iCtrlCfgSel[j] == 2)
            {
                g_sCtrlConfig.iCtrlCfgSel[j] = 0;
            }

            if (g_sCtrlConfig.iCtrlCfgSel[j] != 1)
            {
                g_sCtrlConfig.bKeySetting[j] = 0;
            }

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonLeftPressed(j))
        {
            ClearJoypadBuf(j);

            if (g_sCtrlConfig.iCtrlCfgSel[j] == 2)
            {
                PlayFrontEndSound(2, 16, 0);
                g_sCtrlConfig.iVibration[j] ^= 1;
            }
            else if (g_sCtrlConfig.iCtrlCfgSel[j] == 0)
            {
                i = g_sCtrlConfig.iCurrCfgSet[j];
                i = i ? i - 1 : 4;
                g_sCtrlConfig.iCurrCfgSet[j] = i;
                PlayFrontEndSound(2, 16, 0);
            }
            else
            {
                PlayFrontEndSound(3, 16, 0);
            }
        }

        if (IsButtonRightPressed(j))
        {
            ClearJoypadBuf(j);

            if (g_sCtrlConfig.iCtrlCfgSel[j] == 2)
            {
                PlayFrontEndSound(2, 16, 0);
                g_sCtrlConfig.iVibration[j] ^= 1;
            }
            else if (g_sCtrlConfig.iCtrlCfgSel[j] == 0)
            {
                i = g_sCtrlConfig.iCurrCfgSet[j];
                i = i != 4 ? i + 1 : 0;
                g_sCtrlConfig.iCurrCfgSet[j] = i;
                PlayFrontEndSound(2, 16, 0);
            }
            else
            {
                PlayFrontEndSound(3, 16, 0);
            }
        }

        if (IsButtonCrossPressed(j) || IsButtonStartPressed(j))
        {
            ClearJoypadBuf(j);

            act = pmm->back;

            if (g_sCtrlConfig.iCtrlCfgSel[j] == 1)
            {
                g_sCtrlConfig.bKeySetting[j] = 1;
                init_key_setting_menu(j);

                act = 0;
            }

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;

                g_sCtrlConfig.bKeyConfig_f = 1;

                for (k = 0; k < 2; k++)
                {
                    params2.param_player_info[k].control_conf = g_sCtrlConfig.iCurrCfgSet[k];
                    memcpy(&params2.custom_joypads[k], &custom_joypads[k], sizeof(JOYPADDEF));
                }
            }
            else
            {
                return;
            }

            PlayFrontEndSound(0, 16, 0);
        }

        if (func_001387E8(j) && pmm->back)
        {
            int scr;
            int c;

            scr = pmm->back;

            ClearJoypadBuf(j);

            for (i = 0; action_map[i].action_id; i++)
            {
                if (action_map[i].action_id == scr)
                {
                    for (c = 0; c < 2; c++)
                    {
                        g_sCtrlConfig.iCurrCfgSet[c] = g_sCtrlConfig.iBkpCfgSet[c];
                        g_sCtrlConfig.iVibration[c] = g_sCtrlConfig.iBkpVibration[c];
                    }

                    PlayFrontEndSound(1, 16, 0);
                    curr_menu = (S_Menu *) action_map[i].action;
                    break;
                }
            }
        }
    }
}

/*
================
game_option_func

Works the menu of the game options. Cross keeps the changes in params2, triangle takes the old ones from there
================
*/
void game_option_func(S_Menu *pmm)
{
    int i;
    int j;
    int act;
    void *pAction;

    for (j = 0; j < 2; j++)
    {
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;
            i = i == 0 ? pmm->count - 1 : i - 1;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonDownPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;
            i = i != pmm->count - 1 ? i + 1 : 0;
            pmm->sel = i;

            PlayFrontEndSound(2, 16, 0);
        }

        if (IsButtonLeftPressed(j))
        {
            ClearJoypadBuf(j);

            switch (pmm->sel)
            {
            case 0:     // difficulty
                i = g_sGameOption.iGameDifficult;
                i = i ? i - 1 : 2;
                g_sGameOption.iGameDifficult = i;
                PlayFrontEndSound(2, 16, 0);
                break;
            case 1:     // rounds: 1, 3, 5 and so on
                i = g_sGameOption.iRounds;
                i = i == 1 ? g_sGameOption.iMaxRounds : i - 2;
                PlayFrontEndSound(2, 16, 0);
                g_sGameOption.iRounds = i;
                break;
            case 2:     // roundtime: 30, 60, 99 or 120 seconds
                i = g_sGameOption.iRoundTime;
                i = i == 0 ? g_sGameOption.iMaxRoundTime : --i;
                g_sGameOption.iRoundTime = i;
                PlayFrontEndSound(2, 16, 0);
                break;
            }
        }

        if (IsButtonRightPressed(j))
        {
            ClearJoypadBuf(j);

            switch (pmm->sel)
            {
            case 0:     // difficulty
                i = g_sGameOption.iGameDifficult;
                i = i != 2 ? i + 1 : 0;
                g_sGameOption.iGameDifficult = i;
                PlayFrontEndSound(2, 16, 0);
                break;
            case 1:     // rounds: 1, 3, 5 and so on
                i = g_sGameOption.iRounds;
                i = i != g_sGameOption.iMaxRounds ? i + 2 : 1;
                PlayFrontEndSound(2, 16, 0);
                g_sGameOption.iRounds = i;
                break;
            case 2:     // roundtime: 30, 60, 99 or 120 seconds
                i = g_sGameOption.iRoundTime;
                i = i != g_sGameOption.iMaxRoundTime ? ++i : 0;
                PlayFrontEndSound(2, 16, 0);
                g_sGameOption.iRoundTime = i;
                break;
            }
        }

        if (IsButtonCrossPressed(j) || IsButtonStartPressed(j))
        {
            ClearJoypadBuf(j);

            act = pmm->back;

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;

                PlayFrontEndSound(0, 16, 0);

                params2.game_difficult = g_sGameOption.iGameDifficult;
                params2.number_of_rounds = g_sGameOption.iRounds;

                switch (g_sGameOption.iRoundTime)
                {
                case 0:
                    params2.round_length = 30;
                    break;
                case 1:
                    params2.round_length = 60;
                    break;
                case 2:
                    params2.round_length = 99;
                    break;
                case 3:
                    params2.round_length = 120;
                    break;
                }
            }
            else
            {
                return;
            }
        }

        if (func_001387E8(j) && pmm->back)
        {
            int scr;

            scr = pmm->back;

            ClearJoypadBuf(j);

            for (i = 0; action_map[i].action_id; i++)
            {
                if (action_map[i].action_id == scr)
                {
                    g_sGameOption.iGameDifficult = params2.game_difficult;
                    g_sGameOption.iRounds = params2.number_of_rounds;

                    switch (params2.round_length)
                    {
                    case 30:
                        g_sGameOption.iRoundTime = 0;
                        break;
                    case 60:
                        g_sGameOption.iRoundTime = 1;
                        break;
                    case 99:
                        g_sGameOption.iRoundTime = 2;
                        break;
                    case 120:
                        g_sGameOption.iRoundTime = 3;
                        break;
                    }

                    PlayFrontEndSound(1, 16, 0);
                    curr_menu = (S_Menu *) action_map[i].action;

                    break;
                }
            }
        }
    }
}

/*
================
navi_character_list

Moves the player's cursor through the fighters, which stand in two rows of twelve with the random choice as a third row. Left and right stay in the
row, up and down change it
================
*/
void navi_character_list(S_Menu *pmm, int pad)
{
    int j = pad;
    int k;
    int count = pmm->char_count;
    int sel = pmm->char_sel[j];
    static int last_sel[2] = { 0, 1 };      // our name; never read

    // The row
    if (sel < count / 2)
    {
        k = 0;
    }
    else if (sel > count / 2 - 1 && sel < count - 1)
    {
        k = 1;
    }
    else if (sel == 24)
    {
        k = 2;
    }

    if (IsButtonLeftPressed(j))
    {
        ClearJoypadBuf(j);

        if (k < 2)
        {
            PlayFrontEndSound(2, 16, 0);

            sel -= count / 2 * k;

            sel = sel == 0 ? count / 2 - 1 : sel - 1;

            sel += count / 2 * k;

            pmm->char_sel[j] = sel;

            MoveCharSelectFrame(pmm, j);

            SetCharInfo(pmm, j);

            last_sel[j] = sel;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonRightPressed(j))
    {
        ClearJoypadBuf(j);

        if (k < 2)
        {
            PlayFrontEndSound(2, 16, 0);

            sel -= count / 2 * k;

            sel = sel != count / 2 - 1 ? sel + 1 : 0;

            sel += count / 2 * k;

            pmm->char_sel[j] = sel;

            MoveCharSelectFrame(pmm, j);

            SetCharInfo(pmm, j);

            last_sel[j] = sel;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonUpPressed(j))
    {
        ClearJoypadBuf(j);

        PlayFrontEndSound(2, 16, 0);

        if (k == 0)
        {
            last_sel[j] = sel;
            sel = count - 1;
            pmm->char_sel[j] = sel;
        }
        else if (k == 2)
        {
            sel = count / 2 + 5;
            pmm->char_sel[j] = sel;
        }
        else
        {
            sel = sel - count / 2;
            pmm->char_sel[j] = sel;
        }

        MoveCharSelectFrame(pmm, j);

        SetCharInfo(pmm, j);
    }

    if (IsButtonDownPressed(j))
    {
        ClearJoypadBuf(j);

        PlayFrontEndSound(2, 16, 0);

        if (k == 2)
        {
            sel = 5;
            pmm->char_sel[j] = sel;
        }
        else if (k == 1)
        {
            sel = count - 1;
            pmm->char_sel[j] = sel;
        }
        else
        {
            sel = (count / 2 + sel) % count;
            pmm->char_sel[j] = sel;
        }

        MoveCharSelectFrame(pmm, j);

        SetCharInfo(pmm, j);
    }
}

/*
================
SetCharInfo

Notes the fighter that the player's cursor stands on, and shows the picture: darker while the fighter is locked, and none at all for a secret one
================
*/
void SetCharInfo(S_Menu *pmm, int iPad)
{
    if (!pmm->psCharInfo)
    {
        return;
    }

    if (pmm->char_count)
    {
        feSetupCharInfo(pmm->psCharInfo, pmm->char_sel[iPad], iPad);

        if (pmm->pMenuSprLst)
        {
            GS_Object_Type *object_p;
            int texid;
            int locked;             // our name

            object_p = feSprites[pmm->pMenuSprLst[iPad + 4].gs_object_id];

            locked = feIsCharLocked(pmm->char_sel[iPad]);

            if (locked != 2)
            {
                texid = g_sCurrSelCharInfo[iPad].tim_idx;
                Set_Sprite_Texture(object_p, texid);

                if (locked == 1)
                {
                    object_p->red = 64;
                    object_p->blue = 64;
                    object_p->green = 64;
                }
                else
                {
                    object_p->red = 196;
                    object_p->green = 196;
                    object_p->blue = 196;
                }

                object_p->hidden_f = 0;
            }
            else
            {
                object_p->hidden_f = 1;
            }
        }
    }
}

/*
================
navi_arena_list

Moves the cursor through the arenas: ten in the first row, nine in the second, and the random choice below them. Updates the chosen arena and its
picture
================
*/
void navi_arena_list(S_Menu *pmm, int pad)
{
    int j = pad;
    int sel;
    int old_sel;    // never read
    int count;      // never read

    count = pmm->count;
    sel = pmm->sel;
    old_sel = sel;

    if (IsButtonLeftPressed(j))
    {
        ClearJoypadBuf(j);

        if (pmm->sel < 19)
        {
            PlayFrontEndSound(2, 16, 0);

            if (sel < 10)
            {
                sel = sel ? sel - 1 : 9;
            }
            else
            {
                sel = sel != 10 ? sel - 1 : 18;
            }

            pmm->sel = sel;

            MoveArenaSelectFrame(pmm, 0);
            setGameArena(pmm, pmm->sel);
            setBigArenaTex(pmm);
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonRightPressed(j))
    {
        ClearJoypadBuf(j);

        if (pmm->sel < 19)
        {
            PlayFrontEndSound(2, 16, 0);

            if (sel < 10)
            {
                sel = sel != 9 ? sel + 1 : 0;
            }
            else
            {
                sel = sel != 18 ? sel + 1 : 10;
            }

            pmm->sel = sel;

            MoveArenaSelectFrame(pmm, 0);
            setGameArena(pmm, pmm->sel);
            setBigArenaTex(pmm);
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonUpPressed(j))
    {
        ClearJoypadBuf(j);

        if (pmm->count >= 2U)
        {
            PlayFrontEndSound(2, 16, 0);

            if (sel >= 10 && sel < 19)
            {
                sel -= 10;
            }
            else if (sel < 10)
            {
                sel = 19;
            }
            else
            {
                sel = 14;
            }

            pmm->sel = sel;

            MoveArenaSelectFrame(pmm, 0);
        }

        setGameArena(pmm, pmm->sel);
        setBigArenaTex(pmm);
    }

    if (IsButtonDownPressed(j))
    {
        ClearJoypadBuf(j);

        if (pmm->count >= 2U)
        {
            PlayFrontEndSound(2, 16, 0);

            if (sel >= 10 && sel < 19)
            {
                sel = 19;
            }
            else if (sel < 10)
            {
                sel += 10;

                if (sel >= 19)
                {
                    sel = 18;
                }
            }
            else
            {
                sel = 4;
            }

            pmm->sel = sel;

            MoveArenaSelectFrame(pmm, 0);
        }

        setGameArena(pmm, pmm->sel);
        setBigArenaTex(pmm);
    }
}

/*
================
setArenaTexture

Only fetches the first two sprites of the menu, one after the other, and does nothing with them. Nothing calls it
================
*/
void setArenaTexture(S_Menu *pmm)
{
    GS_Object_Type *object_p;    // never read

    if (pmm->count)
    {
        if (pmm->pMenuSprLst)
        {
            object_p = feSprites[pmm->pMenuSprLst->gs_object_id];

            object_p = feSprites[pmm->pMenuSprLst[1].gs_object_id];
        }
    }
}

/*
================
init_key_setting_menu

Forgets the buttons that a player has set, and changes to the player's own setting
================
*/
void init_key_setting_menu(int pad)
{
    int i;

    g_sCtrlConfig.iKeySettingSel[pad] = 0;

    g_sCtrlConfig.iCurrCfgSet[pad] = 4;

    for (i = 0; i < 9; i++)
    {
        g_sCtrlConfig.iKeyUsed[pad][i] = 0;
    }

    for (i = 0; i < 8; i++)
    {
        g_sCtrlConfig.iKeyDef[pad][i] = 0;
    }
}

/*
================
key_setting_func

Lets a player give the eight actions their buttons, one after the other. A button that is taken already doesn't count again
================
*/
void key_setting_func(S_Menu *pmm, int pad)
{
    if (IsJoypadDisconnected(pad))
    {
        return;
    }

    // All eight are set. A cross takes them, and so does a second without a button
    if (g_sCtrlConfig.iKeySettingSel[pad] >= 8)
    {
        key_count++;

        if (key_count < 60 && !IsButtonCrossPressed(pad))
        {
            if (IsButtonPressed(pad))
            {
                PlayFrontEndSound(3, 16, 0);
                ClearJoypadBuf(pad);
            }

            return;
        }

        if (g_sCtrlConfig.bKeySetting[pad] == 1)
        {
            g_sCtrlConfig.bKeySetting[pad] = 0;

            custom_joypads[pad].punch1 = g_sCtrlConfig.iKeyDef[pad][0];
            custom_joypads[pad].punch2 = g_sCtrlConfig.iKeyDef[pad][1];
            custom_joypads[pad].kick1 = g_sCtrlConfig.iKeyDef[pad][2];
            custom_joypads[pad].kick2 = g_sCtrlConfig.iKeyDef[pad][3];
            custom_joypads[pad].b_throw = g_sCtrlConfig.iKeyDef[pad][4];
            custom_joypads[pad].counter = g_sCtrlConfig.iKeyDef[pad][5];
            custom_joypads[pad].meter_transfer = g_sCtrlConfig.iKeyDef[pad][6];
            custom_joypads[pad].eight_way_walk = g_sCtrlConfig.iKeyDef[pad][7];

            memcpy(params2.custom_joypads, custom_joypads, sizeof(params2.custom_joypads));

            ClearJoypadBuf(pad);
            return;
        }
    }

    if (IsButtonSquarePressed(pad))
    {
        ClearJoypadBuf(pad);

        if (g_sCtrlConfig.iKeyUsed[pad][1] == 0)
        {
            PlayFrontEndSound(0, 16, 0);
            g_sCtrlConfig.iKeyUsed[pad][1] = 1;
            g_sCtrlConfig.iKeyDef[pad][g_sCtrlConfig.iKeySettingSel[pad]] = SCE_PADRleft;
            g_sCtrlConfig.iKeySettingSel[pad]++;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonTrianglePressed(pad))
    {
        if (g_sCtrlConfig.iKeySettingSel[pad] < 8)
        {
            ClearJoypadBuf(pad);
        }
        if (g_sCtrlConfig.iKeyUsed[pad][3] == 0)
        {
            PlayFrontEndSound(0, 16, 0);
            g_sCtrlConfig.iKeyUsed[pad][3] = 1;
            g_sCtrlConfig.iKeyDef[pad][g_sCtrlConfig.iKeySettingSel[pad]] = SCE_PADRup;
            g_sCtrlConfig.iKeySettingSel[pad]++;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonCirclePressed(pad))
    {
        ClearJoypadBuf(pad);

        if (g_sCtrlConfig.iKeyUsed[pad][2] == 0)
        {
            PlayFrontEndSound(0, 16, 0);
            g_sCtrlConfig.iKeyUsed[pad][2] = 1;
            g_sCtrlConfig.iKeyDef[pad][g_sCtrlConfig.iKeySettingSel[pad]] = SCE_PADRright;
            g_sCtrlConfig.iKeySettingSel[pad]++;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonCrossPressed(pad))
    {
        ClearJoypadBuf(pad);

        if (g_sCtrlConfig.iKeyUsed[pad][4] == 0)
        {
            PlayFrontEndSound(0, 16, 0);
            g_sCtrlConfig.iKeyUsed[pad][4] = 1;
            g_sCtrlConfig.iKeyDef[pad][g_sCtrlConfig.iKeySettingSel[pad]] = SCE_PADRdown;
            g_sCtrlConfig.iKeySettingSel[pad]++;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonL1Pressed(pad))
    {
        ClearJoypadBuf(pad);

        if (g_sCtrlConfig.iKeyUsed[pad][5] == 0)
        {
            PlayFrontEndSound(0, 16, 0);
            g_sCtrlConfig.iKeyUsed[pad][5] = 1;
            g_sCtrlConfig.iKeyDef[pad][g_sCtrlConfig.iKeySettingSel[pad]] = SCE_PADL1;
            g_sCtrlConfig.iKeySettingSel[pad]++;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonL2Pressed(pad))
    {
        ClearJoypadBuf(pad);

        if (g_sCtrlConfig.iKeyUsed[pad][6] == 0)
        {
            PlayFrontEndSound(0, 16, 0);
            g_sCtrlConfig.iKeyUsed[pad][6] = 1;
            g_sCtrlConfig.iKeyDef[pad][g_sCtrlConfig.iKeySettingSel[pad]] = SCE_PADL2;
            g_sCtrlConfig.iKeySettingSel[pad]++;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonR1Pressed(pad))
    {
        ClearJoypadBuf(pad);

        if (g_sCtrlConfig.iKeyUsed[pad][7] == 0)
        {
            PlayFrontEndSound(0, 16, 0);
            g_sCtrlConfig.iKeyUsed[pad][7] = 1;
            g_sCtrlConfig.iKeyDef[pad][g_sCtrlConfig.iKeySettingSel[pad]] = SCE_PADR1;
            g_sCtrlConfig.iKeySettingSel[pad]++;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonR2Pressed(pad))
    {
        ClearJoypadBuf(pad);

        if (g_sCtrlConfig.iKeyUsed[pad][8] == 0)
        {
            PlayFrontEndSound(0, 16, 0);
            g_sCtrlConfig.iKeyUsed[pad][8] = 1;
            g_sCtrlConfig.iKeyDef[pad][g_sCtrlConfig.iKeySettingSel[pad]] = SCE_PADR2;
            g_sCtrlConfig.iKeySettingSel[pad]++;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }
}

/*
================
func_001E2418

Prepares the choice of the costume for the fighter that the player has chosen: which of the eight are locked. The second four are the first ones in
other colours
================
*/
void func_001E2418(S_Menu *pmm, int pad)
{
    int locked;                     // our name

    g_sVersOptionInfo.iOptionMenuSel[pad] = 0;

    g_sOutfitMenu[pad].select = 0;

    locked = func_001D15C0();
    g_sOutfitMenu[pad].locked[1] = locked;
    g_sOutfitMenu[pad].locked[5] = locked;

    locked = func_001D15F8(pmm->char_sel[pad]);
    g_sOutfitMenu[pad].locked[2] = locked;
    g_sOutfitMenu[pad].locked[6] = locked;

    locked = IsSkinUnlocked(pmm->char_sel[pad]);
    g_sOutfitMenu[pad].locked[3] = locked;
    g_sOutfitMenu[pad].locked[7] = locked;

    g_sOutfitMenu[pad].preset = g_sOutfitMenu[pad].select;

    g_bOutfitChosen[pad] = 0;
}

/*
================
func_001E25F8

Prepares the choice of the health in the versus menu, and shows as many of the five bars as the player has
================
*/
void func_001E25F8(S_Menu *pmm, int pad)
{
    int health;                     // our name

    g_sVersOptionInfo.iOptionMenuSel[pad] = 0;

    health = vers_option_menu[pad][0].select;

    func_001E5A00(pad, health, false);

    vers_option_menu[pad][0].preset = health;
}

/*
================
func_001E26A8

Lets a player of the versus menu choose the health, from 1 to 5, with up and down. Cross keeps it with the costume of g_sOutfitMenu, and the player
is ready. Triangle goes back to the choice of the fighter, with the health as it was
================
*/
void func_001E26A8(S_Menu *pmm, int pad)
{
    int health;                     // our name

    if (IsJoypadDisconnected(pad))
    {
        return;
    }

    if (IsButtonUpPressed(pad))
    {
        ClearJoypadBuf(pad);

        health = vers_option_menu[pad][0].select;

        if (health < 5)
        {
            health++;

            PlayFrontEndSound(2, 16, 0);

            vers_option_menu[pad][0].select = health;

            func_001E5A00(pad, health, false);
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonDownPressed(pad))
    {
        ClearJoypadBuf(pad);

        health = vers_option_menu[pad][0].select;

        if (health > 1)
        {
            health--;

            PlayFrontEndSound(2, 16, 0);

            vers_option_menu[pad][0].select = health;

            func_001E5A00(pad, 5, true);
            func_001E5A00(pad, health, false);
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (func_00138798(pad))
    {
        ClearJoypadBuf(pad);

        g_sVersOptionInfo.iActiveOptionMenu_f[pad] = 0;

        func_001E5A00(pad, 5, true);

        if (!G_start[pad])
        {
            G_start[pad] = 1;

            PlayFrontEndSound(0, 16, 0);

            params2.param_player_info[pad].health = vers_option_menu[pad][0].select;
            params2.param_player_info[pad].subtype = g_sOutfitMenu[pad].select;

            g_bOutfitChosen[pad] = 1;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (func_001387E8(pad) && pmm->back)
    {
        PlayFrontEndSound(1, 16, 0);

        func_001E5A00(pad, 5, true);

        if (G_ready[pad])
        {
            G_ready[pad] = 0;
            return;
        }

        ClearJoypadBuf(pad);

        g_sVersOptionInfo.iActiveOptionMenu_f[pad] = 0;

        G_start[pad] = 0;

        vers_option_menu[pad][0].select = vers_option_menu[pad][0].preset;
        g_sOutfitMenu[pad].select = g_sOutfitMenu[pad].preset;

        MoveCharSelectFrame(pmm, pad);
    }
}

/*
================
func_001E2B48

Lets the player choose the costume with left and right, which leave out the locked ones. Cross keeps it, and g_bOutfitChosen says so; triangle goes
back to the choice of the fighter
================
*/
void func_001E2B48(S_Menu *pmm, int pad)
{
    int sel;                        // our name
    int count;                      // our name

    // For the opponent in practice acad_menu uses the pad that isn't there
    if (IsJoypadDisconnected(pad) && pmm != &acad_menu)
    {
        return;
    }

    if (IsButtonLeftPressed(pad))
    {
        ClearJoypadBuf(pad);

        sel = g_sOutfitMenu[pad].select;
        count = g_sOutfitMenu[pad].count;

        do
        {
            sel = sel == 0 ? count - 1 : --sel;
        }
        while (g_sOutfitMenu[pad].locked[sel]);

        g_sOutfitMenu[pad].select = sel;

        PlayFrontEndSound(2, 16, 0);
    }

    if (IsButtonRightPressed(pad))
    {
        ClearJoypadBuf(pad);

        sel = g_sOutfitMenu[pad].select;
        count = g_sOutfitMenu[pad].count;

        do
        {
            sel = sel != count - 1 ? ++sel : 0;
        }
        while (g_sOutfitMenu[pad].locked[sel]);

        g_sOutfitMenu[pad].select = sel;

        PlayFrontEndSound(2, 16, 0);
    }

    if (func_00138798(pad))
    {
        ClearJoypadBuf(pad);

        g_sVersOptionInfo.iActiveOptionMenu_f[pad] = 0;

        G_start[pad] = 1;

        PlayFrontEndSound(0, 16, 0);

        params2.param_player_info[pad].subtype = g_sOutfitMenu[pad].select;

        g_bOutfitChosen[pad] = 1;
    }

    if (func_001387E8(pad) && pmm->back)
    {
        PlayFrontEndSound(1, 16, 0);

        if (G_ready[pad])
        {
            G_ready[pad] = 0;
            return;
        }

        G_start[pad] = 0;

        ClearJoypadBuf(pad);

        g_sVersOptionInfo.iActiveOptionMenu_f[pad] = 0;

        G_start[pad] = 0;

        g_sOutfitMenu[pad].select = g_sOutfitMenu[pad].preset;

        MoveCharSelectFrame(pmm, pad);
    }
}

/*
================
FEMenu_LookupAction

Returns the menu that an action opens, or NULL
================
*/
void *FEMenu_LookupAction(int action_id)
{
    void *pAction = NULL;
    int mapIdx;

    for (mapIdx = 0; action_map[mapIdx].action_id; mapIdx++)
    {
        if (action_map[mapIdx].action_id == action_id)
        {
            pAction = action_map[mapIdx].action;
            break;
        }
    }

    return pAction;
}

/*
================
func_001E3098

Does nothing, and nothing calls it
================
*/
void func_001E3098(S_Menu *pmm)
{
}

/*
================
setGameCharParam

Notes the player's fighter for the match. The computer plays for everybody who doesn't take part. The costume isn't chosen yet: it gets 0 here, and
func_001E26A8 or func_001E2B48 note the player's choice
================
*/
void setGameCharParam(S_Menu *pmm, int padIdx)
{
    int model_id = feGetCurrSelCharId(pmm, padIdx);
    int j;

    j = padIdx;

    if (j < 2)
    {
        params2.param_player_info[j].character_type = model_id;

        for (int i = 0; i < 2; i++)
        {
            params2.param_player_info[i].computer_f = 1;

            if (selected[i] == 2)
            {
                params2.param_player_info[i].computer_f = 0;
            }
        }

        params2.param_player_info[padIdx].vibration_f = g_sCtrlConfig.iVibration[padIdx];

        params2.param_player_info[j].subtype = vers_option_menu[j][1].select;
    }
}

/*
================
setGameAudioVol
================
*/
void setGameAudioVol()
{
    params2.music_vol = g_sAudioSettingInfo.iSoundVol[1];
    params2.effect_vol = g_sAudioSettingInfo.iSoundVol[0];
    params2.movie_volume = g_sAudioSettingInfo.iSoundVol[2];
}

/*
================
setGameMode
================
*/
void setGameMode(int mode)
{
    params2.game_mode = mode;
}

/*
================
IsArenaLocked

Is the arena at this place of the list locked?
================
*/
int IsArenaLocked(int iArena)
{
    if (g_ArenaLockInfo[iArena])
    {
        return 1;
    }

    return 0;
}

/*
================
setBigArenaTex

Shows the large picture of the arena that the cursor stands on, darker while it is locked
================
*/
void setBigArenaTex(S_Menu *pmm)
{
    GS_Object_Type *object_p;
    int objid = pmm->pMenuSprLst[1].gs_object_id;
    int iSel;                       // our name
    int iTex;

    object_p = feSprites[objid];

    iSel = pmm->sel;

    iTex = g_BigArenaTexId[iSel];
    object_p->nTex = textureNum[iTex];

    if (IsArenaLocked(pmm->sel))
    {
        object_p->red = 64;
        object_p->green = 64;
        object_p->blue = 64;
    }
    else
    {
        object_p->red = 128;
        object_p->green = 128;
        object_p->blue = 128;
    }
}

// The first place of each arena in g_eArenaType, from manhattan to the tomb. Practice changes from one to the next
int g_FirstArena[9] = { 0, 2, 4, 7, 10, 12, 14, 16 };       // our name

/*
================
setGameArena

Notes the arena at this place of the list for the match
================
*/
void setGameArena(S_Menu *pmm, int iSel)
{
    int iArena;                     // our name

    iArena = g_eArenaType[iSel];

    params2.arena_type = iArena;
    g_stArenaInfo.iCurrArena = params2.arena_type;

    params2.arena_sub_type = g_SubArena[iSel];
    g_stArenaInfo.iSubArena = params2.arena_sub_type;
    g_stArenaInfo.unknown_30 = iSel;
}

/*
================
setGameSubArena

Notes the part of the chosen arena for the match
================
*/
void setGameSubArena(int iSel)
{
    int idx = g_stArenaInfo.iCurrArena - FIRST_ARENA;

    params2.arena_sub_type = g_eSubArenaInfoTbl[idx][iSel].iSubArenaId;
    g_stArenaInfo.iSubArena = params2.arena_sub_type;
}

/*
================
InitSubArenaMenu

Fills the menu with the parts of the chosen arena. Nothing calls this
================
*/
void InitSubArenaMenu(S_Menu *pmm)
{
    int i;
    int idx = g_stArenaInfo.iCurrArena - FIRST_ARENA;
    SubArenaInfo *pSubArenaInfo;

    pmm->count = g_stArenaInfo.iaMaxSubArena[idx];
    pSubArenaInfo = g_eSubArenaInfoTbl[idx];

    for (i = 0; pmm->count > i; i++)
    {
        pmm->menutext[i] = pSubArenaInfo->iSubArenaName;
        pmm->menu_act[i] = pSubArenaInfo->iSubArenaId;
        pSubArenaInfo++;
    }
}

/*
================
InitPadInputDlg

Opens the dialog in which a text is put together with the pad. Nothing calls this
================
*/
void InitPadInputDlg(S_Menu *pmm)
{
    gPadInputDialog.iDrawDlg_f = 1;

    gPadInputDialog.iCharTableX = 200;
    gPadInputDialog.iCharTableY = 200;
    gPadInputDialog.iEditBoxX = 200;
    gPadInputDialog.iEditBoxY = 160;
    gPadInputDialog.iCurrRow = 0;
    gPadInputDialog.iCurrCol = 0;
    gPadInputDialog.iCurrInputPos = 0;

    sprintf(gPadInputDialog.strPadInput, "%c", 0);
}

/*
================
ResetDialog

Closes the dialog for texts and empties it
================
*/
void ResetDialog()
{
    gPadInputDialog.iDrawDlg_f = 0;

    gPadInputDialog.iCharTableX = 0;
    gPadInputDialog.iCharTableY = 0;
    gPadInputDialog.iEditBoxX = 0;
    gPadInputDialog.iEditBoxY = 0;
    gPadInputDialog.iCurrRow = 0;
    gPadInputDialog.iCurrCol = 0;
    gPadInputDialog.iCurrInputPos = 0;

    for (int i = 0; i < gPadInputDialog.iMaxPadInput; i++)
    {
        gPadInputDialog.strPadInput[i] = '\0';
    }
}

/*
================
InitUnLockDlg

Closes the dialog that says what was unlocked, and empties it
================
*/
void InitUnLockDlg()
{
    g_UnLockDlg.iDrawDlg_f = 0;

    memset(g_UnLockDlg.unLockCharMsgBuf, 0, sizeof(g_UnLockDlg.unLockCharMsgBuf));
    memset(g_UnLockDlg.unLockMapMsgBuf, 0, sizeof(g_UnLockDlg.unLockMapMsgBuf));
    memset(g_UnLockDlg.unLockSkinMsgBuf, 0, sizeof(g_UnLockDlg.unLockSkinMsgBuf));
}

/*
================
DoUnLockDlg

Nothing to do: frontend itself waits for the cross
================
*/
void DoUnLockDlg()
{
}

/*
================
UnLockAll

Unlocks seven fighters and the arena, for tests. Nothing calls this
================
*/
void UnLockAll()
{
    UnLockChar(0x100000);   // sentinel a
    UnLockChar(0x200000);   // sentinel b
    UnLockChar(0x4000);     // psylocke
    UnLockChar(0x40000);    // bishop
    UnLockChar(0x80000);    // dark phoenix
    UnLockChar(0x400000);   // bastion
    UnLockChar(0x800000);   // blob

    UnLockMap(1);           // the citadel

    check_unlock_character();
    check_unlockmap();

    g_UnLockDlg.iDrawDlg_f = 1;
    g_ShowDlgTime = 600;
}

/*
================
MemCardCheck

Reads the memory card before the menus begin. A message says what came of it, until the cross button is pressed. Without a card the question is
whether to start all the same: "no" reads again
================
*/
void MemCardCheck(S_Menu *pmm)
{
    int no_quit = 1;
    char msg[256];
    int i;
    int count = 0;
    char *str_p = fe_text[81];      // "press the {cross} button  to continue..."
    int status;                     // our name
    int x = 320;
    int y = 120;
    int dy = 16;
    char *pdest;
    int result;
    int ch = '\n';
    float len;
    float maxlen = 0.0f;
    int line = 0;
    char strBuf[10][64];
    char *p;
    int anti_alias = G_Flags.anti_alias;    // our name
    int x1;
    int y1;
    int x2;
    int y2;
    int r;
    int g;
    int b;
    int a;
    static int check_state = 0;     // our name
    static int start_f = 1;         // our name; "yes" is chosen

    G_Flags.anti_alias = 0;

    while (no_quit)
    {
        ProcessJoypad();

        count++;

        y = 100;

        switch (check_state)
        {
        case 0:
            MCReadInit();
            check_state = 1;
            count = 0;
            break;
        case 1:     // five seconds, or a cross
            for (i = 0; i < 2; i++)
            {
                if (IsButtonCrossPressed(i))
                {
                    ClearJoypadBuf(i);
                    count = 0;
                    check_state = 2;
                    break;
                }
            }

            PrntWarningMsg(320, 100);

            if (count > 300)
            {
                count = 0;
                check_state = 2;
            }

            break;
        case 2:     // reading
            status = mc_read(0, msg);

            if (status != 2)
            {
                if (status == 3)    // no card
                {
                    check_state = 3;
                    start_f = 1;
                }
                else
                {
                    check_state = 4;
                }

                // The message in lines, and the width of the longest one
                if (strlen(msg))
                {
                    p = msg;

                    while ((pdest = strchr(p, ch)) != NULL)
                    {
                        result = pdest - p;

                        p[result] = '\0';
                        strcpy(strBuf[line++], p);

                        len = GetPixelLength(p);

                        if (maxlen < len)
                        {
                            maxlen = len;
                        }

                        p = &p[result + 1];
                    }

                    len = GetPixelLength(p);

                    if (maxlen < len)
                    {
                        maxlen = len;
                    }

                    strcpy(strBuf[line++], p);
                }

                p = str_p;

                len = GetPixelLength(p);

                if (maxlen < len)
                {
                    maxlen = len;
                }
            }

            break;
        case 3:     // the question, with "yes" and "no"
            for (i = 0; i < 2; i++)
            {
                if (IsButtonLeftPressed(i))
                {
                    ClearJoypadBuf(i);
                    start_f ^= 1;
                    PlayFrontEndSound(2, 16, 0);
                }

                if (IsButtonRightPressed(i))
                {
                    ClearJoypadBuf(i);
                    start_f ^= 1;
                    PlayFrontEndSound(2, 16, 0);
                }

                if (func_00138798(i))
                {
                    ClearJoypadBuf(i);
                    PlayFrontEndSound(0, 16, 0);

                    if (start_f)
                    {
                        start_f = 1;
                        check_state = 5;
                        break;
                    }
                    else
                    {
                        MCReadInit();
                        check_state = 1;
                        count = 0;
                        line = 0;
                        len = maxlen = 0.0f;
                        break;
                    }
                }
            }

            for (i = 0; i < line; i++, y += dy)
            {
                PrintStringCentered(x, y, 128, 0, strBuf[i]);
            }

            if (count >= 10)
            {
                count = 0;
            }

            x1 = 300;
            x2 = 340;

            // The chosen word blinks
            if (start_f)
            {
                if (count < 5)
                {
                    PrintStringCentered(x1, y, 0xFF7F7FF0, 0, fe_text[77]);
                }
                else
                {
                    PrintStringCentered(x1, y, 0xFFBFBFF0, 0, fe_text[77]);
                }

                PrintStringCentered(x2, y, 0xFFBFBFF0, 0, fe_text[78]);
            }
            else
            {
                PrintStringCentered(x1, y, 0xFFBFBFF0, 0, fe_text[77]);

                if (count < 5)
                {
                    PrintStringCentered(x2, y, 0xFF7F7FF0, 0, fe_text[78]);
                }
                else
                {
                    PrintStringCentered(x2, y, 0xFFBFBFF0, 0, fe_text[78]);
                }
            }

            y += dy;

            x1 = -(int) maxlen / 2 - 10;
            y1 = -75;
            x2 = (int) maxlen + x1 + 20;
            y2 = (y - 240) / 2;

            r = 16;
            g = 16;
            b = 16;
            a = 64;

            if (G_Pal_Flag)
            {
                y1 -= 8;
                y2 -= 8;
            }

            Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
            break;
        case 4:     // the message
            for (i = 0; i < 2; i++)
            {
                if (func_00138798(i))
                {
                    ClearJoypadBuf(i);
                    PlayFrontEndSound(0, 16, 0);
                    check_state = 5;
                    break;
                }
            }

            for (i = 0; i < line; i++, y += dy)
            {
                PrintStringCentered(x, y, 128, 0, strBuf[i]);
            }

            if (count % 15 < 8)
            {
                PrintStringCentered(x, y, 128, 0, str_p);
            }
            else
            {
                PrintStringCentered(x, y, 64, 0, str_p);
            }

            y += dy;

            x1 = -(int) maxlen / 2 - 10;
            y1 = -75;
            x2 = (int) maxlen + x1 + 20;
            y2 = (y - 240) / 2;

            r = 16;
            g = 16;
            b = 16;
            a = 64;

            if (G_Pal_Flag)
            {
                y1 -= 8;
                y2 -= 8;
            }

            Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
            break;
        case 5:
            no_quit = 0;
            break;
        }

        Draw_Front(pmm);

        pxSoundUpdateSystem();
    }

    G_Flags.anti_alias = anti_alias;
}

/*
================
check_unlockmap

Unlocks the two parts of Magneto's Citadel when params2 has them as won, and writes it into the dialog. Otherwise it locks them again. Returns true
when they are new
================
*/
bool check_unlockmap()
{
    char *pStr;
    bool bUnlock = false;           // our name

    if (params2.unlockedMap & 1)
    {
        if (!g_MapUnLock_f)
        {
            int i;

            g_UnLockDlg.iDrawDlg_f = 1;

            i = 500;    // "Magneto's Citadel"
            pStr = fe_text[i];

            strcpy(g_UnLockDlg.unLockMapMsgBuf, pStr);
            strcat(g_UnLockDlg.unLockMapMsgBuf, "\n");

            g_MapUnLock_f = true;

            bUnlock = true;

            g_ArenaLockInfo[14] = false;
            g_ArenaLockInfo[15] = false;
            g_BigArenaTexId[14] = 193;
            g_BigArenaTexId[15] = 194;
            func_001E5690(1);
        }
    }
    else
    {
        g_MapUnLock_f = false;

        g_ArenaLockInfo[14] = true;
        g_ArenaLockInfo[15] = true;
        g_BigArenaTexId[14] = 210;
        g_BigArenaTexId[15] = 211;
        func_001E5848(1);
    }

    return bUnlock;
}
