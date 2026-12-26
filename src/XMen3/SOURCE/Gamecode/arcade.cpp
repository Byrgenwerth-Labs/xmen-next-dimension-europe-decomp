// arcade.cpp -- the order of the fights and the arenas in arcade mode, and the "press start" message for a second player

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

#define NUM_ARCADE_MATCHES 50          // our name

_BOSS_MATCH g_Boss_Match[NUM_CHARACTERS] = {
    {4, 11}, {4, 11}, {4, 11}, {4, 11}, {15, 11}, {4, 11}, {1, 11}, {4, 11}, {4, 11}, {4, 11}, {4, 11}, {4, 11}, {4, 11},
    {4, 11}, {4, 11}, {6, 11}, {4, 11}, {4, 11}, {4, 11}, {4, 11}, {4, 11}, {4, 11}, {4, 11}, {4, 11}, {4, 11},
};
ARCADE_MATCH_LIST g_AC_Match;

/*
================
Init_Arcade_Progression

Sets up the first fight: the orders of the opponents and arenas, and the parameters of the match
================
*/
void Init_Arcade_Progression()
{
    if (G_Match_Number == 0)
    {
        Set_Arcade_Opponent_Order();
        Set_Arcade_Arena_Order();

        params2.param_player_info[dummy_player - 1].character_type = g_AC_Match.pMatch[0].iOpp;
        params2.arena_type = g_AC_Match.pMatch[0].iMap;
        params2.arena_sub_type = g_AC_Match.pMatch[0].iSub_Arena;
        Background_Sub_Number = g_AC_Match.pMatch[0].iSub_Arena;
        Visibility_Sub_Number = Background_Sub_Number;
    }
}

/*
================
Update_Arcade_Progression

Sets the parameters of the next fight. The last one has more rounds
================
*/
void Update_Arcade_Progression()
{
    if (G_Match_Number >= 0 && G_Match_Number < NUM_ARCADE_MATCHES)
    {
        params2.param_player_info[dummy_player - 1].character_type = g_AC_Match.pMatch[G_Match_Number].iOpp;

        if (params2.arena_type != g_AC_Match.pMatch[G_Match_Number].iMap)
        {
            g_AC_Match.bNew_Map_f = true;
        }
        else
        {
            g_AC_Match.bNew_Map_f = false;
            iNo_Map_Camera_Intro_f = 1;
        }

        params2.arena_type = g_AC_Match.pMatch[G_Match_Number].iMap;
        params2.arena_sub_type = g_AC_Match.pMatch[G_Match_Number].iSub_Arena;
        Background_Sub_Number = g_AC_Match.pMatch[G_Match_Number].iSub_Arena;
        Visibility_Sub_Number = Background_Sub_Number;

        if (G_Match_Number == NUM_ARCADE_MATCHES - 1)
        {
            gNumOfRounds = 7;
        }
        else
        {
            gNumOfRounds = 3;
        }
    }
}

/*
================
Set_Arcade_Opponent_Order

Mixes the characters that are unlocked, without the player's own, and repeats them until every fight has one
================
*/
void Set_Arcade_Opponent_Order()
{
    int ii;
    int iPlayer_Char;
    int pTemp_Char_List[NUM_CHARACTERS];
    int iCount = 0;
    int iIndex = 0;
    int iLoop = 0;

    iPlayer_Char = params2.param_player_info[human_player - 1].character_type;

    for (ii = 0; ii < NUM_CHARACTERS; ii++)
    {
        if (isCharEnable(ii) && iPlayer_Char != ii)
        {
            pTemp_Char_List[iIndex] = ii;
            iIndex++;
        }
    }
    Randomize_List(pTemp_Char_List, iIndex);

    for (; iCount < NUM_ARCADE_MATCHES; iCount++)
    {
        iLoop = iCount;
        iLoop = iLoop % iIndex;
        g_AC_Match.pMatch[iCount].iOpp = pTemp_Char_List[iLoop];
    }
}

