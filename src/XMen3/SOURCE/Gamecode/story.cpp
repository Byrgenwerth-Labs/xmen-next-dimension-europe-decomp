// story.cpp -- the story mode: which fight comes next, the fights against the clock, the choice of a character between two fights. Then the menus
// that stop a match in any mode (IGM_...): continue, rematch, pause, and the menus of the practice mode

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

// The lines of the practice mode's options, whose values are in pList_Hor_Id
#define OPTION_SUPERS 0                 // our name
#define OPTION_PANEL_DISPLAY 1          // our name
#define OPTION_KEY_DISPLAY 2            // our name
#define OPTION_DUMMY 3                  // our name
#define OPTION_ACTION 4                 // our name
#define OPTION_BLOCK 5                  // our name
#define OPTION_TRANSITIONS 6            // our name
#define DUMMY_CONTROLLER 1              // our name; the value of OPTION_DUMMY when somebody moves the dummy

// The super meters of a fighter when they are full, 256 for each point
#define SUPER1_FULL (20 * 256)          // our name
#define SUPER2_FULL (30 * 256)          // our name
#define SUPER3_FULL (40 * 256)          // our name

#define NUM_STORY_MAPS 7                // our name

// The computer's difficulty and level in each match
STORY_LEVEL story_level[25] = {         // our name
    { 0, 7 }, { 0, 8 },
    { 1, 5 }, { 1, 6 }, { 1, 7 }, { 1, 8 }, { 1, 9 }, { 1, 10 }, { 1, 11 }, { 1, 12 }, { 1, 12 },
    { 2, 3 }, { 2, 4 }, { 2, 5 }, { 2, 6 }, { 2, 7 }, { 2, 8 }, { 2, 9 }, { 2, 10 }, { 2, 11 }, { 2, 12 }, { 2, 12 }, { 2, 12 }, { 2, 12 }, { 2, 12 }
};

// The clock of the fights against the sentinels. iTime has a digit in each element: two for the seconds, two for the frames. The frames start at 69
// and not at 59, so a second of this clock is longer than a real one
SS_TIMER_POS SS_Time = {
    0, 0, 0, -24, 400, 1.5f, 1.0f, 2.0f,
    { 3, -10 },                                 // iOff_y: the two dots
    { -37, -15, 15, 37 },                       // iOff_x: the digits and, 0, the dots
    { 5 },                                      // iTime
    { 5, 9, 6, 9 },                             // iDig_Reset
    { 5 },                                      // iTime_Reset
    false, false, 0
};
STORY_CONTINUE Story_Continue = {
    320, 240, 50, 110, 120, 125, 1, 60, -4210752, -0xFFFF00, 2.0f, 1.0f, 1.0f, 1.3f,
    { 320.0f, 375.0f, 0, 0 },
    { 0.95f, 1.0f, 0, 0 },
    { 0, 20, 40 },
    { 1.3f, 1.0f },
    { 255, 84 },
    { 71, 75 },
    {
        { 182.0f, 433.0f, 0.7f },
        { 257.0f, 434.0f, 0.7f },
        { 359.0f, 436.0f, 0.7f },
        { 425.0f, 436.0f, 0.7f }
    },
    { 2, 35, 36, 0 },
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL
};

// The first match of each map, and an end that no match reaches
static int g_aMatch2MapTbl[8] = { 0, 2, 5, 9, 13, 19, 22, 1000 };

// arenaType, maxCharacters, charactersId, maxOpponents, opponentsId
_StoryMapData g_StoryMapInfo[7] = {
    { 4, 1, { 12 }, 1, { 7 } },
    { 7, 6, { 0, 1, 12, 5, 2, 3 }, 6, { 0, 1, 12, 5, 2, 3 } },
    { 6, 4, { 1, 5, 2, 10, 0, 0 }, 4, { 13, 8, 6, 7, 0, 0 } },
    { 9, 5, { 4, 5, 10, 11, 15, 0 }, 4, { 8, 13, 7, 6, 0, 0 } },
    { 5, 4, { 9, 7, 13, 8, 0, 0 }, 4, { 0, 11, 15, 4, 0, 0 } },
    { 10, 4, { 9, 1, 0, 2, 0, 0 }, 2, { 20, 21 } },
    { 8, 1, { 1 }, 1, { 7 } }
};

// bDesignateChar, designateChar, designateOpponent, matchArena, maxSubArena, subArena, subArenaId, iDifficulty, iStage, sNum_Rounds,
// iSpecial_Match_f. The two designated ones count only with bDesignateChar, and -1 leaves the character as it is
_StoryMatchData g_StoryMatchInfo[25] = {
    { true, 12, 7, 4, 1, { 1 }, { 1 }, 0, 3, 1, 0 },
    { true, 12, 10, 4, 1, { 1 }, { 1 }, 0, 4, 1, SPECIAL_CHOOSE_CHAR },
    { false, -1, -1, 7, 1, { 0 }, { 0 }, 0, 5, 1, 0 },
    { false, -1, -1, 7, 2, { 1, 2 }, { 1, 2 }, 0, 6, 1, 0 },
    { false, -1, -1, 7, 2, { 1, 2 }, { 1, 2 }, 0, 7, 1, SPECIAL_CHOOSE_CHAR },
    { false, -1, -1, 6, 2, { 0, 4 }, { 0, 1 }, 0, 8, 1, 0 },
    { false, -1, -1, 6, 2, { 0, 4 }, { 0, 1 }, 0, 9, 1, 0 },
    { false, -1, -1, 6, 2, { 0, 4 }, { 0, 1 }, 0, 10, 1, 0 },
    { true, 12, 20, 6, 1, { 2 }, { 2 }, 0, 11, 1, SPECIAL_SURVIVAL | SPECIAL_CHOOSE_CHAR },
    { false, -1, -1, 9, 2, { 0, 1, 0 }, { 0, 1, 2 }, 0, 12, 1, 0 },
    { false, -1, -1, 9, 3, { 2, 0, 1 }, { 0, 1, 2 }, 1, 3, 1, 0 },
    { false, -1, -1, 9, 3, { 2, 0, 1 }, { 0, 1, 2 }, 1, 4, 1, 0 },
    { true, -1, 21, 9, 3, { 2, 0, 1 }, { 0, 1, 2 }, 1, 5, 1, 0 },
    { true, 9, 20, 5, 1, { 3 }, { 3 }, 1, 6, 1, SPECIAL_SURVIVAL | SPECIAL_CHOOSE_CHAR },
    { false, -1, -1, 5, 2, { 0, 3 }, { 1 }, 1, 7, 1, 0 },
    { false, -1, -1, 5, 2, { 0, 3 }, { 1 }, 1, 8, 1, 0 },
    { false, -1, -1, 5, 2, { 0, 3 }, { 1 }, 1, 9, 1, 0 },
    { false, -1, -1, 5, 2, { 0, 3 }, { 1 }, 1, 10, 1, 0 },
    { true, 9, 20, 5, 2, { 0, 3 }, { 1 }, 1, 11, 1, SPECIAL_CHOOSE_CHAR },
    { false, -1, 21, 10, 1, { 1, 0 }, { 1 }, 1, 12, 1, 0 },
    { false, -1, 20, 10, 1, { 1, 0 }, { 0, 1 }, 2, 3, 1, 0 },
    { true, 0, 20, 10, 1, { 1 }, { 1 }, 2, 4, 1, SPECIAL_SURVIVAL },
    // BUG: the list for subArenaId was forgotten, so the 2, 5 and 1 that are meant for iDifficulty, iStage and sNum_Rounds land in it
    { true, 1, 22, 8, 1, { 0 }, 2, 5, 1, 0 },
    { true, 9, 22, 8, 1, { 2 }, { 1 }, 2, 6, 1, 0 },
    { true, 5, 22, 8, 1, { 0 }, { 1 }, 2, 7, 1, 0 }
};

// After each match the film, a number for MoviePlayback, and what it unlocks of the front end's pictures and films. -1: none
StoryFMVData g_StoryFMVInfo = {
    { -1, 6, -1, -1, 7, -1, -1, 8, 9, 10, 11, 12, 13, 14, -1, -1, -1, -1, 15, -1, -1, 16, 17, 18, 19 },
    { -1, 6, -1, -1, 7, -1, -1, 8, 9, 10, 11, 12, 13, 14, -1, -1, -1, -1, 15, -1, -1, 16, 17, 18, 19 }
};


// The choice of the next character: fStart_Scale, fEnd_Scale, iIntro_Time, iFlash_Alpha_Start, iFlash_Alpha_Adj and iYText_Offsets, then the arenas
// from FIRST_ARENA on. Each has the numbers of its three sub-objects (enSCS_PARTS), and the characters with their places in front of the camera and
// what is to the left, to the right, above and below of each. The entry of the asteroid isn't for that arena, see Update_Story_Char_Select
SCS_STORY_CHAR_SELECT g_Scs = {
    0.001f, 0.1f, 15, 128, 3, { -75, -20 },
    {
        {
            SCS_AVAILABLE, { 1586, 1587, 1588 }, 6,
            {
                { 0, { -51.0f, -16.0f, 240.0f }, { 3, 1, 4, 4 } },
                { 1, { -18.0f, -16.0f, 240.0f }, { 0, 2, 4, 4 } },
                { 12, { 15.0f, -16.0f, 240.0f }, { 1, 3, 5, 5 } },
                { 5, { 48.0f, -16.0f, 240.0f }, { 2, 0, 5, 5 } },
                { 2, { -9.0f, 22.0f, 240.0f }, { 5, 5, 1, 1 } },
                { 3, { 24.0f, 22.0f, 240.0f }, { 4, 4, 2, 2 } }
            }
        },
        {
            SCS_AVAILABLE, { 675, 676, 677 }, 4,
            {
                { 1, { -51.0f, 3.0f, 240.0f }, { 3, 1 } },
                { 9, { -18.0f, 3.0f, 240.0f }, { 0, 2, 1, 1 } },
                { 0, { 15.0f, 3.0f, 240.0f }, { 1, 3, 2, 2 } },
                { 2, { 48.0f, 3.0f, 240.0f }, { 2, 0, 3, 3 } },
                { -1, { 0.0f }, { 0 } },
                { -1, { 0.0f }, { 0 } }
            }
        },
        {
            SCS_AVAILABLE, { 1240, 1238, 1239 }, 5,
            {
                { 4, { -65.0f, 3.0f, 240.0f }, { 4, 1 } },
                { 5, { -32.0f, 3.0f, 240.0f }, { 0, 2, 1, 1 } },
                { 10, { 1.0f, 3.0f, 240.0f }, { 1, 3, 2, 2 } },
                { 11, { 34.0f, 3.0f, 240.0f }, { 2, 4, 3, 3 } },
                { 15, { 66.0f, 3.0f, 240.0f }, { 3, 0, 4, 4 } },
                { -1, { 0.0f }, { 0 } }
            }
        },
        {
            SCS_AVAILABLE, { 1158, 1157, 1159 }, 4,
            {
                { 1, { -51.0f, 3.0f, 240.0f }, { 3, 1 } },
                { 5, { -18.0f, 3.0f, 240.0f }, { 0, 2, 1, 1 } },
                { 2, { 15.0f, 3.0f, 240.0f }, { 1, 3, 2, 2 } },
                { 10, { 48.0f, 3.0f, 240.0f }, { 2, 0, 3, 3 } },
                { -1, { 0.0f }, { 0 } },
                { -1, { 0.0f }, { 0 } }
            }
        },
        {
            SCS_AVAILABLE, { 678, 679, 680 }, 4,
            {
                { 9, { -51.0f, 3.0f, 240.0f }, { 3, 1 } },
                { 7, { -18.0f, 3.0f, 240.0f }, { 0, 2, 1, 1 } },
                { 13, { 15.0f, 3.0f, 240.0f }, { 1, 3, 2, 2 } },
                { 8, { 48.0f, 3.0f, 240.0f }, { 2, 0, 3, 3 } },
                { -1, { 0.0f }, { 0 } },
                { -1, { 0.0f }, { 0 } }
            }
        }
    },
    {
        { { 0.0f, 0.0f, 250.0f } },             // SCS_MAIN_PLATE
        { { -85.0f, -26.0f, 240.0f } },         // SCS_SELECT_BOX, not used: it is where the character is
        { { -0.5f, 2.0f, 2.0f } }               // SCS_FLASH, from the character
    },
    0, 0, 0, 0.0f, 0.0f
};
StoryProgData g_StoryProgression;
ST_RAND_OPPONENT ST_Rand_Opp;           // the opponents of this map that have been there already

/*
================
InitStoryProgression

Starts the story with its first match. The menus call it when the story is chosen. params2, which is saved, gets a copy of g_StoryProgression
================
*/
void InitStoryProgression()
{
    int ii;
    int iMapId;
    int iMatch;

    g_StoryProgression.bChoiceChar = false;
    g_StoryProgression.bAI_Off = false;

    g_StoryProgression.currMapId = 0;
    g_StoryProgression.currMatch = 0;

    g_StoryProgression.currentDifficulty = 0;
    g_StoryProgression.effectsVolume = params2.effect_vol;
    g_StoryProgression.musicVolume = params2.music_vol;

    iMapId = g_StoryProgression.currMapId;
    iMatch = g_StoryProgression.currMatch;

    g_StoryProgression.currCharId = g_StoryMapInfo[iMapId].charactersId[0];

    g_StoryProgression.prevCharId = g_StoryMapInfo[iMapId].charactersId[0];

    g_StoryProgression.currOppId = g_StoryMapInfo[iMapId].opponentsId[0];

    g_StoryProgression.prevOppId = g_StoryMapInfo[iMapId].opponentsId[0];

    SetCurrStoryArena(iMapId);

    g_StoryProgression.prevArena = g_StoryProgression.currArena;

    SetCurrStorySubArena(iMatch);

    ST_Rand_Opp.iIndex = 0;

    for (ii = 0; ii < 10; ii++)
    {
        ST_Rand_Opp.pOpp_Buffer[ii] = -1;
    }

    params2.story_progression = g_StoryProgression;
}

