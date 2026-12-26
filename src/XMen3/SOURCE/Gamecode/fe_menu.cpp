// fe_menu.cpp -- the menus themselves: what stands in each, and what the players can do in it
// Each menu has a function that is called in every frame and looks at both pads. The sounds of PlayFrontEndSound: 0 chosen, 1 back, 2 moved, 3 not
// possible. Its second argument, a pitch, has no effect

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

int g_ActiveGeomIn = 0;             // nothing uses it
int G_fade_out_f = 0;               // nothing sets it any more
int G_start[2] = { 0 };             // the player has chosen a fighter
int G_ready[2] = { 0 };             // and the options, too. The versus menu had them in a step of their own, option_menu_func
int g_bSelectOpp = 0;               // practice: the fighter is chosen, now it is the opponent's turn
bool g_bLoadCharModel[2] = { false };   // nothing uses it
static pxRect fe_screen = { 0, 0, 640, 480 };
pxRect screen_backup = { 0, 0, 640, 480 };
sGameOption g_sGameOption = { 0, 1, 3, 99, 3, 99, 9, 99 };

// The options of the versus menu for each player. A number of its own, how many choices there are, the place of the first one in opt_disp_name,
// whether the line can be chosen, 1 for a choice by name or 2 for a number, the choice, and the default
S_Option vers_option_menu[2][6] = {
    {
        { 1, 5, 0, 1, 1, 2, 2 },        // health
        { 2, 5, 5, 1, 1, 0, 0 },        // key config
        { 3, 11, 10, 0, 1, 0, 0 },      // stage
        { 4, 99, 0, 1, 2, 99, 99 },     // roundtime
        { 5, 9, 0, 1, 2, 3, 3 }         // rounds
    },
    {
        { 1, 5, 0, 1, 1, 2, 2 },
        { 2, 5, 5, 1, 1, 0, 0 },
        { 3, 11, 10, 0, 1, 0, 0 },
        { 4, 99, 0, 1, 2, 99, 99 },
        { 5, 9, 0, 1, 2, 3, 3 }
    }
};
S_VersOptionInfo g_sVersOptionInfo = { { 0 } };

// The 22 places to fight in, of which arena_menu offers the first 19: two of sentinel attack and savage lands, three of x-mansion and danger room,
// two of asteroid m, morlock tunnels and the citadel, three of the tomb and the bar. For each its arena, whether it is locked, the texture of its
// large picture, its number within the arena, and its name
char g_eArenaType[22] = {
    4, 4, 5, 5, 6, 6, 6, 7, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 11, 12, 12, 12
};
bool g_ArenaLockInfo[22] = {
    false, false, true, true, false, false, false, false, false, false, true, true, true, true, true, true, false, false, false, true, true, true
};
int g_BigArenaTexId[22] = {
    186, 187, 190, 191, 192, 193, 194, 180, 181, 182, 173, 174, 188, 189, 178, 179, 183, 184, 185, 175, 176, 177
};
bool g_bSwitchCharHead = false;
bool g_bSwitchArena = false;
int g_SubArena[22] = {
    0, 1, 0, 3, 0, 2, 4, 0, 1, 2, 0, 2, 0, 1, 0, 1, 0, 1, 2, 2, 0, 1
};
int g_SubArenaName[22] = {
    304, 305, 307, 308, 309, 310, 311, 312, 313, 314, 315, 317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327
};
ArenaInfo g_stArenaInfo = { 4, 0, { 2, 2, 3, 3, 2, 2, 2, 3, 2 } };