/*
================
Set_Arcade_Arena_Order

Does the same with the arenas and their sub-arenas. The last fight is in the boss's arena
================
*/
void Set_Arcade_Arena_Order()
{
    int ii;
    int iTemp_Map_List[9];
    int iNum_Maps = 0;
    int iMap_Index = 0;
    int iTemp_Sub_List[6];
    int iNum_Subs = 0;
    int iCount = 0;
    int iPlayer_Char;
    int iArena;
    SubArenaInfo *pSub_Arenas;

    iPlayer_Char = params2.param_player_info[human_player - 1].character_type;

    for (ii = 0; ii < 9; ii++)
    {
        iArena = ii + FIRST_ARENA;
        if (iArena == 11 || iArena == 4 || iArena == 6 || iArena == 7)
        {
            iTemp_Map_List[iNum_Maps] = ii;
            iNum_Maps++;
        }
    }
    Randomize_List(iTemp_Map_List, iNum_Maps);

    while (iCount < NUM_ARCADE_MATCHES)
    {
        pSub_Arenas = g_eSubArenaInfoTbl[iTemp_Map_List[iMap_Index]];
        iNum_Subs = 0;
        for (ii = 0; ii < 6; ii++)
        {
            if (pSub_Arenas[ii].iSubArenaName)
            {
                iNum_Subs++;
            }
        }
        for (ii = 0; ii < iNum_Subs; ii++)
        {
            iTemp_Sub_List[ii] = pSub_Arenas[ii].iSubArenaId;
        }
        Randomize_List(iTemp_Sub_List, iNum_Subs);

        for (ii = 0; ii < iNum_Subs; ii++)
        {
            g_AC_Match.pMatch[iCount].iMap = iTemp_Map_List[iMap_Index] + FIRST_ARENA;
            g_AC_Match.pMatch[iCount].iSub_Arena = iTemp_Sub_List[ii];
            iCount++;
            if (iCount >= NUM_ARCADE_MATCHES)
            {
                break;
            }
        }
        iMap_Index++;
        if (iMap_Index >= iNum_Maps)
        {
            iMap_Index = 0;
        }
    }

    pSub_Arenas = g_eSubArenaInfoTbl[g_Boss_Match[iPlayer_Char].iMap - FIRST_ARENA];
    iNum_Subs = 0;
    for (ii = 0; ii < 6; ii++)
    {
        if (pSub_Arenas[ii].iSubArenaName)
        {
            iNum_Subs++;
        }
    }
    for (ii = 0; ii < iNum_Subs; ii++)
    {
        iTemp_Sub_List[ii] = pSub_Arenas[ii].iSubArenaId;
    }
    Randomize_List(iTemp_Sub_List, iNum_Subs);

    g_AC_Match.pMatch[NUM_ARCADE_MATCHES - 1].iMap = g_Boss_Match[iPlayer_Char].iMap;
    g_AC_Match.pMatch[NUM_ARCADE_MATCHES - 1].iSub_Arena = iTemp_Sub_List[0];
}

/*
================
Randomize_List

Exchanges two neighbours of the list 300 times
================
*/
void Randomize_List(int *pList, int iNum_Elements)
{
    int ii;
    int iRand;
    int iTemp1;
    int iTemp2;

    for (ii = 0; ii < 300; ii++)
    {
        if (iNum_Elements == 0)
        {
            return;
        }
        iRand = rand_pete() % iNum_Elements;

        if (iRand + 1 != iNum_Elements)
        {
            iTemp1 = pList[iRand];
            iTemp2 = pList[iRand + 1];
            pList[iRand] = iTemp2;
            pList[iRand + 1] = iTemp1;
        }
        else
        {
            iTemp1 = pList[iRand];
            iTemp2 = pList[0];
            pList[iRand] = iTemp2;
            pList[0] = iTemp1;
        }
    }
}

/*
================
Is_New_Arcade_Map

Is the next fight in another arena?
================
*/
bool Is_New_Arcade_Map()
{
    return g_AC_Match.bNew_Map_f;
}

PRESS_START_TAUNT g_Start_Taunt = {
    45, 400, 3, {0.6f, 0.9f, 0.0f, 0.0f}, {255.0f, 255.0f, 0.0f, 0.0f}, {{100.0f, 25.0f, 0.0f, 0.0f}, {535.0f, 25.0f, 0.0f, 0.0f}}, 0, 0, 0,
};

/*
================
Press_Start_To_Join

The message for the second player in arcade mode. iFlag: 0 looks at the other player's pad, anything else shows the message
================
*/
void Press_Start_To_Join(int iFlag)
{
    int ii;
    int jj;
    int iColor;
    PAD_CONTROL_DATA *pGPad;

    if (params2.game_mode != 3)
    {
        g_Start_Taunt.iText_Active_f = 0;
        return;
    }
    if (G_Flags2.panel == 0)
    {
        return;
    }
    if (fade_active_f == 1)
    {
        return;
    }
    if (!widescreen_list[0].sobject_p->hidden_f)
    {
        return;
    }

    if (iFlag == 0)
    {
        pGPad = &joypad_data.pad[2 - human_player];
        if (pGPad->raw == 0x800)
        {
            g_Start_Taunt.iExit_f = 1;
        }
    }
    else
    {
        if (g_Start_Taunt.iExit_f)
        {
            Exit_Set = 1;
            params2.game_mode = 4;
            for (jj = 0; jj < 8; jj++)
            {
                tgtStart_Draw();
                tgtEnd_Draw();
            }
            g_Start_Taunt.iExit_f = 0;
            return;
        }
        else
        {
            g_Start_Taunt.iExit_f = 0;
        }
    }

    g_Start_Taunt.iPause_Count++;
    g_Start_Taunt.iPause_Count = g_Start_Taunt.iPause_Count % g_Start_Taunt.iPause_Time;

    if (g_Start_Taunt.iPause_Count > g_Start_Taunt.iPause_Time / g_Start_Taunt.iFlash_Balence)
    {
        g_Start_Taunt.iText_Active_f = 1;
        iColor = -(((int) g_Start_Taunt.vecColor[0] << 16) + ((int) g_Start_Taunt.vecColor[1] << 8) + (int) g_Start_Taunt.vecColor[2]);

        for (ii = 0; ii < 2; ii++)
        {
            if (ii == human_player - 1)
            {
                continue;
            }
            PrintStringCenteredScaled((int) g_Start_Taunt.vecPos_Player[ii][0], (int) g_Start_Taunt.vecPos_Player[ii][1], iColor, 1,
                    InGame_Text[g_Start_Taunt.iText_Id], g_Start_Taunt.vecScale[0], g_Start_Taunt.vecScale[1]);
        }
    }
    else
    {
        g_Start_Taunt.iText_Active_f = 0;
    }
}