/*
================
UpdateStoryProgression

Goes on to match iMatch. A new map gets its arena, and all its opponents are free again. The opponent and the place in the arena are drawn by lot,
unless g_StoryMatchInfo names one
================
*/
void UpdateStoryProgression(int iMatch)
{
    int ii;
    int iMap;
    int iMaxOpp;

    g_StoryProgression.currMatch = iMatch;

    for (iMap = 0; iMap < NUM_STORY_MAPS; iMap++)
    {
        if (g_aMatch2MapTbl[iMap + 1] > iMatch)
        {
            break;
        }
    }

    if (g_StoryProgression.currMapId != iMap)
    {
        printf(" new map id = %d, prev map id = %d\n", iMap, g_StoryProgression.currMapId);

        g_StoryProgression.currMapId = iMap;

        if (iMatch != 13)
        {
            g_StoryProgression.bChoiceChar = true;
        }
        else
        {
            g_StoryProgression.bChoiceChar = false;
        }

        iMaxOpp = g_StoryMapInfo[iMap].maxOpponents;

        for (int j = 0; j < iMaxOpp; j++)
        {
            g_StoryProgression.opponentsId[j] = g_StoryMapInfo[iMap].opponentsId[j];
        }

        SetCurrStoryArena(iMap);

        iNo_Map_Camera_Intro_f = 0;

        ST_Rand_Opp.iIndex = 0;

        for (ii = 0; ii < 10; ii++)
        {
            ST_Rand_Opp.pOpp_Buffer[ii] = -1;
        }
    }
    else
    {
        if (iMatch == 14)
        {
            g_StoryProgression.bChoiceChar = true;
        }
        else
        {
            g_StoryProgression.bChoiceChar = false;
        }

        g_StoryProgression.prevArena = g_StoryProgression.currArena;

        iNo_Map_Camera_Intro_f = 1;
    }

    g_StoryProgression.prevCharId = g_StoryProgression.currCharId;

    g_StoryProgression.prevOppId = g_StoryProgression.currOppId;

    if (g_StoryMatchInfo[iMatch].bDesignateChar)
    {
        g_StoryProgression.bChoiceChar = false;

        if (g_StoryMatchInfo[iMatch].designateChar != -1)
        {
            g_StoryProgression.currCharId = g_StoryMatchInfo[iMatch].designateChar;
        }

        g_StoryProgression.currOppId = g_StoryMatchInfo[iMatch].designateOpponent;
    }
    else
    {
        SetCurrStoryOpp();
    }

    SetCurrStorySubArena(iMatch);

    params2.story_progression = g_StoryProgression;
}

/*
================
isStoryCharChoice

May the player choose a character before this match? Nothing asks
================
*/
bool isStoryCharChoice()
{
    return g_StoryProgression.bChoiceChar;
}

/*
================
isStoryOppAIOff

Does the computer leave the opponent alone?
================
*/
bool isStoryOppAIOff()
{
    return g_StoryProgression.bAI_Off;
}

/*
================
isStoryNewChar

Does another character of the player have to be loaded?
================
*/
bool isStoryNewChar()
{
    return G_Objects[human_player].character_type != g_StoryProgression.currCharId;
}

/*
================
isStoryNewOpp

Is the opponent another one than in the last match?
================
*/
bool isStoryNewOpp()
{
    return g_StoryProgression.prevOppId != g_StoryProgression.currOppId;
}

/*
================
isStoryNewArena

Is the arena another one than in the last match?
================
*/
bool isStoryNewArena()
{
    return g_StoryProgression.currArena != g_StoryProgression.prevArena;
}

/*
================
GetStoryChar

The player's character in this match
================
*/
short GetStoryChar()
{
    return g_StoryProgression.currCharId;
}

/*
================
GetStoryOpp

The opponent in this match
================
*/
short GetStoryOpp()
{
    return g_StoryProgression.currOppId;
}

/*
================
GetStoryDifficulty

The computer's difficulty in match iMatch, for iActive_Diff
================
*/
short GetStoryDifficulty(int iMatch)
{
    return story_level[iMatch].iDifficulty;
}

/*
================
GetStoryStage

The computer's level in match iMatch, for iActive_Level
================
*/
short GetStoryStage(int iMatch)
{
    return story_level[iMatch].iStage;
}

/*
================
Get_Story_Rounds

How many rounds match iMatch has
================
*/
short Get_Story_Rounds(int iMatch)
{
    return g_StoryMatchInfo[iMatch].sNum_Rounds;
}

/*
================
isStory_Timed_Survival

Is match iMatch of the story one against the clock?
================
*/
bool isStory_Timed_Survival(int iMatch)
{
    if (params2.game_mode != GAME_MODE_STORY)
    {
        return false;
    }

    if (g_StoryMatchInfo[iMatch].iSpecial_Match_f & SPECIAL_SURVIVAL)
    {
        return true;
    }

    return false;
}

/*
================
isStory_Timed_Survival_End

Is match iMatch one against the clock that isn't over yet? Despite the name it is true until the clock has run down; GameMain then goes on with the
same match and another sentinel
================
*/
bool isStory_Timed_Survival_End(int iMatch)
{
    if (params2.game_mode != GAME_MODE_STORY)
    {
        return false;
    }

    if ((g_StoryMatchInfo[iMatch].iSpecial_Match_f & SPECIAL_SURVIVAL) && !SS_Time.bComplete)
    {
        return true;
    }

    return false;
}

/*
================
isStory_Timed_Survival_Round

Is match iMatch one against the clock that is running already? Then a sentinel has been beaten, and the next one comes without an introduction. A
match without the clock clears bOpponent_Beaten_f
================
*/
bool isStory_Timed_Survival_Round(int iMatch)
{
    if (params2.game_mode != GAME_MODE_STORY)
    {
        return false;
    }

    if ((g_StoryMatchInfo[iMatch].iSpecial_Match_f & SPECIAL_SURVIVAL) && SS_Time.iTime[0] == SS_Time.iTime_Reset[0]
            && SS_Time.iTime[1] == SS_Time.iTime_Reset[1] && SS_Time.iTime[2] == SS_Time.iTime_Reset[2]
            && SS_Time.iTime[3] == SS_Time.iTime_Reset[3])
    {
        return false;
    }
    else
    {
        if (!(g_StoryMatchInfo[iMatch].iSpecial_Match_f & SPECIAL_SURVIVAL))
        {
            SS_Time.bOpponent_Beaten_f = 0;
            return false;
        }
    }

    return true;
}

/*
================
is_Char_Same_As_Opp

Draws another opponent when the player's character would fight against itself
================
*/
void is_Char_Same_As_Opp()
{
    if (g_StoryProgression.currCharId != g_StoryProgression.currOppId)
    {
        return;
    }
    else
    {
        SetCurrStoryOpp();
    }
}

/*
================
SetCurrStoryOpp

Draws an opponent by lot from those of the map that haven't been there yet, and gives it to the computer's player. Falls back to the map's first
opponent when all have been used
================
*/
void SetCurrStoryOpp()
{
    int ii;
    int jj;
    int iCharType;
    int iTemp_Buff[10];
    int iIndex = 0;
    int iFlag = 0;
    int iOppId = 0;
    int iMap = g_StoryProgression.currMapId;

    for (ii = 0; g_StoryMapInfo[iMap].maxOpponents > ii; ii++)
    {
        iFlag = 0;

        for (jj = 0; jj < ST_Rand_Opp.iIndex; jj++)
        {
            if (ST_Rand_Opp.pOpp_Buffer[jj] == g_StoryMapInfo[iMap].opponentsId[ii])
            {
                iFlag = 1;
                break;
            }
        }

        if (iFlag == 0)
        {
            iTemp_Buff[iIndex] = g_StoryMapInfo[iMap].opponentsId[ii];
            iIndex++;
        }
    }

    if (iIndex)
    {
        iIndex = rand_pete() % iIndex;
        iOppId = iTemp_Buff[iIndex];
    }
    else
    {
        iOppId = g_StoryMapInfo[iMap].opponentsId[0];
    }

    ST_Rand_Opp.pOpp_Buffer[ST_Rand_Opp.iIndex] = iOppId;
    ST_Rand_Opp.iIndex++;

    for (int i = 0; i < 2; i++)
    {
        if (params2.param_player_info[i].computer_f == 0)
        {
            continue;
        }
        iCharType = iOppId;
        params2.param_player_info[i].character_type = iCharType;
        g_StoryProgression.currOppId = iCharType;
    }
}

/*
================
SetCurrStoryArena

Sets the arena of map iMap. Map 3 draws between two arenas by lot, and its matching entries in g_StoryMatchInfo get the sub-arenas of the chosen
arena
================
*/
void SetCurrStoryArena(int iMap)
{
    int iMatch = 0;
    int idx;
    int iMaxSubArena;

    if (iMap == 3)
    {
        int iArenaId;

        idx = rand_pete() % 2;                  // morlock tunnels or egypt tomb

        switch (idx)
        {
        case 0:
            g_StoryMapInfo[iMap].arenaType = 9;
            iMaxSubArena = 2;
            break;
        case 1:
            g_StoryMapInfo[iMap].arenaType = 11;
            iMaxSubArena = 3;
            break;
        default:
            ASSERT_M(1 == 0, 2192);
        }

        iArenaId = g_StoryMapInfo[iMap].arenaType;

        for (int j = iMatch; j < 25; j++)
        {
            if (g_StoryMatchInfo[j].matchArena == iArenaId)
            {
                g_StoryMatchInfo[j].maxSubArena = iMaxSubArena;

                for (int i = 0; i < iMaxSubArena; i++)
                {
                    g_StoryMatchInfo[j].subArena[i] = g_eSubArenaInfoTbl[iArenaId - FIRST_ARENA][i].iSubArenaId;
                }
            }
        }
    }

    params2.arena_type = g_StoryMapInfo[iMap].arenaType;

    g_StoryProgression.prevArena = g_StoryProgression.currArena;

    g_StoryProgression.currArena = g_StoryMapInfo[iMap].arenaType;
}

/*
================
SetCurrStorySubArena

Sets the place in the arena for match iMatch, by lot if it has more than one
================
*/
void SetCurrStorySubArena(int iMatch)
{
    int iSubArena;
    int iSubArenaId;
    int idx = 0;

    if (g_StoryMatchInfo[iMatch].maxSubArena == 1)
    {
        iSubArena = g_StoryMatchInfo[iMatch].subArena[0];
        iSubArenaId = g_StoryMatchInfo[iMatch].subArenaId[0];
    }
    else
    {
        idx = rand_pete() % g_StoryMatchInfo[iMatch].maxSubArena;
        iSubArena = g_StoryMatchInfo[iMatch].subArena[idx];
        iSubArenaId = g_StoryMatchInfo[iMatch].subArenaId[idx];
    }

    params2.arena_sub_type = iSubArena;
    Background_Sub_Number = iSubArena;
    Visibility_Sub_Number = iSubArena;

    g_StoryProgression.currSubArenaId = iSubArenaId;

    g_StoryProgression.currSubArena = iSubArena;
    g_StoryProgression.prevSubArena = iSubArena;
}

/*
================
setStoryCharParam

Gives the two characters of the match to the player and to the computer. selected is 2 for the player's pad
================
*/
void setStoryCharParam()
{
    int iCharId = g_StoryProgression.currCharId;
    int iOppId = g_StoryProgression.currOppId;

    for (int i = 0; i < 2; i++)
    {
        params2.param_player_info[i].computer_f = 1;

        if (selected[i] == 2)
        {
            params2.param_player_info[i].computer_f = 0;

            params2.param_player_info[i].character_type = gsCharInfo[iCharId].model_id;
        }
        else
        {
            params2.param_player_info[i].character_type = gsCharInfo[iOppId].model_id;
        }
    }
}

/*
================
StoryOutroMoviePlay

Plays the film after match iMatch, if it has one, and handles the credits and bonus ending films after the last two matches
================
*/
void StoryOutroMoviePlay(int iMatch)
{
    int iMovieId = g_StoryFMVInfo.outroFMV[iMatch];
    int iAsset = g_StoryFMVInfo.outroAsset[iMatch];             // our name

    if (iMovieId != -1)
    {
        if (G_Match_Number == 25 && gRoundEnd.perfect_f)
        {
            MoviePlayback(21);
            MoviePlayback(4);
            func_001CFE60(21);
            MoviePlayback(22);
            func_001CFE60(22);
        }
        else if (G_Match_Number == 24 && story_lost_f == 0)
        {
            MoviePlayback(20);
            func_001CFE60(20);
            MoviePlayback(4);
            MoviePlayback(22);
            func_001CFE60(22);
        }
        else
        {
            MoviePlayback(iMovieId);

            if (G_Match_Number == 25)
            {
                MoviePlayback(4);
                MoviePlayback(22);
                func_001CFE60(22);
            }
        }
    }

    if (iAsset != -1)
    {
        func_001CFE60(iAsset);
    }
}

/*
================
StoryIntroMoviePlay

Plays the first film of the story in front of its first match
================
*/
void StoryIntroMoviePlay(int iMatch)
{
    if (iMatch == 0)
    {
        MoviePlayback(5);                       // story 1
    }
}

/*
================
PrintStoryInfo

Meant to write the number of the match, the two characters, the arena and the computer's difficulty and level over the picture. The release returns at
once
================
*/
void PrintStoryInfo()
{
    int iCharId;
    int iOppId;
    char pcTime[4];
    int iArenaId;
    int iSubArenaId;
    int iArenaTextId;
    int iSubArenaTextId;
    char str_buff[255];

    return;                                     // the rest is never reached. guess: how it used its texts, which are in the program

    sprintf(str_buff, "match %d", g_StoryProgression.currMatch + 1);

    PrintStringCentered(320, 360, 255, 1, str_buff);

    iCharId = g_StoryProgression.currCharId;
    iOppId = g_StoryProgression.currOppId;

    sprintf(str_buff, "%s vs %s", InGame_Text[iCharId + FIRST_CHARACTER_TEXT], InGame_Text[iOppId + FIRST_CHARACTER_TEXT]);

    PrintStringCentered(320, 380, 255, 1, str_buff);

    iArenaId = g_StoryProgression.currArena - FIRST_ARENA;
    iSubArenaId = g_StoryProgression.currSubArenaId;

    iArenaTextId = iArenaId + 295;              // the names of the arenas in fe_text
    iSubArenaTextId = g_eSubArenaInfoTbl[iArenaId][iSubArenaId].iSubArenaName;

    sprintf(str_buff, "%s of %s", fe_text[iSubArenaTextId], fe_text[iArenaTextId]);

    PrintStringCentered(320, 400, 255, 1, str_buff);

    sprintf(pcTime, "%d", AI[1].iActive_Diff);
    PrintString(50, 150, 255, 1, "Diff");
    PrintString(150, 150, 255, 1, pcTime);

    sprintf(pcTime, "%d", AI[1].iActive_Level - 3);
    PrintString(50, 175, 255, 1, "Level");
    PrintString(150, 175, 255, 1, pcTime);
}