// The parts of each arena: its name, and its number within the arena
SubArenaInfo g_eSubArenaInfoTbl[9][6] = {
    {
        { 304, 0 },     // construction site
        { 305, 1 }      // streets
    },
    {
        { 307, 0 },     // cliffs
        { 308, 3 }      // lagoon
    },
    {
        { 309, 0 },     // Hallway Sitting Room
        { 311, 4 },     // hanger
        { 310, 2 }      // garden
    },
    {
        { 312, 0 },     // practice section
        { 313, 1 },     // coliseum
        { 314, 2 }      // war zone
    },
    {
        { 315, 0 },     // control room
        { 316, 1 },     // generator room
        { 317, 2 }      // generator room
    },
    {
        { 318, 0 },     // subway station
        { 319, 2 },     // sewers
        { 1, 1 }        // no name, and iaMaxSubArena doesn't count it
    },
    {
        { 320, 0 },     // throne room
        { 321, 1 }      // lava pits
    },
    {
        { 322, 2 },     // treasure room
        { 323, 1 },     // catacombs
        { 324, 0 }      // crypt
    },
    {
        { 325, 2 },     // alley
        { 326, 0 },     // bar
        { 327, 1 }      // restaurant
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
    1, 0, { 26 }, { 1 },                                        // "press start"
    0, 0, 0, 0,
    loading_spr_lst, NULL, draw_title_menu, NULL, title_func
};

S_Menu title_menu = {
    { 0, 0, 0, 0 },
    20, 20, -1,
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    360, 400, 0, 24,
    1, 0, { 26 }, { 1 },                                        // "press start"
    0, 0, 0, 0,
    loading_spr_lst, bg_spr_lst, draw_title_menu, NULL, title_func
};

S_Menu main_menu = {
    { 0, 0, 180, 0 },
    328, 50, -1,
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 106, 0, 42,
    // "story mode", "arcade mode", "versus mode", "survival mode", "practice mode", "options", "credits"
    7, 1, { 27, 28, 29, 30, 33, 35, 36 }, { 3, 4, 5, -1, 7, 10, 18 },
    0, 0, 1, 283,                                               // "^# move * or start accept"
    main_spr_lst, bg_spr_lst, NULL, NULL, NULL
};

S_Menu acad_menu = {
    { 0, 0, 180, 0 },
    328, 50, 6,                                                 // "practice"
    0, { { 120, 50, 0 } },
    24, { 0, 1 }, versusCharLst,
    0, 0, 0, 0,
    0, 0, { 0 }, { 0 },
    0, 1, 6, 284,                                               // "<>  select * accept ) back"
    vers_spr_lst, bg_spr_lst, draw_acad_menu, NULL, acad_func
};

S_Menu acad_mode_menu = {
    { 0, 0, 0, 0 },
    320, 40, 33,                                                // "practice mode"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    0, 60, 0, 12,
    3, 0, { 68, 69, 70 }, { 27, 28, 29 },                       // "academy training", "independent study", "time test"
    0, 7, 15, 293,                                              // "^# select * accept) back"
    main_spr_lst, NULL, NULL, NULL, sub_menu_func
};

S_Menu stor_menu = {
    { 0, 0, 160, 0 },
    320, 60, 1,                                                 // "story"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 150, 0, 24,
    2, 0, { 66, 67 }, { -1, -1 },                               // "gameplay", "progression test"
    0, 1, 2, 284,                                               // "<>  select * accept ) back"
    NULL, NULL, NULL, NULL, stor_func
};

S_Menu arcade_menu = {
    { 0, 0, 180, 0 },
    328, 50, 2,                                                 // "arcade"
    0, { { 120, 50, 0 } },
    24, { 1, 1 }, versusCharLst,
    0, 0, 0, 0,
    0, 0, { 64 }, { 41 },
    0, 1, 3, 284,                                               // "<>  select * accept ) back"
    vers_spr_lst, bg_spr_lst, draw_stor_menu, NULL, arcade_func
};

S_Menu arcade_option_menu = {
    { 0, 0, 0, 0 },
    20, 10, 2,                                                  // "arcade"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 100, 0, 24,
    3, 0, { 162, 163, 164 }, { -1, -1, -1 },                    // "easy", "medium", "expert"
    0, 4, 18, 284,                                              // "<>  select * accept ) back"
    NULL, NULL, NULL, NULL, arcade_option_func
};

S_Menu surv_menu = {
    { 0, 0, 180, 0 },
    328, 50, 4,                                                 // "survival"
    0, { { 120, 50, 0 } },
    24, { 0, 1 }, versusCharLst,
    0, 0, 0, 0,
    0, 0, { 0 }, { -1 },
    0, 1, 5, 284,                                               // "<>  select * accept ) back"
    vers_spr_lst, bg_spr_lst, draw_surv_menu, NULL, surv_func
};

S_Menu surv_result_menu = {
    { 0, 0, 0, 0 },
    256, 22, 41,                                                // "survival data"
    1, { { 180, 181, 42 } },                                    // "total wins"
    10, { 0 }, NULL,
    0, 0, 0, 0,
    0, 0, { 0 }, { -1 },
    0, 6, 12, 292,                                              // "-  continue"
    main_spr_lst, NULL, NULL, NULL, surv_result_func
};

S_Menu vers_menu = {
    { 0, 0, 180, 0 },
    328, 50, 3,                                                 // "versus"
    0, { { 120, 50, 0 } },
    24, { 0, 1 }, versusCharLst,
    0, 0, 0, 16,
    5, 0, { 156, 157, 158, 159, 160 }, { 1, 2, 3, 4, 5 },       // "health", "key config", "stage", "roundtime", "rounds"
    0, 1, 4, 284,                                               // "<>  select * accept ) back"
    vers_spr_lst, bg_spr_lst, draw_vers_menu, NULL, vers_func
};

S_Menu arena_menu = {
    { 0, 0, 180, 0 },
    328, 50, 15,                                                // "section"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 140, 0, 20,
    // "sentinel attack", "savage lands", "x-mansion", "danger room", "Asteroid M", "Morlock Tunnels", "Magneto's Citadel", "Tomb"
    19, 0, { 295, 296, 297, 298, 299, 300, 301, 302 }, { -1, -1, -1, -1, -1, -1, -1, -1 },
    0, 5, 16, 294,                                              // "<> select * or start accept) back"
    arena_spr_lst, bg_spr_lst, draw_arena_menu, NULL, arena_func
};

S_Menu sub_arena_menu = {
    { 0, 0, 180, 0 },
    328, 50, 16,                                                // "section map"
    0, { { 120, 50, 0 } },
    0, { 0 }, NULL,
    320, 140, 0, 20,
    1, 0, { 304 }, { 1 },                                       // "construction site"
    0, 20, 19, 294,                                             // "<> select * or start accept) back"
    NULL, bg_spr_lst, NULL, NULL, SubArenaFunc
};

S_Menu opt_menu = {
    { 0, 0, 180, 0 },
    328, 50, 7,                                                 // "options"
    0, { { 320, 80, 35 } },
    0, { 0 }, NULL,
    320, 122, 0, 42,
    4, 0, { 55, 50, 51, 53 }, { 17, 11, 15, 13 },               // "memory card", "audio adjust", "screen adjust", "controller"
    0, 1, 7, 285,                                               // "^# select * accept ) back"
    option_spr_lst, bg_spr_lst, NULL, NULL, opt_func
};

S_Menu audio_menu = {
    { 0, 0, 160, 0 },
    328, 50, 10,                                                // "audio adjust"
    3, { { 180, 200, 56 }, { 180, 240, 57 }, { 180, 280, 58 } },// "effect", "music", "mode"
    0, { 0 }, NULL,
    100, 60, 0, 20,
    1, 0, { 0 }, { 10 },
    0, 10, 8, 286,                                              // "^# select <>  adjust * accept  ) back"
    audio_spr_lst, bg_spr_lst, draw_audio_menu, NULL, audio_func
};

S_Menu scr_adj_menu = {
    { 0, 0, 160, 0 },
    328, 50, 11,                                                // "screen adjust"
    0, { { 105, 120, 0 } },
    0, { 0 }, NULL,
    120, 60, 0, 20,
    1, 0, { -1 }, { 10 },
    0, 10, 9, 288,                                              // "<>  ^# move * accept ) back"
    scr_adj_lst, bg_spr_lst, NULL, NULL, screen_func
};

S_Menu ccfg_menu = {
    { 0, 0, 160, 0 },
    328, 50, 13,                                                // "controller"
    0, { { 105, 120, 0 } },
    0, { 0 }, NULL,
    80, 280, 0, 16,
    3, 0, { 103, 104, 105 }, { -1, -1, -1 },                    // "current set", "edit", "vibration"
    0, 10, 10, 289,                                             // "<>  ^# select * accept ) back"
    ccfg_spr_lst, bg_spr_lst, draw_ccfg_menu, NULL, ccfg_func
};

S_Menu game_option_menu = {
    { 0, 0, 0, 0 },
    320, 80, 12,                                                // "game option"
    0, { { 105, 120, 0 } },
    0, { 0 }, NULL,
    160, 140, 0, 24,
    4, 0, { 64, 65, 160, 159 }, { -1, -1, -1, -1 },             // "difficulty", "demo play", "rounds", "roundtime"
    0, 10, 14, 289,                                             // "<>  ^# select * accept ) back"
    main_spr_lst, NULL, draw_game_option_menu, NULL, game_option_func
};

S_Menu key_setting_menu = {
    { 0, 0, 0, 0 },
    256, 20, 0,                                                 // "main"
    0, { { 0 } },
    0, { 0 }, NULL,
    100, 100, 0, 12,
    // "punch1", "punch2", "punch3", "kick1", "kick2", "kick3", "counter", "throw"
    8, 0, { 107, 108, 109, 110, 111, 112, 113, 114 }, { -1 },
    0, 10, 10, 0,
    main_spr_lst, NULL, NULL, NULL, NULL
};

S_Menu mc_menu = {
    { 0, 0, 160, 0 },
    328, 50, 8,                                                 // "memory card"
    0, { { 0 } },
    0, { 0 }, NULL,
    320, 122, 0, 42,
    2, 0, { 73, 74 }, { -1, -1 },                               // "load data", "save data"
    0, 10, 13, 285,                                             // "^# select * accept ) back"
    mem_spr_lst, bg_spr_lst, NULL, NULL, mc_func
};

S_Menu mc_util_menu = {
    { 0, 0, 0, 0 },
    320, 80, 99,                                                // "Memory Card Utility"
    0, { { 0 } },
    0, { 0 }, NULL,
    320, 140, 0, 20,
    3, 0, { 100, 101, 102 }, { -1, -1, -1 },                    // "Format Memory Card", "Unformat Memory Card", "Dir Files In Memory Card"
    0, 40, 17, 285,                                             // "^# select * accept ) back"
    main_spr_lst, NULL, NULL, NULL, MC_Util
};

S_Menu records_menu = {
    { 0, 0, 0, 0 },
    320, 80, 14,                                                // "records"
    0, { { 500, 40, 63 } },
    0, { 0 }, NULL,
    320, 140, 0, 20,
    3, 0, { 187, 188, 189 }, { -1, -1, -1 },                    // "arcade rating data", "survival data", "versus character data"
    0, 10, 11, 287,                                             // "< >  next page ) back"
    main_spr_lst, NULL, NULL, NULL, records_func
};

S_Menu Fmv_test_menu = {
    { 0, 0, 0, 0 },
    320, 80, 14,                                                // "records"
    0, { { 500, 40, 63 } },
    0, { 0 }, NULL,
    320, 140, 0, 20,
    3, 0, { 187, 188, 189 }, { -1, -1, -1 },                    // "arcade rating data", "survival data", "versus character data"
    0, 10, 11, 287,                                             // "< >  next page ) back"
    main_spr_lst, NULL, NULL, NULL, records_func
};

// The menu that each action opens. FEMenu_LookupAction takes the first entry with the number, so the second one with 15 isn't reached
static struct {
    int action_id;
    void *action;
} action_map[29] = {
    { 1, &main_menu },
    { 7, &acad_menu },
    { 3, &stor_menu },
    { 4, &arcade_menu },
    { 5, &vers_menu },
    { 6, &surv_menu },
    { 10, &opt_menu },
    { 40, &mc_menu },
    { 11, &audio_menu },
    { 15, &scr_adj_menu },
    { 12, &game_option_menu },
    { 13, &ccfg_menu },
    { 14, &records_menu },
    { 15, &opt_menu },
    { 17, &mc_menu },
    { 26, &opt_menu },
    { 18, &main_menu },
    { 9, &main_menu },
    { 22, &stor_menu },
    { 23, &stor_menu },
    { 24, &stor_menu },
    { 25, &stor_menu },
    { 27, &acad_menu },
    { 28, &acad_menu },
    { 29, &acad_menu },
    { 41, &arcade_option_menu },
    { 20, &arena_menu },
    { 21, &sub_arena_menu }
};

S_Menu *old_menu;                   // the menu that is seen. It differs from curr_menu while one goes out and the other comes in
S_Menu *curr_menu;
int selected[2];                    // for each pad: 2 when its player takes part, -1 when not

/*
================
menu_init

Gets a menu ready to be opened: its sprites, the pictures of the chosen fighters, and what single menus need (the bars of the volumes, the picture of
the arena, copies of the settings that the triangle button gives back)
================
*/
void menu_init(S_Menu *pmm)
{
    int i;

    ResetDialog();

    InitGS_Objects();

    if (pmm->pBgSprLst)
    {
        SetupGS_Objects(pmm->pBgSprLst);
    }

    if (pmm->pMenuSprLst)
    {
        SetupGS_Objects(pmm->pMenuSprLst);
    }

    InitCharInfo(pmm);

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
        setBigArenaTex(pmm, pmm->sel);
        setGameArena(pmm, pmm->sel);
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

    if (pmm->init)
    {
        pmm->init(pmm);
    }

    for (i = 0; i < 2; i++)
    {
        G_start[i] = 0;
        G_ready[i] = 0;
        g_bSelectOpp = 0;
    }

    if (pmm->char_count)
    {
        InitCharSelHead(pmm->char_sel[0]);

        for (i = 0; i < 2; i++)
        {
            // Only the fighters of the players who take part are shown
            if (selected[i] == -1)
            {
                HideCharSelectFrame(pmm, i);
            }

            if (selected[i] == 2)
            {
                MoveCharSelectFrame(pmm, i);
            }
        }
    }

    if (curr_menu == &title_menu)
    {
        DisableAllTexChannels();
    }
}

/*
================
InitCharInfo

Shows the picture of the chosen fighter for each player who takes part, in a menu that has fighters to choose from. In any other menu the two models
are hidden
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
                    PX_ASSERT(object_p != NULL, 2709);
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
HideCharSprite

Hides the frame of a player and gives its sprite the picture of the chosen fighter. Nothing calls this
================
*/
void HideCharSprite(S_Menu *pmm, int iPad)
{
    int i = iPad;
    GS_Object_Type *object_p;
    int texid;

    if (!pmm->psCharInfo)
    {
        PX_ASSERT(pmm->psCharInfo != NULL, 2821);
    }

    object_p = feSprites[pmm->pMenuSprLst[i].gs_object_id];

    if (!object_p)
    {
        printf("NULL Gs_Object Pointer!\n");
        PX_ASSERT(object_p != NULL, 2829);
    }

    HideGsObject(object_p);

    if (pmm->pMenuSprLst)
    {
        object_p = feSprites[pmm->pMenuSprLst[i].gs_object_id];
        texid = g_sCurrSelCharInfo[i].tim_idx;
        Set_Sprite_Texture(object_p, texid);
    }
}

/*
================
title_func

Waits for start, on either pad. Then it opens the main menu, and the pads aren't listened to for a second
================
*/
void title_func(S_Menu *pmm)
{
    int i;
    int act;
    void *pAction;
    static int quit_menu = 0;

    for (i = 0;; i++)
    {
        if (i >= 2 || quit_menu)
        {
            break;
        }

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

                g_iDelayTime = 60;
            }
            else
            {
                PlayFrontEndSound(3, 16, 0);
                return;
            }
        }
    }
}

/*
================
menu_func

Works the menu that is open. A menu with a function of its own is left to that; the rest is for the main menu: up and down move, cross or start
chooses. The player whose pad has chosen takes part, in versus both do. Two lines can't be chosen: survival, and versus without a second pad
================
*/
void menu_func(S_Menu *pmm)
{
    long i;
    long j = 0;
    long k;
    int act;
    void *pAction;
    static int quit_menu = 0;

    if (pmm == &main_menu)
    {
        if (pmm->sel == 3)    // survival
        {
            G_lit_help_info_f = 1;
            G_err_msg_id = 335;         // "not available in demo"
        }

        if (GetJoypadNum() < 2)
        {
            if (pmm->sel == 2)    // versus
            {
                G_lit_help_info_f = 1;
                G_err_msg_id = 329;     // "need two controllers"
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

        if (curr_menu == &vers_menu)
        {
            // nothing under this test in the release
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

        selected[i] = -1;

        if (IsJoypadDisconnected(i))
        {
            continue;
        }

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

            // The story has no menu of its own to go through
            if (curr_menu == &stor_menu)
            {
                InitStoryProgression();

                g_StoryProgression.bAI_Off = false;
                setStoryCharParam();
                setGameMode(GAME_MODE_STORY);
                in_frontend_f = 0;
            }

            break;
        }

        if (IsButtonTrianglePressed(i) && pmm->back)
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

Begins the story at once
================
*/
void stor_func(S_Menu *pmm)
{
    int i;
    int j = 0;
    void *pAction;

    InitStoryProgression();

    g_StoryProgression.bAI_Off = false;
    setStoryCharParam();
    setGameMode(GAME_MODE_STORY);
    in_frontend_f = 0;
    return;

    // This can't be reached. guess: it was for the menu "gameplay", "progression test" that the story once had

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

        if (IsButtonTrianglePressed(j) && pmm->back)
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

        if (IsButtonCrossPressed(j) || IsButtonCirclePressed(j) || IsButtonSquarePressed(j))
        {
            InitStoryProgression();

            if (pmm->sel == 1)
            {
                fast_to_kills_f = 0;
                g_StoryProgression.bAI_Off = true;
            }
            else
            {
                fast_to_kills_f = 0;
                g_StoryProgression.bAI_Off = false;
            }

            setStoryCharParam();

            setGameMode(GAME_MODE_STORY);

            in_frontend_f = 0;
        }
    }
}

/*
================
arcade_func

Lets the player choose a fighter. Any of the buttons for an outfit begins the match, triangle goes back
================
*/
void arcade_func(S_Menu *pmm)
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
            continue;
        }

        navi_character_list(pmm, j);

        if (IsButtonTrianglePressed(j) && pmm->back)
        {
            int act;

            HideCharSelHead(pmm->char_sel[j]);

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

        if (IsButtonCrossPressed(j) || IsButtonCirclePressed(j) || IsButtonSquarePressed(j)
                || IsButtonComboR1CrossPressed(j) || IsButtonComboR1SquarePressed(j)
                || IsButtonComboR1CirclePressed(j))
        {
            int act;

            setCharOutfit(j);

            ClearJoypadBuf(j);

            sel = pmm->char_sel[j];

            if (feIsCharLocked(pmm->psCharInfo, sel))
            {
                PlayFrontEndSound(3, 16, 0);
                continue;
            }

            setGameCharParam(pmm, j);

            setGameMode(GAME_MODE_ARCADE);

            act = pmm->menu_act[0];

            PlayFrontEndSound(0, 16, 0);

            in_frontend_f = 0;
        }
    }
}

/*
================
arcade_option_func

Lets the player choose the difficulty and begins the match. Nothing opens this menu: arcade_func leaves the front end at once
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

        if (IsButtonTrianglePressed(j) && pmm->back)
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

Lets the player choose a fighter for survival, and begins the match. The main menu of this build doesn't offer it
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
            continue;
        }

        navi_character_list(pmm, j);

        if (IsButtonTrianglePressed(j) && pmm->back)
        {
            int act;

            act = pmm->back;

            HideCharSelHead(pmm->char_sel[j]);

            ClearJoypadBuf(j);

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            return;
        }

        if (!IsButtonCrossPressed(j) && !IsButtonCirclePressed(j) && !IsButtonSquarePressed(j)
                && !IsButtonComboR1CrossPressed(j) && !IsButtonComboR1SquarePressed(j)
                && !IsButtonComboR1CirclePressed(j))
        {
            continue;
        }

        setCharOutfit(j);

        ClearJoypadBuf(j);

        sel = pmm->char_sel[j];

        if (feIsCharLocked(pmm->psCharInfo, sel))
        {
            PlayFrontEndSound(3, 16, 0);
            continue;
        }

        setGameCharParam(pmm, j);

        setGameArena(pmm, 2);   // the cliffs in the savage lands

        setGameMode(GAME_MODE_SURVIVAL);

        PlayFrontEndSound(0, 16, 0);

        in_frontend_f = 0;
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

Lets both players choose the arena, and begins the match when it isn't locked. Triangle goes back to the fighters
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
            selected[j] = -1;
            continue;
        }
        else
        {
            selected[j] = 2;
        }

        navi_arena_list(pmm, j);

        if (IsButtonCrossPressed(j))
        {
            ClearJoypadBuf(j);

            if (IsArenaLocked(pmm))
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

        if (IsButtonTrianglePressed(j) && pmm->back)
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
        G_err_msg_id = 335;     // "not available in demo"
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

        if (IsButtonTrianglePressed(j) && pmm->back)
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

Lets each player choose a fighter, and opens the arena menu when both have. Triangle takes the choice back, or goes back to the main menu. The menu
closes when a pad is pulled out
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
            selected[j] = -1;

            for (i = 0; i < 2; i++)
            {
                if (selected[i] == 2)
                {
                    selected[i] = -1;
                    G_start[i] = 0;
                    G_ready[i] = 0;
                }
            }

            pAction = FEMenu_LookupAction(act);
            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
                PlayFrontEndSound(1, 16, 0);
            }

            return;
        }
        else
        {
            selected[j] = 2;
        }

        if (G_start[j] == 0)
        {
            navi_character_list(pmm, j);
        }

        if (IsButtonCrossPressed(j) || IsButtonCirclePressed(j)
                || IsButtonSquarePressed(j) || IsButtonComboR1CrossPressed(j)
                || IsButtonComboR1SquarePressed(j)
                || IsButtonComboR1CirclePressed(j))
        {
            int sel;

            setCharOutfit(j);

            ClearJoypadBuf(j);

            sel = pmm->char_sel[j];

            if (feIsCharLocked(pmm->psCharInfo, sel))
            {
                PlayFrontEndSound(3, 16, 0);
                continue;
            }
            else
            {
                G_start[j] = 1;
                PlayFrontEndSound(0, 16, 0);
            }

            setGameCharParam(pmm, j);

            setGameMode(GAME_MODE_VERSUS);

            if (G_start[0] == 1 && G_start[1] == 1)
            {
                curr_menu = &arena_menu;

                // Two of the same fighter don't wear the same clothes
                if (params2.param_player_info[0].character_type == params2.param_player_info[1].character_type)
                {
                    if (params2.param_player_info[0].subtype == params2.param_player_info[1].subtype)
                    {
                        switch (params2.param_player_info[0].subtype)
                        {
                        case 0:
                        case 1:
                            params2.param_player_info[1].subtype = 2;
                            break;
                        case 2:
                            params2.param_player_info[1].subtype = 0;
                            break;
                        }
                    }
                }

                break;
            }
        }

        if (IsButtonTrianglePressed(j) && pmm->back)
        {
            ClearJoypadBuf(j);

            HideCharSelHead(pmm->char_sel[j]);

            if (G_start[j] == 1)
            {
                PlayFrontEndSound(1, 16, 0);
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

        if (selected[j] != 2)
        {
            continue;
        }
    }
}

/*
================
acad_func

Lets the player choose a fighter for practice, and the opponent after that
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
            continue;
        }

        if (selected[j] != 2)
        {
            continue;
        }

        navi_character_list(pmm, j);

        if (IsButtonCrossPressed(j) || IsButtonCirclePressed(j)
                || IsButtonSquarePressed(j) || IsButtonComboR1CrossPressed(j)
                || IsButtonComboR1SquarePressed(j)
                || IsButtonComboR1CirclePressed(j))
        {
            setCharOutfit(j);

            ClearJoypadBuf(j);

            sel = pmm->char_sel[j];

            if (feIsCharLocked(pmm->psCharInfo, sel))
            {
                PlayFrontEndSound(3, 16, 0);
                continue;
            }
            else
            {
                g_bSelectOpp = 1;

                for (i = 0; i < 2; i++)
                {
                    if (selected[i] != 2)
                    {
                        MoveCharSelectFrame(pmm, i);
                        UnHideBigChar(pmm, i);
                    }
                }
            }

            setGameCharParam(pmm, j);

            setGameMode(GAME_MODE_PRACTICE);

            PlayFrontEndSound(0, 16, 0);
        }

        if (IsButtonTrianglePressed(j) && pmm->back)
        {
            ClearJoypadBuf(j);

            HideCharSelHead(pmm->char_sel[j]);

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

Lets the player choose the opponent with the same pad: what it does counts for the other player's cursor. Triangle goes back to the player's own
fighter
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
        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (selected[j] == 2)
        {
            continue;
        }

        CopyJoypadBuf(iSrcBuf, j);

        navi_character_list(pmm, j);

        if (IsButtonCrossPressed(j) || IsButtonCirclePressed(j) || IsButtonSquarePressed(j)
                || IsButtonComboR1CrossPressed(j) || IsButtonComboR1SquarePressed(j)
                || IsButtonComboR1CirclePressed(j))
        {
            setCharOutfit(j);

            ClearJoypadBuf(j);

            sel = pmm->char_sel[j];

            if (feIsCharLocked(pmm->psCharInfo, sel) || G_start[j])
            {
                continue;
            }

            if (!feIsCharLocked(pmm->psCharInfo, sel))
            {
                G_start[j] = 1;
            }

            setGameCharParam(pmm, j);

            in_frontend_f = 0;
        }

        if (IsButtonTrianglePressed(j) && pmm->back)
        {
            ClearJoypadBuf(j);

            g_bSelectOpp = 0;

            HideCharSelectFrame(pmm, j);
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
    static int quit_menu = 0;

    for (i = 0;; i++)
    {
        if (i >= 2 || quit_menu)
        {
            break;
        }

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
                PlayFrontEndSound(0, 30, 0);
            }
            else
            {
                PlayFrontEndSound(3, 16, 0);
                return;
            }
        }

        if (IsButtonTrianglePressed(i) && pmm->back)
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

        if (curr_sel < 2)    // effect or music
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

        if (curr_sel < 2)    // effect or music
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

            PlayFrontEndSound(0, 30, 0);
        }

        if (IsButtonTrianglePressed(j) && pmm->back)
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

Works the memory card menu. While something is being loaded or saved, mc_process does the rest. Select opens a menu for tests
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

    DisableDrawMcMsg();

    // Loading
    if (mc_op_f && pmm->sel == 0)
    {
        if (delay_time)
        {
            delay_time--;
            setupWarningMsg(msg);
            return;
        }

        mc_process(pmm, pad);
        return;
    }

    // Saving, once the player has confirmed it
    if (mc_op_f && pmm->sel)
    {
        if (enter_mc_process_f == 0)
        {
            G_err_msg_id = 333;     // " <>    select * accept "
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

        if (IsButtonSelectPressed(j))
        {
            ClearJoypadBuf(j);

            curr_menu = &mc_util_menu;
        }

        if (IsButtonCrossPressed(j) || IsButtonStartPressed(j))
        {
            ClearJoypadBuf(j);

            pad = j;

            enter_mc_process_f = 0;

            if (pmm->sel == 0)
            {
                MC_InitiateLoad(0, cbLoad, NULL);

                delay_time = 1;
            }

            if (pmm->sel == 1)
            {
                printf("enter flag = %d", enter_mc_process_f);
            }

            mc_op_f = 1;
            mc_op_count = 1;
            PlayFrontEndSound(0, 30, 0);
        }

        if (IsButtonTrianglePressed(j) && pmm->back)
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

            PlayFrontEndSound(1, 30, 0);
        }
    }
}

/*
================
records_func

Turns the pages of the records with left and right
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

        if (IsButtonTrianglePressed(j) && pmm->back)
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
    int Min_y;      // BUG: the limits for y differ between the two systems, but Min_y is used for x, and y stops at 0 upwards
    int Max_y;
    void *pAction;

    if (G_Pal_Flag)
    {
        Min_y = 0;
        Max_y = 32;
    }
    else
    {
        Min_y = -16;
        Max_y = 16;
    }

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

            if (fe_screen.y < 0)
            {
                fe_screen.y = 0;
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

            PlayFrontEndSound(0, 30, 0);
        }

        if (IsButtonTrianglePressed(j) && pmm->back)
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
                }
            }
            else
            {
                return;
            }

            PlayFrontEndSound(0, 30, 0);
        }

        if (IsButtonTrianglePressed(j) && pmm->back)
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
            case 1:     // demo play
                PlayFrontEndSound(2, 16, 0);
                g_sGameOption.iPlayDemo ^= 1;
                break;
            case 2:     // rounds: 1, 3, 5 and so on
                i = g_sGameOption.iRounds;
                i = i == 1 ? g_sGameOption.iMaxRounds : i - 2;
                g_sGameOption.iRounds = i;
                break;
            case 3:     // roundtime: 9, 19 and so on
                i = g_sGameOption.iRoundTime;
                i = i == 9 ? g_sGameOption.iMaxRoundTime : i - 10;
                g_sGameOption.iRoundTime = i;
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
            case 1:     // demo play
                PlayFrontEndSound(2, 16, 0);
                g_sGameOption.iPlayDemo ^= 1;
                break;
            case 2:     // rounds: 1, 3, 5 and so on
                i = g_sGameOption.iRounds;
                i = i != g_sGameOption.iMaxRounds ? i + 2 : 1;
                g_sGameOption.iRounds = i;
                break;
            case 3:     // roundtime: 9, 19 and so on
                i = g_sGameOption.iRoundTime;
                i = i != g_sGameOption.iMaxRoundTime ? i + 10 : 9;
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

                params2.game_difficult = g_sGameOption.iGameDifficult;
                params2.play_demo_f = g_sGameOption.iPlayDemo;
                params2.number_of_rounds = g_sGameOption.iRounds;
                params2.round_length = g_sGameOption.iRoundTime;
            }
            else
            {
                return;
            }
        }

        if (IsButtonTrianglePressed(j) && pmm->back)
        {
            int scr;

            scr = pmm->back;

            ClearJoypadBuf(j);

            for (i = 0; action_map[i].action_id; i++)
            {
                if (action_map[i].action_id == scr)
                {
                    g_sGameOption.iGameDifficult = params2.game_difficult;
                    g_sGameOption.iPlayDemo = params2.play_demo_f;
                    g_sGameOption.iRounds = params2.number_of_rounds;
                    g_sGameOption.iRoundTime = params2.round_length;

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
TntNameFunc

Lets a player enter a text with the pad. guess: the name of a tournament. Nothing calls this
================
*/
void TntNameFunc(S_Menu *pmm)
{
    static int quit_menu = 0;
    void *pAction;

    for (int i = 0;; i++)
    {
        if (i >= 2 || quit_menu)
        {
            break;
        }

        selected[i] = -1;

        if (IsJoypadDisconnected(i))
        {
            continue;
        }

        if (IsJoypadBufEmpty(i))
        {
            JoypadInput("", i);
        }

        if (IsButtonTrianglePressed(i) && pmm->back)
        {
            int act;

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
navi_character_list

Moves the player's cursor through the fighters, which stand in two rows. Left and right stay in the row, up and down change it
================
*/
void navi_character_list(S_Menu *pmm, int pad)
{
    int j = pad;
    int k;
    int count = pmm->char_count;
    int sel = pmm->char_sel[j];
    int old_sel;                // nothing reads it

    k = sel > count / 2 - 1;    // the row

    old_sel = sel;

    if (IsButtonLeftPressed(j))
    {
        ClearJoypadBuf(j);

        if (count >= 2)
        {
            PlayFrontEndSound(2, 16, 0);

            sel -= count / 2 * k;

            sel = sel == 0 ? count / 2 - 1 : sel - 1;

            sel += count / 2 * k;

            pmm->char_sel[j] = sel;

            MoveCharSelectFrame(pmm, j);

            if (feIsCharLocked(pmm->psCharInfo, sel))
            {
                // nothing under this test in the release
            }

            MoveCharSelectFrame(pmm, j);
        }

        SetCharInfo(pmm, j);
    }

    if (IsButtonRightPressed(j))
    {
        ClearJoypadBuf(j);

        if (count >= 2)
        {
            PlayFrontEndSound(2, 16, 0);

            sel -= count / 2 * k;

            sel = sel != count / 2 - 1 ? sel + 1 : 0;

            sel += count / 2 * k;

            pmm->char_sel[j] = sel;

            if (feIsCharLocked(pmm->psCharInfo, sel))
            {
                // nothing under this test in the release
            }

            MoveCharSelectFrame(pmm, j);
        }

        SetCharInfo(pmm, j);
    }

    if (IsButtonUpPressed(j))
    {
        ClearJoypadBuf(j);

        if (count >= 2)
        {
            PlayFrontEndSound(2, 16, 0);

            sel = sel >= count / 2 ? sel - count / 2 : sel + count / 2;
            pmm->char_sel[j] = sel;

            if (feIsCharLocked(pmm->psCharInfo, sel))
            {
                // nothing under this test in the release
            }

            MoveCharSelectFrame(pmm, j);
        }

        SetCharInfo(pmm, j);
    }

    if (IsButtonDownPressed(j))
    {
        ClearJoypadBuf(j);

        if (count >= 2)
        {
            PlayFrontEndSound(2, 16, 0);
            sel = (count / 2 + sel) % count;
            pmm->char_sel[j] = sel;

            if (feIsCharLocked(pmm->psCharInfo, sel))
            {
                // nothing under this test in the release
            }

            MoveCharSelectFrame(pmm, j);
        }

        SetCharInfo(pmm, j);
    }
}

/*
================
SetCharInfo

Notes the fighter that the player's cursor stands on, and shows the picture. A locked fighter has none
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

            object_p = feSprites[pmm->pMenuSprLst[iPad + 4].gs_object_id];

            if (!feIsCharLocked(pmm->psCharInfo, pmm->char_sel[iPad]))
            {
                texid = g_sCurrSelCharInfo[iPad].tim_idx;
                Set_Sprite_Texture(object_p, texid);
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

Moves the cursor through the arenas, ten in the first row and nine in the second, and shows the picture of the new one
================
*/
void navi_arena_list(S_Menu *pmm, int pad)
{
    long j = pad;
    int sel;
    int old_sel;    // nothing reads these two
    int count;

    count = pmm->count;
    sel = pmm->sel;
    old_sel = sel;

    if (IsButtonLeftPressed(j))
    {
        ClearJoypadBuf(j);

        if (pmm->count >= 2U)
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
        }

        setBigArenaTex(pmm, pmm->sel);
        setGameArena(pmm, pmm->sel);
    }

    if (IsButtonRightPressed(j))
    {
        ClearJoypadBuf(j);

        if (pmm->count >= 2U)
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
        }

        setBigArenaTex(pmm, pmm->sel);
        setGameArena(pmm, pmm->sel);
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
                sel += 10;

                if (sel >= 19)
                {
                    sel = 18;
                }
            }

            pmm->sel = sel;

            MoveArenaSelectFrame(pmm, 0);
        }

        setBigArenaTex(pmm, pmm->sel);
        setGameArena(pmm, pmm->sel);
    }

    if (IsButtonDownPressed(j))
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
                sel += 10;

                if (sel >= 19)
                {
                    sel = 18;
                }
            }

            pmm->sel = sel;

            MoveArenaSelectFrame(pmm, 0);
        }

        setBigArenaTex(pmm, pmm->sel);
        setGameArena(pmm, pmm->sel);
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
            custom_joypads[pad].punch3 = g_sCtrlConfig.iKeyDef[pad][2];
            custom_joypads[pad].kick1 = g_sCtrlConfig.iKeyDef[pad][3];
            custom_joypads[pad].kick2 = g_sCtrlConfig.iKeyDef[pad][4];
            custom_joypads[pad].kick3 = g_sCtrlConfig.iKeyDef[pad][5];
            custom_joypads[pad].counter = g_sCtrlConfig.iKeyDef[pad][6];
            custom_joypads[pad].b_throw = g_sCtrlConfig.iKeyDef[pad][7];

            // BUG: custom_joypads has only two entries, and four are copied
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
init_option_menu