/*
================
Init_Story_Continue

Makes the plate behind the title of the menus, a sprite that is hidden until it is needed
================
*/
void Init_Story_Continue()
{
    GS_Object_Type *sobject_p;

    Story_Continue.sobject_p = GetAvailableObject();
    sobject_p = Story_Continue.sobject_p;

    AssignPanelSprite(sobject_p, 0, 61, TIMER_BACKGROUND_SPRITE);

    sobject_p->x_scn = Story_Continue.x;
    sobject_p->y_scn = Story_Continue.y;
    sobject_p->xs = Story_Continue.fScale1;
    sobject_p->ys = Story_Continue.fScale1;

    sobject_p->flags = 0x830;                   // centred in x and y, in the foreground
    sobject_p->sort_adjust = 6;
    sobject_p->UpdateRoutine = NULL;
    Story_Continue.sobject_p->hidden_f = 1;
}

/*
================
Update_Story_Continue

Stops the match for a menu, IGM_TYPE_..., and comes back when the menu is closed. The players' answer is in iInGameSelect and Exit_Set. Does nothing
during a fade, while the black bars of an introduction or a victory are shown for a pause, or for the dummy's pad in practice mode
================
*/
void Update_Story_Continue(int iType)
{
    if (fade_active_f)
    {
        return;
    }

    if (widescreen_list[0].sobject_p->hidden_f == 0 && iType == IGM_TYPE_PAUSE)
    {
        return;
    }

    if (params2.game_mode == GAME_MODE_PRACTICE && g_sInGameMenuInfo.iActivePad == dummy_player - 1
            && g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex != DUMMY_CONTROLLER)         // dummy on controller
    {
        return;
    }

    Story_Continue.iType = iType;

    if (!IGM_Set_No_Controller())
    {
        return;
    }

    IGM_Set_Base_Parameters();

    while (g_sInGameMenuInfo.iInGameSelect == 0)
    {
        if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_MAIN)
        {
            g_Con.Practice.Record_Menu.iIndex = 0;
            g_Con.Practice.Toggle_Main_Menu.iIndex = 0;
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_MAIN)
        {
            g_Con.Practice.Toggle_Arena_Menu.iIndex = 0;
            g_Con.Practice.Toggle_Character_Menu.iIndex = 0;
            g_Con.Practice.Toggle_Character_Menu.iSub_Index = 0;
        }

        IGM_Update_Menu_Controls();

        UpdatePanel();
        Update_Screen_Flash();

        if (params2.game_mode == GAME_MODE_PRACTICE)
        {
            UpdatePractice2Mode();
        }

        if (Story_Continue.iType == IGM_TYPE_REMATCH || Story_Continue.iType == IGM_TYPE_CONTINUE)
        {
            // The countdown stands still while a controller is missing
            if (Story_Continue.iNo_Controller_f == 0 || (Story_Continue.iNo_Controller_f && g_Con.iState != IGM_STATE_OPEN))
            {
                Story_Continue.iTimer_Active_f = Update_Continue();
            }
        }
        else
        {
            Story_Continue.iTimer_Active_f = Update_Continue();
        }

        if (IGM_Do_Menu_Exit())
        {
            break;
        }

        Draw_All_No_Updates();

        IGM_Check_For_Controller();

        IGM_Do_Menu_Text();

        IGM_Update_Menu_Sounds();
    }

    if (params2.game_mode == GAME_MODE_PRACTICE)
    {
        if (g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_SUPERS].iIndex == 2)            // max supers
        {
            g_Con.Practice.iFill_Supers_f = 1;
        }
    }

    if (Exit_Set == 0 && Will_Exit == 0)
    {
        RestartGameSounds();
    }
}

/*
================
Story_Survival_Change_Opp

In a match against the clock, alternates to the other sentinel and starts the round again with it. Returns 1 then, and 0 in any other match
================
*/
int Story_Survival_Change_Opp()
{
    if (params2.game_mode != GAME_MODE_STORY)
    {
        return 0;
    }

    if (g_StoryMatchInfo[G_Match_Number].iSpecial_Match_f & SPECIAL_SURVIVAL)
    {
        if (params2.param_player_info[dummy_player - 1].character_type == 20)
        {
            params2.param_player_info[dummy_player - 1].character_type = 21;            // sentinel b
        }
        else
        {
            params2.param_player_info[dummy_player - 1].character_type = 20;            // sentinel a
        }

        second_game_f = 5;                      // with another opponent
        PartialGameDataReset();
        Clear_Word_Slides();
        ResetRound();
        gCurrentRound--;
        G_Objects[1].hidden_f = 0;
        G_Objects[2].hidden_f = 0;
        SetWideScreenOff();
        return 1;
    }

    return 0;
}

/*
================
Story_Survival_Timer

Counts the clock down in a match against the clock, and draws it. At 0 the picture fades to black, the player chooses a character if the match has
that, and the opponent loses. It stands still during the introduction, while paused, and when one of the two is beaten
================
*/
void Story_Survival_Timer()
{
    SS_Time.bComplete = false;

    if (!(g_StoryMatchInfo[G_Match_Number].iSpecial_Match_f & SPECIAL_SURVIVAL))
    {
        return;
    }

    if (G_Objects[1].energy_meter == 0 || G_Objects[2].energy_meter == 0)
    {
        Draw_Story_Survival_Timer_Numbers();
        return;
    }

    if (G_Flags2.panel == 0)
    {
        return;
    }

    if (intro_f)
    {
        Draw_Story_Survival_Timer_Numbers();
        return;
    }

    if (!SS_Time.bTime_Over_f)
    {
        if (!GameTimer_Pause_f)
        {
            SS_Time.iTime[3]--;

            if (SS_Time.iTime[3] < 0)
            {
                SS_Time.iTime[3] = SS_Time.iDig_Reset[3];

                SS_Time.iTime[2]--;

                if (SS_Time.iTime[2] < 0)
                {
                    SS_Time.iTime[2] = SS_Time.iDig_Reset[2];

                    SS_Time.iTime[1]--;

                    if (SS_Time.iTime[1] < 0)
                    {
                        SS_Time.iTime[1] = SS_Time.iDig_Reset[1];

                        SS_Time.iTime[0]--;

                        if (SS_Time.iTime[0] < 0)
                        {
                            SS_Time.iTime[0] = 0;
                            SS_Time.iTime[1] = 0;
                            SS_Time.iTime[2] = 0;
                            SS_Time.iTime[3] = 0;

                            if (!SS_Time.bOpponent_Beaten_f)
                            {
                                G_Objects[human_player].energy_meter = 0;
                                return;
                            }

                            SS_Time.bTime_Over_f = true;
                            fade_active_f = 1;
                            fade_brightness = 1;
                        }
                    }
                }
            }
        }
    }
    else
    {
        fade_brightness += 2;

        if (fade_brightness > 128)
        {
            Check_Story_Char_Select();

            SS_Time.iTime[0] = SS_Time.iTime_Reset[0];
            SS_Time.iTime[1] = SS_Time.iTime_Reset[1];
            SS_Time.iTime[2] = SS_Time.iTime_Reset[2];
            SS_Time.iTime[3] = SS_Time.iTime_Reset[3];

            SS_Time.bTime_Over_f = false;
            fade_active_f = 0;
            SS_Time.bComplete = true;
            G_Objects[dummy_player].energy_meter = 0;
            gRoundEnd.winner = 2 - dummy_player;
            fade_brightness = 128;
            Exit_Set = 2;
            return;
        }
    }

    Draw_Story_Survival_Timer_Numbers();
}

/*
================
Draw_Story_Survival_Timer_Numbers

Draws the clock beside the energy bars, yellow at first and red at the end
================
*/
void Draw_Story_Survival_Timer_Numbers()
{
    int iColor[3];
    int iFull_Color;
    char pcTime[4];

    SS_Time.x = g_Panel_Pos.pBase[0] + SS_Time.iBase_Off_x;
    SS_Time.y = g_Panel_Pos.pBase[1] + SS_Time.iBase_Off_y;

    iColor[0] = 255;                            // red, green and blue
    iColor[2] = 0;

    iColor[1] = (SS_Time.iTime[0] * 10 + SS_Time.iTime[1]) * 255
            / (SS_Time.iTime_Reset[0] * 10 + SS_Time.iTime_Reset[1]);

    if (iColor[1] < 0 || iColor[1] > 255)
    {
        iColor[1] = 0;
    }

    iFull_Color = -((iColor[0] << 16) + (iColor[1] << 8) + iColor[2]);

    sprintf(pcTime, "%d", SS_Time.iTime[0]);

    PrintStringCenteredScaled(SS_Time.x + SS_Time.iOff_x[0], SS_Time.y, iFull_Color, 1, pcTime, SS_Time.xs, SS_Time.ys);

    sprintf(pcTime, "%d", SS_Time.iTime[1]);

    PrintStringCenteredScaled(SS_Time.x + SS_Time.iOff_x[1], SS_Time.y, iFull_Color, 1, pcTime, SS_Time.xs, SS_Time.ys);

    PrintStringCenteredScaled(SS_Time.x + SS_Time.iOff_x[4], SS_Time.y + SS_Time.iOff_y[0], iFull_Color, 1, ".",
            SS_Time.xs, SS_Time.ys);

    PrintStringCenteredScaled(SS_Time.x + SS_Time.iOff_x[4], SS_Time.y + SS_Time.iOff_y[1], iFull_Color, 1, ".",
            SS_Time.xs, SS_Time.ys);

    sprintf(pcTime, "%d", SS_Time.iTime[2]);

    PrintStringCenteredScaled(SS_Time.x + SS_Time.iOff_x[2], SS_Time.y, iFull_Color, 1, pcTime, SS_Time.xs, SS_Time.ys);

    sprintf(pcTime, "%d", SS_Time.iTime[3]);

    PrintStringCenteredScaled(SS_Time.x + SS_Time.iOff_x[3], SS_Time.y, iFull_Color, 1, pcTime, SS_Time.xs, SS_Time.ys);
}

/*
================
Check_Story_Char_Select

After a match that has it, lets the player choose the next character. Comes back when that is done. After a match against the clock the picture is
black, and comes back first
================
*/
void Check_Story_Char_Select()
{
    int iTemp_Count = 60;

    if (g_StoryMatchInfo[G_Match_Number].iSpecial_Match_f & SPECIAL_CHOOSE_CHAR)
    {
        StopGameSounds();
        JoyPad_StopAllShocks();

        if (g_StoryMatchInfo[G_Match_Number].iSpecial_Match_f & SPECIAL_SURVIVAL)
        {
            G_Objects[1].hidden_f = 1;
            G_Objects[2].hidden_f = 1;

            G_Flags2.panel = 0;

            Draw_All();

            while (1)
            {
                iTemp_Count--;
                if (iTemp_Count > 0)
                {
                    Draw_All_No_Updates();
                    continue;
                }
                else
                {
                    iTemp_Count = 0;
                }

                SetWideScreenOn();

                fade_brightness -= 2;

                if (fade_brightness <= 0)
                {
                    fade_brightness = 1;
                    ReleaseFadeObject();
                    break;
                }

                func_0012E838();
                Draw_All_No_Updates();
            }
        }

        g_Scs.iState = SCS_START;
        while (g_Scs.iState != SCS_NULL)
        {
            ProcessJoypad();
            func_0012AB40();
            pxSoundUpdateSystem();
            Update_Story_Char_Select();
            IGM_Check_For_Controller();
            IGM_Do_Menu_Directions();
            Draw_All_No_Updates();
        }

        Draw_All_No_Updates();

        G_Flags2.panel = 1;
    }
}