Gets the options of the versus menu ready for a player. Nothing calls this
================
*/
void init_option_menu(S_Menu *pmm, int pad)
{
    int i;
    int arena_sel;  // nothing reads it

    g_sVersOptionInfo.iOptionMenuSel[pad] = 0;

    if (g_sCtrlConfig.bKeyConfig_f == 1)
    {
        for (i = 0; i < 2; i++)
        {
            vers_option_menu[i][1].select = params2.param_player_info[i].control_conf;
            printf("key = %d, \n", params2.param_player_info[i].control_conf);
        }

        g_sCtrlConfig.bKeyConfig_f = 0;
    }

    for (i = 0; i < 2; i++)
    {
        if (vers_option_menu[i][2].enable)
        {
            arena_sel = vers_option_menu[i][2].select;
        }
    }
}

/*
================
option_menu_func

Lets a player change the options of the versus menu. Cross says that the player is ready. Nothing calls this: the options are never shown
================
*/
void option_menu_func(S_Menu *pmm, int pad)
{
    long i;
    long j;
    int enable;
    int arena_sel = 0;  // nothing reads it

    if (IsJoypadDisconnected(pad))
    {
        return;
    }

    if (IsButtonUpPressed(pad))
    {
        ClearJoypadBuf(pad);

        PlayFrontEndSound(2, 16, 0);

        j = g_sVersOptionInfo.iOptionMenuSel[pad];

        for (;;)
        {
            j = j == 0 ? pmm->count - 1 : j - 1;
            enable = vers_option_menu[pad][j].enable;

            if (pmm->menu_act[j] != -1 && enable)
            {
                break;
            }
        }

        g_sVersOptionInfo.iOptionMenuSel[pad] = j;
    }

    if (IsButtonDownPressed(pad))
    {
        ClearJoypadBuf(pad);

        PlayFrontEndSound(2, 16, 0);

        j = g_sVersOptionInfo.iOptionMenuSel[pad];

        for (;;)
        {
            j = j != pmm->count - 1 ? j + 1 : 0;
            enable = vers_option_menu[pad][j].enable;

            if (pmm->menu_act[j] != -1 && enable)
            {
                break;
            }
        }

        g_sVersOptionInfo.iOptionMenuSel[pad] = j;
    }

    if (IsButtonLeftPressed(pad))
    {
        ClearJoypadBuf(pad);

        PlayFrontEndSound(2, 16, 0);

        update_option(pad, SCE_PADLleft);
    }

    if (IsButtonRightPressed(pad))
    {
        ClearJoypadBuf(pad);

        PlayFrontEndSound(2, 16, 0);

        update_option(pad, SCE_PADLright);
    }

    if (IsButtonCrossPressed(pad))
    {
        ClearJoypadBuf(pad);

        g_sVersOptionInfo.iActiveOptionMenu_f[pad] = 0;

        if (G_ready[pad] == 0)
        {
            G_ready[pad] = 1;
        }
        else
        {
            PlayFrontEndSound(3, 16, 0);
        }
    }

    if (IsButtonTrianglePressed(pad) && pmm->back)
    {
        PlayFrontEndSound(1, 16, 0);
        if (G_ready[pad])
        {
            G_ready[pad] = 0;
            return;
        }

        ClearJoypadBuf(pad);

        g_sVersOptionInfo.iActiveOptionMenu_f[pad] = 0;
        G_start[pad] = 0;

        vers_option_menu[pad][1].select = g_sCtrlConfig.iCurrCfgSet[pad];

        for (i = 0; i < 2; i++)
        {
            // nothing in this loop in the release
        }

        for (i = 0; i < 2; i++)
        {
            if (i == pad)
            {
                continue;
            }
            if (vers_option_menu[i][2].enable)
            {
                arena_sel = vers_option_menu[i][2].select;
            }
        }

        for (i = 0; i < 2; i++)
        {
            if (G_start[pad] == 0 && G_start[i] == 0)
            {
                continue;
            }

            for (j = 2; pmm->count > j; j++)
            {
                vers_option_menu[pad][j].enable = 0;
            }
        }
    }
}

/*
================
update_option

Changes the chosen option of a player: back to the one before with SCE_PADLleft in key, on to the next with anything else
================
*/
void update_option(int pad, int key)
{
    int j;
    int enable;
    int type;
    int count;
    int item_id;    // nothing reads it
    int sel = g_sVersOptionInfo.iOptionMenuSel[pad];

    enable = vers_option_menu[pad][sel].enable;
    type = vers_option_menu[pad][sel].type;
    item_id = vers_option_menu[pad][sel].item_id;

    if (enable)
    {
        j = vers_option_menu[pad][sel].select;
        count = vers_option_menu[pad][sel].count;

        if (key == SCE_PADLleft)
        {
            if (type == 1)
            {
                j = j == 0 ? count - 1 : j - 1;
                vers_option_menu[pad][sel].select = j;
            }
            else
            {
                if (sel == 4)    // rounds; the other number is the roundtime
                {
                    j = j != 1 ? j - 2 : count;
                }
                else
                {
                    j = j == 9 ? count + 10 : j - 10;
                }

                vers_option_menu[pad][sel].select = j;
            }
        }
        else
        {
            if (type == 1)
            {
                j = j != count - 1 ? j + 1 : 0;
                vers_option_menu[pad][sel].select = j;
            }
            else
            {
                if (sel == 4)
                {
                    j = j != count ? j + 2 : 1;
                }
                else
                {
                    j = j != count + 10 ? j + 10 : 9;
                }

                vers_option_menu[pad][sel].select = j;
            }
        }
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
setCharOutfit

Chooses the clothes by the button that the fighter was chosen with, as far as they are unlocked
================
*/
void setCharOutfit(int padIdx)
{
    if (IsButtonCrossPressed(padIdx))
    {
        charOutfit[padIdx] = 0;
    }

    if (IsButtonCirclePressed(padIdx))
    {
        charOutfit[padIdx] = 1;
    }

    // BUG: each of the four else that follow takes back what was chosen before it, so only R1 and square leave another outfit than 0
    if (IsButtonSquarePressed(padIdx) && IsSkinUnlocked(2))
    {
        charOutfit[padIdx] = 2;
    }
    else
    {
        charOutfit[padIdx] = 0;
    }

    if (IsButtonComboR1CrossPressed(padIdx) && IsSkinUnlocked(4))
    {
        charOutfit[padIdx] = 3;
    }
    else
    {
        charOutfit[padIdx] = 0;
    }

    if (IsButtonComboR1CirclePressed(padIdx) && IsSkinUnlocked(2))
    {
        charOutfit[padIdx] = 4;
    }
    else
    {
        charOutfit[padIdx] = 0;
    }

    if (IsButtonComboR1SquarePressed(padIdx) && IsSkinUnlocked(2))
    {
        charOutfit[padIdx] = 5;
    }
    else
    {
        charOutfit[padIdx] = 0;
    }
}

/*
================
setGameCharParam

Notes the player's fighter and its clothes for the match. The computer plays for everybody who doesn't take part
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

        params2.param_player_info[j].subtype = charOutfit[j];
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

Is the arena locked that the cursor stands on?
================
*/
bool IsArenaLocked(S_Menu *pmm)
{
    if (g_ArenaLockInfo[pmm->sel])
    {
        return true;
    }

    return false;
}

/*
================
setBigArenaTex

Shows the large picture of this place of the list
================
*/
void setBigArenaTex(S_Menu *pmm, int iSel)
{
    GS_Object_Type *object_p;
    int objid = pmm->pMenuSprLst[1].gs_object_id;
    int iTex;

    object_p = feSprites[objid];

    iTex = g_BigArenaTexId[iSel];
    object_p->nTex = textureNum[iTex];
}

/*
================
setGameArena

Notes the arena at this place of the list for the match
================
*/
void setGameArena(S_Menu *pmm, int iSel)
{
    params2.arena_type = g_eArenaType[iSel];
    g_stArenaInfo.iCurrArena = params2.arena_type;

    params2.arena_sub_type = g_SubArena[iSel];
    g_stArenaInfo.iSubArena = params2.arena_sub_type;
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
    UnLockChar(0x20000);    // psylocke b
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

Reads the memory card before the menus begin, and shows what came of it until a cross is pressed or five seconds are over. Nothing calls this
================
*/
void MemCardCheck(S_Menu *pmm)
{
    int no_quit = 1;
    char msg[256];
    int i;
    int count;
    char *str_p;
    int x;
    int y;
    int dy;
    char *pdest;
    int result;
    int ch;
    float len;
    float maxlen;
    int line;
    char strBuf[10][64];
    char *p;

    str_p = fe_text[96];    // "*  to continue..."

    x = 320;
    y = 140;
    dy = 16;

    ch = '\n';
    maxlen = 0.0f;
    line = 0;

    MCReadInit();

    count = 120;

    while (count--)
    {
        PrntWarningMsg(320, 140);
        Draw_Front(pmm);
    }

    while (mc_read(0, msg) == 2)
    {
        Draw_Front(pmm);
    }

    count = 0;

    // The message in lines, and the width of the longest one
    if (strlen(msg))
    {
        p = msg;

        while ((pdest = strchr(p, ch)) != NULL)
        {
            result = pdest - p;

            p[result] = '\0';
            strcpy(strBuf[line++], p);

            len = GetPixelLength(p) * 0.75f;

            if (maxlen < len)
            {
                maxlen = len;
            }

            p = &p[result + 1];
        }

        len = GetPixelLength(p) * 0.75f;

        if (maxlen < len)
        {
            maxlen = len;
        }

        strcpy(strBuf[line++], p);
    }

    p = str_p;

    len = GetPixelLength(p) * 0.75f;

    if (maxlen < len)
    {
        maxlen = len;
    }

    while (no_quit)
    {
        y = 140;

        ProcessJoypad();

        count++;

        for (i = 0; i < 2; i++)
        {
            if (IsRowButtonPressed(i))
            {
                count = 0;
            }

            if (IsButtonCrossPressed(i))
            {
                ClearJoypadBuf(i);

                no_quit = 0;
                break;
            }

            // Five seconds without a button
            if (count >= 300)
            {
                no_quit = 0;
                break;
            }
        }

        for (int i = 0; i < line; i++, y += dy)
        {
            PrintStringCenteredScaled(x, y, 128, 0, strBuf[i], 0.75f, 1.0f);
        }

        if (count % 15 < 8)
        {
            PrintStringCenteredScaled(x, y, 128, 0, str_p, 0.75f, 1.0f);
        }
        else
        {
            PrintStringCenteredScaled(x, y, 64, 0, str_p, 0.75f, 1.0f);
        }

        y += dy;

        int x1 = -(int) maxlen / 2 - 10;
        int y1 = -55;
        int x2 = (int) maxlen + x1 + 20;
        int y2 = (y - 240) / 2;

        int r = 16;
        int g = 16;
        int b = 128;
        int a = 64;

        Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);

        Draw_Front(pmm);
    }
}