/*
================
Update_Story_Char_Select

One frame of the choice of a character: the plate and the box grow, the player goes from picture to picture and takes one, the box flashes, and all
shrinks again
================
*/
void Update_Story_Char_Select()
{
    int ii;
    int iMap_Id;
    PAD_CONTROL_DATA *pGPad;

    // Match 13 is in the savage lands like match 18, but has other characters
    if (G_Match_Number == 13)
    {
        iMap_Id = 4;
    }
    else
    {
        iMap_Id = Background_Number - FIRST_ARENA;
    }

    if (g_Scs.pMap[iMap_Id].iAvailable == SCS_NOT_AVAILABLE)
    {
        g_Scs.iState = SCS_NULL;
        return;
    }

    // SetSubsHiddenFlag(id, 2) hides an object of the arena, and SetSubsHiddenFlag(id, ~3) shows it
    switch (g_Scs.iState)
    {
    case SCS_NULL:
        for (ii = 0; ii < SCS_MAX_PARTS; ii++)
        {
            if (Background_Number == 5)    // the savage lands have two sets
            {
                SetSubsHiddenFlag(g_Scs.pMap[4].pObj_Id[ii], 2);
                SetSubsHiddenFlag(g_Scs.pMap[Background_Number - FIRST_ARENA].pObj_Id[ii], 2);
            }
            else
            {
                SetSubsHiddenFlag(g_Scs.pMap[iMap_Id].pObj_Id[ii], 2);
            }
        }
        return;

    case SCS_START:
        Clear_Word_Slides();

        g_Scs.fCurr_Scale = g_Scs.fStart_Scale;
        g_Scs.fAdj_Scale = (g_Scs.fEnd_Scale - g_Scs.fStart_Scale) / g_Scs.iIntro_Time;

        arena_subs_transparency[g_Scs.pMap[iMap_Id].pObj_Id[SCS_FLASH]] = g_Scs.iFlash_Alpha_Start;
        g_Scs.iChar_Index = 0;
        g_Scs.iIntro_Count = g_Scs.iIntro_Time;
        g_Scs.iState = SCS_SLIDE_IN;

        break;
    case SCS_SLIDE_IN:
        Position_Story_Char_Select();
        Update_Story_Char_Select_Text();

        SetSubsHiddenFlag(g_Scs.pMap[iMap_Id].pObj_Id[SCS_MAIN_PLATE], ~3);

        g_Scs.fCurr_Scale += g_Scs.fAdj_Scale;
        if (g_Scs.fCurr_Scale >= g_Scs.fEnd_Scale)
        {
            g_Scs.fCurr_Scale = g_Scs.fEnd_Scale;
        }

        g_Scs.iIntro_Count--;
        if (g_Scs.iIntro_Count < 0)
        {
            SetSubsHiddenFlag(g_Scs.pMap[iMap_Id].pObj_Id[SCS_SELECT_BOX], ~3);
            g_Scs.iState = SCS_SELECT;
        }

        break;
    case SCS_SELECT:
        Position_Story_Char_Select();
        Update_Story_Char_Select_Text();

        pGPad = &joypad_data.pad[human_player - 1];

        if (pGPad->debounced & SCE_PADLright)
        {
            g_Scs.iChar_Index = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].iSelect_Index[1];
            PlayFrontEndSound(0, 16, 0);
        }
        else if (pGPad->debounced & SCE_PADLleft)
        {
            g_Scs.iChar_Index = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].iSelect_Index[0];
            PlayFrontEndSound(0, 16, 0);
        }
        else if (pGPad->debounced & SCE_PADLup)
        {
            g_Scs.iChar_Index = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].iSelect_Index[2];
            PlayFrontEndSound(0, 16, 0);
        }
        else if (pGPad->debounced & SCE_PADLdown)
        {
            g_Scs.iChar_Index = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].iSelect_Index[3];
            PlayFrontEndSound(0, 16, 0);
        }

        if (pGPad->debounced & SCE_PADRdown)
        {
            PlayFrontEndSound(0, 16, 0);
            g_StoryProgression.currCharId = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].iChar;
            g_Scs.iState = SCS_CONFIRM;
        }

        break;
    case SCS_CONFIRM:
        Position_Story_Char_Select();
        Update_Story_Char_Select_Text();

        SetSubsHiddenFlag(g_Scs.pMap[iMap_Id].pObj_Id[SCS_FLASH], ~3);

        arena_subs_transparency[g_Scs.pMap[iMap_Id].pObj_Id[SCS_FLASH]] -= g_Scs.iFlash_Alpha_Adj;

        if (arena_subs_transparency[g_Scs.pMap[iMap_Id].pObj_Id[SCS_FLASH]] <= 0)
        {
            arena_subs_transparency[g_Scs.pMap[iMap_Id].pObj_Id[SCS_FLASH]] = 1;

            SetSubsHiddenFlag(g_Scs.pMap[iMap_Id].pObj_Id[SCS_FLASH], 2);

            g_Scs.iIntro_Count = g_Scs.iIntro_Time;
            g_Scs.iState = SCS_SLIDE_OUT;
        }

        break;
    case SCS_SLIDE_OUT:
        Position_Story_Char_Select();
        Update_Story_Char_Select_Text();

        SetSubsHiddenFlag(g_Scs.pMap[iMap_Id].pObj_Id[SCS_SELECT_BOX], 2);

        g_Scs.fCurr_Scale -= g_Scs.fAdj_Scale;
        if (g_Scs.fCurr_Scale < g_Scs.fStart_Scale)
        {
            g_Scs.fCurr_Scale = g_Scs.fStart_Scale;
        }

        g_Scs.iIntro_Count--;
        if (g_Scs.iIntro_Count < 0)
        {
            SetSubsHiddenFlag(g_Scs.pMap[iMap_Id].pObj_Id[SCS_MAIN_PLATE], 2);
            g_Scs.iState = SCS_END;
        }

        break;
    case SCS_END:
        g_Scs.iState = SCS_NULL;

        break;
    default:
        break;
    }
}

/*
================
Position_Story_Char_Select

Puts the three objects of the choice in front of the camera, the box and the flash where the chosen character is
================
*/
void Position_Story_Char_Select()
{
    int ii;
    int iMap_Id;
    pxVec4f vecInput;
    pxVec4f vecOutput;

    if (G_Match_Number == 13)
    {
        iMap_Id = 4;
    }
    else
    {
        iMap_Id = Background_Number - FIRST_ARENA;
    }

    if (g_Scs.pMap[iMap_Id].iAvailable == SCS_NOT_AVAILABLE)
    {
        return;
    }

    for (ii = 0; ii < SCS_MAX_PARTS; ii++)
    {
        if (ii == SCS_SELECT_BOX)
        {
            vecInput[0] = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].vecPos[0];
            vecInput[1] = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].vecPos[1];
            vecInput[2] = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].vecPos[2];
        }
        else if (ii == SCS_FLASH)
        {
            vecInput[0] = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].vecPos[0] + g_Scs.pPart[ii].vecPos[0];
            vecInput[1] = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].vecPos[1] + g_Scs.pPart[ii].vecPos[1];

            if (Background_Number == 6)    // the X-mansion
            {
                vecInput[2] = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].vecPos[2] + g_Scs.pPart[ii].vecPos[2]
                        - 1.0f;
            }
            else
            {
                vecInput[2] = g_Scs.pMap[iMap_Id].pChars[g_Scs.iChar_Index].vecPos[2] + g_Scs.pPart[ii].vecPos[2];
            }
        }
        else
        {
            vecInput[0] = g_Scs.pPart[ii].vecPos[0];
            vecInput[1] = g_Scs.pPart[ii].vecPos[1];
            vecInput[2] = g_Scs.pPart[ii].vecPos[2];
        }

        vecInput[3] = 1.0f;

        tgtMake_Vector_Relative_Camera(vecOutput, vecInput);

        tsobject.x = vecOutput[0];
        tsobject.y = vecOutput[1];
        tsobject.z = vecOutput[2];
        tgtSet_Sub_Object_Position(G_Objects, &tsobject, g_Scs.pMap[iMap_Id].pObj_Id[ii]);

        tsobject.zr = 0.0f;
        tsobject.yr = 0.0f;
        tsobject.xr = 0.0f;
        tsobject.face_camera_f = 1;
        tgtSet_Sub_Object_Rotation(G_Objects, &tsobject, g_Scs.pMap[iMap_Id].pObj_Id[ii]);

        tsobject.xs = g_Scs.fCurr_Scale;
        tsobject.ys = g_Scs.fCurr_Scale;
        tsobject.zs = g_Scs.fCurr_Scale;

        tgtSet_Sub_Object_Scale((tgt_Object_Type *) G_Objects, (tgt_Object_Type *) &tsobject,
                g_Scs.pMap[iMap_Id].pObj_Id[ii]);
    }
}

/*
================
Update_Story_Char_Select_Text

Writes the title and, when all needed controllers are connected, the pulsing help for the buttons
================
*/
void Update_Story_Char_Select_Text()
{
    static int iBright = 255;                   // our name
    static int iDir = 0;                        // our name
    static int iStep = 5;                       // our name

    PrintStringCenteredScaled(Story_Continue.x, Story_Continue.y - Story_Continue.iOff_y1 + g_Scs.iYText_Offsets[0],
            Story_Continue.iBright, 1, "CHOOSE NEXT CHARACTER", Story_Continue.fScale2, Story_Continue.fScale2);

    if (Story_Continue.iNo_Controller_f)
    {
        return;
    }

    if (iDir == 0)
    {
        iBright -= iStep;
    }
    else
    {
        iBright += iStep;
    }

    if (iBright >= 255)
    {
        iDir = 0;
        iBright = 255;
    }
    else if (iBright <= 64)
    {
        iBright = 64;
        iDir = 1;
    }

    PrintStringCenteredScaled((int) Story_Continue.fDirect_Pos[0][0],
            (int) Story_Continue.fDirect_Pos[0][1] + g_Scs.iYText_Offsets[1], iBright, 1, "\007\022\007\023",
            Story_Continue.fDirect_Pos[0][2], Story_Continue.fDirect_Pos[0][2]);

    PrintStringCenteredScaled((int) Story_Continue.fDirect_Pos[1][0],
            (int) Story_Continue.fDirect_Pos[1][1] + g_Scs.iYText_Offsets[1], iBright, 1, InGame_Text[40],
            Story_Continue.fDirect_Pos[1][2], Story_Continue.fDirect_Pos[1][2]);

    PrintStringCenteredScaled((int) Story_Continue.fDirect_Pos[2][0],
            (int) Story_Continue.fDirect_Pos[2][1] + g_Scs.iYText_Offsets[1], iBright, 1, "\007\001",
            Story_Continue.fDirect_Pos[2][2], Story_Continue.fDirect_Pos[2][2]);

    PrintStringCenteredScaled((int) Story_Continue.fDirect_Pos[3][0],
            (int) Story_Continue.fDirect_Pos[3][1] + g_Scs.iYText_Offsets[1], iBright, 1, InGame_Text[39],
            Story_Continue.fDirect_Pos[3][2], Story_Continue.fDirect_Pos[3][2]);
}

/*
================
IGM_Set_Base_Parameters

Gets a menu ready to open: the match stands still and without sounds, and nothing is chosen yet. A recording of the practice mode ends
================
*/
void IGM_Set_Base_Parameters()
{
    Story_Continue.iSelected = 0;
    Story_Continue.iNo_Controller_f = 0;
    g_Con.iNo_Choice_Count = 0;
    g_Con.iExit_Asap = IGM_EXIT_ASAP_NULL;
    Story_Continue.iPrev_Timer_Pause = GameTimer_Pause_f;
    g_sInGameMenuInfo.iInGameSelect = 0;
    g_Con.iState = IGM_STATE_START;

    if (Story_Continue.iType == IGM_TYPE_PAUSE && params2.game_mode == GAME_MODE_PRACTICE)
    {
        g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_MAIN;
    }
    else
    {
        g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_NULL;
    }

    Clear_Word_Slides();

    StopGameSounds();

    JoyPad_StopAllShocks();

    GameTimer_Pause_f = 1;

    PlayFrontEndSound(0, 16, 0);

    Story_Continue.iConfirm_f = 0;

    if (AI[dummy_player - 1].Record.iTemp_Sequence_f || AI[dummy_player - 1].Record.iRecord_AI_Sequence_f)
    {
        g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex = 0;                 // off
    }

    AI_Flag_Manage(dummy_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
    AI_Flag_Manage(human_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
}

/*
================
IGM_Set_No_Controller

Turns IGM_TYPE_NO_CONTROLLER into a pause for the player whose controller is missing. Returns 0 when nobody needs the missing one, and then there is
no menu; 1 in all other cases. Check_Controller says which are missing: 1, 2, or 3 for both
================
*/
int IGM_Set_No_Controller()
{
    int ret;

    if (Story_Continue.iType == IGM_TYPE_NO_CONTROLLER)
    {
        ret = Check_Controller();

        if (ret)
        {
            if (ret == 1 && G_Objects[1].human_f == 0)
            {
                return 0;
            }

            if (ret == 2 && G_Objects[2].human_f == 0)
            {
                return 0;
            }

            if (ret == 3)
            {
                if (G_Objects[1].human_f == 0 && G_Objects[2].human_f == 0)
                {
                    return 0;
                }
            }
        }
        else
        {
            return 0;
        }

        // The dummy needs its controller only when it is moved with it and no recording is active
        if (params2.game_mode == GAME_MODE_PRACTICE
                && (g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex != DUMMY_CONTROLLER
                        || AI[dummy_player - 1].Record.iRecord_AI_Sequence_f
                        || AI[dummy_player - 1].Record.iTemp_Sequence_f))
        {
            switch (ret)
            {
            case 1:
                if (dummy_player == 1)
                {
                    return 0;
                }

                break;
            case 2:
                if (dummy_player - 1 == 1)
                {
                    return 0;
                }

                break;
            case 3:
                if (dummy_player == 1)
                {
                    ret = 2;
                }
                else
                {
                    ret = 1;
                }

                break;
            default:
                break;
            }
        }

        iDelayed_Controller_Check = 60;
        Story_Continue.iType = IGM_TYPE_PAUSE;

        if (ret == 1)
        {
            g_sInGameMenuInfo.iActivePad = 0;
        }
        else if (ret == 2)
        {
            g_sInGameMenuInfo.iActivePad = 1;
        }
        else
        {
            if (G_Objects[1].human_f == 0)
            {
                g_sInGameMenuInfo.iActivePad = 1;
            }
            else if (G_Objects[2].human_f == 0)
            {
                g_sInGameMenuInfo.iActivePad = 0;
            }
            else
            {
                g_sInGameMenuInfo.iActivePad = 0;
            }
        }
    }

    return 1;
}

/*
================
IGM_Check_For_Controller

Which controllers are missing while a menu is open? iNo_Controller_f gets the answer, without those that nobody needs. A pause goes back from its
second page then, because only the first one shows the message, and resets the selection once all needed controllers are back
================
*/
void IGM_Check_For_Controller()
{
    int iPrev_No_Controller;            // our name

    iPrev_No_Controller = Story_Continue.iNo_Controller_f;
    Story_Continue.iNo_Controller_f = Check_Controller();

    switch (Story_Continue.iNo_Controller_f)
    {
    case 1:
        if (G_Objects[1].human_f != 1)
        {
            Story_Continue.iNo_Controller_f = 0;
        }

        break;
    case 2:
        if (G_Objects[2].human_f != 1)
        {
            Story_Continue.iNo_Controller_f = 0;
        }

        break;
    case 3:
        if (G_Objects[1].human_f != 1 && G_Objects[2].human_f != 1)
        {
            Story_Continue.iNo_Controller_f = 0;
        }
        else if (G_Objects[1].human_f != 1)
        {
            Story_Continue.iNo_Controller_f = 2;
        }
        else if (G_Objects[2].human_f != 1)
        {
            Story_Continue.iNo_Controller_f = 1;
        }

        break;
    default:
        break;
    }

    if (params2.game_mode == GAME_MODE_PRACTICE && g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex != DUMMY_CONTROLLER)
    {
        switch (Story_Continue.iNo_Controller_f)
        {
        case 1:
            if (dummy_player == 1)
            {
                Story_Continue.iNo_Controller_f = 0;
            }

            break;
        case 2:
            if (dummy_player - 1 == 1)
            {
                Story_Continue.iNo_Controller_f = 0;
            }

            break;
        case 3:
            if (dummy_player == 1)
            {
                Story_Continue.iNo_Controller_f = 2;
            }
            else
            {
                Story_Continue.iNo_Controller_f = 1;
            }

            break;
        default:
            break;
        }
    }

    if (Story_Continue.iNo_Controller_f && g_Con.iState != IGM_STATE_OPEN && Story_Continue.iType == IGM_TYPE_PAUSE
            && g_Con.iState != IGM_STATE_CLOSE && g_Con.iState != IGM_STATE_SLIDE_OUT && g_Con.iState != IGM_STATE_END
            && g_Con.iState != IGM_STATE_CLOSED)
    {
        g_Con.iExit_Asap = IGM_EXIT_ASAP_TO_MAIN_MENU;
    }

    if (iPrev_No_Controller != Story_Continue.iNo_Controller_f && Story_Continue.iNo_Controller_f == 0)
    {
        g_Con.iPause_Option_Selected = 0;
        g_Con.Practice.Main_Menu.iIndex = 0;
    }
}

/*
================
IGM_Update_Menu_Controls

What the players press in a menu. After "continue" the pad of the player that has lost counts, in a pause the one that has asked for it, and for a
rematch both. iChoice_Confirmed becomes 1 for the button that accepts, and 2 to go back
================
*/
void IGM_Update_Menu_Controls()
{
    int jj;
    PAD_CONTROL_DATA *pGPad;
    PAD_CONTROL_DATA *pGPad2;
    IGM_TEXT_MENU *pMenu;
    IGM_TEXT_HOR_ID *pLine;

    ProcessJoypad();
    func_0012AB40();

    if (g_Con.iNo_Choice_Count)
    {
        g_Con.iNo_Choice_Count--;
        if (g_Con.iNo_Choice_Count < 0)
        {
            g_Con.iNo_Choice_Count = 0;
        }

        return;
    }

    if (g_Con.iExit_Asap)
    {
        if (g_Con.iExit_Asap == IGM_EXIT_ASAP_TO_MAIN_MENU && Story_Continue.iType == IGM_TYPE_PAUSE && g_Con.iState == IGM_STATE_OPEN)
        {
            g_Con.iExit_Asap = IGM_EXIT_ASAP_NULL;
            g_Con.iChoice_Confirmed = 0;
        }
        else
        {
            g_Con.iChoice_Confirmed = 2;
            return;
        }
    }

    if (Story_Continue.iNo_Controller_f && (Story_Continue.iType == IGM_TYPE_CONTINUE || Story_Continue.iType == IGM_TYPE_REMATCH))
    {
        return;
    }

    // While a controller is missing, a pause offers only its last line, EXIT, and both controllers can choose it
    if (Story_Continue.iNo_Controller_f == 1 || Story_Continue.iNo_Controller_f == 2 || Story_Continue.iNo_Controller_f == 3)
    {
        pGPad = &joypad_data.pad[0];
        pGPad2 = &joypad_data.pad[1];
        g_Con.iPause_Option_Selected = 2;
        g_Con.Practice.Main_Menu.iIndex = 5;
    }
    else if (Story_Continue.iType == IGM_TYPE_REMATCH)
    {
        pGPad = &joypad_data.pad[0];
        pGPad2 = &joypad_data.pad[1];
    }
    else if (Story_Continue.iType == IGM_TYPE_PAUSE)
    {
        pGPad = &joypad_data.pad[g_sInGameMenuInfo.iActivePad];
        pGPad2 = &joypad_data.pad[g_sInGameMenuInfo.iActivePad];
    }
    else
    {
        pGPad = &joypad_data.pad[1 - gRoundEnd.winner];
        pGPad2 = &joypad_data.pad[1 - gRoundEnd.winner];
    }

    if ((pGPad->debounced & SCE_PADRdown) || (pGPad2->debounced & SCE_PADRdown))
    {
        if (g_Con.iState == IGM_STATE_OPEN)
        {
            g_Con.iChoice_Confirmed = 1;
            Story_Continue.iSound_Forward_f = 1;
        }
    }

    if ((pGPad->debounced & SCE_PADRup) && Story_Continue.iType != IGM_TYPE_CONTINUE && Story_Continue.iType != IGM_TYPE_REMATCH
            && (g_Con.iState == IGM_STATE_OPEN || g_Con.iState == IGM_STATE_SUB_OPEN || g_Con.iState == IGM_STATE_SUB_SLIDE_OUT))
    {
        if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER
                || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT
                || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA)
        {
            g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_MAIN;
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM)
        {
            g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_PLAYER;
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM)
        {
            g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_OPPONENT;
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM)
        {
            g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_ARENA;
        }
        else
        {
            g_Con.iChoice_Confirmed = 2;
        }

        Story_Continue.iSound_Back_f = 1;
    }

    if ((pGPad->debounced & SCE_PADLleft) || (pGPad->debounced & SCE_PADLright) || (pGPad2->debounced & SCE_PADLleft)
            || (pGPad2->debounced & SCE_PADLright))
    {
        Story_Continue.iSelected = 1 - Story_Continue.iSelected;
        Story_Continue.iSound_Direction_f = 1;
    }

    if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_OPTIONS)
    {
        int iCheck_Controller;

        if (pGPad->repeat & SCE_PADLup)
        {
            Story_Continue.iSound_Direction_f = 1;
            g_Con.Practice.Options_Menu.iIndex += NUM_OPTIONS - 1;
            g_Con.Practice.Options_Menu.iIndex %= NUM_OPTIONS;
        }

        if (pGPad->repeat & SCE_PADLdown)
        {
            Story_Continue.iSound_Direction_f = 1;
            g_Con.Practice.Options_Menu.iIndex++;
            g_Con.Practice.Options_Menu.iIndex %= NUM_OPTIONS;
        }

        pMenu = &g_Con.Practice.Options_Menu;
        pLine = &g_Con.Practice.Options_Menu.pList_Hor_Id[pMenu->iIndex];

        iCheck_Controller = Check_Controller();

        // Values that are left out: the controller for the dummy when that isn't there, "text only" when somebody moves the dummy, and always
        // "counter basic"
        if (pGPad->repeat & SCE_PADLleft)
        {
            Story_Continue.iSound_Direction_f = 1;
            pLine->iIndex += pLine->iNum_Index - 1;
            pLine->iIndex %= pLine->iNum_Index;

            if ((iCheck_Controller == 1 && dummy_player == 1 && pLine->iIndex == DUMMY_CONTROLLER
                        && g_Con.Practice.Options_Menu.iIndex == OPTION_DUMMY)
                    || (iCheck_Controller == 2 && dummy_player - 1 == 1 && pLine->iIndex == DUMMY_CONTROLLER
                        && g_Con.Practice.Options_Menu.iIndex == OPTION_DUMMY)
                    || (pLine->iIndex == 2 && g_Con.Practice.Options_Menu.iIndex == OPTION_PANEL_DISPLAY
                        && g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex == DUMMY_CONTROLLER)
                    || (pLine->iIndex == 3 && g_Con.Practice.Options_Menu.iIndex == OPTION_ACTION))
            {
                pLine->iIndex += pLine->iNum_Index - 1;
                pLine->iIndex %= pLine->iNum_Index;
            }

            func_001F06E0();
        }

        if (pGPad->repeat & SCE_PADLright)
        {
            Story_Continue.iSound_Direction_f = 1;
            pLine->iIndex++;
            pLine->iIndex %= pLine->iNum_Index;

            if ((iCheck_Controller == 1 && dummy_player == 1 && pLine->iIndex == DUMMY_CONTROLLER
                        && g_Con.Practice.Options_Menu.iIndex == OPTION_DUMMY)
                    || (iCheck_Controller == 2 && dummy_player - 1 == 1 && pLine->iIndex == DUMMY_CONTROLLER
                        && g_Con.Practice.Options_Menu.iIndex == OPTION_DUMMY)
                    || (pLine->iIndex == 2 && g_Con.Practice.Options_Menu.iIndex == OPTION_PANEL_DISPLAY
                        && g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex == DUMMY_CONTROLLER)
                    || (pLine->iIndex == 3 && g_Con.Practice.Options_Menu.iIndex == OPTION_ACTION))
            {
                pLine->iIndex++;
                pLine->iIndex %= pLine->iNum_Index;
            }

            func_001F06E0();
        }

        if (pGPad->debounced & SCE_PADRup)    // back, and all options are as they were
        {
            Story_Continue.iSound_Back_f = 1;
            g_Con.iChoice_Confirmed = 2;

            for (jj = 0; jj < 20; jj++)
            {
                g_Con.Practice.Options_Menu.pList_Hor_Id[jj].iIndex =
                        g_Con.Practice.Options_Menu.pBackup_List_Hor_Id[jj].iIndex;
            }
        }

        if (pGPad->debounced & SCE_PADRdown)    // back, and they are kept
        {
            Story_Continue.iSound_Forward_f = 1;
            g_Con.iChoice_Confirmed = 2;
        }
    }
    else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_RECORD)
    {
        if (pGPad->repeat & SCE_PADLup)
        {
            Story_Continue.iSound_Direction_f = 1;
            g_Con.Practice.Record_Menu.iIndex += 3;
            g_Con.Practice.Record_Menu.iIndex %= 4;
        }

        if (pGPad->repeat & SCE_PADLdown)
        {
            Story_Continue.iSound_Direction_f = 1;
            g_Con.Practice.Record_Menu.iIndex++;
            g_Con.Practice.Record_Menu.iIndex %= 4;
        }

        if (pGPad->debounced & SCE_PADRdown)
        {
            switch (g_Con.Practice.Record_Menu.iIndex)
            {
            case 0:                             // record player
                g_Con.iExit_Asap = IGM_EXIT_ASAP_RECORD_PLAYER;

                break;
            case 1:                             // record opponent
                g_Con.iExit_Asap = IGM_EXIT_ASAP_RECORD_OPPONENT;

                break;
            case 2:                             // play normal
                if (g_Con.Practice.iLast_Player_Recorded)
                {
                    g_Con.iExit_Asap = IGM_EXIT_ASAP_RECORD_PLAY_NORMAL;
                }
                else
                {
                    g_Con.iNo_Choice_Count = 30;
                    Story_Continue.iSound_Error_f = 1;
                }

                break;
            case 3:                             // play repeat
                if (g_Con.Practice.iLast_Player_Recorded)
                {
                    g_Con.iExit_Asap = IGM_EXIT_ASAP_RECORD_PLAY_REPEAT;
                }
                else
                {
                    g_Con.iNo_Choice_Count = 30;
                    Story_Continue.iSound_Error_f = 1;
                }

                break;
            default:
                break;
            }
        }
    }
    else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_MAIN)
    {
        if (pGPad->repeat & SCE_PADLup)
        {
            Story_Continue.iSound_Direction_f = 1;
            g_Con.Practice.Toggle_Main_Menu.iIndex += 2;
            g_Con.Practice.Toggle_Main_Menu.iIndex %= 3;
        }

        if (pGPad->repeat & SCE_PADLdown)
        {
            Story_Continue.iSound_Direction_f = 1;
            g_Con.Practice.Toggle_Main_Menu.iIndex++;
            g_Con.Practice.Toggle_Main_Menu.iIndex %= 3;
        }

        if (pGPad->debounced & SCE_PADRdown)
        {
            Story_Continue.iSound_Forward_f = 1;

            switch (g_Con.Practice.Toggle_Main_Menu.iIndex)
            {
            case 0:
                g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_PLAYER;

                break;
            case 1:
                g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_OPPONENT;

                break;
            case 2:
                g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_ARENA;

                break;
            default:
                break;
            }
        }
    }
    else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER
            || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT)
    {
        // The list shows ten characters, and iSub_Index is the first of them
        if (pGPad->repeat & SCE_PADLup)
        {
            Story_Continue.iSound_Direction_f = 1;

            if (g_Con.Practice.Toggle_Character_Menu.iIndex == g_Con.Practice.Toggle_Character_Menu.iSub_Index)
            {
                g_Con.Practice.Toggle_Character_Menu.iIndex += NUM_TOGGLE_CHARACTERS - 1;
                g_Con.Practice.Toggle_Character_Menu.iIndex %= NUM_TOGGLE_CHARACTERS;
                g_Con.Practice.Toggle_Character_Menu.iSub_Index = g_Con.Practice.Toggle_Character_Menu.iIndex;
            }
            else
            {
                g_Con.Practice.Toggle_Character_Menu.iIndex += NUM_TOGGLE_CHARACTERS - 1;
                g_Con.Practice.Toggle_Character_Menu.iIndex %= NUM_TOGGLE_CHARACTERS;
            }
        }

        if (pGPad->repeat & SCE_PADLdown)
        {
            Story_Continue.iSound_Direction_f = 1;

            if (g_Con.Practice.Toggle_Character_Menu.iIndex
                    == (g_Con.Practice.Toggle_Character_Menu.iSub_Index + 9) % NUM_TOGGLE_CHARACTERS)
            {
                g_Con.Practice.Toggle_Character_Menu.iIndex++;
                g_Con.Practice.Toggle_Character_Menu.iIndex %= NUM_TOGGLE_CHARACTERS;

                g_Con.Practice.Toggle_Character_Menu.iSub_Index++;
                g_Con.Practice.Toggle_Character_Menu.iSub_Index %= NUM_TOGGLE_CHARACTERS;
            }
            else
            {
                g_Con.Practice.Toggle_Character_Menu.iIndex++;
                g_Con.Practice.Toggle_Character_Menu.iIndex %= NUM_TOGGLE_CHARACTERS;
            }
        }

        if (pGPad->debounced & SCE_PADRdown)
        {
            if (!isCharEnable(g_Con.Practice.Toggle_Character_Menu.iIndex))
            {
                g_Con.iNo_Choice_Count = 30;
                Story_Continue.iSound_Error_f = 1;
            }
            else
            {
                Story_Continue.iSound_Forward_f = 1;
                g_Con.Practice.Toggle_Confirm_Menu.iIndex = 0;

                if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER)
                {
                    g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM;
                }
                else
                {
                    g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM;
                }
            }
        }
    }
    else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA)
    {
        if (pGPad->repeat & SCE_PADLup)
        {
            Story_Continue.iSound_Direction_f = 1;
            g_Con.Practice.Toggle_Arena_Menu.iIndex += NUM_TOGGLE_ARENAS - 1;
            g_Con.Practice.Toggle_Arena_Menu.iIndex %= NUM_TOGGLE_ARENAS;
        }

        if (pGPad->repeat & SCE_PADLdown)
        {
            Story_Continue.iSound_Direction_f = 1;
            g_Con.Practice.Toggle_Arena_Menu.iIndex++;
            g_Con.Practice.Toggle_Arena_Menu.iIndex %= NUM_TOGGLE_ARENAS;
        }

        if (pGPad->debounced & SCE_PADRdown)
        {
            if (IsArenaLocked(g_FirstArena[g_Con.Practice.Toggle_Arena_Menu.iIndex]))
            {
                g_Con.iNo_Choice_Count = 30;
                Story_Continue.iSound_Error_f = 1;
            }
            else
            {
                Story_Continue.iSound_Forward_f = 1;
                g_Con.Practice.Toggle_Confirm_Menu.iIndex = 0;
                g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM;
            }
        }
    }
    else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM
            || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM
            || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM)
    {
        if ((pGPad->repeat & SCE_PADLup) || (pGPad->repeat & SCE_PADLdown))
        {
            Story_Continue.iSound_Direction_f = 1;
            g_Con.Practice.Toggle_Confirm_Menu.iIndex = 1 - g_Con.Practice.Toggle_Confirm_Menu.iIndex;
        }

        if (pGPad->debounced & SCE_PADRdown)
        {
            Story_Continue.iSound_Forward_f = 1;

            // Toggle_Confirm_Menu has NO and YES
            switch (g_Con.Practice.iMenu_Index)
            {
            case IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM:
                if (g_Con.Practice.Toggle_Confirm_Menu.iIndex == 0)
                {
                    g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_PLAYER;
                }
                else
                {
                    g_Con.iExit_Asap = IGM_EXIT_ASAP_CHANGE_PLAYER;
                }

                break;
            case IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM:
                if (g_Con.Practice.Toggle_Confirm_Menu.iIndex == 0)
                {
                    g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_OPPONENT;
                }
                else
                {
                    g_Con.iExit_Asap = IGM_EXIT_ASAP_CHANGE_OPPONENT;
                }

                break;
            case IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM:
                if (g_Con.Practice.Toggle_Confirm_Menu.iIndex == 0)
                {
                    g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_ARENA;
                }
                else
                {
                    g_Con.iExit_Asap = IGM_EXIT_ASAP_CHANGE_ARENA;
                }

                break;
            default:
                break;
            }
        }
    }

    // The first page of a pause: RESUME, MOVES, EXIT, or the six lines of the practice mode. The question whether to leave is answered with the same
    // buttons
    if (Story_Continue.iType == IGM_TYPE_PAUSE)
    {
        if (g_Con.iChoice_Confirmed == 0)
        {
            if ((pGPad->repeat & SCE_PADLdown) || (pGPad2->repeat & SCE_PADLdown))
            {
                Story_Continue.iSound_Direction_f = 1;

                if (Story_Continue.iConfirm_f == 0)
                {
                    if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_MAIN
                            && (Story_Continue.iNo_Controller_f != 1 && Story_Continue.iNo_Controller_f != 2 && Story_Continue.iNo_Controller_f != 3))
                    {
                        g_Con.Practice.Main_Menu.iIndex++;
                        g_Con.Practice.Main_Menu.iIndex %= 6;
                    }

                    if (Story_Continue.iNo_Controller_f != 1 && Story_Continue.iNo_Controller_f != 2 && Story_Continue.iNo_Controller_f != 3)
                    {
                        g_Con.iPause_Option_Selected++;
                        g_Con.iPause_Option_Selected %= 3;
                    }
                }

                g_Con.iPause_Confirm_Option_Selected++;
                g_Con.iPause_Confirm_Option_Selected %= 2;
            }

            if ((pGPad->repeat & SCE_PADLup) || (pGPad2->repeat & SCE_PADLup))
            {
                Story_Continue.iSound_Direction_f = 1;

                if (Story_Continue.iConfirm_f == 0)
                {
                    if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_MAIN
                            && (Story_Continue.iNo_Controller_f != 1 && Story_Continue.iNo_Controller_f != 2 && Story_Continue.iNo_Controller_f != 3))
                    {
                        g_Con.Practice.Main_Menu.iIndex += 5;
                        g_Con.Practice.Main_Menu.iIndex %= 6;
                    }

                    if (Story_Continue.iNo_Controller_f != 1 && Story_Continue.iNo_Controller_f != 2 && Story_Continue.iNo_Controller_f != 3)
                    {
                        g_Con.iPause_Option_Selected--;
                        if (g_Con.iPause_Option_Selected < 0)
                        {
                            g_Con.iPause_Option_Selected = 2;
                        }
                    }
                }

                g_Con.iPause_Confirm_Option_Selected--;
                if (g_Con.iPause_Confirm_Option_Selected < 0)
                {
                    g_Con.iPause_Confirm_Option_Selected = 1;
                }
            }
        }
    }
}

/*
================
IGM_Do_Menu_Text

Writes a menu: the title and "YES" and "NO", or the lines of a pause. When the player wants to leave, "CONFIRM" with "NO" and "YES" takes their place
================
*/
void IGM_Do_Menu_Text()
{
    int ii;
    static int iPal_Offset = 0;                 // our name

    if (G_Pal_Flag)
    {
        iPal_Offset = -15;
    }

    if (g_Con.iState == IGM_STATE_OPEN || g_Con.iState == IGM_STATE_TIME_OVER || g_Con.iState == IGM_STATE_CLOSE
            || g_Con.iState == IGM_STATE_SUB_SLIDE_IN || g_Con.iState == IGM_STATE_SUB_OPEN || g_Con.iState == IGM_STATE_SUB_SLIDE_OUT)
    {
        PrintStringCenteredScaled((int) (Story_Continue.x + g_Con.fPause_Menu_Moves_Font_Slide_Offset),
                (int) (Story_Continue.y - Story_Continue.iOff_y1 + g_Con.vecCurrent_Sprite_Pause_Offset[1] + iPal_Offset),
                Story_Continue.iBright, 1, InGame_Text[Story_Continue.iTypeText[Story_Continue.iType]], Story_Continue.fScale2,
                Story_Continue.fScale2);

        if (Story_Continue.iType != IGM_TYPE_PAUSE)
        {
            if (Story_Continue.iNo_Controller_f == 0)
            {
                Story_Continue.iBright_Curr[Story_Continue.iSelected] = Story_Continue.iBright;
                Story_Continue.fScale_Curr[Story_Continue.iSelected] = Story_Continue.fScale4;
                Story_Continue.iOff_Curr_y[Story_Continue.iSelected] = Story_Continue.iOff_y2;

                Story_Continue.iBright_Curr[1 - Story_Continue.iSelected] = Story_Continue.iDim;
                Story_Continue.fScale_Curr[1 - Story_Continue.iSelected] = Story_Continue.fScale3;
                Story_Continue.iOff_Curr_y[1 - Story_Continue.iSelected] = Story_Continue.iOff_y3;

                PrintStringCenteredScaled(Story_Continue.x - Story_Continue.iOff_x1,
                        Story_Continue.y + Story_Continue.iOff_Curr_y[0], Story_Continue.iBright_Curr[0], 1, InGame_Text[129],
                        Story_Continue.fScale_Curr[0], Story_Continue.fScale_Curr[0]);

                PrintStringCenteredScaled(Story_Continue.x + Story_Continue.iOff_x1,
                        Story_Continue.y + Story_Continue.iOff_Curr_y[1], Story_Continue.iBright_Curr[1], 1, InGame_Text[130],
                        Story_Continue.fScale_Curr[1], Story_Continue.fScale_Curr[1]);
            }
        }
        else
        {
            if (Story_Continue.iConfirm_f)
            {
                PrintStringCenteredScaled((int) (g_Con.iSprite_Pos[0] + g_Con.vecConfirm_Pos[0]
                            + g_Con.fPause_Menu_Moves_Font_Slide_Offset),
                        (int) (g_Con.iSprite_Pos[1] + g_Con.vecConfirm_Pos[1] + g_Con.fPause_Menu_Pos_Adjust
                            + g_Con.vecCurrent_Sprite_Pause_Offset[1]), Story_Continue.iBright, 1, InGame_Text[4],
                        g_Con.fPause_Menu_Scale_Large, g_Con.fPause_Menu_Scale_Large);

                for (ii = 0; ii < 2; ii++)
                {
                    if (ii == g_Con.iPause_Confirm_Option_Selected)
                    {
                        PrintStringCenteredScaled((int) (g_Con.iSprite_Pos[0] + g_Con.pPause_Confirm[ii].vecPos[0]
                                    + g_Con.fPause_Menu_Moves_Font_Slide_Offset),
                                (int) (g_Con.iSprite_Pos[1] + g_Con.pPause_Confirm[ii].vecPos[1]
                                    + g_Con.fPause_Menu_Pos_Adjust + g_Con.vecCurrent_Sprite_Pause_Offset[1]),
                                Story_Continue.iBright, 1, InGame_Text[g_Con.pPause_Confirm[ii].iText],
                                g_Con.fPause_Menu_Scale_Large, g_Con.fPause_Menu_Scale_Large);
                    }
                    else
                    {
                        int iColor;

                        iColor = Story_Continue.iDim;

                        if (g_Con.Practice.iMenu_Index != IGM_PRACTICE_MENU_NULL)
                        {
                            iColor = -(((int) g_Con.Practice.Main_Menu.vecColor_Dim[0] << 16)
                                    + ((int) g_Con.Practice.Main_Menu.vecColor_Dim[1] << 8)
                                    + (int) g_Con.Practice.Main_Menu.vecColor_Dim[2]);
                        }

                        PrintStringCenteredScaled((int) (g_Con.iSprite_Pos[0] + g_Con.pPause_Confirm[ii].vecPos[0]
                                    + g_Con.fPause_Menu_Moves_Font_Slide_Offset),
                                (int) (g_Con.iSprite_Pos[1] + g_Con.pPause_Confirm[ii].vecPos[1]
                                    + g_Con.vecCurrent_Sprite_Pause_Offset[1]), iColor, 1,
                                InGame_Text[g_Con.pPause_Confirm[ii].iText],
                                g_Con.fPause_Menu_Scale_Small, g_Con.fPause_Menu_Scale_Small);
                    }
                }
            }
            else if (g_Con.Practice.iMenu_Index != IGM_PRACTICE_MENU_NULL)
            {
                IGM_Do_Practice_Main_Menu();
            }
            else
            {
                for (ii = 0; ii < 3; ii++)
                {
                    if (ii == g_Con.iPause_Option_Selected)
                    {
                        PrintStringCenteredScaled((int) (g_Con.iSprite_Pos[0] + g_Con.pPause[ii].vecPos[0]
                                    + g_Con.fPause_Menu_Moves_Font_Slide_Offset),
                                (int) (g_Con.iSprite_Pos[1] + g_Con.pPause[ii].vecPos[1]
                                    + g_Con.fPause_Menu_Pos_Adjust + g_Con.vecCurrent_Sprite_Pause_Offset[1]),
                                Story_Continue.iBright, 1, InGame_Text[g_Con.pPause[ii].iText],
                                g_Con.fPause_Menu_Scale_Large, g_Con.fPause_Menu_Scale_Large);
                    }
                    else
                    {
                        PrintStringCenteredScaled((int) (g_Con.iSprite_Pos[0] + g_Con.pPause[ii].vecPos[0]
                                    + g_Con.fPause_Menu_Moves_Font_Slide_Offset),
                                (int) (g_Con.iSprite_Pos[1] + g_Con.pPause[ii].vecPos[1]
                                    + g_Con.vecCurrent_Sprite_Pause_Offset[1]), Story_Continue.iDim, 1,
                                InGame_Text[g_Con.pPause[ii].iText], g_Con.fPause_Menu_Scale_Small,
                                g_Con.fPause_Menu_Scale_Small);
                    }
                }
            }
        }

        IGM_Do_Menu_Directions();
    }
}

/*
================
IGM_Update_Menu_Sounds

Plays the sounds that the buttons have asked for. All four are the same one
================
*/
void IGM_Update_Menu_Sounds()
{
    pxSoundUpdateSystem();

    if (Story_Continue.iSound_Forward_f)
    {
        PlayFrontEndSound(0, 16, 0);
    }

    if (Story_Continue.iSound_Back_f)
    {
        PlayFrontEndSound(0, 16, 0);
    }

    if (Story_Continue.iSound_Direction_f)
    {
        PlayFrontEndSound(0, 16, 0);
    }

    if (Story_Continue.iSound_Error_f)
    {
        PlayFrontEndSound(0, 16, 0);
    }

    Story_Continue.iSound_Forward_f = 0;
    Story_Continue.iSound_Back_f = 0;
    Story_Continue.iSound_Direction_f = 0;
    Story_Continue.iSound_Error_f = 0;
}

/*
================
IGM_Do_Menu_Exit

When the menu has closed (iTimer_Active_f is 0), does what was chosen in it, and lets the match go on. Returns 1 then, and 0 while the menu is still
open. In the practice mode it can be another character or arena, which are loaded after the match has ended, or a recording. A new character never
wears the same costume number as the other fighter
================
*/
int IGM_Do_Menu_Exit()
{
    int jj;

    if (Story_Continue.iTimer_Active_f == 0)
    {
        if (g_Con.iExit_Asap)
        {
            switch (g_Con.iExit_Asap)
            {
            case IGM_EXIT_ASAP_CHANGE_PLAYER:
                Exit_Set = 5;                   // practice goes on
                second_game_f = 6;              // with another character for the player

                params2.param_player_info[human_player - 1].character_type =
                        g_Con.Practice.Toggle_Character_Menu.iIndex;

                if (G_Objects[human_player].character_sub_type == G_Objects[dummy_player].character_sub_type)
                {
                    if (G_Objects[human_player].character_sub_type == 0)
                    {
                        params2.param_player_info[human_player - 1].subtype = 1;
                        G_Objects[human_player].character_sub_type = 1;
                    }
                    else
                    {
                        params2.param_player_info[human_player - 1].subtype = 0;
                        G_Objects[human_player].character_sub_type = 0;
                    }
                }

                ResetRound();

                break;
            case IGM_EXIT_ASAP_CHANGE_OPPONENT:
                Exit_Set = 5;
                second_game_f = 5;              // with another opponent

                params2.param_player_info[dummy_player - 1].character_type =
                        g_Con.Practice.Toggle_Character_Menu.iIndex;

                if (G_Objects[human_player].character_sub_type == G_Objects[dummy_player].character_sub_type)
                {
                    if (G_Objects[human_player].character_sub_type == 0)
                    {
                        params2.param_player_info[dummy_player - 1].subtype = 1;
                        G_Objects[dummy_player].character_sub_type = 1;
                    }
                    else
                    {
                        params2.param_player_info[dummy_player - 1].subtype = 0;
                        G_Objects[dummy_player].character_sub_type = 0;
                    }
                }

                ResetRound();

                break;
            case IGM_EXIT_ASAP_CHANGE_ARENA:
                Exit_Set = 5;
                second_game_f = 1;              // everything is loaded again
                g_Con.Practice.iReload_From_Menu_f = 1;
                params2.arena_type = g_Con.Practice.Toggle_Arena_Menu.iIndex + FIRST_ARENA;
                params2.arena_sub_type = 0;
                Background_Sub_Number = 0;
                Visibility_Sub_Number = Background_Sub_Number;
                ResetRound();

                break;
            case IGM_EXIT_ASAP_RECORD_PLAYER:
                AI_Flag_Manage(human_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                AI[human_player - 1].Record.iRecord_AI_Sequence_f = 1;

                break;
            case IGM_EXIT_ASAP_RECORD_OPPONENT:
                AI_Flag_Manage(dummy_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                AI[dummy_player - 1].Record.iRecord_AI_Sequence_f = 1;

                g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex = DUMMY_CONTROLLER;
                g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_ACTION].iIndex = 0;
                g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_BLOCK].iIndex = 0;

                break;
            case IGM_EXIT_ASAP_RECORD_PLAY_NORMAL:
                if (g_Con.Practice.iLast_Player_Recorded == IGM_LAST_PL_REC_DUMMY)
                {
                    AI_Flag_Manage(dummy_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                    AI[dummy_player - 1].Record.iTemp_Sequence_f = 1;
                }
                else
                {
                    AI_Flag_Manage(human_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                    AI[human_player - 1].Record.iTemp_Sequence_f = 1;
                }

                if (g_Con.Practice.iLast_Player_Recorded == IGM_LAST_PL_REC_DUMMY)
                {
                    g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex = DUMMY_CONTROLLER;
                    g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_ACTION].iIndex = 0;
                    g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_BLOCK].iIndex = 0;
                }

                break;
            case IGM_EXIT_ASAP_RECORD_PLAY_REPEAT:      // iExit_Asap itself tells AI.cpp to start again at the end
                if (g_Con.Practice.iLast_Player_Recorded == IGM_LAST_PL_REC_DUMMY)
                {
                    AI_Flag_Manage(dummy_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                    AI[dummy_player - 1].Record.iTemp_Sequence_f = 1;
                }
                else
                {
                    AI_Flag_Manage(human_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                    AI[human_player - 1].Record.iTemp_Sequence_f = 1;
                }

                if (g_Con.Practice.iLast_Player_Recorded == IGM_LAST_PL_REC_DUMMY)
                {
                    g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex = DUMMY_CONTROLLER;
                    g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_ACTION].iIndex = 0;
                    g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_BLOCK].iIndex = 0;
                }

                break;
            default:
                break;
            }

            g_Con.iState = IGM_STATE_CLOSED;
            GameTimer_Pause_f = Story_Continue.iPrev_Timer_Pause;
            return 1;
        }

        if (Story_Continue.iType == IGM_TYPE_PAUSE)
        {
            if (g_Con.iChoice_Confirmed == 2)
            {
                g_Con.iState = IGM_STATE_CLOSED;
                GameTimer_Pause_f = Story_Continue.iPrev_Timer_Pause;
                return 1;
            }

            // EXIT is the third line of a pause, and the sixth in the practice mode. The question behind it has NO and YES
            if ((g_Con.iPause_Option_Selected == 2 && g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_NULL)
                    || (g_Con.Practice.Main_Menu.iIndex == 5 && g_Con.Practice.iMenu_Index != IGM_PRACTICE_MENU_NULL))
            {
                if (g_Con.iPause_Confirm_Option_Selected == 1)
                {
                    func_001F0768();            // the next practice begins with the first options again
                    IGM_Do_Practice_Options(dummy_player - 1, 0);
                    UpdatePanel();
                    ResetRound();
                    Exit_Set = 1;               // the player leaves the match

                    for (jj = 0; jj < 5; jj++)
                    {
                        tgtStart_Draw();
                        tgtEnd_Draw();
                    }
                }
            }

            // A pause during the introduction skips the rest of it
            if (intro_f && frameNum && Exit_Set == 0)
            {
                frameNum = end_intro_end_frame - 1;
            }

            g_Con.iState = IGM_STATE_CLOSED;
            GameTimer_Pause_f = Story_Continue.iPrev_Timer_Pause;
            return 1;
        }

        if (g_Con.iChoice_Confirmed == 0 || (Story_Continue.iSelected == 1 && g_Con.iChoice_Confirmed))
        {
            g_sInGameMenuInfo.iInGameSelect = 12;       // the front end
        }
        else
        {
            g_sInGameMenuInfo.iInGameSelect = 10;       // the same match again
        }

        g_Con.iState = IGM_STATE_CLOSED;
        Story_Continue.iTimer_Active_f = Update_Continue();

        Story_Continue.sobject_p->hidden_f = 1;
        gTimer = 99;
        GameTimer_Pause_f = Story_Continue.iPrev_Timer_Pause;
        return 1;
    }

    return 0;
}

/*
================
IGM_Do_Menu_Directions

Writes which button does what at the bottom of the screen, or that a controller is missing. While the story mode's choice of a character is open, only
the second
================
*/
void IGM_Do_Menu_Directions()
{
    int kk;

    if (g_Scs.iState == SCS_NULL)
    {
        int pos_val;
        int pos_add;

        switch (g_Con.Practice.iMenu_Index)
        {
        case IGM_PRACTICE_MENU_MOVES:
            IGM_Do_New_Menu_Directions(2);
            func_001733B0(1);
            return;

        case IGM_PRACTICE_MENU_OPTIONS:
            IGM_Do_New_Menu_Directions(0);
            func_001733B0(1);
            return;

        case IGM_PRACTICE_MENU_TOGGLE_MAIN:
        case IGM_PRACTICE_MENU_TOGGLE_PLAYER:
        case IGM_PRACTICE_MENU_TOGGLE_OPPONENT:
        case IGM_PRACTICE_MENU_TOGGLE_ARENA:
        case IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM:
        case IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM:
        case IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM:
        case IGM_PRACTICE_MENU_RECORD:
            IGM_Do_New_Menu_Directions(1);
            func_001733B0(1);
            return;

        default:
            break;
        }

        pos_add = 20;
        pos_val = 0;

        for (kk = 0; kk < 3; kk++)
        {
            Story_Continue.iYNo_Controller_Offset[kk] = pos_val;

            pos_val += pos_add;
        }
    }

    if (Story_Continue.iNo_Controller_f)
    {
        switch (Story_Continue.iNo_Controller_f)
        {
        case 1:
            for (kk = 0; kk < 3; kk++)
            {
                PrintStringCenteredScaled((int) Story_Continue.vecNo_Controller_Pos[0],
                        (int) (Story_Continue.vecNo_Controller_Pos[1] + Story_Continue.iYNo_Controller_Offset[kk]), 255,
                        1, cpMiss_Controller0_Msg[kk], Story_Continue.vecNo_Controller_Scale[0],
                        Story_Continue.vecNo_Controller_Scale[1]);
            }

            break;
        case 2:
            for (kk = 0; kk < 3; kk++)
            {
                PrintStringCenteredScaled((int) Story_Continue.vecNo_Controller_Pos[0],
                        (int) (Story_Continue.vecNo_Controller_Pos[1] + Story_Continue.iYNo_Controller_Offset[kk]), 255,
                        1, cpMiss_Controller1_Msg[kk], Story_Continue.vecNo_Controller_Scale[0],
                        Story_Continue.vecNo_Controller_Scale[1]);
            }

            break;
        case 3:
            for (kk = 0; kk < 3; kk++)
            {
                PrintStringCenteredScaled((int) Story_Continue.vecNo_Controller_Pos[0],
                        (int) (Story_Continue.vecNo_Controller_Pos[1] + Story_Continue.iYNo_Controller_Offset[kk]), 255,
                        1, cpNo_Controller_Msg[kk], Story_Continue.vecNo_Controller_Scale[0],
                        Story_Continue.vecNo_Controller_Scale[1]);
            }

            break;
        default:
            break;
        }
    }
    else if (Story_Continue.iType == IGM_TYPE_PAUSE)
    {
        if (g_Scs.iState == SCS_NULL)
        {
            if (g_Con.iState == IGM_STATE_SUB_OPEN || g_Con.iState == IGM_STATE_SUB_SLIDE_OUT)
            {
                IGM_Do_New_Menu_Directions(2);
                func_001733B0(1);
            }
            else
            {
                IGM_Do_New_Menu_Directions(1);
                func_001733B0(0);
            }
        }
    }
    else if (g_Scs.iState == SCS_NULL)
    {
        IGM_Do_New_Menu_Directions(3);
    }
}

/*
================
IGM_Do_Practice_Main_Menu

Writes the practice mode's pause menu beside its picture: the chosen line, and the one before and behind it in a darker colour
================
*/
void IGM_Do_Practice_Main_Menu()
{
    int iMenu_Index;
    int iColor;
    int iPos_x;
    int iPos_y;
    IGM_TEXT_MENU *pMenu = &g_Con.Practice.Main_Menu;

    if (g_Con.pGSObject[1])
    {
        pMenu->vecPos_Current[0] = g_Con.pGSObject[1]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[1]->y_scn;
    }
    else
    {
        return;
    }

    pMenu->vecPos_Current[0] += pMenu->vecPos_Base[0];
    pMenu->vecPos_Current[1] += pMenu->vecPos_Base[1];

    iMenu_Index = pMenu->iIndex;

    iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
    iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Lit[0]);
    iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Lit[1]);

    PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[iMenu_Index]],
            pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);

    iMenu_Index = pMenu->iIndex;
    iMenu_Index += 5;
    iMenu_Index %= 6;

    iColor = -(((int) pMenu->vecColor_Dim[0] << 16) + ((int) pMenu->vecColor_Dim[1] << 8) + (int) pMenu->vecColor_Dim[2]);
    iPos_x = (int) (pMenu->vecPos_Current[0] - pMenu->vecPos_Space[0]);
    iPos_y = (int) (pMenu->vecPos_Current[1] - pMenu->vecPos_Space[1]);

    PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[iMenu_Index]],
            pMenu->vecScale_Dim[0], pMenu->vecScale_Dim[1]);

    iMenu_Index = pMenu->iIndex;
    iMenu_Index++;
    iMenu_Index %= 6;

    iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Space[0]);
    iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Space[1]);

    PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[iMenu_Index]],
            pMenu->vecScale_Dim[0], pMenu->vecScale_Dim[1]);
}

/*
================
IGM_Do_New_Menu_Directions

Writes one of the four lines of help for the buttons, with pulsing brightness
================
*/
void IGM_Do_New_Menu_Directions(int iFlag)
{
    static int iBright = 255;                   // our name
    static int iDir = 0;                        // our name
    static int iStep = 5;                       // our name

    if (iDir == 0)
    {
        iBright -= iStep;
    }
    else
    {
        iBright += iStep;
    }

    if (iBright >= 255)
    {
        iDir = 0;
        iBright = 255;
    }
    else if (iBright <= 64)
    {
        iBright = 64;
        iDir = 1;
    }

    switch (iFlag)
    {
    case 0:                                     // choose a line and a value, confirm, back
        PrintStringCenteredScaled(320, 435, iBright, 1, InGame_Text[46], 0.7f, 0.7f);

        break;
    case 1:                                     // choose a line, confirm, back
        PrintStringCenteredScaled(320, 435, iBright, 1, InGame_Text[47], 0.7f, 0.7f);

        break;
    case 2:                                     // choose a line, back
        PrintStringCenteredScaled(320, 435, iBright, 1, InGame_Text[48], 0.7f, 0.7f);

        break;
    case 3:                                     // choose left or right, confirm
        PrintStringCenteredScaled(320, 435, iBright, 1, InGame_Text[49], 0.7f, 0.7f);

        break;
    default:
        break;
    }
}

/*
================
IGM_Do_Practice_Options

Does in each frame of the practice mode what its options say. iDummy is the number of the dummy, 0 or 1, and iPad what its controller or the computer
presses. Returns the buttons that count for the dummy: iPad, or those of an action or a block
================
*/
int IGM_Do_Practice_Options(int iDummy, int iPad)
{
    int ii;
    int iReturn_Pad = 0;
    static int iFlag = 0;
    G_Object_Type *pDummy;
    G_Object_Type *pObject;
    AI_CONTAINER *pAI;
    IGM_TEXT_HOR_ID *pOption;

    pObject = &G_Objects[human_player];
    pDummy = &G_Objects[iDummy + 1];

    if (iFlag == 0)
    {
        func_001F0768();

        iFlag = 1;
    }

    // The dummy does the same move again and again. Bit 1 of its move_direction says that it faces to the right
    pOption = &g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_ACTION];

    switch (pOption->iIndex)
    {
    case 1:                                     // crouch
        if (pDummy->current_move == IDLE_MOVE || pDummy->current_move == EVADE_MOVE
                || pDummy->current_move == CROUCH_MOVE)
        {
            iReturn_Pad = SCE_PADLdown;
        }

        break;
    case 2:                                     // jump
        if (pDummy->current_move == IDLE_MOVE || pDummy->current_move == EVADE_MOVE)
        {
            iReturn_Pad = SCE_PADLup;
        }

        break;
    case 3:                                     // counter basic
        if (pDummy->current_move == IDLE_MOVE)
        {
            iReturn_Pad = SCE_PADR2;
        }

        break;
    case 4:                                     // counter punch
        if (pDummy->current_move == IDLE_MOVE)
        {
            if (pDummy->move_direction & 2)
            {
                iReturn_Pad = SCE_PADLright | SCE_PADR2;
            }
            else
            {
                iReturn_Pad = SCE_PADLleft | SCE_PADR2;
            }
        }

        break;
    case 5:                                     // counter kick
        if (pDummy->current_move == IDLE_MOVE)
        {
            if (pDummy->move_direction & 2)
            {
                iReturn_Pad = SCE_PADLleft | SCE_PADR2;
            }
            else
            {
                iReturn_Pad = SCE_PADLright | SCE_PADR2;
            }
        }

        break;
    case 6:                                     // counter low
        if (pDummy->current_move == IDLE_MOVE)
        {
            iReturn_Pad = SCE_PADLdown | SCE_PADR2;
        }

        break;
    case 7:                                     // throw
        if (pDummy->current_move == IDLE_MOVE)
        {
            iReturn_Pad = SCE_PADR1;
        }

        break;
    case 8:                                     // tech front
        if (pDummy->current_move == FALL_MOVE || pDummy->current_move == LIE_MOVE)
        {
            if (pDummy->move_direction & 2)
            {
                iReturn_Pad = SCE_PADLright;
            }
            else
            {
                iReturn_Pad = SCE_PADLleft;
            }
        }

        break;
    case 9:                                     // tech back
        if (pDummy->current_move == FALL_MOVE || pDummy->current_move == LIE_MOVE)
        {
            if (pDummy->move_direction & 2)
            {
                iReturn_Pad = SCE_PADLleft;
            }
            else
            {
                iReturn_Pad = SCE_PADLright;
            }
        }

        break;
    case 10:                                    // tech up
        if (pDummy->current_move == FALL_MOVE || pDummy->current_move == LIE_MOVE)
        {
            iReturn_Pad = SCE_PADLup;
        }

        break;
    case 11:                                    // tech down
        if (pDummy->current_move == FALL_MOVE || pDummy->current_move == LIE_MOVE)
        {
            iReturn_Pad = SCE_PADLdown;
        }

        break;
    case 12:                                    // tech attack
        if (pDummy->current_move == FALL_MOVE || pDummy->current_move == LIE_MOVE || pDummy->current_move == RECOIL_MOVE)
        {
            iReturn_Pad = SCE_PADRup | SCE_PADRright | SCE_PADRdown | SCE_PADRleft;
        }

        break;
    default:
        break;
    }

    // The dummy blocks: away from the other one, and down as well unless the attack can't be blocked that way
    pOption = &g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_BLOCK];

    switch (pOption->iIndex)
    {
    case 1:                                     // all
        if (pObject->current_move == ATTACK_MOVE
                && (pObject->animation_info.frame
                    < anim_p_info[pObject->animation_info.current_animation]->hit_off_frame + 1
                    || pDummy->current_move == BLOCK_MOVE)
                && pDummy->current_move != FALL_MOVE && pDummy->current_move != LIE_MOVE)
        {
            if (pObject->unblockable_height & STATE_CROUCHING)
            {
                if (pDummy->move_direction & 2)
                {
                    iReturn_Pad = SCE_PADLleft;
                }
                else
                {
                    iReturn_Pad = SCE_PADLright;
                }
            }
            else
            {
                if (pDummy->move_direction & 2)
                {
                    iReturn_Pad = SCE_PADLleft | SCE_PADLdown;
                }
                else
                {
                    iReturn_Pad = SCE_PADLright | SCE_PADLdown;
                }
            }
        }

        break;
    case 2:                                     // high
        if (pObject->current_move == ATTACK_MOVE
                && (pObject->animation_info.frame
                    < anim_p_info[pObject->animation_info.current_animation]->hit_off_frame + 1
                    || pDummy->current_move == BLOCK_MOVE)
                && pDummy->current_move != FALL_MOVE && pDummy->current_move != LIE_MOVE)
        {
            if (pDummy->move_direction & 2)
            {
                iReturn_Pad = SCE_PADLleft;
            }
            else
            {
                iReturn_Pad = SCE_PADLright;
            }
        }

        break;
    case 3:                                     // low, always
        if (pDummy->current_move != FALL_MOVE && pDummy->current_move != LIE_MOVE && pDummy->iGround_React_f == 0)
        {
            if (pDummy->move_direction & 2)
            {
                iReturn_Pad = SCE_PADLleft | SCE_PADLdown;
            }
            else
            {
                iReturn_Pad = SCE_PADLright | SCE_PADLdown;
            }
        }

        break;
    case 4:                                     // auto: for 60 frames after a hit
        if (pDummy->current_move == FALL_MOVE || pDummy->current_move == RECOIL_MOVE)
        {
            g_Con.Practice.iAuto_Block_Count = 0;
        }
        else if (pDummy->current_move == GET_UP_MOVE)
        {
            g_Con.Practice.iAuto_Block_Count = 60;
        }
        else if (pObject->current_move != ATTACK_MOVE || g_Con.Practice.iAuto_Block_Count < 59)
        {
            g_Con.Practice.iAuto_Block_Count++;

            if (g_Con.Practice.iAuto_Block_Count > 60)
            {
                g_Con.Practice.iAuto_Block_Count = 60;
            }
        }

        if (g_Con.Practice.iAuto_Block_Count < 60)
        {
            if (pObject->current_move == ATTACK_MOVE
                    && (pObject->animation_info.frame
                        < anim_p_info[pObject->animation_info.current_animation]->hit_off_frame + 1
                        || pDummy->current_move == BLOCK_MOVE)
                    && pDummy->current_move != FALL_MOVE && pDummy->current_move != LIE_MOVE)
            {
                if (pObject->unblockable_height & STATE_CROUCHING)
                {
                    if (pDummy->move_direction & 2)
                    {
                        iReturn_Pad = SCE_PADLleft;
                    }
                    else
                    {
                        iReturn_Pad = SCE_PADLright;
                    }
                }
                else
                {
                    if (pDummy->move_direction & 2)
                    {
                        iReturn_Pad = SCE_PADLleft | SCE_PADLdown;
                    }
                    else
                    {
                        iReturn_Pad = SCE_PADLright | SCE_PADLdown;
                    }
                }
            }
        }

        break;
    default:
        break;
    }

    pOption = &g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY];
    pAI = &AI[iDummy];

    switch (pOption->iIndex)
    {
    case DUMMY_CONTROLLER:
        iReturn_Pad = iPad;
        pDummy->human_f = 1;

        break;
    case 2:                                     // level one to level ten
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        iReturn_Pad = iPad;
        pDummy->human_f = 0;
        pAI->iActive_Diff = params2.game_difficult;
        pAI->iActive_Level = pOption->iIndex + 1;

        break;
    default:
        pDummy->human_f = 1;

        break;
    }

    if (pOption->iIndex == DUMMY_CONTROLLER)
    {
        g_Con.Practice.iDummy_On_Controller_f = 1;
    }
    else
    {
        g_Con.Practice.iDummy_On_Controller_f = 0;
    }

    pOption = &g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_SUPERS];

    switch (pOption->iIndex)
    {
    case 1:                                     // infinite
        for (ii = 0; ii < 2; ii++)
        {
            G_Objects[ii + 1].super1 = SUPER1_FULL;
            G_Objects[ii + 1].super2 = SUPER2_FULL;
            G_Objects[ii + 1].super3 = SUPER3_FULL;
        }

        break;
    case 2:    // max: they fill up again when a fighter has done nothing for a while
    {
        for (ii = 0; ii < 2; ii++)
        {
            if (G_Objects[ii + 1].iIdle_Loop_Count > 0)
            {
                g_Con.Practice.iFill_Supers_f = 1;
            }

            if (g_Con.Practice.iFill_Supers_f)
            {
                if (G_Objects[ii + 1].super1 != SUPER1_FULL || G_Objects[ii + 1].super2 != SUPER2_FULL
                        || G_Objects[ii + 1].super3 != SUPER3_FULL)
                {
                    static int siSuper_Time = 15;       // how many frames it takes

                    G_Objects[ii + 1].super1 += SUPER1_FULL / siSuper_Time;
                    if (G_Objects[ii + 1].super1 > SUPER1_FULL)
                    {
                        G_Objects[ii + 1].super1 = SUPER1_FULL;
                    }

                    G_Objects[ii + 1].super2 += SUPER2_FULL / siSuper_Time;
                    if (G_Objects[ii + 1].super2 > SUPER2_FULL)
                    {
                        G_Objects[ii + 1].super2 = SUPER2_FULL;
                    }

                    G_Objects[ii + 1].super3 += SUPER3_FULL / siSuper_Time;
                    if (G_Objects[ii + 1].super3 > SUPER3_FULL)
                    {
                        G_Objects[ii + 1].super3 = SUPER3_FULL;
                    }
                }
                else
                {
                    g_Con.Practice.iFill_Supers_f = 0;
                }
            }
        }

        break;
    }
    default:
        break;
    }

    pOption = &g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_PANEL_DISPLAY];

    switch (pOption->iIndex)
    {
    case 0:                                     // off
        gPracticeInfo.display = 3;

        break;
    case 1:                                     // all
        gPracticeInfo.display = 0;

        break;
    case 2:                                     // text only, but not when somebody moves the dummy
        if (g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex == DUMMY_CONTROLLER)
        {
            gPracticeInfo.display = 0;
            pOption->iIndex = 1;
        }
        else
        {
            gPracticeInfo.display = 1;
        }

        break;
    case 3:                                     // bars only
        gPracticeInfo.display = 2;

        break;
    default:
        break;
    }

    pOption = &g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_KEY_DISPLAY];

    if (pOption->iIndex == 1 && AI[0].Record.iRecord_AI_Sequence_f == 0 && AI[1].Record.iRecord_AI_Sequence_f == 0)
    {
        gDisplayMove = 1;
    }
    else
    {
        gDisplayMove = 0;
    }

    pOption = &g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_TRANSITIONS];

    if (pOption->iIndex == 0)
    {
        g_Con.Practice.iNo_Sequences_f = 1;
    }
    else
    {
        g_Con.Practice.iNo_Sequences_f = 0;
    }

    return iReturn_Pad;
}

/*
================
func_001F0528

In match 22 of the story, the super bars of a Wolverine whom a player moves are locked. While he could win back energy he loses it instead, a little
every few frames, but the last point stays. Control calls it in each frame
================
*/
void func_001F0528()
{
    int ii;
    static int iCount = 0;              // our name: frames until he loses energy again
    static int iAmount = 25;            // our name
    static int iDelay = 5;              // our name

    if (!G_Objects[1].energy_meter || !G_Objects[2].energy_meter)
    {
        return;
    }

    if (params2.game_mode == GAME_MODE_STORY && G_Match_Number == 22)
    {
        for (ii = 0; ii < MAX_PLAYERS; ii++)
        {
            if (G_Objects[ii + 1].character_type == 1 && G_Objects[ii + 1].human_f)
            {
                G_Objects[ii + 1].sSuper_Lock_Timer = 60;

                if (G_Objects[ii + 1].energy_meter && G_Objects[ii + 1].recoverable_meter)
                {
                    iCount--;
                    if (iCount < 0)
                    {
                        iCount = iDelay;

                        if (G_Objects[ii + 1].energy_meter - iAmount <= 0)
                        {
                            G_Objects[ii + 1].energy_meter = 1;
                        }
                        else if (G_Objects[ii + 1].recoverable_meter - iAmount <= 0)
                        {
                            G_Objects[ii + 1].recoverable_meter = 1;
                        }
                        else
                        {
                            G_Objects[ii + 1].energy_meter -= iAmount;
                            G_Objects[ii + 1].recoverable_meter -= iAmount;
                        }
                    }
                }
            }
        }
    }
}

/*
================
func_001F0630

From match 12 of the story on, some hits of the Sentinels and of Bastion lock the super bars of a player for 600 frames, and "super disabled" slides
in. when_hit calls it for each hit
================
*/
void func_001F0630(G_Object_Type *attacker, G_Object_Type *defender)
{
    if (params2.game_mode == GAME_MODE_STORY && G_Match_Number >= 12 && defender->human_f)
    {
        if (attacker->character_type >= 20 && attacker->character_type <= 22)
        {
            if (anim_p_info[attacker->animation_info.current_animation]->attacking_part >= 16
                    && anim_p_info[attacker->animation_info.current_animation]->attacking_part <= 17)
            {
                func_00164A98(InGame_Text[143], callout_pink, defender->object_number - 1);
                defender->sSuper_Lock_Timer = 600;
            }
        }
    }
}

/*
================
func_001F06E0

Turns off the options of the practice mode that don't go together with the one that was just turned on: a dummy that somebody moves or the
computer plays doesn't act or block by itself
================
*/
void func_001F06E0()
{
    IGM_TEXT_MENU *pMenu = &g_Con.Practice.Options_Menu;                                   // our name
    IGM_TEXT_HOR_ID *pLine = &g_Con.Practice.Options_Menu.pList_Hor_Id[pMenu->iIndex];     // our name

    if (pLine->iIndex && g_Con.Practice.Options_Menu.iIndex == OPTION_DUMMY)
    {
        g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_ACTION].iIndex = 0;
        g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_BLOCK].iIndex = 0;
    }

    if (pLine->iIndex && g_Con.Practice.Options_Menu.iIndex == OPTION_ACTION)
    {
        g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex = 0;
    }

    if (pLine->iIndex && g_Con.Practice.Options_Menu.iIndex == OPTION_BLOCK)
    {
        g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_DUMMY].iIndex = 0;
    }
}

/*
================
func_001F0768

Gives the options of the practice mode the values that they begin with
================
*/
void func_001F0768()
{
    int ii;

    for (ii = 0; ii < NUM_OPTIONS; ii++)
    {
        g_Con.Practice.Options_Menu.pList_Hor_Id[ii].iIndex = 0;
    }

    g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_PANEL_DISPLAY].iIndex = 1;
    g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_KEY_DISPLAY].iIndex = 1;
    g_Con.Practice.Options_Menu.pList_Hor_Id[OPTION_TRANSITIONS].iIndex = 1;
    g_Con.Practice.iAuto_Block_Count = 60;
}
